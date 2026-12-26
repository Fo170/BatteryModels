// ============================================================
// tech/LiFePO4.h — LiFePO4 (LFP) — 3,2 V nominal/cellule
// ============================================================
// Généré par fractionnement de BatteryModels.h v1.6.11 (cf. FORK.md).
// Les coefficients sont IDENTIQUES à l'amont — aucune valeur modifiée.
// ============================================================

#pragma once
#include "../BatteryModelsCore.h"

// ---- Table OCV (OCV_LIFEPO4) ----
static const float OCV_LIFEPO4[7][2] BATT_PROGMEM = {
    {3.600f, 100.0f},
    {3.450f,  90.0f},
    {3.350f,  75.0f},
    {3.300f,  50.0f},
    {3.250f,  25.0f},
    {3.100f,  10.0f},
    {2.800f,   0.0f},
};

    // TECH_LIFEPO4 (4) - Lithium (faible dependance SoC)
static const TechParams TECH_PARAMS_LIFEPO4 BATT_PROGMEM = {
        {-0.400000f, 1.200000f, 2.800000f},
        5.0f, 0.003f, 0.3f, 1.0f, 0.5f, 2.0f, 1.05f, -0.0005f,
        3.45f, 3.65f, 2.80f, 3.65f, 6.0f, true,
        1500.0f, 0.008f, -2e-6f, // E_a_R, alpha_tau, d2Vocv_dT2
        {0.05f, 0.6f, 0.02f, 0.010f, 0.1f, 2.0f, 0.8f},  // detect (plateau plat → repos OCV 2h)
        {300.0f, 0.10f, 1e-6f, 1e-7f, 2e-6f, 0.008f, 8.0f, 0.5f, 100.0f, 0.1f,
         0.20f, 0.5f, {5.0f, 8.0f, 10.0f}, 15.0f, true,
         0.30f, 3, 15.0f, 0.020f, 30.0f, 6, 32,
         0.95f, 0.70f, 0.15f, 0.3f, 0.6f}  // kalman
};


// ============================================================
// COMPORTEMENT SPÉCIFIQUE — LiFePO4 (LFP) — v2.4.0
// ============================================================
// Voir tech/Pb.h pour le principe : le commun reste dans BatteryModelPhy.h,
// ici seulement ce qui est propre au LiFePO4. Formules IDENTIQUES à la v2.3.0.
// ============================================================

/** @brief Tension nominale par cellule (V) — LiFePO4 : 3,2 V. */
inline float tech_LiFePO4_nominalVoltagePerCell() { return 3.2f; }

/** @brief L'OCV est-il exploitable comme ancre de SoC ? (LiFePO4 : oui) */
inline bool tech_LiFePO4_ocvReliable() { return true; }

/** @brief Courant de référence Peukert (A) — lithium : C/1. */
inline float tech_LiFePO4_peukertIref(float c_nominal) { return c_nominal; }

/** @brief OCV (V/cell) -> SoC % — table 7 points du LiFePO4. */
inline float tech_LiFePO4_ocvToSoc(float V_cell, const TechParams&) {
    return ocvTableInterp(OCV_LIFEPO4, 7, V_cell);
}

/** @brief SoC % -> OCV (V/cell) — table 7 points du LiFePO4. */
inline float tech_LiFePO4_socToOcv(float soc, const TechParams&) {
    return ocvTableInterpInverse(OCV_LIFEPO4, 7, soc);
}

/**
 * @brief Signature d'auto-détection : PLATEAU PLAT du LiFePO4.
 *
 * Le LiFePO4 se reconnaît à sa pente dV/dSoC quasi nulle entre 3,0 et 3,6 V :
 * on estime un SoC, on avance de 10 points dans la table et on mesure la
 * variation de tension. |slope| < 0,5 V par 10 % de SoC => LiFePO4.
 */
inline bool tech_LiFePO4_autoDetectMatch(float V_cell) {
    if (V_cell < 3.0f || V_cell > 3.6f) return false;
    float soc_est = ocvTableInterp(OCV_LIFEPO4, 7, V_cell);
    float V_check = ocvTableInterpInverse(OCV_LIFEPO4, 7, soc_est + 10.0f);
    float slope = (V_check - V_cell) / 0.1f;
    return fabsf(slope) < 0.5f;
}

// ============================================================
// LOT (c) — CONFIANCE DE PLATEAU ET RISQUE DE PLATING — v2.6.0
// ============================================================
// Ce que la v2.4.0 ne savait PAS faire : dire QUAND une mesure d'OCV est
// crédible sur un LiFePO4. Son plateau est si plat (3,20–3,30 V sur ~70 % de
// la capacité) qu'une variation de 10 mV y vaut des dizaines de points de SoC :
// une ancre OCV y est presque sans information, alors que le modèle la traite
// comme une mesure franche.
// ============================================================

/**
 * @brief Confiance [0 ; 1] à accorder à une ancre OCV à cette tension.
 *
 * On mesure la PENTE de la table : on avance de 10 points de SoC et on regarde
 * de combien la tension bouge, puis on ramène à l'unité de SoC (×10), comme
 * le fait `tech_LiFePO4_autoDetectMatch()` :
 *     pente = (V(s + 10 %) − V(s)) / 0,1      [V par unité de SoC, 0..1]
 *     confiance = 1 / (1 + |pente| / 0,5)
 *
 * Repères sur la table LiFePO4 actuelle :
 *     pente 0,2 (la plus plate : 3,25–3,35 V) -> confiance 0,71
 *     pente 0,5 (seuil d'auto-détection)      -> confiance 0,50
 *     pente 2,0 (zone pentue, 3,45–3,60 V)    -> confiance 0,20
 *
 * ⚠️ Le maximum RÉEL de la table est 0,71, pas 1,00 : le plateau du LiFePO4
 *    n'est pas parfaitement plat (50 mV sur 50 points de SoC). Une ancre OCV
 *    de LiFePO4 ne mérite donc jamais une confiance totale.
 *
 * @param V_cell Tension par cellule (V)
 * @return 0 si la tension sort de la plage LiFePO4 (3,0–3,6 V/cell).
 */
inline float tech_LiFePO4_plateauConfidence(float V_cell) {
    if (V_cell < 3.0f || V_cell > 3.6f) return 0.0f;
    float soc_est = ocvTableInterp(OCV_LIFEPO4, 7, V_cell);
    float V_check = ocvTableInterpInverse(OCV_LIFEPO4, 7, soc_est + 10.0f);
    float pente = fabsf((V_check - V_cell) / 0.1f);
    return 1.0f / (1.0f + pente / 0.5f);
}

/**
 * @brief Risque de dépôt de lithium (lithium plating) en charge.
 *
 * Un LiFePO4 chargé sous 0 °C dépose du lithium métallique sur l'anode : le
 * lithium ne s'insère plus, il se plaque — perte irréversible ET risque de
 * court-circuit. Critère retenu : CHARGE (I > 0) à température négative.
 *
 * @param temp_c  Température (°C)
 * @param current Courant (A), > 0 en charge
 * @return true si la charge est dangereuse à cette température.
 */
inline bool tech_LiFePO4_platingRisk(float temp_c, float current) {
    return (current > 0.0f) && (temp_c < 0.0f);
}

// ============================================================
// ÉTAPE LITHIUM — VIEILLISSEMENT SEI ET INCERTITUDE D'ANCRE — v2.8.0
// ============================================================
// La vitesse SEI n'existait que pour la famille Li-ion (tech/LiIon.h). Or le
// LiFePO4 vieillit aussi par SEI, avec une activation thermique DIFFÉRENTE
// (électrode positive plus stable, électrolyte différent). Même loi, Ea/R à
// part : c'est ce que `techSeiRate()` (TechRegistry.h) aiguille.
// ============================================================

/**
 * @brief Vitesse RELATIVE de croissance SEI du LiFePO4.
 *
 * Même forme que `tech_LiIon_seiRate()` : `f_T · (0,5 + SoC/100)`,
 * normalisée à **1,00 pour 25 °C / 50 %**, avec `Ea/R ≈ 5500 K` (LiFePO4).
 *
 * @param temp_c  Température (°C)
 * @param soc_pct SoC (%)
 */
inline float tech_LiFePO4_seiRate(float temp_c, float soc_pct) {
    if (!isfinite(temp_c) || !isfinite(soc_pct)) return 1.0f;
    const float EA_OVER_R = 5500.0f;
    float T_abs = temp_c + 273.15f;
    if (T_abs < 150.0f) T_abs = 150.0f;
    float f_T = expf(-EA_OVER_R * (1.0f / T_abs - 1.0f / 298.15f));
    if (!isfinite(f_T)) return 1.0f;
    float s = constrain(soc_pct, 0.0f, 100.0f) / 100.0f;
    return f_T * (0.5f + s);
}

/**
 * @brief Incertitude (en POINTS de SoC) d'une ancre OCV sur le PLATEAU.
 *
 * Complément de `tech_LiFePO4_plateauConfidence()` : l'arbitre et le validateur
 * de segment travaillent en POINTS de SoC (comme pour NiFe/sodium), pas en
 * confiance 0..1.
 *     u_ancre = 100 · (1 − confiance)
 * Repères : plateau (confiance 0,71) -> 29 points ; zone pentue (0,20) -> 80.
 *
 * @param V_cell Tension par cellule (V)
 * @return 100 hors plage LiFePO4 (l'ancre n'y est pas exploitable du tout).
 */
inline float tech_LiFePO4_ocvAnchorUncertaintyPct(float V_cell) {
    float c = tech_LiFePO4_plateauConfidence(V_cell);
    if (c <= 0.0f) return 100.0f;
    return 100.0f * (1.0f - c);
}
