# Comportement par technologie — briques `tech/*.h` et aiguillage

**Versions** : v2.5.0 → v2.13.0  
**Fichiers** : `src/tech/<Famille>.h` (briques) · `src/tech/TechRegistry.h` (aiguillage)

---

Le modèle physique est **commun** (MODELES_PHYSIQUES.md) ; ce qui **distingue** les
chimies vit dans les briques `tech_<X>_*`, sélectionnées par `tech/TechRegistry.h`.
Ce document recense, **par famille**, les briques et la technique associée.

---

## Plomb (`tech/Pb.h`) — v2.5.0, v2.7.0

Technologies : FLOODED, AGM, GEL, PBC. Tension 2,0 V/cell, Peukert `I_ref = C/20`.

| Briques | Rôle | Version |
|---|---|---|
| `tech_Pb_chargeStage(V, I, …)` | phase de charge **3 phases** : IDLE / BULK / ABSORPTION / FLOAT | v2.7.0 |
| `tech_Pb_psocFactor(…)` | pénalité **PSoC** (rester sous 80 % de SoC = vieillissement le + destructeur) | v2.7.0 |
| `tech_Pb_corrosionRate(…)` | corrosion de la grille, **thermiquement activée** (Q10 = 2) | v2.7.0 |
| `tech_Pb_chargeEfficiency(…)` | rendement faradique plomb (≈ 90 %, abaisse à très faible courant) | v2.7.0 |
| `tech_Pb_gasCurrent` / `tech_Pb_gassingThreshold` | gazage (loi **PVsyst**) | v2.5.0 |
| `tech_Pb_hysteresisMaxPerCell` / `tech_Pb_hysteresisGammaPerS` | paramètres d'hystérésis propres au plomb (asymétrie → 2 états, v2.14.0) | v2.7.0 |
| `tech_Pb_peukertIref(C_nom)` | `C/20` | — |

**Charge 3 phases** : `tech_Pb_chargeStage` classe la phase d'après `(V_cell, I)`.
⚠️ **L'ordre des tests est significatif** : FLOAT est testé **avant** ABSORPTION,
et la **borne haute** `!near_abs` est essentielle (à 2,45 V avec courant faible, la
condition `≥ v_float` seule classait FLOAT à tort). Même piège que
`detectChargeState()` (v1.3.0).

**Gazage PVsyst** : `techUsesGassing() == true` pour le plomb seul. Le courant de
gazage est une branche parasite (cf. MODELES_PHYSIQUES.md §3).

---

## Lithium — LiFePO4, Li-ion, LTO (`tech/LiFePO4.h`, `tech/LiIon.h`, `tech/LTO.h`)

### Famille Li-ion (`tech_LiIon.h`) — v2.8.0

Technologies : LION, LIPO, LMNO, NMC, NCA, LCO. Peukert `I_ref = C/1`.

| Briques | Rôle |
|---|---|
| `tech_LiIon_seiRate(T, soc)` | vitesse relative de croissance **SEI** (activation thermique 5000 K) |
| `tech_LiIon_sohFromEsr(esrFactor)` | SOH par **ESR** : `100·(2 − facteur)` (ESR doublée = EOL) |
| `tech_LiIon_thermalRunawayRisk(T)` | emballement thermique : rampe 45 → 80 °C |
| `tech_LiIon_platingRisk(T, I)` | dépôt de lithium en charge sous 0 °C |
| `tech_LiIon_cccvPhase(V, I, …)` | phase **CC/CV** (courant constant → tension constante) |

### LiFePO4 (`tech/LiFePO4.h`) — v2.6.0, v2.8.0, v2.13.0

| Briques | Rôle |
|---|---|
| `tech_LiFePO4_seiRate(T, soc)` | SEI (activation 5500 K — LFP plus stable) |
| `tech_LiFePO4_platingRisk(T, I)` | dépôt sous 0 °C |
| `tech_LiFePO4_plateauConfidence(V)` | **détecteur de plateau** (« suis-je sur le plateau ? ») |
| `tech_LiFePO4_ocvAnchorUncertaintyPct(V_cell)` | **u_ancre** (v2.13.0) : `σ_V/(dV/dSoC)` |

### LTO (`tech/LTO.h`) — v2.12.0

Le LTO n'est **pas** un Li-ion : anode spinelle ~1,55 V vs Li⁺/Li, pas d'oxygène
libéré avant ~120 °C.

| Briques | Rôle |
|---|---|
| `tech_LTO_thermalRunawayRisk(T)` | **0 jusqu'à 120 °C**, puis rampe jusqu'à 1 à **200 °C** |
| `tech_LTO_platingRisk(T, I)` | dépôt seulement **sous −30 °C** (au lieu de 0 °C) |
| `tech_LTO_seiRate(T, soc)` | SEI (activation 4000 K) |

### Incertitude d'ancre OCV — u_ancre (v2.13.0)

`techOcvAnchorUncertaintyPct(tech, V_cell)` :

```
u_ancre = σ_V / (dV/dSoC)      [points de SoC]     (LiFePO4, fenêtre ±5 pts)
NiFe → 15 pts, sodium → 10 pts, autres → 1,0 pt (OCV franche)
```

> ⚠️ **Leçon v2.8.0 → v2.13.0** : la brique LiFePO4 était **inversée** — elle valait
> `100·(1 − plateauConfidence)` et `plateauConfidence` récompense une pente
> **faible** : le plateau recevait 29 points et la zone **pentue** 80, l'exact
> contraire de la physique (une courbe raide = meilleure résolution). La pente est
> désormais mesurée **localement**, bornée à [0 ; 100]. Repères : plateau 2,5 pts,
> zone pentue 0,3 pt.

---

## Nickel — NiMH, NiCd, NiZn (`tech/NiMh.h`, `tech/NiCd.h`, `tech/NiZn.h`) — v2.5.0, v2.9.0

Tension 1,2 V/cell (NiZn 1,6 V). **Pas de plateau OCV exploitable** → le signal de
**fin de charge** est le repère (`techIsNickel()`).

| Briques | Rôle |
|---|---|
| `tech_NiMh_endOfCharge(…)` | **−ΔV** (chute de tension en fin de charge) et **ΔT/Δt** |
| `tech_NiCd_endOfCharge(…)` | idem, propre au NiCd |
| `tech_NiMh_overcharge(…)` / `tech_NiMh_overchargeCurrent(…)` | surcharge contrôlée **C/10** (v2.9.0) |
| `tech_NiCd_memoryFactor(…)` | effet **mémoire** NiCd (v2.9.0) |

> Le **−ΔV** est le pendant nickel du gazage plomb : c'est lui qui signale la fin
> de charge, pas l'OCV (plate et dépendante de l'historique).

---

## NiFe et Sodium — ancres SANS OCV (`tech/NiFe.h`, `tech/Sodium.h`) — v2.10.0

`techOcvReliable() == false` : leur OCV est plate et dépend de l'historique. Les
segments ancrés sur l'OCV sont donc désactivés — **le SoC n'a plus d'ancre OCV**.

| Briques | Rôle |
|---|---|
| `tech_NiFe_emptyAnchor(V, I, v_min)` / `tech_NiFe_fullAnchor(…)` | ancre **basse** (coupure en décharge) et **haute** (fin de charge) |
| `tech_Sodium_emptyAnchor` / `tech_Sodium_fullAnchor` | idem sodium |
| `tech_NiFe_ocvAnchorUncertaintyPct()` | 15 pts | 
| `tech_Sodium_ocvAnchorUncertaintyPct()` | 10 pts |
| `tech_NiFe_electrolyteTopUpDue(…)` | maintenance : appoint d'électrolyte dû |

La **coupure** et la **fin de charge** ne dépendent pas de l'OCV : ce sont les deux
**ancres de repli** (`techEmptyAnchor` / `techFullAnchor`, retour `false` hors
NiFe/sodium).

---

## Supercondensateur (`tech/Supercap.h`) — v2.6.0, v2.11.0

Pas de plateau OCV : le SoC se calcule par **énergie** `(V²−V_min²)/(V_max²−V_min²)`.
Résistance = **ESR seule** (pas de polarisation RC), Peukert neutralisé.
`V_max = 2,7 V/cell`, `V_min = 0,5 × V_max`.

| Briques | Rôle |
|---|---|
| `tech_Supercap_energyWh(C, v_cell, v_min)` | énergie stockée au-dessus de `V_min` : `E = ½·C·(V²−V_min²)/3600` |
| `tech_Supercap_sohFromEsr(esrFactor)` | SOH par **ESR** : `100·(2 − facteur)` |
| `tech_Supercap_isEol(esrFactor, capFactor)` | fin de vie : `ESR ≥ 2×` **OU** `capacité ≤ 80 %` |
| `tech_Supercap_esrAgingFactor(…)` | facteur de vieillissement ESR |
| `tech_Supercap_selfDischargePctPerDay(…)` | auto-décharge |

> `techSohFromEsr(tech, esrFactor)` aiguille : **lithium et supercondensateur**
> partagent le même critère (ESR doublée) ; **−1** pour les technos dont la fin de
> vie se lit ailleurs (plomb, nickel, alcaline).

---

## Alkaline (`tech/Alkaline.h`) — hors périmètre

Primaire **non rechargeable** : `isRechargeable() == false`. Présente pour
l'exhaustivité de l'enum (20 technologies), mais aucun modèle de charge n'a de sens.

---

## Aiguillage récapitulatif (`tech/TechRegistry.h`)

| Fonction | Plomb | Lithium | LTO | Nickel | NiFe/Na | Supercap |
|---|---|---|---|---|---|---|
| `techUsesGassing` | ✅ | — | — | — | — | — |
| `techOcvReliable` | ✅ | ✅ | ✅ | ✅ | ❌ | ✅ |
| `techSeiRate` | 1,0 | chimie | 4000 K | 1,0 | 1,0 | 1,0 |
| `techThermalRunawayRisk` | 0 | 45→80 °C | **120→200 °C** | 0 | 0 | 0 |
| `techPlatingRisk` | false | < 0 °C | **< −30 °C** | false | false | false |
| `techSohFromEsr` | −1 | `100·(2−f)` | `100·(2−f)` | −1 | −1 | `100·(2−f)` |
| `techEmptyAnchor`/`techFullAnchor` | false | false | false | false | ✅ | false |
| `techOcvAnchorUncertaintyPct` | 1,0 | local (LFP) | 1,0 | 1,0 | 15/10 | 1,0 |
