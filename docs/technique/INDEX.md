# BatteryModels — Documentation technique

> **Version couverte : v2.17.0** — modèle physique commun (`BatteryModelPhy.h`) +
> comportement par technologie (`tech/*.h`, aiguillé par `tech/TechRegistry.h`).
>
> Ce dossier décrit les **modèles** et **techniques** implémentés, avec les formules
> exactes (identiques au code) et les références aux versions qui les ont introduits.

---

## Index des documents

| Document | Sujet | Version d'introduction |
|---|---|---|
| [`MODELES_OCV.md`](MODELES_OCV.md) | Conversion OCV ↔ SoC : tables, polynôme, override cubique, **Shepherd/Tremblay** | table v1.0 · cubique v1.6.2 · Shepherd v2.17.0 |
| [`MODELES_PHYSIQUES.md`](MODELES_PHYSIQUES.md) | Thévenin 2 RC, hystérésis (1 et **2 états**), gazage, correction ohmique, **PNGV** | hystérésis 2 états v2.14.0 · PNGV v2.16.0 |
| [`MODELES_THERMIQUES.md`](MODELES_THERMIQUES.md) | Compensation thermique (Arrhenius, RC, OCV quadratique) + **nœud thermique interne** | thermique v1.2.0 · nœud v2.15.0 |
| [`IDENTIFICATION.md`](IDENTIFICATION.md) | **AFFRLS** (`RlsIdentifier`) et **EKF d'état** (`SocEkf`) | v1.6.6 (durci v1.6.8/v1.6.9) |
| [`COULOMB_PEUKERT.md`](COULOMB_PEUKERT.md) | Loi de Peukert — capacité effective vs courant | v1.0.1 (découplée de η en v1.6.10) |
| [`RSOC_SATURATION.md`](RSOC_SATURATION.md) | Saturation lisse de la résistance à bas SoC (`R_soc`) | v1.0.1 |
| [`TECHNOLOGIES.md`](TECHNOLOGIES.md) | Briques **par technologie** (plomb, lithium, LTO, nickel, NiFe/sodium, supercap) + aiguillage | v2.5.0 → v2.13.0 |

---

## Architecture : un modèle commun, un comportement aiguillé

Depuis **v2.4.0**, la bibliothèque est scindée en deux :

```
src/
├── BatteryModelPhy.h      ← MODÈLE PHYSIQUE COMMUN (aucun switch(tech))
├── BatteryModelsCore.h    ← enum, TechParams, tables OCV, interpolation, polynômes
├── BatteryModels.h        ← en-tête d'agrégation (ce qu'on #include)
├── RlsIdentifier.h        ← AFFRLS (identification R0/R1/τ1 en ligne)
├── SocEkf.h               ← EKF d'état [SoC, V1, V2]
└── tech/                  ← COMPORTEMENT PAR TECHNOLOGIE
    ├── TechRegistry.h     ← aiguillage nominatif enum → fonction
    ├── Pb.h  LiFePO4.h  LiIon.h  LTO.h  Sodium.h  NiFe.h
    ├── NiMh.h  NiCd.h  NiZn.h  Alkaline.h  Supercap.h  Unknown.h
```

**`BatteryModelPhy.h`** porte la dynamique **commune** (Thévenin, hystérésis,
gazage, correction ohmique, thermique, PNGV…) : rien n'y dépend de la chimie.

**`tech/TechRegistry.h`** fait l'**aiguillage** : chaque famille (`Pb`, `LiIon`,
`LTO`, `NiFe`…) expose ses fonctions `tech_<X>_*`, et un `switch` **nominatif**
choisit la bonne. Ce n'est plus un tableau indexé par l'enum (un décalage de rang
corrompait silencieusement toutes les technologies suivantes — cf. CHANGELOG v2.4.0).

### Les fonctions d'aiguillage

| Fonction | Rôle | Retour hors famille |
|---|---|---|
| `techNominalVoltagePerCell(t)` | tension nominale/cellule | inconnu |
| `techUsesPoly(t)` | passe-t-elle par le polynôme OCV ? | — |
| `techOcvToSoc` / `techSocToOcv` | conversion OCV ↔ SoC | — |
| `techPeukertIref(t, C_nom)` | courant de référence Peukert (C/20 plomb, C/1 lithium) | — |
| `techOcvReliable(t)` | l'OCV est-elle exploitable comme ancre ? | `true` (sauf NiFe/sodium) |
| `techOcvAnchorUncertaintyPct(t, V_cell)` | **u_ancre** (points de SoC) | 1,0 pt (OCV franche) |
| `techSeiRate(t, T, soc)` | vitesse relative de croissance **SEI** | 1,0 (pas de SEI) |
| `techEmptyAnchor` / `techFullAnchor` | ancres de SoC **sans OCV** | `false` (sauf NiFe/sodium) |
| `techIsLithium(t)` | chimie lithium ? | — |
| `techThermalRunawayRisk(t, T)` | risque d'emballement thermique | 0 hors lithium |
| `techPlatingRisk(t, T, I)` | risque de dépôt de lithium | `false` hors lithium |
| `techIsNickel(t)` | chimie nickel (NiMH/NiCd/NiZn) ? | — |
| `techSohFromEsr(t, esrFactor)` | SOH par ESR (ESR doublée = EOL) | −1 (se lit ailleurs) |
| `techUsesGassing(t)` | gazze-t-elle en charge (loi PVsyst) ? | `false` (plomb seul) |
| `techAutoDetect(V_cell, I, r_int)` | auto-détection (ordre significatif) | — |

---

## Tableau récapitulatif : version → modèle / technique

| Version | Modèle / technique | Fichier(s) |
|---|---|---|
| v1.0.1 | Peukert, `R_soc` saturé, tolérance tension dynamique | BatteryModelPhy.h |
| v1.2.0 | Thermique avancé (Arrhenius, RC thermique, OCV quadratique) | BatteryModelPhy.h |
| v1.6.2 | Override OCV **cubique** (`setOcvPolynomial`) | BatteryModelPhy.h |
| v1.6.4 | 2ᵉ branche RC (`setSecondRC`) | BatteryModelPhy.h |
| v1.6.6 | **AFFRLS** (`RlsIdentifier`) + **EKF d'état** (`SocEkf`) | RlsIdentifier.h, SocEkf.h |
| v2.4.0 | **Refonte** : modèle commun + aiguillage `tech/*.h` | BatteryModelPhy.h, TechRegistry.h |
| v2.5.0 | Gazage plomb (PVsyst), **−ΔV** NiMH/NiCd | Pb.h, NiMh.h, NiCd.h |
| v2.6.0 | Briques LiFePO4/Li-ion/NiFe/sodium/supercap, plating LFP | LiFePO4.h, NiFe.h, Sodium.h |
| v2.7.0 | Plomb : charge 3 phases, PSoC, corrosion + gazage branché | Pb.h |
| v2.8.0 | **SEI** par chimie, SOH ESR, u_ancre LFP | LiIon.h, LiFePO4.h |
| v2.9.0 | Nickel : surcharge NiMH, mémoire NiCd, `endOfCharge`/`overcharge` | NiMh.h, NiCd.h |
| v2.10.0 | NiFe/Sodium : ancres **sans OCV** (empty/full) | NiFe.h, Sodium.h |
| v2.11.0 | Supercondensateur : énergie Wh, SOH ESR, EOL | Supercap.h |
| v2.12.0 | **LTO** : sécurité thermique 120→200 °C, charge à froid | LTO.h |
| v2.13.0 | **u_ancre** aiguillée (brique LiFePO4 inversée corrigée) | TechRegistry.h, LiFePO4.h |
| v2.14.0 | **Hystérésis 2 états** (Plett) | BatteryModelPhy.h |
| v2.15.0 | **Nœud thermique interne** | BatteryModelPhy.h |
| v2.16.0 | **PNGV** (capacité de bulk, SoC lisse) | BatteryModelPhy.h |
| v2.17.0 | **Shepherd/Tremblay** (OCV universel) | BatteryModelPhy.h |

---

## Conventions

- **Unités** : tension en **V** (par cellule sauf mention), courant en **A**
  (`I > 0` = charge, `I < 0` = décharge), température en **°C**, capacité en **Ah**,
  résistance en **mΩ/cellule** (sauf `RlsIdentifier`, en **Ω batterie**).
- **Signe** : `V_terminal = OCV + I·R0 + V1 + V2 + h + V_gas`.
- **OCV monotone croissant sur [0,1]** : l'inversion `V → SoC` se fait par
  **bissection** (24 itérations), ce qui l'exige — une courbe OCV non monotone
  casse la conversion tension → SoC.
- **Opt-in** : chaque nouveau modèle (PNGV, Shepherd, hystérésis 2 états, nœud
  thermique, 2ᵉ RC, gazage) est **désactivé par défaut** → aucune non-régression
  sur la sortie des 20 technologies tant qu'il n'est pas activé.
