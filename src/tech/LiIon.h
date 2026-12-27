// ============================================================
// tech/LiIon.h — Lithium-ion : LION, LIPO, LMNO, NMC, NCA, LCO
// ============================================================
// Généré par fractionnement de BatteryModels.h v1.6.11 (cf. FORK.md).
// Les coefficients sont IDENTIQUES à l'amont — aucune valeur modifiée.
// ============================================================

#pragma once
#include "../BatteryModelsCore.h"

// ---- Table OCV (OCV_LION) ----
static const float OCV_LION[9][2] BATT_PROGMEM = {
    {4.200f, 100.0f},
    {4.050f,  90.0f},
    {3.920f,  80.0f},
    {3.870f,  70.0f},
    {3.800f,  50.0f},
    {3.680f,  30.0f},
    {3.620f,  20.0f},
    {3.500f,  10.0f},
    {3.000f,   0.0f},
};

// ---- Table OCV (OCV_LIPO) ----
static const float OCV_LIPO[9][2] BATT_PROGMEM = {
    {4.200f, 100.0f},
    {4.100f,  95.0f},
    {3.950f,  85.0f},
    {3.880f,  70.0f},
    {3.820f,  50.0f},
    {3.750f,  30.0f},
    {3.650f,  15.0f},
    {3.450f,   5.0f},
    {3.000f,   0.0f},
};

// ---- Table OCV (OCV_LMNO) ----
static const float OCV_LMNO[9][2] BATT_PROGMEM = {
    {4.300f, 100.0f},
    {4.150f,  90.0f},
    {4.000f,  75.0f},
    {3.900f,  55.0f},
    {3.800f,  40.0f},
    {3.700f,  25.0f},
    {3.600f,  12.0f},
    {3.400f,   5.0f},
    {3.000f,   0.0f},
};

// ---- Table OCV (OCV_NMC) ----
static const float OCV_NMC[9][2] BATT_PROGMEM = {
    {4.200f, 100.0f},
    {4.070f,  90.0f},
    {3.950f,  75.0f},
    {3.880f,  55.0f},
    {3.800f,  40.0f},
    {3.700f,  25.0f},
    {3.600f,  12.0f},
    {3.500f,   5.0f},
    {3.000f,   0.0f},
};

// ---- Table OCV (OCV_NCA) ----
static const float OCV_NCA[9][2] BATT_PROGMEM = {
    {4.200f, 100.0f},
    {4.050f,  90.0f},
    {3.930f,  75.0f},
    {3.870f,  55.0f},
    {3.800f,  40.0f},
    {3.700f,  25.0f},
    {3.600f,  12.0f},
    {3.480f,   5.0f},
    {3.000f,   0.0f},
};

// ---- Table OCV (OCV_LCO) ----
static const float OCV_LCO[9][2] BATT_PROGMEM = {
    {4.200f, 100.0f},
    {4.100f,  95.0f},
    {3.950f,  85.0f},
    {3.880f,  70.0f},
    {3.820f,  50.0f},
    {3.750f,  30.0f},
    {3.650f,  15.0f},
    {3.450f,   5.0f},
    {3.000f,   0.0f},
};

    // TECH_LION (5) - Lithium Ion
static const TechParams TECH_PARAMS_LION BATT_PROGMEM = {
        {-0.800000f, 2.000000f, 3.000000f},
        3.0f, 0.005f, 0.3f, 0.8f, 0.5f, 2.0f, 1.02f, -0.0003f,
        4.10f, 4.20f, 3.00f, 4.20f, 7.0f, true,
        1800.0f, 0.009f, -3e-6f, // E_a_R, alpha_tau, d2Vocv_dT2
        {0.05f, 0.6f, 0.02f, 0.015f, 0.1f, 0.5f, 0.8f},  // detect
        {200.0f, 0.10f, 1e-6f, 1e-7f, 2e-6f, 0.005f, 3.0f, 0.5f, 100.0f, 0.1f,
         0.20f, 0.5f, {2.0f, 3.0f, 5.0f}, 15.0f, true,
         0.30f, 3, 15.0f, 0.020f, 30.0f, 6, 32,
         0.95f, 0.70f, 0.15f, 0.3f, 0.6f}  // kalman
};

    // TECH_LIPO (6) - Lithium Polymere
static const TechParams TECH_PARAMS_LIPO BATT_PROGMEM = {
        {-0.880000f, 2.080000f, 3.000000f},
        2.5f, 0.004f, 0.25f, 0.6f, 0.4f, 1.5f, 1.01f, -0.0002f,
        4.15f, 4.20f, 3.00f, 4.20f, 6.5f, true,
        1700.0f, 0.007f, -2e-6f, // E_a_R, alpha_tau, d2Vocv_dT2
        {0.05f, 0.6f, 0.02f, 0.015f, 0.1f, 0.5f, 0.8f},  // detect
        {200.0f, 0.10f, 1e-6f, 1e-7f, 2e-6f, 0.005f, 3.0f, 0.5f, 100.0f, 0.1f,
         0.20f, 0.5f, {2.0f, 3.0f, 5.0f}, 15.0f, true,
         0.30f, 3, 15.0f, 0.020f, 30.0f, 6, 32,
         0.95f, 0.70f, 0.15f, 0.3f, 0.6f}  // kalman
};

    // TECH_LMNO (8) - Lithium Manganese
    // CORRIGÉ: V_abs 4.30→4.20V (limite de structure spinelle Mn, >4.25V = perte O₂ et dissolution Mn)
static const TechParams TECH_PARAMS_LMNO BATT_PROGMEM = {
        {-0.600000f, 1.900000f, 3.000000f},
        3.5f, 0.005f, 0.3f, 0.9f, 0.5f, 2.0f, 1.02f, -0.0004f,
        4.15f, 4.20f, 3.00f, 4.20f, 7.0f, true,
        1800.0f, 0.009f, -3e-6f, // E_a_R, alpha_tau, d2Vocv_dT2
        {0.05f, 0.6f, 0.02f, 0.015f, 0.1f, 0.5f, 0.8f},  // detect
        {200.0f, 0.10f, 1e-6f, 1e-7f, 2e-6f, 0.005f, 3.0f, 0.5f, 100.0f, 0.1f,
         0.20f, 0.5f, {2.0f, 3.0f, 5.0f}, 15.0f, true,
         0.30f, 3, 15.0f, 0.020f, 30.0f, 6, 32,
         0.95f, 0.70f, 0.15f, 0.3f, 0.6f}  // kalman
};

    // TECH_NMC (9) - Nickel Manganese Cobalt
static const TechParams TECH_PARAMS_NMC BATT_PROGMEM = {
        {-0.800000f, 2.000000f, 3.000000f},
        3.2f, 0.005f, 0.32f, 0.85f, 0.55f, 2.2f, 1.02f, -0.00035f,
        4.10f, 4.20f, 3.00f, 4.20f, 7.0f, true,
        1850.0f, 0.009f, -3e-6f, // E_a_R, alpha_tau, d2Vocv_dT2
        {0.05f, 0.6f, 0.02f, 0.015f, 0.1f, 0.5f, 0.8f},  // detect
        {200.0f, 0.10f, 1e-6f, 1e-7f, 2e-6f, 0.005f, 3.0f, 0.5f, 100.0f, 0.1f,
         0.20f, 0.5f, {2.0f, 3.0f, 5.0f}, 15.0f, true,
         0.30f, 3, 15.0f, 0.020f, 30.0f, 6, 32,
         0.95f, 0.70f, 0.15f, 0.3f, 0.6f}  // kalman
};

    // TECH_NCA (10) - Nickel Cobalt Aluminium
static const TechParams TECH_PARAMS_NCA BATT_PROGMEM = {
        {-0.800000f, 2.000000f, 3.000000f},
        3.0f, 0.005f, 0.3f, 0.8f, 0.5f, 2.0f, 1.02f, -0.0003f,
        4.10f, 4.20f, 3.00f, 4.20f, 7.0f, true,
        1800.0f, 0.009f, -3e-6f, // E_a_R, alpha_tau, d2Vocv_dT2
        {0.05f, 0.6f, 0.02f, 0.015f, 0.1f, 0.5f, 0.8f},  // detect
        {200.0f, 0.10f, 1e-6f, 1e-7f, 2e-6f, 0.005f, 3.0f, 0.5f, 100.0f, 0.1f,
         0.20f, 0.5f, {2.0f, 3.0f, 5.0f}, 15.0f, true,
         0.30f, 3, 15.0f, 0.020f, 30.0f, 6, 32,
         0.95f, 0.70f, 0.15f, 0.3f, 0.6f}  // kalman
};

    // TECH_LCO (15) - Li-Cobalt (LiCoO2) - legacy smartphones/tablets
static const TechParams TECH_PARAMS_LCO BATT_PROGMEM = {
        {-0.800000f, 2.000000f, 3.000000f},
        4.0f, 0.004f, 0.3f, 0.8f, 0.5f, 2.0f, 1.02f, -0.0003f,
        4.10f, 4.20f, 3.00f, 4.20f, 7.0f, true,
        1800.0f, 0.009f, -3e-6f, // E_a_R, alpha_tau, d2Vocv_dT2
        {0.05f, 0.6f, 0.02f, 0.015f, 0.1f, 0.5f, 0.8f},  // detect
        {200.0f, 0.10f, 1e-6f, 1e-7f, 2e-6f, 0.005f, 3.0f, 0.5f, 100.0f, 0.1f,
         0.20f, 0.5f, {2.0f, 3.0f, 5.0f}, 15.0f, true,
         0.30f, 3, 15.0f, 0.020f, 30.0f, 6, 32,
         0.95f, 0.70f, 0.15f, 0.3f, 0.6f}  // kalman
};


// ============================================================
// COMPORTEMENT SPÉCIFIQUE — LITHIUM-ION (LION / LIPO / LMNO / NMC / NCA / LCO) — v2.4.0
// ============================================================
// Six technologies partagent ce fichier : leurs tables OCV diffèrent (d'où le
// paramètre `BatteryTech t`), mais leur comportement est le même.
// Formules IDENTIQUES à la v2.3.0 — seule la domiciliation change.
// ============================================================

/** @brief Tension nominale par cellule (V) — 3,6 (NMC/NCA) ou 3,7 (LiPo/LMNO/LCO). */
inline float tech_LiIon_nominalVoltagePerCell(BatteryTech t) {
    switch (t) {
        case TECH_LION:
        case TECH_NMC:
        case TECH_NCA: return 3.6f;
        default:       return 3.7f;   // LIPO, LMNO, LCO
    }
}

/** @brief L'OCV est-il exploitable comme ancre de SoC ? (lithium : oui) */
inline bool tech_LiIon_ocvReliable() { return true; }

/** @brief Courant de référence Peukert (A) — lithium : C/1. */
inline float tech_LiIon_peukertIref(float c_nominal) { return c_nominal; }

/** @brief OCV (V/cell) -> SoC % — table 9 points de la variante. */
inline float tech_LiIon_ocvToSoc(BatteryTech t, float V_cell, const TechParams&) {
    switch (t) {
        case TECH_LION: return ocvTableInterp(OCV_LION, 9, V_cell);
        case TECH_LIPO: return ocvTableInterp(OCV_LIPO, 9, V_cell);
        case TECH_LMNO: return ocvTableInterp(OCV_LMNO, 9, V_cell);
        case TECH_NMC:  return ocvTableInterp(OCV_NMC,  9, V_cell);
        case TECH_NCA:  return ocvTableInterp(OCV_NCA,  9, V_cell);
        default:        return ocvTableInterp(OCV_LCO,  9, V_cell);
    }
}

/** @brief SoC % -> OCV (V/cell) — table 9 points de la variante. */
inline float tech_LiIon_socToOcv(BatteryTech t, float soc, const TechParams&) {
    switch (t) {
        case TECH_LION: return ocvTableInterpInverse(OCV_LION, 9, soc);
        case TECH_LIPO: return ocvTableInterpInverse(OCV_LIPO, 9, soc);
        case TECH_LMNO: return ocvTableInterpInverse(OCV_LMNO, 9, soc);
        case TECH_NMC:  return ocvTableInterpInverse(OCV_NMC,  9, soc);
        case TECH_NCA:  return ocvTableInterpInverse(OCV_NCA,  9, soc);
        default:        return ocvTableInterpInverse(OCV_LCO,  9, soc);
    }
}

/** @brief Signature d'auto-détection : lithium = tension haute (>= 3,8 V/cell). */
inline bool tech_LiIon_autoDetectMatch(float V_cell) { return V_cell >= 3.8f; }

/**
 * @brief Choix de la variante lithium d'après la tension et le courant.
 * @return LMNO au-dessus de 4,25 V/cell ; LIPO si en charge (> 0,5 A) et
 *         table Li-ion > 90 % sous 4,15 V/cell ; LION sinon.
 */
inline BatteryTech tech_LiIon_autoDetectPick(float V_cell, float current) {
    if (V_cell > 4.25f) return TECH_LMNO;
    if (current > 0.5f) {
        float soc_est = ocvTableInterp(OCV_LION, 9, V_cell);
        if (soc_est > 90.0f && V_cell < 4.15f) return TECH_LIPO;
    }
    return TECH_LION;
}

// ============================================================
// LOT (c) — SÉCURITÉ, PHASES DE CHARGE ET VIEILLISSEMENT SEI — v2.6.0
// ============================================================
// Trois choses que la v2.4.0 ne savait PAS dire sur un lithium-ion :
//   1. à partir de quelle température le risque devient sérieux ;
//   2. dans quelle phase de charge on se trouve (CC ou CV) ;
//   3. à quelle vitesse la couche SEI pousse (vieillissement calendaire
//      dépendant du SoC, que le modèle ignorait : il ne connaît que T).
//
// ⚠️ Les constantes ci-dessous sont des ORDRES DE GRANDEUR de la littérature,
//    PAS des valeurs calées sur une installation. Elles servent à ORDONNER
//    (plus chaud / plus chargé = pire), pas à prédire une durée de vie.
// ============================================================

/**
 * @brief Risque d'emballement thermique [0 ; 1] à la température donnée.
 *
 * 0 en dessous de 45 °C, puis montée linéaire jusqu'à 1 à 80 °C.
 * Un lithium-ion ne s'emballe pas à 45 °C — mais la marge de sécurité, elle,
 * a déjà commencé à se réduire : c'est un indicateur de MARGE, pas d'incident.
 */
inline float tech_LiIon_thermalRunawayRisk(float temp_c) {
    if (!isfinite(temp_c)) return 1.0f;      // échec fermé : on ne minimise pas
    if (temp_c <= 45.0f) return 0.0f;
    if (temp_c >= 80.0f) return 1.0f;
    return (temp_c - 45.0f) / (80.0f - 45.0f);
}

/**
 * @brief Risque de dépôt de lithium (plating) en charge — famille Li-ion.
 *
 * Un lithium-ion chargé sous 0 °C dépose du lithium métallique sur l'anode :
 * le lithium ne s'insère plus, il se plaque — perte irréversible ET risque de
 * court-circuit. Critère retenu : CHARGE (I > 0) à température négative.
 *
 * ⚠️ Même critère que `tech_LiFePO4_platingRisk()` ; le **LTO** y échappe
 *    (`tech_LTO_platingRisk()` : seuil −30 °C).
 *
 * @param temp_c  Température (°C)
 * @param current Courant (A), > 0 en charge
 * @return true si la charge est dangereuse à cette température.
 */
inline bool tech_LiIon_platingRisk(float temp_c, float current) {
    return (current > 0.0f) && (temp_c < 0.0f);
}

/**
 * @brief Phase de charge d'un lithium-ion (charge CC-CV).
 *
 * @param V_cell        Tension par cellule (V)
 * @param current       Courant (A), > 0 en charge
 * @param v_abs_per_cell Tension d'absorption par cellule (V)
 * @param i_tail        Courant de queue (A) — en dessous, la charge est finie
 * @return 0 = pas en charge, 1 = CC (courant plein), 2 = CV (tension tenue,
 *         courant en queue de charge).
 */
inline uint8_t tech_LiIon_cccvPhase(float V_cell, float current,
                                    float v_abs_per_cell, float i_tail) {
    if (!(current > 0.0f)) return 0;
    if (V_cell < v_abs_per_cell) return 1;            // CC : la tension monte
    if (current <= i_tail) return 2;                  // CV : le courant s'effondre
    return 1;                                         // seuil atteint, courant encore plein
}

/**
 * @brief Vitesse RELATIVE de croissance de la couche SEI.
 *
 * La SEI (Solid Electrolyte Interphase) croît par réaction thermiquement
 * activée, et PLUS VITE quand la batterie est chargée (le potentiel de l'anode
 * s'éloigne de celui du lithium). Forme retenue :
 *
 *     f_T   = exp( −(Ea/R) · (1/T − 1/T25) )      Ea/R ≈ 5000 K (typique)
 *     f_SoC = 0,5 + SoC/100                        (×0,5 à vide, ×1,5 à 100 %)
 *     vitesse = f_T · f_SoC
 *
 * Normalisation : **1,00 à 25 °C et 50 % de SoC**.
 *
 * @param temp_c  Température (°C)
 * @param soc_pct SoC (%)
 * @return vitesse relative (sans dimension), ≥ 0.
 */
inline float tech_LiIon_seiRate(float temp_c, float soc_pct) {
    if (!isfinite(temp_c) || !isfinite(soc_pct)) return 1.0f;
    const float EA_OVER_R = 5000.0f;          // K — Ea ≈ 41,6 kJ/mol
    float T_abs  = temp_c + 273.15f;
    float T25    = 298.15f;
    if (T_abs < 150.0f) T_abs = 150.0f;       // garde : pas de division par ~0
    float f_T = expf(-EA_OVER_R * (1.0f / T_abs - 1.0f / T25));
    if (!isfinite(f_T)) return 1.0f;
    float s = constrain(soc_pct, 0.0f, 100.0f) / 100.0f;
    return f_T * (0.5f + s);
}

// ============================================================
// ÉTAPE LITHIUM — SOH PAR RÉSISTANCE (ESR) — v2.8.0
// ============================================================
// Le SOH n'était calculé QUE par la capacité (`capacity_current /
// capacity_new`). Or un lithium en fin de vie perd AUSSI — et parfois d'abord —
// sa résistance : l'ESR monte. Un SOH « capacité seule » peut donc rester à
// 90 % sur une batterie qui ne tient plus la puissance.
// ============================================================

/**
 * @brief État de santé (%) déduit de la croissance de l'ESR.
 *
 * Critère de fin de vie retenu : **ESR doublée** (facteur 2) — c'est la limite
 * d'usage communément admise pour un lithium-ion. D'où une décroissance
 * LINÉAIRE de 100 % (ESR d'origine) à 0 % (ESR doublée) :
 *
 *     SOH_ESR = 100 · (2 − facteur)     borné [0 ; 100]
 *
 * @param esrFactor ESR actuelle / ESR d'origine (1,0 = neuve)
 * @return 100 à 1,0 ; 50 à 1,5 ; 0 à 2,0 et au-delà. 100 si l'entrée est
 *         invalide (on ne condamne pas une batterie sur une mesure absente).
 */
inline float tech_LiIon_sohFromEsr(float esrFactor) {
    if (!isfinite(esrFactor) || esrFactor <= 1.0f) return 100.0f;
    float soh = 100.0f * (2.0f - esrFactor);
    if (soh < 0.0f) soh = 0.0f;
    return soh;
}
