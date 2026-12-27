# Modèles physiques — Thévenin, hystérésis, gazage, PNGV

**Fichier** : `src/BatteryModelPhy.h` (modèle **commun**, aucune dépendance à la chimie)  
**Versions** : Thévenin v1.0 · 2ᵉ RC v1.6.4 · gazage v2.5.0 · hystérésis 2 états v2.14.0 · PNGV v2.16.0

---

## 1. Modèle de Thévenin 2 RC (observation)

```
V_terminal = OCV(SoC) + I·R0 + V1 + V2 + h + V_gas        (I > 0 ⇒ V_terminal > OCV)
```

- `R0` : résistance ohmique (mΩ/cellule) — corrigée en température **et** SoC.
- `V1` : branche RC rapide (`R1`, `τ1`).
- `V2` : branche RC lente de diffusion (`setSecondRC`, v1.6.4) — **désactivée** par défaut.
- `h` : hystérésis (voir §2).
- `V_gas` : gazage (voir §3).

Discrétisation exacte des branches RC (ZOH, `a_k = e^(−Δt/τ_k)`) :

```
V1(k) = a1·V1(k−1) + R1·(1 − a1)·I(k)          a1 = e^(−Δt/τ1)
V2(k) = a2·V2(k−1) + R2·(1 − a2)·I(k)          a2 = e^(−Δt/τ2)
```

Garde : `|V1|, |V2| ≤ 5 V` (bornage appliqué en prédiction **et** correction).

---

## 2. Hystérésis — 1 état (défaut) et 2 états (Plett, v2.14.0)

L'OCV dépend de l'**historique** : à SoC égal, la tension est plus haute après une
charge, plus basse après une décharge. L'hystérésis `h` est **retranchée** dans la
conversion `V_terminal → OCV` pour que la lecture de SoC ne dépende plus du sens du courant.

### 2.1 Un état (v1.x, mode par défaut)

```
h_ss  = +h_max   si I > 0   (charge)
h_ss  = −h_max   si I < 0   (décharge)
h_ss  = h(k−1)   si I = 0   (gelé)
h(k)  = h(k−1) + (1 − e^(−Δt·γ))·(h_ss − h(k−1))       borné à [−h_max, +h_max]
```

API : `setHysteresis(h_max_per_cell, gamma_per_s)`.

### 2.2 Deux états (Plett) — v2.14.0

Branches **charge** et **décharge** **séparées**, **asymétriques** (le plomb a une
hystérésis plus large en décharge) :

```
h = h_ch + h_dis
h_ch  ∈ [0, +h_ch_max]    (γ_ch)
h_dis ∈ [−h_dis_max, 0]   (γ_dis)
```

API : `setHysteresis2State(h_ch_max, h_dis_max, gamma_ch, gamma_dis)`,
`isHysteresis2State()`. `getHysteresis()` / `getHysteresisMax()` renvoient la
**somme** des deux branches en mode 2 états. `setHysteresis()` rétablit le 1 état.

> **Non-régression** : le 1 état reste le défaut — la sortie des 20 technologies
> est inchangée tant que `setHysteresis2State()` n'est pas appelé.

---

## 3. Gazage (branche parasite de fin de charge) — v2.5.0, branché plomb v2.7.0

En fin de charge, une partie du courant part en **électrolyse** (dégagement gazeux),
qui élève la tension sans stocker d'énergie :

```
V_gas_ss = k_gas·(V_cell − V_gas_seuil)   si I > 0 ET V_cell > V_gas_seuil
V_gas_ss = 0                              sinon
V_gas(k) = V_gas(k−1) + (1 − e^(−Δt/20))·(V_gas_ss − V_gas(k−1))      borné à [0 ; 5] V
```

API : `setGassing(v_gas_per_cell, k_gas)`, `clearGassing()`.

> **Aiguillage** : `techUsesGassing()` renvoie `true` pour le **plomb seul**
> (FLOODED, AGM, GEL, PBC). Un lithium ne gazze pas dans son domaine d'usage (le
> dégagement est un défaut), et les NiMH/NiCd ont leur propre signal (−ΔV, cf.
> TECHNOLOGIES.md).

---

## 4. Correction ohmique (`correctVoltageToOCV`)

Retrouve l'OCV à partir de la tension mesurée sous charge :

```
V_cell   = V_terminal / n_cells
R_T      = R25 · exp(α_R·(T25_abs − T_abs))   si E_a_R > 0,001 J/mol  (Arrhenius)
           R25 · (1 + β·(25 − T))             sinon                   (linéaire)
R_soc    = 1 + γ_soc·(1/s_ref − 1)            saturé à R_soc_max (cf. RSOC_SATURATION.md)
R_int    = R_T · R_soc / 1000                 [Ω/cellule]
V_pol(k) = V_pol(k−1) + (1 − e^(−Δt/τ_pol))·(I·R_pol − V_pol(k−1))
V_OCV    = V_cell − (I·R_int + V_pol) − h − V_gas   puis correction thermique OCV
```

> ⚠️ **Sens thermique** : `R` **augmente quand la température baisse** — d'où
> `(25 − T)` / `(T25_abs − T_abs)`. Un signe inversé rendrait la batterie
> « meilleure à froid », physiquement faux.

---

## 5. Modèle PNGV (capacité de bulk) — v2.16.0

Le modèle **PNGV** (Partnership for a New Generation of Vehicles) ajoute une
**capacité de bulk** `C_b` en série, qui intègre le courant pour produire un SoC
**lisse et monotone** — sans passer par la bissection :

```
C_b      = C_nom · 3600 / ΔV_ocv          ΔV_ocv = OCV(100%) − OCV(0%)  (à 25 °C)
dV_cb/dt = −I / C_b                        (intégré à chaque update)
SoC_pngv = (1 − V_cb / ΔV_ocv) · 100       [%]
```

- `setPngvModel()` : auto-calibre `C_b` sur la technologie.
- `setPngvCapacitance(c_b_f)` : surcharge la capacité de bulk (F).
- `setPngvSoC(soc_pct)` : aligne `V_cb` sur un SoC connu (init/recalage).
- `pngvSoC()` : SoC lisse ; **−1** si désactivé.
- `pngvVoltage()` : tension **terminale** prédite par le PNGV complet
  (`OCV(100%) − V_cb − R0·I − ΣRC − h − gazage`), calculée **en parallèle** pour
  comparaison — elle n'interfère jamais avec la voie OCV-table.
- `pngvBulkVoltage()` : tension de bulk `V_cb`.

> **Non-régression** : désactivé par défaut (`_pngvOn = false`). Le PNGV est un
> **modèle**, pas un filtre : il fournit une seconde lecture de SoC, consommée par
> la façade (`Battery::socFused()`) comme observateur supplémentaire.
