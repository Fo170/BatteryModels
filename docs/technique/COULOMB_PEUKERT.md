# Loi de Peukert — capacité effective vs courant

**Versions** : v1.0.1 (appliquée au comptage) · v1.6.10 (η découplé de Peukert)  
**Fichier** : `src/BatteryModelPhy.h`

---

## Le principe

La capacité **disponible** d'une batterie **diminue** quand le courant augmente
(le plomb surtout, le lithium très peu). La loi de Peukert la modélise :

```
C_eff(I) = C_nom · (I_ref / |I|)^(n−1)      si |I| ≥ 0,01 A et n > 1
C_eff(I) = C_nom                            sinon

peukert_ratio = C_nom / C_eff(I)  ≥ 1       (amplifie les Ah prélevés à fort courant)
ΔAh = I · Δt_h · peukert_ratio
```

- `k = 1,0` : pas de correction (idéal).
- `k = 1,4` (plomb) : forte dégradation à fort courant.
- `k = 1,05` (LiFePO4) : très faible.

**Courant de référence** `I_ref` (`techPeukertIref`) : **C/20** sur plomb et NiFe,
**C/1** sur lithium (cf. TECHNOLOGIES.md).

> ⚠️ **Le facteur `(I_ref/|I|)^(n−1)` est > 1 quand `|I| > I_ref`** : la capacité
> disponible **diminue** à fort courant. C'est pourquoi il **ne doit jamais** servir
> de rendement η (cf. ci-dessous, v1.6.10).

---

## API

| Méthode | Rôle |
|---|---|
| `getEffectiveCapacity(current)` | capacité effective Peukert à un courant |
| `getPeukertReferenceRate()` | courant de référence (`C/20` plomb, `C/1` lithium) |
| `getPeukertExponent()` / `setPeukertExponent(n)` | lire / régler `n` |
| `setPeukertReferenceRate(iref_A)` | régler `I_ref` |
| `updateCoulombCount(current, dt_hours)` | intègre `ΔAh` **avec** `peukert_ratio` |
| `getLastChargeDelta()` | ΔSoC (%) du dernier pas |
| `getCoulombSoc(initial_soc)` | SoC coulomb (défaut 100 %) |
| `resetCoulombCount()` | remet le compteur à zéro |

---

## Rendement η découplé de Peukert (v1.6.10)

`getChargeEfficiency()` / `getDischargeEfficiency()` appliquaient à tort la loi de
Peukert comme rendement :

```
η(I) = η_base · (I_ref/|I|)^(n−1)   borné à [0,5 ; 1]      ← FAUX
```

Deux défauts : **(1)** sens inversé en décharge — Peukert décrit la capacité
*disponible* (les Ah prélevés doivent être **amplifiés**, pas réduits), donc la
décharge n'était comptée qu'à 58 % à 5 A ; **(2)** écrêtée à 1,0, la loi valait
exactement 1,0 pour `|I| ≤ ~1 A`. η est désormais **constant** :

```
η(I) = η_base          (le paramètre `current` est ignoré)
```

La loi de Peukert reste là où elle est juste : `getEffectiveCapacity()` et
`updateCoulombCount()`.

---

## Exemple — plomb 100 Ah, `n = 1,4`

| Courant | C_eff | ratio | ΔSoC sur 1 h |
|---|---|---|---|
| 10 A (C/10) | 100 Ah | 1,0 | −10 % |
| 50 A (C/2) | ~49 Ah | ~2,0 | −100 % en ~1,2 h |
| 100 A (1 C) | ~25 Ah | ~4,0 | épuisée en ~15 min |

À fort courant, la batterie se vide **plus vite** que ne le dirait un comptage
coulomb brut : c'est le rôle du `peukert_ratio`.

> **Note** : sur lithium (k ≈ 1,02–1,05), l'effet est négligeable ; il est
> **très visible** sur plomb à 1–2 C.
