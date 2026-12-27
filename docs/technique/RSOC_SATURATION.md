# R_soc — saturation de la résistance à bas SoC

**Version** : v1.0.1  
**Fichier** : `src/BatteryModelPhy.h` (`calculateRsocWithSaturation`)

---

## Le principe

La résistance interne **augmente quand le SoC baisse** (électrolyte moins
conducteur à bas SoC). `R_soc` est un **facteur multiplicatif** :

```
R_int_final = R_T · R_soc        R_T = résistance corrigée en température (mΩ)
```

---

## Le problème historique

La formule d'origine `R_soc = 1 + γ·(1/s − 1)` **explosait** à bas SoC, avec un
seuil arbitraire à 1 % et un fallback « magique » (×99) :

```
SoC = 50 % → R_soc = 1,5
SoC = 1 %  → R_soc = 50,5     (plomb, γ = 0,5)
SoC = 0,1 % → R_soc = 500,5   ✗ physiquement impossible
```

## La solution : saturation lisse

Un **plafond physique par technologie** `R_soc_max`, atteint par une **saturation
exponentielle lisse** :

```
Step 1 : R_unbounded  = 1 + γ_soc·(1/s_ref − 1)
Step 2 : overshoot    = R_unbounded − 1
         max_overshoot = R_soc_max − 1
         factor       = overshoot / max_overshoot
Step 3 : smoothing    = 1 − e^(−2·factor²)
Output : R_soc        = 1 + max_overshoot · smoothing      ∈ [1 ; R_soc_max]
```

Propriétés : `R_soc(SoC=100 %) = 1,0`, `R_soc(SoC→0) → R_soc_max`, **courbe
lisse, continue, dérivable partout** (pas de saut).

### Plafonds `R_soc_max` (et `gamma_soc`) par famille

| Famille | gamma_soc | R_soc_max |
|---|---|---|
| Plomb (inondé / AGM / gel) | 0,5–0,6 | 15–18 |
| NiFe | 0,4 | 12 |
| Lithium (LFP, Li-ion, Na-ion, LTO…) | 0,28–0,3 | 6–7 |

À très bas SoC, la résistance ne dépasse pas ~18× pour le plomb, ~6–7× pour le
lithium — valeurs cohérentes avec la physique.

---

## Usage

`calculateRsocWithSaturation(s_ref, gamma_soc, max_ratio)` est appelé dans
`correctVoltageToOCV()` (cf. MODELES_PHYSIQUES.md). Exemple plomb 100 Ah à
SoC = 0,5 % : `R_soc ≈ 18` (plafond), soit `R_int = 15 × 18 = 270 mΩ` — réaliste —
au lieu des `757 mΩ` de l'ancienne formule.

> **Compatibilité** : résultats identiques à l'ancienne méthode pour SoC > 1 %
> (aucune régression). L'effet est moins visible sur lithium (`gamma_soc` faible,
> `R_soc_max` bas) mais reste important au-delà de 0,1 % SoC.
