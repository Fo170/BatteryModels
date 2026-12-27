# Modèles d'OCV — conversion tension ↔ SoC

**Versions** : tables v1.0 · polynôme v1.0 · override cubique v1.6.2 · **Shepherd/Tremblay v2.17.0**  
**Fichier** : `src/BatteryModelPhy.h` + `src/BatteryModelsCore.h` + `src/tech/*.h`

---

## Les quatre sources d'OCV (ordre de priorité)

La conversion OCV ↔ SoC passe par **quatre mécanismes**, dans cet ordre de
priorité dans `ocvToSoc()` / `socToOcv()` :

```
1. Shepherd/Tremblay (v2.17)   si setOcvShepherd()   → toutes les technos
2. Override cubique (v1.6.2)   si setOcvPolynomial() → technos À POLYNÔME seulement
3. Table OCV / polynôme        comportement de la technologie (techOcvToSoc)
4. (toutes normalisées à 25 °C puis corrigées thermiquement — voir MODELES_THERMIQUES.md)
```

> ⚠️ **Règle d'or** : une **table OCV** ne se remplace pas par un polynôme.
> L'override cubique ne s'applique qu'aux technologies **à polynôme** (plomb,
> NiFe, NiMH, NiCd, NiZn, alcaline, inconnu — `techUsesPoly() == true`).
> Shepherd/Tremblay, lui, est **universel** (prioritaire sur tout).

---

## 1. Tables OCV (précision maximale)

Les technologies lithium/sodium/supercap disposent d'une **table de points
OCV–SoC** (9 points typiquement), interpolée **linéairement** entre deux points
(`ocvTableInterp` / `ocvTableInterpInverse`, dans `BatteryModelsCore.h`).

| Technologie | Table | Points |
|---|---|---|
| LiFePO4, Li-ion (×6), LTO, sodium, LCO | OCV (V/cell) | 9 |
| Supercondensateur | SoC par **énergie** `(V²−V_min²)/(V_max²−V_min²)` | — |

La table est la référence : elle capture la forme exacte de la courbe (plateau
LiFePO4, pente raide Li-ion) qu'un polynôme ne peut reproduire.

## 2. Polynôme OCV (repli)

Les technologies **sans table** (plomb, NiFe, nickel, alcaline) utilisent un
**polynôme** `tech_<X>_socToOcv` / `tech_<X>_ocvToSoc` (ex. plomb `{a0, a1, a2, a3}`).
Il sert de repli là où une table serait surparamétrée.

## 3. Override cubique (`setOcvPolynomial`) — v1.6.2

Un **cubique** ajusté par l'utilisateur, qui **remplace** le polynôme de la
technologie (mais jamais une table) :

```
OCV(s) = a0 + a1·s + a2·s² + a3·s³       s = SoC/100 ∈ [0 ; 1]   (V/cell)
```

API : `setOcvPolynomial(a0, a1, a2, a3)`, `clearOcvPolynomial()`,
`hasOcvPolynomial()`, `getOcvPolynomial(...)`.

## 4. Shepherd/Tremblay (`setOcvShepherd`) — v2.17.0

Modèle **universel** de Shepherd (électrochimie) — Tremblay (plomb), valable pour
**toutes** les technologies :

```
E_OCV(s) = E0 − K/s + A·e^(−B·C_nom·(1−s))

  E0  tension « pleine » (V)
  K   terme de polarisation (V)      → K/s : chute marquée à bas SoC
  A   amplitude de la composante exponentielle (V)
  B   capacité⁻¹ (Ah⁻¹)             → B·C_nom : constante de l'exponentielle
  C_nom  capacité nominale (Ah)     → injectée, pas un 5ᵉ paramètre
```

- **4 paramètres** lus sur la courbe constructeur.
- **Prioritaire** sur le cubique et sur la table (universel).
- **Monotone croissant** en `s` : `dE/ds = K/s² + A·B·C·e^(−B·C·(1−s)) > 0`
  → l'inversion par bissection est garantie.

API : `setOcvShepherd(e0, k, a, b)`, `clearOcvShepherd()`, `hasOcvShepherd()`,
`getOcvShepherd(...)`.

---

## Inversion : OCV → SoC par bissection

L'OCV étant supposé **monotone croissant** sur `[0 ; 1]`, l'inverse est une
recherche de racine par **bissection** (24 itérations) :

```
si  OCV(0) ≥ V  → SoC = 0 %
si  OCV(1) ≤ V  → SoC = 100 %
sinon : racine de f(s) = OCV(s) − V sur [0 ; 1]
```

- `soc_from_ocv_cubic(V)` — inverse du cubique.
- `soc_from_ocv_shepherd(V)` — inverse de Shepherd (s_min = 0,001 pour éviter K/0).

> ⚠️ **Monotonie obligatoire** : toute courbe OCV non monotone casse la
> conversion tension → SoC. C'est la contrainte structurelle de tout le pipeline
> (cf. INDEX.md, conventions).

---

## Correction thermique

Toutes les conversions passent par une **normalisation à 25 °C** avant lecture
de la table/polynôme, puis une **correction thermique** en sortie :

```
V_cell ← removeThermalCorrectionOCV(V_cell, T)   (entrée : mesurée → 25 °C)
V_cell ← applyThermalCorrectionOCV(V_cell, T)    (sortie : 25 °C → T)
```

Voir [`MODELES_THERMIQUES.md`](MODELES_THERMIQUES.md).
