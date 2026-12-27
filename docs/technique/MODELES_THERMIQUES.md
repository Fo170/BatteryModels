# Modèles thermiques

**Version** : compensation thermique v1.2.0 · **nœud thermique interne v2.15.0**  
**Fichier** : `src/BatteryModelPhy.h`

---

## Vue d'ensemble

La bibliothèque corrige **trois** grandeurs en température, plus un **nœud
thermique** qui prédit la température interne :

| Grandeur | Modèle | Méthode |
|---|---|---|
| Résistance interne | Arrhenius exponentiel (repli linéaire) | `getResistanceAtTemp()` |
| Constante de temps RC | exponentielle | `getTauPol_thermal()` |
| Tension OCV | polynôme quadratique | `applyThermalCorrectionOCV()` / `removeThermalCorrectionOCV()` |
| **Température interne** | nœud thermique (1ᵉʳ ordre) | `updateThermal()` / `getInternalTemperature()` |

Plage précise : **−30 à +80 °C**.

---

## 1. Résistance interne — Arrhenius

```
R(T) = R25 · exp(α_R · (T25_abs − T_abs))     si E_a_R > 0,001 J/mol
R(T) = R25 · (1 + β · (25 − T))               sinon (linéaire, repli v1.1)

α_R = E_a_R / (R_gas · T25_abs · T_abs)
T_abs = T + 273,15 K   ·   T25_abs = 298,15 K   ·   R_gas = 8,314 J/(mol·K)
```

**Énergies d'activation** `E_a_R` par famille :

| Famille | E_a_R (J/mol) | Sensibilité |
|---|---|---|
| Lithium (LFP, LiPo, LTO) | 1500–1900 | très faible |
| Li-Ion (NMC, NCA) | 1800–1850 | faible |
| Sodium-Ion | 1600 | très stable |
| NiMH | 2600 | modérée |
| NiFe | 2800 | élevée |
| Plomb AGM | 3200 | élevée |
| Plomb inondé | 3500 | **très élevée** |

> ⚠️ **Sens** : `R` **augmente quand la température baisse** (terme `(T25_abs − T_abs)`).
> Un signe inversé rendrait la batterie « meilleure à froid ».

## 2. Constante de temps RC — exponentielle

```
τ(T) = τ_25 · exp(α_tau · (T − 25))
```

À **froid**, les ions bougent lentement → `τ` **augmente** (réponse lente). À
**chaud**, l'inverse. `α_tau` : plomb/NiFe élevé (0,03–0,05), lithium très faible
(0,007–0,009).

## 3. Tension OCV — quadratique

```
V_ocv(T) = V_ref + dVocv_dT · ΔT + 0,5 · d2Vocv_dT2 · ΔT²        ΔT = T − 25
```

`applyThermalCorrectionOCV()` ajoute la correction (25 °C → T) ;
`removeThermalCorrectionOCV()` la **retire** (T → 25 °C) — utilisé en interne pour
normaliser une tension mesurée avant de lire les tables OCV (toutes à 25 °C).

---

## 4. Nœud thermique interne — v2.15.0

Les corrections ci-dessus supposent que l'on **connaît** `T_bat`. Le nœud
thermique la **prédit** quand on ne dispose que d'une température ambiante :

```
C_th · dT/dt = I² · R_tot − (T − T_amb) / R_th

  C_th   capacité thermique (J/K)        — setThermalNode()
  R_th   résistance thermique vers l'ambiance (K/W)
  I²·R_tot   échauffement Joule (R_tot en Ω batterie entière)
  (T−T_amb)/R_th   dissipation vers l'ambiance
```

API :

| Méthode | Rôle |
|---|---|
| `setThermalNode(c_th_jPerK, r_th_kPerW)` | active le nœud (0 = désactivé) |
| `setAmbientTemperature(t_amb_c)` | entrée : température mesurée |
| `updateThermal(current_A, dt_s)` | un pas d'intégration (Euler) |
| `getInternalTemperature()` | sortie : T prédite (ou mesurée si nœud off) |
| `isThermalNodeOn()` | état |
| `clearThermalNode()` | désactive (T interne = T ambiante) |

Discrétisation (Euler, bornée à `[−40 ; 200] °C`) :

```
pJoule = I² · R_tot          R_tot = R_int/1000 · n_cells   (Ω)
pLoss  = (T − T_amb) / R_th
T ← T + (dt_s / C_th) · (pJoule − pLoss)
```

> **Non-régression** : désactivé par défaut (`_cTh = _rTh = 0`). Tant que
> `setThermalNode()` n'est pas appelé, `getInternalTemperature()` suit la
> température mesurée — aucun impact sur la sortie des 20 technologies.
