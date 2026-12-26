// ============================================================
// tech/Supercap.h — Supercondensateur (EDLC)
// ============================================================
// Généré par fractionnement de BatteryModels.h v1.6.11 (cf. FORK.md).
// Les coefficients sont IDENTIQUES à l'amont — aucune valeur modifiée.
// ============================================================

#pragma once
#include "../BatteryModelsCore.h"

    // TECH_SUPERCAP (19) - Supercondensateur (EDLC) - tension lineaire
    // Pas de plateau OCV : SoC base energie (V²). ESR seule (pas de polarisation RC).
    // V_max = tension nominale cellule (2.7V classique), V_min = 0.5 * V_max.
static const TechParams TECH_PARAMS_SUPERCAP BATT_PROGMEM = {
        {0.0f, 0.0f, 0.0f},             // ocv poly inutilise (case dediee dans ocvToSoc)
        5.0f, 0.003f, 0.0f, 0.0f, 0.0f, 0.0f, 1.00f, 0.0f,
        2.70f, 2.70f, 1.35f, 2.70f, 0.0f, true,
        0.0f, 0.0f, 0.0f, // E_a_R, alpha_tau, d2Vocv_dT2
        {0.05f, 0.6f, 0.02f, 0.015f, 0.1f, 1.0f, 0.8f},  // detect
        {600.0f, 0.10f, 1e-6f, 1e-7f, 2e-6f, 0.030f, 6.0f, 0.5f, 100.0f, 0.1f,
         0.20f, 0.5f, {3.0f, 5.0f, 8.0f}, 15.0f, true,
         0.30f, 3, 15.0f, 0.030f, 30.0f, 6, 32,
         0.95f, 0.70f, 0.15f, 0.3f, 0.6f}  // kalman
};


// ============================================================
// COMPORTEMENT SPÉCIFIQUE — SUPERCONDENSATEUR (EDLC) — v2.4.0
// ============================================================
// Seule technologie dont le SoC n'est PAS une affaire d'OCV : il se déduit de
// l'ÉNERGIE stockée, E = ½·C·(V² − V_min²) (convention Maxwell). Formules
// IDENTIQUES à la v2.3.0 — seule la domiciliation change.
// ============================================================

/** @brief Tension nominale par cellule (V) — ~0,75 × V_max (convention constructeurs). */
inline float tech_Supercap_nominalVoltagePerCell() { return 2.0f; }

/** @brief L'OCV est-il exploitable comme ancre de SoC ? (supercap : oui, lecture directe) */
inline bool tech_Supercap_ocvReliable() { return true; }

/** @brief Courant de référence Peukert (A) — C/1 (Peukert neutralisé par ailleurs). */
inline float tech_Supercap_peukertIref(float c_nominal) { return c_nominal; }

/**
 * @brief OCV (V/cell) -> SoC % par l'ÉNERGIE : (V² − V_min²) / (V_max² − V_min²).
 *
 * ⚠️ La tension d'un supercondensateur est LINÉAIRE en charge, mais son
 *    énergie est quadratique : un SoC « tension » serait faux de moitié à
 *    mi-charge.
 */
inline float tech_Supercap_ocvToSoc(float V_cell, const TechParams& tp) {
    float vmin2 = tp.V_min_per_cell * tp.V_min_per_cell;
    float vmax2 = tp.V_max_per_cell * tp.V_max_per_cell;
    float soc = (V_cell * V_cell - vmin2) / (vmax2 - vmin2) * 100.0f;
    return constrain(soc, 0.0f, 100.0f);
}

/** @brief SoC % -> OCV (V/cell) — inverse énergie : V = sqrt(V_min² + s·(V_max²−V_min²)). */
inline float tech_Supercap_socToOcv(float soc, const TechParams& tp) {
    float vmin2 = tp.V_min_per_cell * tp.V_min_per_cell;
    float vmax2 = tp.V_max_per_cell * tp.V_max_per_cell;
    return sqrtf(vmin2 + soc / 100.0f * (vmax2 - vmin2));
}

// ============================================================
// LOT (c) — AUTODÉCHARGE ET VIEILLISSEMENT PAR ESR — v2.6.0
// ============================================================
// Deux mécanismes propres au supercondensateur, absents de la v2.4.0 :
//   1. il se DÉCHARGE tout seul (la tension baisse sans aucun courant) — un
//      SoC « compté » dérive donc même au repos, et une ancre OCV prise après
//      un repos prolongé lit une batterie… vide ;
//   2. son vieillissement se lit sur l'ESR (elle monte), pas sur la capacité
//      (elle bouge peu) — l'inverse d'une batterie.
//
// ⚠️ Constantes INDICATIVES (ordre de grandeur des EDLC) : à caler par mesure.
// ============================================================

/**
 * @brief Autodécharge du supercondensateur (% de la capacité par jour).
 *
 * 5 %/jour à 25 °C, doublée tous les +10 °C (loi Q10 = 2, comme la plupart des
 * fuites électrochimiques). Bornée à 100 %/jour.
 *
 * @param temp_c Température (°C)
 */
inline float tech_Supercap_selfDischargePctPerDay(float temp_c) {
    if (!isfinite(temp_c)) return 5.0f;
    float pct = 5.0f * powf(2.0f, (temp_c - 25.0f) / 10.0f);
    if (!isfinite(pct) || pct < 0.0f) return 100.0f;   // échec fermé : on surestime
    return (pct > 100.0f) ? 100.0f : pct;
}

/**
 * @brief Facteur multiplicateur de l'ESR (1,0 = ESR d'origine).
 *
 * La résistance série croît avec la température (Arrhenius, ×2 par +20 °C
 * au-dessus de 25 °C) et avec le cyclage (ordre de grandeur : +50 % pour
 * 100 000 cycles). Les deux effets se multiplient.
 *
 * ⚠️ Un facteur de 2 signifie « ESR doublée » — c'est la limite d'usage
 *    habituelle d'un supercondensateur, pas une fin de vie soudaine.
 *
 * @param temp_c Température (°C)
 * @param cycles Nombre de cycles effectués
 * @return facteur ≥ 1,0.
 */
inline float tech_Supercap_esrAgingFactor(float temp_c, uint32_t cycles) {
    float f_T = 1.0f;
    if (isfinite(temp_c) && temp_c > 25.0f) {
        f_T = powf(2.0f, (temp_c - 25.0f) / 20.0f);
        if (!isfinite(f_T)) f_T = 4.0f;
    }
    float f_cyc = 1.0f + 0.5f * ((float)cycles / 100000.0f);
    return f_T * f_cyc;
}

// ============================================================
// ÉTAPE SUPERCONDENSATEUR — ÉNERGIE, SOH PAR ESR, FIN DE VIE — v2.11.0
// ============================================================
// Le supercondensateur est la seule technologie dont le SoC se calcule par
// l'ÉNERGIE (`tech_Supercap_ocvToSoc`) — et pourtant aucune fonction ne
// calculait cette énergie en Wh. Un bilan énergétique (ce que réclame
// `SourceMask::ENERGY`, encore sans producteur) commence ici.
//
// Deuxième manque : le vieillissement d'un EDLC se lit sur l'ESR et sur la
// capacité, avec des critères de fin de vie NORMALISÉS (ESR doublée OU
// capacité −20 %). Rien ne les exprimait.
// ============================================================

/**
 * @brief Énergie stockée AU-DESSUS de la tension mini (Wh).
 *
 *     E = ½ · C · (V² − V_min²) / 3600
 *
 * ⚠️ La référence est `V_min`, pas 0 V : sous `V_min`, l'énergie n'est pas
 *    exploitable (et le convertisseur décroche). C'est la même convention que
 *    le SoC par énergie (`tech_Supercap_ocvToSoc`).
 *
 * @param capacitance_F   Capacité en farads
 * @param v_cell          Tension par cellule (V)
 * @param v_min_per_cell  Tension mini par cellule (V)
 * @return énergie en Wh ; 0 si la tension est sous le minimum ou si l'entrée
 *         est invalide.
 */
inline float tech_Supercap_energyWh(float capacitance_F, float v_cell,
                                    float v_min_per_cell) {
    if (!isfinite(capacitance_F) || capacitance_F <= 0.0f) return 0.0f;
    if (!isfinite(v_cell) || !isfinite(v_min_per_cell)) return 0.0f;
    if (v_cell <= v_min_per_cell) return 0.0f;
    float e = 0.5f * capacitance_F * (v_cell * v_cell - v_min_per_cell * v_min_per_cell);
    return e / 3600.0f;
}

/**
 * @brief SOH (%) déduit de la croissance de l'ESR d'un supercondensateur.
 *
 * Critère de fin de vie EDLC : **ESR doublée** (facteur 2) — identique au
 * lithium-ion, d'où la même loi linéaire :
 *
 *     SOH_ESR = 100 · (2 − facteur)     borné [0 ; 100]
 *
 * @param esrFactor ESR actuelle / ESR d'origine (1,0 = neuf)
 * @return 100 à 1,0 ; 50 à 1,5 ; 0 à 2,0. 100 si l'entrée est invalide.
 */
inline float tech_Supercap_sohFromEsr(float esrFactor) {
    if (!isfinite(esrFactor) || esrFactor <= 1.0f) return 100.0f;
    float soh = 100.0f * (2.0f - esrFactor);
    if (soh < 0.0f) soh = 0.0f;
    return soh;
}

/**
 * @brief Fin de vie d'un supercondensateur : ESR doublée OU capacité −20 %.
 *
 * Les deux critères sont NORMALISÉS et se cumulent en OU logique : un EDLC est
 * en fin de vie dès que l'un des deux est atteint (c'est la définition
 * constructeur habituelle).
 *
 * @param esrFactor  ESR actuelle / ESR d'origine (1,0 = neuf)
 * @param capFactor  Capacité actuelle / capacité d'origine (1,0 = neuf)
 * @return true si `esrFactor ≥ 2,0` ou `capFactor ≤ 0,8`.
 */
inline bool tech_Supercap_isEol(float esrFactor, float capFactor) {
    if (isfinite(esrFactor) && esrFactor >= 2.0f) return true;
    if (isfinite(capFactor) && capFactor <= 0.8f) return true;
    return false;
}
