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
