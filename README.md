# BatteryModels — Modèles paramétriques pour batteries

[![License: GPL-3.0](https://img.shields.io/badge/License-GPL%20v3-blue.svg)](https://www.gnu.org/licenses/gpl-3.0)
[![Version](https://img.shields.io/badge/Version-2.17.2-brightgreen.svg)](https://github.com/Fo170/BatteryModels/releases)

Bibliothèque **header-only C++11** de modèles physiques pour **20 technologies** de batteries :
tables OCV, modèle Thévenin 2-RC, thermique Arrhenius, hystérésis, gazage, Peukert, plus
**PNGV**, **Shepherd/Tremblay**, **AFFRLS** (`RlsIdentifier`) et **EKF d'état** (`SocEkf`).
Aucune allocation dynamique, aucune STL, PROGMEM sur AVR, cross-platform.

> **Auteur** : FOURNET Olivier (olivier.fournet@free.fr) · org `Fo170` · **GPL-3.0-only**.
> Documentation technique détaillée : [`docs/technique/`](docs/technique/INDEX.md).

---

## Architecture (depuis v2.4.0)

```
src/
├── BatteryModels.h        ← en-tête d'agrégation (ce qu'on #include)
├── BatteryModelsCore.h    ← enum BatteryTech, TechParams, tables OCV, interpolation, polynômes
├── BatteryModelPhy.h      ← MODÈLE PHYSIQUE COMMUN (aucun switch(tech))
├── RlsIdentifier.h        ← AFFRLS : identification R0/R1/τ1 en ligne
├── SocEkf.h               ← EKF d'état [SoC, V1, V2]
└── tech/                  ← COMPORTEMENT PAR TECHNOLOGIE
    ├── TechRegistry.h     ← aiguillage nominatif enum → fonction
    ├── Pb.h  LiFePO4.h  LiIon.h  LTO.h  Sodium.h  NiFe.h
    └── NiMh.h  NiCd.h  NiZn.h  Alkaline.h  Supercap.h  Unknown.h
```

Le modèle **commun** (Thévenin, hystérésis, gazage, correction ohmique, thermique, PNGV,
Shepherd) vit dans `BatteryModelPhy.h` ; le **comportement par chimie** est aiguillé par
`tech/TechRegistry.h` vers les briques `tech_<X>_*` de `tech/<Famille>.h`.

## Technologies (20)

Plomb (FLOODED, AGM, GEL, PBC) · Lithium (LiFePO4, LION, LIPO, LTO, LMNO, NMC, NCA, LCO) ·
Nickel (NiFe, NiMH, NiCd, NiZn) · Sodium · Alkaline · Supercondensateur. Voir
[`docs/technique/TECHNOLOGIES.md`](docs/technique/TECHNOLOGIES.md).

## Utilisation rapide

```cpp
#include <BatteryModels.h>

BatteryModel bat(TECH_LIFEPO4, 4, 100.0f, 5.0f);   // techno, cellules, Ah, mΩ/cellule

float soc  = bat.ocvToSoc(voltage, temperature);          // tension → SoC %
float vocv = bat.socToOcv(soc, temperature);              // SoC → tension
float ocv  = bat.correctVoltageToOCV(V, I, T, dt_s);      // V sous charge → OCV
```

Convention : `I > 0` = charge, `I < 0` = décharge. Tensions **par cellule** en interne,
**batterie entière** dans `getNominalVoltage()`/`getFloatVoltage()`…

## Modèles disponibles

| Modèle | API | Version |
|---|---|---|
| OCV (table / polynôme) | `ocvToSoc` / `socToOcv` | v1.0 |
| Override cubique | `setOcvPolynomial(a0,a1,a2,a3)` | v1.6.2 |
| **Shepherd/Tremblay** (OCV universel) | `setOcvShepherd(e0,k,a,b)` | v2.17.0 |
| Thévenin 2-RC + hystérésis | `correctVoltageToOCV`, `setHysteresis`, `setSecondRC` | v1.x |
| **Hystérésis 2 états** (Plett) | `setHysteresis2State(...)` | v2.14.0 |
| Gazage (plomb, PVsyst) | `setGassing(v_gas, k_gas)` | v2.5.0 |
| Thermique (Arrhenius) | `getResistanceAtTemp`, `getTauPol_thermal` | v1.2.0 |
| **Nœud thermique interne** | `setThermalNode`, `updateThermal`, `getInternalTemperature` | v2.15.0 |
| **PNGV** (capacité de bulk) | `setPngvModel`, `pngvSoC`, `pngvVoltage` | v2.16.0 |
| Peukert | `getEffectiveCapacity`, `setPeukertExponent` | v1.0.1 |
| **AFFRLS** (R0/R1/τ1) | `RlsIdentifier` | v1.6.6 |
| **EKF d'état** [SoC,V1,V2] | `SocEkf` | v1.6.6 |
| Incertitude d'ancre OCV (`u_ancre`) | `ocvAnchorUncertaintyPct(V_cell)` | v2.13.0 |
| SOH par ESR | `techSohFromEsr` (lithium/supercap) | v2.11.0 |

Détail (formules exactes) : [`docs/technique/MODELES_PHYSIQUES.md`](docs/technique/MODELES_PHYSIQUES.md),
[`MODELES_OCV.md`](docs/technique/MODELES_OCV.md), [`IDENTIFICATION.md`](docs/technique/IDENTIFICATION.md).

## Installation

**PlatformIO** (forme git, tag exact — jamais `@^x.y.z`) :

```ini
lib_deps = https://github.com/Fo170/BatteryModels.git@2.17.2
```

**Arduino IDE** : ZIP depuis les [releases](https://github.com/Fo170/BatteryModels/releases).

## Historique

Le CHANGELOG complet (v1.0 → v2.17.2) est dans [`CHANGELOG.md`](CHANGELOG.md).

## Licence

**GPL-3.0-only** — voir [`LICENSE`](LICENSE).
