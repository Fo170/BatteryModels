// ============================================================
// tech/NiMh.h — Nickel-Metal Hydride (NiMH)
// ============================================================
// Généré par fractionnement de BatteryModels.h v1.6.11 (cf. FORK.md).
// Les coefficients sont IDENTIQUES à l'amont — aucune valeur modifiée.
// ============================================================

#pragma once
#include "../BatteryModelsCore.h"

    // TECH_NIMH (13) - Nickel-Metal Hydride (Rechargeable AA/AAA) - NOUVEAU
static const TechParams TECH_PARAMS_NIMH BATT_PROGMEM = {
        {-0.350000f, 1.100000f, 1.400000f},
        6.0f, 0.004f, 0.4f, 2.5f, 1.2f, 3.0f, 1.15f, -0.0004f,
        1.40f, 1.50f, 0.90f, 1.55f, 8.0f, true,
        2600.0f, 0.025f, -4e-6f, // E_a_R, alpha_tau, d2Vocv_dT2
        {0.05f, 0.6f, 0.02f, 0.015f, 0.1f, 1.0f, 0.8f},  // detect
        {400.0f, 0.10f, 1e-6f, 1e-7f, 2e-6f, 0.015f, 6.0f, 0.5f, 100.0f, 0.1f,
         0.20f, 1.0f, {4.0f, 6.0f, 8.0f}, 15.0f, true,
         0.30f, 3, 15.0f, 0.030f, 30.0f, 6, 32,
         0.95f, 0.70f, 0.15f, 0.3f, 0.6f}  // kalman (petite capacité → seuil ΔAh relatif 1%)
};


// ============================================================
// COMPORTEMENT SPÉCIFIQUE — NICKEL-MÉTAL-HYDRURE (NiMH) — v2.4.0
// ============================================================
// Formules IDENTIQUES à la v2.3.0 — seule la domiciliation change.
// ============================================================

/** @brief Tension nominale par cellule (V) — NiMH : 1,2 V. */
inline float tech_NiMh_nominalVoltagePerCell() { return 1.2f; }

/** @brief L'OCV est-il exploitable comme ancre de SoC ? (NiMH : oui, courbe plate mais monotone) */
inline bool tech_NiMh_ocvReliable() { return true; }

/** @brief Courant de référence Peukert (A) — C/1. */
inline float tech_NiMh_peukertIref(float c_nominal) { return c_nominal; }

/** @brief OCV (V/cell) -> SoC % — polynôme quadratique du NiMH. */
inline float tech_NiMh_ocvToSoc(float V_cell, const TechParams& tp) {
    return ocvSocFromPoly(tp.ocv, V_cell);
}

/** @brief SoC % -> OCV (V/cell) — polynôme quadratique du NiMH. */
inline float tech_NiMh_socToOcv(float soc, const TechParams& tp) {
    return ocvFromSocPoly(tp.ocv, soc);
}

// ============================================================
// LOT (b) — FIN DE CHARGE DU NiMH (−ΔV / ΔT) — v2.5.0
// ============================================================
// Ce que la v2.4.0 ne savait PAS faire : la fin de charge d'un NiMH/NiCd ne se
// voit pas à la TENSION (elle monte puis retombe), elle se voit à sa PENTE.
// La méthode normalisée est le « −ΔV » : quand la tension CESSES de monter et
// commence à redescendre, la charge est finie. Le « ΔT/Δt » (élévation de
// température) sert de garde quand la tension est bruitée.
//
// Seuils TYPIQUES (BU-403 / pratique des chargeurs) — à caler sur le chargeur :
//     NiMH : −ΔV ≤ −5 mV/cellule par minute   OU   dT/dt ≥ 1 °C/min
//     NiCd : −ΔV ≤ −10 mV/cellule par minute  OU   dT/dt ≥ 1 °C/min
//
// ⚠️ Un NiMH qui ne voit JAMAIS son −ΔV (charge lente, T basse) est en
//    surcharge permanente : c'est le mode de vieillissement le plus destructeur.
//    Ces fonctions ne décident pas d'arrêter la charge — elles SIGNALENT.
// ============================================================

/**
 * @brief Fin de charge NiMH détectée par −ΔV ou par élévation de température.
 *
 * @param dVdt_mV_per_min  Pente de tension par cellule (mV/min). NÉGATIVE quand
 *                         la tension redescend — c'est le signal recherché.
 * @param dTdt_C_per_min   Pente de température (°C/min), ≥ 0 en charge.
 * @return true si l'un des deux critères est atteint.
 */
inline bool tech_NiMh_endOfCharge(float dVdt_mV_per_min, float dTdt_C_per_min) {
    if (isfinite(dVdt_mV_per_min) && dVdt_mV_per_min <= -5.0f) return true;
    if (isfinite(dTdt_C_per_min)  && dTdt_C_per_min  >= 1.0f)  return true;
    return false;
}

// ============================================================
// ÉTAPE NICKEL — SURCHARGE (NiMH) — v2.9.0
// ============================================================
// La fin de charge par −ΔV (v2.5.0) dit QUAND arrêter. Elle ne dit pas ce qui
// se passe si l'on ne s'arrête pas : au-delà de C/10, un NiMH n'absorbe plus
// la charge, il l'hydrolyse (échauffement + perte d'électrolyte). C'est le
// régime de surcharge, et c'est le mode de vieillissement le plus destructeur
// d'un NiMH.
//
// Seuil retenu : **C/10** — c'est la limite communément admise pour une charge
// d'entretien (trickle) permanente sans dégât.
// ============================================================

/**
 * @brief Le courant de charge est-il un courant de SURCHARGE (NiMH) ?
 *
 * @param I         Courant (A), > 0 en charge
 * @param c_nominal Capacité nominale (Ah)
 * @return true si `I > C/10` en charge : au-delà, la charge n'est plus absorbée
 *         (elle s'hydrolyse) — échauffement et perte d'électrolyte.
 *         false hors charge, ou si la capacité est inconnue.
 */
inline bool tech_NiMh_overcharge(float I, float c_nominal) {
    if (!(I > 0.0f)) return false;
    if (!(c_nominal > 0.0f) || !isfinite(c_nominal)) return false;
    return I > (c_nominal / 10.0f);
}

/**
 * @brief Excès de courant de charge au-delà du régime d'entretien (A).
 *
 * @return `max(0 ; I − C/10)` en A — la part du courant qui n'est plus
 *         stockée mais dissipée. 0 hors charge.
 */
inline float tech_NiMh_overchargeCurrent(float I, float c_nominal) {
    if (!(I > 0.0f) || !(c_nominal > 0.0f) || !isfinite(c_nominal)) return 0.0f;
    float excess = I - c_nominal / 10.0f;
    return (excess > 0.0f) ? excess : 0.0f;
}
