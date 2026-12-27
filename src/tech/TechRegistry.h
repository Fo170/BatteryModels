// ============================================================
// tech/TechRegistry.h — Correspondance NOMINATIVE enum → paramètres
// ============================================================
// Remplace l'indexation par tableau `TECH_PARAMS[TECH_COUNT]` de la v1.6.11.
//
// POURQUOI CE CHANGEMENT
// ----------------------
// L'ancien tableau était indexé par la valeur de l'enum `BatteryTech`. Ajouter
// une technologie obligeait à INSÉRER l'entrée au bon rang : une erreur de rang
// décalait SILENCIEUSEMENT toutes les technologies suivantes (aucune erreur de
// compilation, aucune erreur d'exécution — juste des paramètres faux).
//
// Ici chaque technologie est nommée (`TECH_PARAMS_FLOODED`, `TECH_PARAMS_AGM`…)
// et le `switch` est nominatif : une technologie oubliée tombe sur `default`,
// jamais sur le voisin de tableau.
//
// POURQUOI UN `switch` ET PAS UN TABLEAU DE POINTEURS
// ---------------------------------------------------
// Sur AVR, un tableau de pointeurs vers PROGMEM exigerait `pgm_read_ptr()` à
// chaque accès, ce qui casserait la sémantique `const TechParams&` renvoyée par
// `BatteryModel::getParams()`. Le `switch` n'est évalué qu'UNE fois (le résultat
// est mémorisé dans `_paramsCache`) : coût CPU nul en régime établi.
// ============================================================

#pragma once

#include "../BatteryModelsCore.h"
#include "Unknown.h"
#include "Pb.h"
#include "LiFePO4.h"
#include "LiIon.h"
#include "LTO.h"
#include "Sodium.h"
#include "NiFe.h"
#include "NiMh.h"
#include "NiCd.h"
#include "NiZn.h"
#include "Alkaline.h"
#include "Supercap.h"

/**
 * @brief Copie les paramètres PROGMEM de la technologie `t` dans `dst`.
 *
 * Toute valeur non reconnue (ou `TECH_COUNT`) reçoit les paramètres
 * `TECH_UNKNOWN` — comportement identique à l'ancien
 * `idx = min(tech, TECH_COUNT-1)` mais SANS dépendre de l'ordre du tableau.
 *
 * @param t   Technologie demandée
 * @param dst Destination (RAM)
 */
inline void techParamsCopy(BatteryTech t, TechParams& dst) {
    switch (t) {
        // --- Plomb ---
        case TECH_FLOODED:  BATT_MEMCPY_P(&dst, &TECH_PARAMS_FLOODED,  sizeof(TechParams)); break;
        case TECH_AGM:      BATT_MEMCPY_P(&dst, &TECH_PARAMS_AGM,      sizeof(TechParams)); break;
        case TECH_GEL:      BATT_MEMCPY_P(&dst, &TECH_PARAMS_GEL,      sizeof(TechParams)); break;
        case TECH_PBC:      BATT_MEMCPY_P(&dst, &TECH_PARAMS_PBC,      sizeof(TechParams)); break;
        // --- Lithium ---
        case TECH_LIFEPO4:  BATT_MEMCPY_P(&dst, &TECH_PARAMS_LIFEPO4,  sizeof(TechParams)); break;
        case TECH_LION:     BATT_MEMCPY_P(&dst, &TECH_PARAMS_LION,     sizeof(TechParams)); break;
        case TECH_LIPO:     BATT_MEMCPY_P(&dst, &TECH_PARAMS_LIPO,     sizeof(TechParams)); break;
        case TECH_LTO:      BATT_MEMCPY_P(&dst, &TECH_PARAMS_LTO,      sizeof(TechParams)); break;
        case TECH_LMNO:     BATT_MEMCPY_P(&dst, &TECH_PARAMS_LMNO,     sizeof(TechParams)); break;
        case TECH_NMC:      BATT_MEMCPY_P(&dst, &TECH_PARAMS_NMC,      sizeof(TechParams)); break;
        case TECH_NCA:      BATT_MEMCPY_P(&dst, &TECH_PARAMS_NCA,      sizeof(TechParams)); break;
        case TECH_LCO:      BATT_MEMCPY_P(&dst, &TECH_PARAMS_LCO,      sizeof(TechParams)); break;
        // --- Nickel ---
        case TECH_NIFE:     BATT_MEMCPY_P(&dst, &TECH_PARAMS_NIFE,     sizeof(TechParams)); break;
        case TECH_NIMH:     BATT_MEMCPY_P(&dst, &TECH_PARAMS_NIMH,     sizeof(TechParams)); break;
        case TECH_NICD:     BATT_MEMCPY_P(&dst, &TECH_PARAMS_NICD,     sizeof(TechParams)); break;
        case TECH_NIZN:     BATT_MEMCPY_P(&dst, &TECH_PARAMS_NIZN,     sizeof(TechParams)); break;
        // --- Autres ---
        case TECH_SODIUM:   BATT_MEMCPY_P(&dst, &TECH_PARAMS_SODIUM,   sizeof(TechParams)); break;
        case TECH_ALKALINE: BATT_MEMCPY_P(&dst, &TECH_PARAMS_ALKALINE, sizeof(TechParams)); break;
        case TECH_SUPERCAP: BATT_MEMCPY_P(&dst, &TECH_PARAMS_SUPERCAP, sizeof(TechParams)); break;
        // --- Défaut (TECH_UNKNOWN, TECH_COUNT, valeur hors enum) ---
        default:            BATT_MEMCPY_P(&dst, &TECH_PARAMS_UNKNOWN,  sizeof(TechParams)); break;
    }
}

// ============================================================
// v2.4.0 — AIGUILLAGE DU COMPORTEMENT PAR TECHNOLOGIE
// ============================================================
// `BatteryModelPhy.h` (modèle physique COMMUN) ne contient plus aucun
// `switch (tech)` : chaque technologie expose ses fonctions `tech_<X>_*` dans
// son propre fichier `tech/<Famille>.h`, et c'est ICI qu'on choisit.
//
// Pourquoi un `switch` et pas une table de pointeurs : même raison que
// ci-dessus — sur AVR une table de pointeurs vers PROGMEM imposerait
// `pgm_read_ptr()` à chaque appel. Le `switch` est compilé en saut direct.
// ============================================================

/** @brief Tension nominale PAR CELLULE (V) de la technologie. */
inline float techNominalVoltagePerCell(BatteryTech t) {
    switch (t) {
        case TECH_FLOODED:
        case TECH_AGM:
        case TECH_GEL:
        case TECH_PBC:      return tech_Pb_nominalVoltagePerCell();
        case TECH_LIFEPO4:  return tech_LiFePO4_nominalVoltagePerCell();
        case TECH_LION:
        case TECH_LIPO:
        case TECH_LMNO:
        case TECH_NMC:
        case TECH_NCA:
        case TECH_LCO:      return tech_LiIon_nominalVoltagePerCell(t);
        case TECH_LTO:      return tech_LTO_nominalVoltagePerCell();
        case TECH_SODIUM:   return tech_Sodium_nominalVoltagePerCell();
        case TECH_NIFE:     return tech_NiFe_nominalVoltagePerCell();
        case TECH_NIMH:     return tech_NiMh_nominalVoltagePerCell();
        case TECH_NICD:     return tech_NiCd_nominalVoltagePerCell();
        case TECH_NIZN:     return tech_NiZn_nominalVoltagePerCell();
        case TECH_ALKALINE: return tech_Alkaline_nominalVoltagePerCell();
        case TECH_SUPERCAP: return tech_Supercap_nominalVoltagePerCell();
        default:            return tech_Unknown_nominalVoltagePerCell();
    }
}

/**
 * @brief La technologie passe-t-elle par le POLYNÔME OCV (et donc par
 *        l'override cubique `setOcvPolynomial()`) ?
 * @return true pour les technologies SANS table OCV (plomb, NiFe, NiMH, NiCd,
 *         NiZn, alcaline, inconnu) — `false` pour les tables et le supercap.
 */
inline bool techUsesPoly(BatteryTech t) {
    switch (t) {
        case TECH_LIFEPO4:
        case TECH_LION:
        case TECH_LIPO:
        case TECH_LTO:
        case TECH_LMNO:
        case TECH_NMC:
        case TECH_NCA:
        case TECH_SODIUM:
        case TECH_LCO:
        case TECH_SUPERCAP: return false;
        default:            return true;
    }
}

/** @brief OCV (V/cell) -> SoC % selon la technologie. */
inline float techOcvToSoc(BatteryTech t, float V_cell, const TechParams& tp) {
    switch (t) {
        case TECH_FLOODED:
        case TECH_AGM:
        case TECH_GEL:
        case TECH_PBC:      return tech_Pb_ocvToSoc(V_cell, tp);
        case TECH_LIFEPO4:  return tech_LiFePO4_ocvToSoc(V_cell, tp);
        case TECH_LION:
        case TECH_LIPO:
        case TECH_LMNO:
        case TECH_NMC:
        case TECH_NCA:
        case TECH_LCO:      return tech_LiIon_ocvToSoc(t, V_cell, tp);
        case TECH_LTO:      return tech_LTO_ocvToSoc(V_cell, tp);
        case TECH_SODIUM:   return tech_Sodium_ocvToSoc(V_cell, tp);
        case TECH_NIFE:     return tech_NiFe_ocvToSoc(V_cell, tp);
        case TECH_NIMH:     return tech_NiMh_ocvToSoc(V_cell, tp);
        case TECH_NICD:     return tech_NiCd_ocvToSoc(V_cell, tp);
        case TECH_NIZN:     return tech_NiZn_ocvToSoc(V_cell, tp);
        case TECH_ALKALINE: return tech_Alkaline_ocvToSoc(V_cell, tp);
        case TECH_SUPERCAP: return tech_Supercap_ocvToSoc(V_cell, tp);
        default:            return tech_Unknown_ocvToSoc(V_cell, tp);
    }
}

/** @brief SoC % -> OCV (V/cell) selon la technologie (SANS correction thermique). */
inline float techSocToOcv(BatteryTech t, float soc, const TechParams& tp) {
    switch (t) {
        case TECH_FLOODED:
        case TECH_AGM:
        case TECH_GEL:
        case TECH_PBC:      return tech_Pb_socToOcv(soc, tp);
        case TECH_LIFEPO4:  return tech_LiFePO4_socToOcv(soc, tp);
        case TECH_LION:
        case TECH_LIPO:
        case TECH_LMNO:
        case TECH_NMC:
        case TECH_NCA:
        case TECH_LCO:      return tech_LiIon_socToOcv(t, soc, tp);
        case TECH_LTO:      return tech_LTO_socToOcv(soc, tp);
        case TECH_SODIUM:   return tech_Sodium_socToOcv(soc, tp);
        case TECH_NIFE:     return tech_NiFe_socToOcv(soc, tp);
        case TECH_NIMH:     return tech_NiMh_socToOcv(soc, tp);
        case TECH_NICD:     return tech_NiCd_socToOcv(soc, tp);
        case TECH_NIZN:     return tech_NiZn_socToOcv(soc, tp);
        case TECH_ALKALINE: return tech_Alkaline_socToOcv(soc, tp);
        case TECH_SUPERCAP: return tech_Supercap_socToOcv(soc, tp);
        default:            return tech_Unknown_socToOcv(soc, tp);
    }
}

/** @brief Courant de référence Peukert (A) — C/20 sur plomb et NiFe, C/1 sinon. */
inline float techPeukertIref(BatteryTech t, float c_nominal) {
    switch (t) {
        case TECH_FLOODED:
        case TECH_AGM:
        case TECH_GEL:
        case TECH_PBC:      return tech_Pb_peukertIref(c_nominal);
        case TECH_NIFE:     return tech_NiFe_peukertIref(c_nominal);
        case TECH_LIFEPO4:  return tech_LiFePO4_peukertIref(c_nominal);
        case TECH_LTO:      return tech_LTO_peukertIref(c_nominal);
        case TECH_SODIUM:   return tech_Sodium_peukertIref(c_nominal);
        case TECH_NIMH:     return tech_NiMh_peukertIref(c_nominal);
        case TECH_NICD:     return tech_NiCd_peukertIref(c_nominal);
        case TECH_NIZN:     return tech_NiZn_peukertIref(c_nominal);
        case TECH_ALKALINE: return tech_Alkaline_peukertIref(c_nominal);
        case TECH_SUPERCAP: return tech_Supercap_peukertIref(c_nominal);
        case TECH_LION:
        case TECH_LIPO:
        case TECH_LMNO:
        case TECH_NMC:
        case TECH_NCA:
        case TECH_LCO:      return tech_LiIon_peukertIref(c_nominal);
        default:            return tech_Unknown_peukertIref(c_nominal);
    }
}

/** @brief L'OCV est-il exploitable comme ancre de SoC ? (non : NiFe, sodium) */
inline bool techOcvReliable(BatteryTech t) {
    switch (t) {
        case TECH_NIFE:   return tech_NiFe_ocvReliable();
        case TECH_SODIUM: return tech_Sodium_ocvReliable();
        default:          return true;
    }
}

/**
 * @brief Incertitude (en POINTS de SoC) d'une ancre OCV — par technologie.
 *
 * v2.13.0 — les briques existaient (v2.6.0 : NiFe 15 pts, sodium 10 pts ;
 * v2.8.0 : LiFePO4 `100·(1−confiance)`) mais **rien ne les aiguillait** : la
 * seule incertitude d'ancre connue du filtre était une constante par NATURE
 * d'ancre (`ANCHOR_SOC_SIGMA_REST` = 1 point), donc un LiFePO4 posé sur son
 * plateau — où 50 mV séparent 50 points de SoC — était crédité de ±1 point.
 *
 * ⚠️ Le défaut **1,0 point** est la valeur d'une OCV franche : c'est
 *    `ANCHOR_SOC_SIGMA_REST` de `BatteryKalman`, qui prend le MAXIMUM des deux.
 *
 * @param V_cell Tension par cellule de l'ancre (V) — la table du LiFePO4 en
 *               dépend (plateau vs zone pentue)
 * @return 1,0 par défaut ; **100** (ancre inexploitable) si la tension sort de
 *         la plage du LiFePO4 (3,0–3,6 V/cell).
 */
inline float techOcvAnchorUncertaintyPct(BatteryTech t, float V_cell) {
    switch (t) {
        case TECH_LIFEPO4: return tech_LiFePO4_ocvAnchorUncertaintyPct(V_cell);
        case TECH_NIFE:    return tech_NiFe_ocvAnchorUncertaintyPct();
        case TECH_SODIUM:  return tech_Sodium_ocvAnchorUncertaintyPct();
        default:           return 1.0f;
    }
}

/**
 * @brief Vitesse RELATIVE de croissance SEI (vieillissement calendaire).
 *
 * v2.8.0 — la loi existait pour la famille Li-ion (`tech_LiIon_seiRate`), elle
 * est étendue à TOUT le lithium avec l'activation thermique propre à chaque
 * chimie : Li-ion 5000 K, LiFePO4 5500 K, LTO 4000 K. Normalisation commune :
 * **1,00 à 25 °C / 50 % de SoC**.
 *
 * @return 1,0 pour une technologie qui n'a pas de SEI (plomb, NiMH, supercap…).
 */
inline float techSeiRate(BatteryTech t, float temp_c, float soc_pct) {
    switch (t) {
        case TECH_LIFEPO4:  return tech_LiFePO4_seiRate(temp_c, soc_pct);
        case TECH_LTO:      return tech_LTO_seiRate(temp_c, soc_pct);
        case TECH_LION:
        case TECH_LIPO:
        case TECH_LMNO:
        case TECH_NMC:
        case TECH_NCA:
        case TECH_LCO:      return tech_LiIon_seiRate(temp_c, soc_pct);
        default:            return 1.0f;
    }
}

/**
 * @brief Ancre de SoC BASSE (coupure atteinte en décharge) — technologies SANS
 *        OCV fiable seulement.
 *
 * v2.10.0 — NiFe et sodium : leur OCV est déclarée inexploitable
 * (`techOcvReliable() == false`), les segments ancrés sur l'OCV sont désactivés,
 * donc le SoC n'a plus d'ancre. La coupure et la fin de charge, elles, ne
 * dépendent pas de l'OCV : ce sont les deux ancres de repli.
 *
 * @return false pour toute technologie dont l'OCV est fiable (elle n'a pas
 *         besoin de cette ancre de repli).
 */
inline bool techEmptyAnchor(BatteryTech t, float V_cell, float I, float v_min_per_cell) {
    switch (t) {
        case TECH_NIFE:   return tech_NiFe_emptyAnchor(V_cell, I, v_min_per_cell);
        case TECH_SODIUM: return tech_Sodium_emptyAnchor(V_cell, I, v_min_per_cell);
        default:          return false;
    }
}

/** @brief Ancre de SoC HAUTE (fin de charge) — NiFe et sodium seulement. */
inline bool techFullAnchor(BatteryTech t, float V_cell, float I,
                           float v_max_per_cell, float i_tail) {
    switch (t) {
        case TECH_NIFE:   return tech_NiFe_fullAnchor(V_cell, I, v_max_per_cell, i_tail);
        case TECH_SODIUM: return tech_Sodium_fullAnchor(V_cell, I, v_max_per_cell, i_tail);
        default:          return false;
    }
}

/** @brief Le lithium est-il la chimie de cette technologie ? (Li-ion, LFP, LTO) */
inline bool techIsLithium(BatteryTech t) {
    switch (t) {
        case TECH_LIFEPO4:
        case TECH_LTO:
        case TECH_LION:
        case TECH_LIPO:
        case TECH_LMNO:
        case TECH_NMC:
        case TECH_NCA:
        case TECH_LCO: return true;
        default:       return false;
    }
}

/**
 * @brief Risque d'emballement thermique [0 ; 1] — par technologie.
 *
 * v2.12.0 — la façade appelait `tech_LiIon_thermalRunawayRisk()` pour TOUT le
 * lithium, donc le **LTO** héritait de la rampe Li-ion (1,00 dès 80 °C). Un LTO
 * n'est pas un Li-ion : anode spinelle à 1,55 V, pas d'oxygène libéré avant
 * ~120 °C → il a sa propre loi (`tech_LTO_thermalRunawayRisk`).
 *
 * @return 0 hors lithium (plomb, nickel, supercondensateur…).
 */
inline float techThermalRunawayRisk(BatteryTech t, float temp_c) {
    switch (t) {
        case TECH_LTO: return tech_LTO_thermalRunawayRisk(temp_c);
        default:       return techIsLithium(t) ? tech_LiIon_thermalRunawayRisk(temp_c)
                                               : 0.0f;
    }
}

/**
 * @brief Risque de dépôt de lithium (plating) en charge — par technologie.
 *
 * v2.12.0 — la brique LiFePO4 existait depuis v2.8.0 sans être aiguillée. Le
 * critère « charge sous 0 °C » est commun à Li-ion / LiFePO4 ; le **LTO** y
 * échappe (charge possible jusqu'à −30 °C, `tech_LTO_platingRisk`).
 *
 * @param temp_c  Température (°C)
 * @param current Courant (A), > 0 en charge
 * @return false hors lithium.
 */
inline bool techPlatingRisk(BatteryTech t, float temp_c, float current) {
    switch (t) {
        case TECH_LTO:     return tech_LTO_platingRisk(temp_c, current);
        case TECH_LIFEPO4: return tech_LiFePO4_platingRisk(temp_c, current);
        default:           return techIsLithium(t) ? tech_LiIon_platingRisk(temp_c, current)
                                                   : false;
    }
}

/**
 * @brief Le nickel est-il la chimie de cette technologie ? (NiMH, NiCd, NiZn)
 *
 * v2.9.0 — les trois ont en commun le signal de fin de charge par **−ΔV**
 * (`tech_NiMh_endOfCharge` / `tech_NiCd_endOfCharge`) : c'est ce prédicat qui
 * dit à la façade quand l'appliquer.
 */
inline bool techIsNickel(BatteryTech t) {
    switch (t) {
        case TECH_NIMH:
        case TECH_NICD:
        case TECH_NIZN: return true;
        default:        return false;
    }
}

/**
 * @brief SOH (%) déduit de la croissance de l'ESR — par technologie.
 *
 * v2.11.0 — lithium et supercondensateur partagent le même critère de fin de
 * vie (**ESR doublée**) et donc la même loi `100·(2 − facteur)`.
 *
 * @param esrFactor ESR actuelle / ESR d'origine (1,0 = neuf)
 * @return SOH en % ; **−1** si la technologie ne se juge pas sur l'ESR
 *         (plomb, nickel, alkaline… : leur fin de vie se lit ailleurs).
 */
inline float techSohFromEsr(BatteryTech t, float esrFactor) {
    if (techIsLithium(t)) return tech_LiIon_sohFromEsr(esrFactor);
    if (t == TECH_SUPERCAP) return tech_Supercap_sohFromEsr(esrFactor);
    return -1.0f;
}

/**
 * @brief La technologie GAZE-t-elle en charge (loi PVsyst applicable) ?
 *
 * v2.7.0 — plomb seulement (FLOODED, AGM, GEL, PBC). Un lithium ne gazze pas
 * dans son domaine d'usage (le dégagement est un défaut, pas un régime), et
 * les NiMH/NiCd ont leur propre signal de fin de charge (−ΔV, cf. tech/NiMh.h).
 */
inline bool techUsesGassing(BatteryTech t) {
    switch (t) {
        case TECH_FLOODED:
        case TECH_AGM:
        case TECH_GEL:
        case TECH_PBC: return true;
        default:       return false;
    }
}

/**
 * @brief Auto-détection de la technologie par la tension (et le courant).
 *
 * ⚠️ L'ORDRE DES TESTS EST SIGNIFICATIF et reproduit celui de la v2.3.0 :
 *    LiFePO4 (plateau) -> LTO (tension basse) -> plomb -> lithium (tension
 *    haute) -> sodium. Un test déplacé change le verdict sur les tensions
 *    frontières.
 *
 * @param V_cell      Tension par cellule (V)
 * @param current     Courant (A), positif en charge
 * @param r_int_mOhm  Résistance interne saisie (mΩ/cell), 0 = inconnue
 */
inline BatteryTech techAutoDetect(float V_cell, float current, float r_int_mOhm) {
    if (tech_LiFePO4_autoDetectMatch(V_cell)) return TECH_LIFEPO4;
    if (tech_LTO_autoDetectMatch(V_cell))     return TECH_LTO;
    if (tech_Pb_autoDetectMatch(V_cell))      return tech_Pb_autoDetectPick(r_int_mOhm);
    if (tech_LiIon_autoDetectMatch(V_cell))   return tech_LiIon_autoDetectPick(V_cell, current);
    if (tech_Sodium_autoDetectMatch(V_cell))  return TECH_SODIUM;
    return TECH_UNKNOWN;
}
