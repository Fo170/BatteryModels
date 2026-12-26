// ============================================================
// tech/LTO.h — Lithium Titanate (LTO)
// ============================================================
// Généré par fractionnement de BatteryModels.h v1.6.11 (cf. FORK.md).
// Les coefficients sont IDENTIQUES à l'amont — aucune valeur modifiée.
// ============================================================

#pragma once
#include "../BatteryModelsCore.h"

// ---- Table OCV (OCV_LTO) ----
static const float OCV_LTO[9][2] BATT_PROGMEM = {
    {2.800f, 100.0f},
    {2.700f,  90.0f},
    {2.600f,  75.0f},
    {2.500f,  60.0f},
    {2.400f,  45.0f},
    {2.300f,  30.0f},
    {2.200f,  15.0f},
    {2.100f,   5.0f},
    {1.900f,   0.0f},
};

    // TECH_LTO (7) - Lithium Titanate
static const TechParams TECH_PARAMS_LTO BATT_PROGMEM = {
        {-0.200000f, 1.100000f, 1.900000f},
        4.0f, 0.006f, 0.35f, 1.2f, 0.6f, 2.5f, 1.03f, -0.0010f,
        2.70f, 2.80f, 1.90f, 2.80f, 6.0f, true,
        1900.0f, 0.010f, -3e-6f, // E_a_R, alpha_tau, d2Vocv_dT2
        {0.05f, 0.6f, 0.02f, 0.010f, 0.1f, 2.0f, 0.8f},  // detect (plateau plat → repos OCV 2h)
        {300.0f, 0.10f, 1e-6f, 1e-7f, 2e-6f, 0.006f, 7.0f, 0.5f, 100.0f, 0.1f,
         0.20f, 0.5f, {5.0f, 8.0f, 10.0f}, 15.0f, true,
         0.30f, 3, 15.0f, 0.020f, 30.0f, 6, 32,
         0.95f, 0.70f, 0.15f, 0.3f, 0.6f}  // kalman
};


// ============================================================
// COMPORTEMENT SPÉCIFIQUE — LTO (Li-Titanate) — v2.4.0
// ============================================================
// Formules IDENTIQUES à la v2.3.0 — seule la domiciliation change.
// ============================================================

/** @brief Tension nominale par cellule (V) — LTO : 2,4 V. */
inline float tech_LTO_nominalVoltagePerCell() { return 2.4f; }

/** @brief L'OCV est-il exploitable comme ancre de SoC ? (LTO : oui) */
inline bool tech_LTO_ocvReliable() { return true; }

/** @brief Courant de référence Peukert (A) — lithium : C/1. */
inline float tech_LTO_peukertIref(float c_nominal) { return c_nominal; }

/** @brief OCV (V/cell) -> SoC % — table 9 points du LTO. */
inline float tech_LTO_ocvToSoc(float V_cell, const TechParams&) {
    return ocvTableInterp(OCV_LTO, 9, V_cell);
}

/** @brief SoC % -> OCV (V/cell) — table 9 points du LTO. */
inline float tech_LTO_socToOcv(float soc, const TechParams&) {
    return ocvTableInterpInverse(OCV_LTO, 9, soc);
}

/** @brief Signature d'auto-détection : LTO = tension très basse (1,8–2,9 V/cell). */
inline bool tech_LTO_autoDetectMatch(float V_cell) {
    return (V_cell >= 1.8f && V_cell <= 2.9f);
}

// ============================================================
// ÉTAPE LITHIUM — VIEILLISSEMENT SEI DU LTO — v2.8.0
// ============================================================
// Le LTO (Li4Ti5O12) est réputé pour sa croissance SEI FAIBLE et sa très
// longue durée de vie. Même loi que les autres lithium, avec une activation
// plus basse (`Ea/R ≈ 4000 K`) : à température égale, il vieillit moins vite.
// ============================================================

/**
 * @brief Vitesse RELATIVE de croissance SEI du LTO.
 *
 * `f_T · (0,5 + SoC/100)`, normalisée à **1,00 pour 25 °C / 50 %**,
 * `Ea/R ≈ 4000 K` (LTO — activation plus basse que Li-ion/LiFePO4).
 *
 * @param temp_c  Température (°C)
 * @param soc_pct SoC (%)
 */
inline float tech_LTO_seiRate(float temp_c, float soc_pct) {
    if (!isfinite(temp_c) || !isfinite(soc_pct)) return 1.0f;
    const float EA_OVER_R = 4000.0f;
    float T_abs = temp_c + 273.15f;
    if (T_abs < 150.0f) T_abs = 150.0f;
    float f_T = expf(-EA_OVER_R * (1.0f / T_abs - 1.0f / 298.15f));
    if (!isfinite(f_T)) return 1.0f;
    float s = constrain(soc_pct, 0.0f, 100.0f) / 100.0f;
    return f_T * (0.5f + s);
}
