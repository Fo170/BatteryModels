// ============================================================
// tech/NiFe.h — Nickel-Fer (Edison)
// ============================================================
// Généré par fractionnement de BatteryModels.h v1.6.11 (cf. FORK.md).
// Les coefficients sont IDENTIQUES à l'amont — aucune valeur modifiée.
// ============================================================

#pragma once
#include "../BatteryModelsCore.h"

    // TECH_NIFE (11) - Nickel-Fer (Edison) (forte dependance)
    // CORRIGÉ: OCV polynomial recalibré (ancien était ~0.3V trop bas)
    // Nouvelle courbe: 1.0V (0% SoC) → 1.2V (50%) → 1.45V (100%)
static const TechParams TECH_PARAMS_NIFE BATT_PROGMEM = {
        {0.1f, 0.35f, 1.0f},
        20.0f, 0.008f, 0.4f, 5.0f, 2.0f, 5.0f, 1.15f, -0.0015f,
        1.45f, 1.55f, 1.10f, 1.60f, 12.0f, true,
        2800.0f, 0.05f, -5e-6f, // E_a_R, alpha_tau, d2Vocv_dT2
        {0.05f, 0.6f, 0.02f, 0.020f, 0.1f, 1.0f, 0.8f},  // detect (OCV peu fiable → tolérance large)
        {800.0f, 0.10f, 1e-6f, 1e-7f, 2e-6f, 0.030f, 12.0f, 0.5f, 100.0f, 0.1f,
         0.20f, 0.5f, {3.0f, 5.0f, 8.0f}, 15.0f, false,
         0.30f, 3, 15.0f, 0.050f, 30.0f, 6, 32,
         0.95f, 0.70f, 0.15f, 0.3f, 0.6f}  // kalman (pas de segment OCV)
};


// ============================================================
// COMPORTEMENT SPÉCIFIQUE — NICKEL-FER (NiFe / Edison) — v2.4.0
// ============================================================
// Formules IDENTIQUES à la v2.3.0 — seule la domiciliation change.
// ============================================================

/** @brief Tension nominale par cellule (V) — NiFe : 1,2 V. */
inline float tech_NiFe_nominalVoltagePerCell() { return 1.2f; }

/**
 * @brief L'OCV est-il exploitable comme ancre de SoC ? — NON pour le NiFe.
 *
 * La courbe OCV du NiFe est plate ET dépend de l'état de charge antérieur :
 * les segments ancrés sur l'OCV sont désactivés (`ocv_segment_allowed = false`).
 */
inline bool tech_NiFe_ocvReliable() { return false; }

/** @brief Courant de référence Peukert (A) — NiFe : C/20 (comme le plomb). */
inline float tech_NiFe_peukertIref(float c_nominal) { return c_nominal / 20.0f; }

/** @brief OCV (V/cell) -> SoC % — polynôme quadratique du NiFe. */
inline float tech_NiFe_ocvToSoc(float V_cell, const TechParams& tp) {
    return ocvSocFromPoly(tp.ocv, V_cell);
}

/** @brief SoC % -> OCV (V/cell) — polynôme quadratique du NiFe. */
inline float tech_NiFe_socToOcv(float soc, const TechParams& tp) {
    return ocvFromSocPoly(tp.ocv, soc);
}

// ============================================================
// LOT (c) — INCERTITUDE D'ANCRE OCV — v2.6.0
// ============================================================
// `tech_NiFe_ocvReliable()` dit déjà « NON » : l'OCV ne sert pas d'ancre. Mais
// un « non » binaire ne dit pas COMBIEN l'OCV est mauvaise. Or un arbitre
// (`EstimateArbiter`) et un validateur de segment ont besoin d'un NOMBRE : une
// ancre incertaine de 15 points de SoC n'a pas le poids d'une ancre à 1 point.
// ============================================================

/**
 * @brief Incertitude (en POINTS de SoC) à donner à une ancre OCV de NiFe.
 *
 * La courbe OCV du NiFe est plate ET dépend de l'état de charge antérieur :
 * 15 points est un ordre de grandeur prudent, à utiliser comme `u_ancre` dans
 * `SegmentValidator` / `EstimateArbiter` plutôt que de désactiver l'ancre.
 */
inline float tech_NiFe_ocvAnchorUncertaintyPct() { return 15.0f; }

// ============================================================
// ÉTAPE NiFe — ANCRE DE SoC SANS OCV — v2.10.0
// ============================================================
// `tech_NiFe_ocvReliable()` dit NON : la courbe OCV du NiFe est plate ET
// dépend de l'historique. Conséquence mesurée : les segments ancrés sur l'OCV
// sont désactivés (`ocv_segment_allowed = false`), donc `C_hat` ne s'apprend
// pas — et le SoC n'a plus AUCUNE ancre.
//
// Les deux ancres qui restent, elles, ne dépendent pas de l'OCV :
//   • BASSE : la tension de coupure ATTEINTE EN DÉCHARGE -> SoC = 0 % ;
//   • HAUTE : la fin de charge (tension max + courant de queue) -> SoC = 100 %.
// C'est exactement ce que fait `syncToEmpty()` / `syncToFull()` de
// BatteryKalman : ici on dit QUAND les déclencher.
//
// L'appoint d'électrolyte : sur un NiFe, la surcharge électrolyse l'eau. Le
// niveau baisse à chaque heure de surcharge — l'appoint est un entretien
// périodique, pas une panne.
// ============================================================

/**
 * @brief Ancre BASSE : la batterie est-elle vide (coupure atteinte) ?
 *
 * @param V_cell          Tension par cellule (V)
 * @param I               Courant (A), < 0 en décharge
 * @param v_min_per_cell  Tension de coupure par cellule (V) — `V_min_per_cell`
 * @return true si EN DÉCHARGE et à la coupure (à 20 mV près).
 *
 * ⚠️ Hors décharge, la tension remonte : une lecture basse au repos n'est PAS
 *    une coupure (la condition `I < 0` est ce qui distingue les deux).
 */
inline bool tech_NiFe_emptyAnchor(float V_cell, float I, float v_min_per_cell) {
    if (!(I < 0.0f)) return false;
    return V_cell <= (v_min_per_cell + 0.02f);
}

/**
 * @brief Ancre HAUTE : la charge est-elle finie ?
 *
 * @param V_cell          Tension par cellule (V)
 * @param I               Courant (A), > 0 en charge
 * @param v_max_per_cell  Tension de fin de charge par cellule (V)
 * @param i_tail          Courant de queue (A) — en dessous, la charge est finie
 * @return true si EN CHARGE, à la tension max, et courant de queue atteint.
 */
inline bool tech_NiFe_fullAnchor(float V_cell, float I,
                                 float v_max_per_cell, float i_tail) {
    if (!(I > 0.0f)) return false;
    if (V_cell < (v_max_per_cell - 0.02f)) return false;
    return I <= i_tail;
}

/**
 * @brief L'appoint d'électrolyte est-il dû (heures de surcharge cumulées) ?
 *
 * Sur un NiFe, chaque heure de surcharge électrolyse l'eau. Ordre de grandeur
 * d'entretien : **500 h** de charge cumulée (indicatif, dépend du courant de
 * fin de charge).
 *
 * @param hours_charged Heures cumulées de CHARGE (pas de décharge)
 */
inline bool tech_NiFe_electrolyteTopUpDue(float hours_charged) {
    if (!isfinite(hours_charged)) return false;
    return hours_charged >= 500.0f;
}
