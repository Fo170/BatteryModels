// ============================================================
// tech/NiCd.h — Nickel-Cadmium (NiCd)
// ============================================================
// Généré par fractionnement de BatteryModels.h v1.6.11 (cf. FORK.md).
// Les coefficients sont IDENTIQUES à l'amont — aucune valeur modifiée.
// ============================================================

#pragma once
#include "../BatteryModelsCore.h"

    // TECH_NICD (17) - Nickel-Cadmium (NiCd) - legacy outils/RC
static const TechParams TECH_PARAMS_NICD BATT_PROGMEM = {
        {-0.200000f, 0.570000f, 1.050000f},
        6.0f, 0.008f, 0.4f, 1.5f, 0.8f, 3.0f, 1.30f, -0.0005f,
        1.40f, 1.45f, 1.00f, 1.55f, 9.0f, true,
        2500.0f, 0.03f, -3e-6f, // E_a_R, alpha_tau, d2Vocv_dT2
        {0.05f, 0.6f, 0.02f, 0.015f, 0.1f, 1.0f, 0.8f},  // detect
        {400.0f, 0.10f, 1e-6f, 1e-7f, 2e-6f, 0.015f, 6.0f, 0.5f, 100.0f, 0.1f,
         0.20f, 1.0f, {4.0f, 6.0f, 8.0f}, 15.0f, true,
         0.30f, 3, 15.0f, 0.030f, 30.0f, 6, 32,
         0.95f, 0.70f, 0.15f, 0.3f, 0.6f}  // kalman
};


// ============================================================
// COMPORTEMENT SPÉCIFIQUE — NICKEL-CADMIUM (NiCd) — v2.4.0
// ============================================================
// Formules IDENTIQUES à la v2.3.0 — seule la domiciliation change.
// ============================================================

/** @brief Tension nominale par cellule (V) — NiCd : 1,2 V. */
inline float tech_NiCd_nominalVoltagePerCell() { return 1.2f; }

/** @brief L'OCV est-il exploitable comme ancre de SoC ? (NiCd : oui) */
inline bool tech_NiCd_ocvReliable() { return true; }

/** @brief Courant de référence Peukert (A) — C/1. */
inline float tech_NiCd_peukertIref(float c_nominal) { return c_nominal; }

/** @brief OCV (V/cell) -> SoC % — polynôme quadratique du NiCd. */
inline float tech_NiCd_ocvToSoc(float V_cell, const TechParams& tp) {
    return ocvSocFromPoly(tp.ocv, V_cell);
}

/** @brief SoC % -> OCV (V/cell) — polynôme quadratique du NiCd. */
inline float tech_NiCd_socToOcv(float soc, const TechParams& tp) {
    return ocvFromSocPoly(tp.ocv, soc);
}

// ============================================================
// LOT (b) — FIN DE CHARGE DU NiCd (−ΔV / ΔT) — v2.5.0
// ============================================================
// Même principe que le NiMH (cf. tech/NiMh.h) avec un seuil −ΔV plus large :
// le NiCd a un plateau de fin de charge plus marqué, et un −ΔV trop sensible
// déclenche sur le bruit.
//
// Seuils TYPIQUES (BU-403) : −ΔV ≤ −10 mV/cellule par minute, ou dT/dt ≥ 1 °C/min.
// ============================================================

/**
 * @brief Fin de charge NiCd détectée par −ΔV ou par élévation de température.
 *
 * @param dVdt_mV_per_min  Pente de tension par cellule (mV/min), négative en fin de charge.
 * @param dTdt_C_per_min   Pente de température (°C/min).
 * @return true si l'un des deux critères est atteint.
 */
inline bool tech_NiCd_endOfCharge(float dVdt_mV_per_min, float dTdt_C_per_min) {
    if (isfinite(dVdt_mV_per_min) && dVdt_mV_per_min <= -10.0f) return true;
    if (isfinite(dTdt_C_per_min)  && dTdt_C_per_min  >= 1.0f)   return true;
    return false;
}

// ============================================================
// ÉTAPE NICKEL — EFFET MÉMOIRE (NiCd) — v2.9.0
// ============================================================
// L'effet mémoire du NiCd est la conséquence de cycles RÉPÉTÉS à faible
// profondeur : la batterie « apprend » le niveau de décharge habituel et la
// capacité au-delà devient difficile à restituer. C'est un phénomène de
// CUMUL (nombre de cycles) aggravé par la faible profondeur.
//
// ⚠️ Formule INDICATIVE (ordre de grandeur, aucun calage) : elle ordonne
//    (beaucoup de cycles peu profonds = pire), elle ne prédit pas un
//    pourcentage de capacité perdue.
// ============================================================

/**
 * @brief Fraction de capacité « piégée » par l'effet mémoire du NiCd.
 *
 *     piégé = min(0,5 ; (cycles / 1000) × (1 − DoD_moyen/100) × 0,5)
 *
 * Repères : 0 si les cycles sont profonds (DoD 100 %) ; 0,5 (le plafond) à
 * 1000 cycles et DoD quasi nul.
 *
 * @param mean_dod_pct Profondeur de décharge MOYENNE des cycles (%)
 * @param cycles       Nombre de cycles effectués
 * @return fraction [0 ; 0,5] de la capacité nominale à retirer du SoC utile.
 */
inline float tech_NiCd_memoryFactor(float mean_dod_pct, float cycles) {
    if (!isfinite(mean_dod_pct) || !isfinite(cycles)) return 0.0f;
    if (cycles <= 0.0f) return 0.0f;
    float dod = constrain(mean_dod_pct, 0.0f, 100.0f) / 100.0f;
    float f = (cycles / 1000.0f) * (1.0f - dod) * 0.5f;
    if (f < 0.0f) f = 0.0f;
    return (f > 0.5f) ? 0.5f : f;
}
