// ============================================================
// tech/Pb.h — Technologies au PLOMB (FLOODED, AGM, GEL, PbC)
// ============================================================
// Généré par fractionnement de BatteryModels.h v1.6.11 (cf. FORK.md).
// Les coefficients sont IDENTIQUES à l'amont — aucune valeur modifiée.
// ============================================================

#pragma once
#include "../BatteryModelsCore.h"

    // TECH_FLOODED (1) - Plomb inonde (forte dependance SoC)
    // CORRIGÉ: V_float 2.30→2.37V (norme IEC 61427, permet charge complète)
static const TechParams TECH_PARAMS_FLOODED BATT_PROGMEM = {
        {0.017143f, 0.109657f, 1.981743f},
        15.0f, 0.015f, 0.5f, 4.0f, 2.0f, 4.0f, 1.40f, -0.0037f,
        2.37f, 2.45f, 1.75f, 2.50f, 18.0f, true,
        3500.0f, 0.04f, -8e-6f, // E_a_R, alpha_tau, d2Vocv_dT2
        {0.05f, 0.6f, 0.02f, 0.015f, 0.1f, 1.0f, 0.8f},  // detect
        {600.0f, 0.10f, 1e-6f, 1e-7f, 2e-6f, 0.030f, 6.0f, 0.5f, 100.0f, 0.1f,
         0.20f, 0.5f, {3.0f, 5.0f, 8.0f}, 15.0f, true,
         0.30f, 3, 15.0f, 0.030f, 30.0f, 6, 32,
         0.95f, 0.70f, 0.15f, 0.3f, 0.6f}  // kalman
};

    // TECH_AGM (2) - Plomb AGM
static const TechParams TECH_PARAMS_AGM BATT_PROGMEM = {
        {-0.001143f, 0.147943f, 1.984657f},
        8.0f, 0.008f, 0.5f, 2.0f, 1.0f, 2.5f, 1.10f, -0.0040f,
        2.30f, 2.45f, 1.80f, 2.45f, 15.0f, true,
        3200.0f, 0.03f, -7e-6f, // E_a_R, alpha_tau, d2Vocv_dT2
        {0.05f, 0.6f, 0.02f, 0.015f, 0.1f, 1.0f, 0.8f},  // detect
        {500.0f, 0.10f, 1e-6f, 1e-7f, 2e-6f, 0.025f, 5.0f, 0.5f, 100.0f, 0.1f,
         0.20f, 0.5f, {3.0f, 5.0f, 8.0f}, 15.0f, true,
         0.30f, 3, 15.0f, 0.030f, 30.0f, 6, 32,
         0.95f, 0.70f, 0.15f, 0.3f, 0.6f}  // kalman
};

    // TECH_GEL (3) - Plomb Gel
    // CORRIGÉ: V_float 2.30→2.37V (GEL strict sur voltage pour éviter migration électrolyte)
static const TechParams TECH_PARAMS_GEL BATT_PROGMEM = {
        {-0.038857f, 0.198857f, 1.986743f},
        12.0f, 0.012f, 0.6f, 3.0f, 1.5f, 3.0f, 1.20f, -0.0040f,
        2.37f, 2.43f, 1.80f, 2.45f, 16.0f, true,
        3300.0f, 0.035f, -7e-6f, // E_a_R, alpha_tau, d2Vocv_dT2
        {0.05f, 0.6f, 0.02f, 0.015f, 0.1f, 1.0f, 0.8f},  // detect
        {500.0f, 0.10f, 1e-6f, 1e-7f, 2e-6f, 0.025f, 5.0f, 0.5f, 100.0f, 0.1f,
         0.20f, 0.5f, {3.0f, 5.0f, 8.0f}, 15.0f, true,
         0.30f, 3, 15.0f, 0.030f, 30.0f, 6, 32,
         0.95f, 0.70f, 0.15f, 0.3f, 0.6f}  // kalman
};

    // TECH_PBC (18) - Plomb-Carbone (PbC) - stop-start auto
static const TechParams TECH_PARAMS_PBC BATT_PROGMEM = {
        {-0.005000f, 0.140000f, 1.975000f},
        8.0f, 0.012f, 0.5f, 2.0f, 1.0f, 3.0f, 1.20f, -0.0037f,
        2.37f, 2.45f, 1.75f, 2.50f, 15.0f, true,
        3400.0f, 0.035f, -7e-6f, // E_a_R, alpha_tau, d2Vocv_dT2
        {0.05f, 0.6f, 0.02f, 0.015f, 0.1f, 1.0f, 0.8f},  // detect
        {600.0f, 0.10f, 1e-6f, 1e-7f, 2e-6f, 0.030f, 6.0f, 0.5f, 100.0f, 0.1f,
         0.20f, 0.5f, {3.0f, 5.0f, 8.0f}, 15.0f, true,
         0.30f, 3, 15.0f, 0.030f, 30.0f, 6, 32,
         0.95f, 0.70f, 0.15f, 0.3f, 0.6f}  // kalman
};


// ============================================================
// COMPORTEMENT SPÉCIFIQUE — PLOMB (FLOODED / AGM / GEL / PBC) — v2.4.0
// ============================================================
// Ce que la technologie fait de SPÉCIFIQUE. Le modèle COMMUN (Thévenin,
// thermique, hystérésis, gazage, Peukert, détection d'état) reste dans
// BatteryModelPhy.h ; ici ne vivent que les fonctions qui dépendent de la
// technologie. Formules IDENTIQUES à la v2.3.0 — seule la domiciliation change.
// ============================================================

/** @brief Tension nominale par cellule (V) — plomb : 2,0 V. */
inline float tech_Pb_nominalVoltagePerCell() { return 2.0f; }

/** @brief L'OCV est-il exploitable comme ancre de SoC ? (plomb : oui) */
inline bool tech_Pb_ocvReliable() { return true; }

/**
 * @brief Courant de référence Peukert (A) — plomb : C/20.
 *
 * La loi de Peukert n'est définie qu'à régime établi ; sur le plomb, la
 * capacité nominale est donnée à C/20 (pas à C/1 comme les lithiums).
 */
inline float tech_Pb_peukertIref(float c_nominal) { return c_nominal / 20.0f; }

/** @brief OCV (V/cell) -> SoC % — polynôme quadratique du plomb. */
inline float tech_Pb_ocvToSoc(float V_cell, const TechParams& tp) {
    return ocvSocFromPoly(tp.ocv, V_cell);
}

/** @brief SoC % -> OCV (V/cell) — polynôme quadratique du plomb. */
inline float tech_Pb_socToOcv(float soc, const TechParams& tp) {
    return ocvFromSocPoly(tp.ocv, soc);
}

/** @brief Signature d'auto-détection : plage de tension du plomb (V/cell). */
inline bool tech_Pb_autoDetectMatch(float V_cell) {
    return (V_cell >= 1.7f && V_cell <= 2.6f);
}

/**
 * @brief Choix de la variante de plomb d'après la résistance interne.
 * @param r_int_mOhm R interne saisie (mΩ/cell), 0 = inconnue
 * @return AGM si R < 10 mΩ/cell, GEL si R > 12, FLOODED sinon
 */
inline BatteryTech tech_Pb_autoDetectPick(float r_int_mOhm) {
    if (r_int_mOhm > 0.0f) {
        if (r_int_mOhm < 10.0f) return TECH_AGM;
        if (r_int_mOhm > 12.0f) return TECH_GEL;
    }
    return TECH_FLOODED;
}

// ============================================================
// LOT (b) — GAZAGE ET HYSTÉRÉSIE DU PLOMB — v2.5.0
// ============================================================
// Ce que la v2.4.0 ne faisait PAS : le gazage n'était qu'un couple de
// paramètres (`setGassing(v_gas_per_cell, k_gas)`) appliqué en soustrayant une
// surtension de la tension terminale. Il manquait la loi qui relie le gazage au
// COURANT — celle qui dit combien d'Ah entrés partent en gaz plutôt qu'en
// charge.
//
// LOI (forme PVsyst) :
//     V_gas(T) = V_gas25 + tempco · (T − 25)          V/cell
//     I_gas    = I_ref · exp( Δ · (V_cell − V_gas(T)) )   A
//     η_chg    = min( η_base , 1 − I_gas / I )        borné [0 ; η_base]
//
// Constantes normalisées plomb (pas régressées ici) :
//     V_gas25 = 2,35 V/cell   seuil de dégagement (IEC 61427 / BU-403)
//     Δ       = 11,7 V⁻¹      pente exponentielle (PVsyst)
//     I_ref   = 0,45 A        courant de dégagement au seuil (calé sur un bilan
//                             d'énergie réel : 87,90 Ah entrés / 57,10 Ah
//                             sortis => η aller-retour 0,650 ; 0,45 A redonne
//                             0,6509, soit 0,2 % d'erreur)
//     tempco  = −0,005 V/°C/cell  le seuil BAISSE quand T monte
//                             (⚠️ ce n'est PAS la compensation de charge
//                             −3 mV/°C/cell, qui est une règle de chargeur)
//
// ⚠️ Ces constantes sont des VALEURS TYPIQUES : `I_ref` est le seul paramètre
//    calé, et il l'a été sur une installation. À recalibrer par bilan
//    d'énergie sur une autre batterie.
// ============================================================

/** @brief Seuil de dégagement gazeux (V/cell) à la température donnée. */
inline float tech_Pb_gassingThreshold(float temp_c,
                                      float v_gas25 = 2.35f,
                                      float tempco = -0.005f) {
    return v_gas25 + tempco * (temp_c - 25.0f);
}

/**
 * @brief Courant de dégagement gazeux (A) à la tension et température données.
 *
 * @param V_cell   Tension PAR CELLULE (V)
 * @param temp_c   Température (°C)
 * @param i_ref    Courant de dégagement au seuil (A) — 0,45 A calé
 * @param delta    Pente exponentielle (V⁻¹) — 11,7 PVsyst
 * @param v_gas25  Seuil à 25 °C (V/cell) — 2,35 V/cell
 * @param tempco   Dérive du seuil (V/°C/cell) — −0,005
 * @return I_gas ≥ 0 en A ; +INFINITY si `expf` déborde (tension très au-dessus
 *         du seuil, ou nombre de cellules incohérent). L'appelant doit traiter
 *         l'infini comme « tout le courant part en gaz » (η = 0), jamais comme
 *         « pas de gazage » : c'est un échec FERMÉ.
 */
inline float tech_Pb_gasCurrent(float V_cell, float temp_c,
                                float i_ref = 0.45f, float delta = 11.7f,
                                float v_gas25 = 2.35f, float tempco = -0.005f) {
    float v_gas = tech_Pb_gassingThreshold(temp_c, v_gas25, tempco);
    float ig = i_ref * expf(delta * (V_cell - v_gas));
    if (!isfinite(ig)) return INFINITY;
    return (ig < 0.0f) ? 0.0f : ig;
}

/**
 * @brief Rendement faradique de CHARGE corrigé du gazage.
 *
 * @param I         Courant de charge (A), > 0
 * @param V_cell    Tension par cellule (V)
 * @param temp_c    Température (°C)
 * @param eta_base  Rendement plafond sans gazage (plomb : 0,80–0,90)
 * @param i_ref, delta, v_gas25, tempco  Paramètres du gazage (défauts = plomb)
 * @return η ∈ [0 ; eta_base]. Décharge ou I ≤ 0 : `eta_base` inchangé.
 *
 * ⚠️ ÉCHEC FERMÉ : un I_gas non fini (débordement) renvoie 0 — tout le courant
 *    part en gaz. Renvoyer `eta_base` réactiverait le sur-comptage de charge
 *    que cette loi existe pour supprimer.
 */
inline float tech_Pb_chargeEfficiency(float I, float V_cell, float temp_c,
                                      float eta_base,
                                      float i_ref = 0.45f, float delta = 11.7f,
                                      float v_gas25 = 2.35f, float tempco = -0.005f) {
    if (!(I > 0.0f)) return eta_base;
    float ig = tech_Pb_gasCurrent(V_cell, temp_c, i_ref, delta, v_gas25, tempco);
    if (!isfinite(ig)) return 0.0f;          // échec fermé
    float eta = 1.0f - ig / I;
    if (!isfinite(eta)) return 0.0f;
    if (eta > eta_base) eta = eta_base;      // le gazage ne peut que RÉDUIRE
    if (eta < 0.0f) eta = 0.0f;
    return eta;
}

// ------------------------------------------------------------
// HYSTÉRÉSIE — réglage recommandé pour le plomb
// ------------------------------------------------------------
// `BatteryModelPhy::setHysteresis(h_max, gamma)` implémente une hystérésis à
// UN état. Les valeurs ci-dessous sont celles qui étaient documentées dans le
// modèle : elles manquaient d'accesseur, donc chaque projet les recopiait.

/** @brief Amplitude d'hystérésis recommandée (V/cell) — plomb : 0,2 V/cell. */
inline float tech_Pb_hysteresisMaxPerCell() { return 0.2f; }

/** @brief Constante de temps d'hystérésis recommandée (1/s) — bascule en ~10 min. */
inline float tech_Pb_hysteresisGammaPerS() { return 1.0f / 300.0f; }

// ============================================================
// ÉTAPE PLOMB-2 — CHARGE 3 PHASES, PSoC, CORROSION — v2.7.0
// ============================================================
// Trois mécanismes du plomb qui n'étaient que DÉTECTÉS (ou pas du tout) :
//   1. la charge d'un plomb a TROIS phases (BULK -> ABSORPTION -> FLOAT) ; le
//      modèle savait reconnaître l'état courant (`detectChargeState`), pas dire
//      à quelle phase de CHARGE il correspond ni ce qu'elle implique ;
//   2. le PSoC (Partial State of Charge) — rester sous 80 % de SoC — est le
//      mode de vieillissement le plus destructeur du plomb ;
//   3. la corrosion de la grille, thermiquement activée (Q10 = 2).
// ============================================================

/** Phases de charge d'un plomb (retour de `tech_Pb_chargeStage`). */
enum PbChargeStage : uint8_t {
    PB_STAGE_IDLE       = 0,   // repos ou décharge
    PB_STAGE_BULK       = 1,   // courant plein, tension encore sous l'absorption
    PB_STAGE_ABSORPTION = 2,   // tension d'absorption tenue, courant qui décroît
    PB_STAGE_FLOAT      = 3    // tension de floating, courant résiduel faible
};

/**
 * @brief Phase de charge d'un plomb, d'après tension et courant.
 *
 * @param V_cell          Tension par cellule (V)
 * @param I               Courant (A), > 0 en charge
 * @param v_float_per_cell Tension de floating (V/cell) — ex. 2,30
 * @param v_abs_per_cell   Tension d'absorption (V/cell) — ex. 2,45
 * @param i_float_max      Courant de floating maximal (A) — au-delà, ce n'est
 *                         pas encore du floating (la batterie accepte du courant)
 * @return PbChargeStage
 *
 * ⚠️ L'ordre des tests est significatif : FLOAT est testé AVANT ABSORPTION,
 *    parce qu'une batterie en floating est à une tension PROCHE de l'absorption
 *    avec un courant faible. C'est le même piège que `detectChargeState()`
 *    (v1.3.0) où `near_float` devait précéder `in_rest`.
 */
inline uint8_t tech_Pb_chargeStage(float V_cell, float I,
                                   float v_float_per_cell, float v_abs_per_cell,
                                   float i_float_max) {
    const float TOL = 0.02f;                 // V/cell — bande de tolérance
    if (!(I > 0.0f)) return PB_STAGE_IDLE;   // repos ou décharge

    const bool near_abs = (V_cell >= v_abs_per_cell - TOL);

    // FLOAT d'abord : tension de floating tenue, SOUS l'absorption, ET courant
    // résiduel faible. ⚠️ La borne haute est essentielle : à 2,45 V (absorption)
    // avec un courant faible, la condition « ≥ v_float » seule classait FLOAT à
    // tort — c'est la tension qui départage, pas le courant.
    const bool near_float = (V_cell >= v_float_per_cell - TOL) && !near_abs;
    if (near_float && I <= i_float_max) return PB_STAGE_FLOAT;

    // ABSORPTION : tension d'absorption atteinte, courant encore significatif.
    if (near_abs) return PB_STAGE_ABSORPTION;

    // Sinon : BULK (le courant fait monter la tension).
    return PB_STAGE_BULK;
}

/**
 * @brief Facteur de pénalité PSoC (Partial State of Charge).
 *
 * Même loi que `BatteryLifePredictor::getSulfatationFactor()` (une seule
 * implémentation de la règle) :
 *     pénalité  = 1 + (heures sous 80 % / 24) × 0,30
 *     bonus éq. = max(0,5 ; 1 − (30 / max(jours depuis égalisation ; 1)) × 0,30)
 *     facteur   = pénalité × bonus
 *
 * @param hours_in_psoc   Heures cumulées sous 80 % de SoC
 * @param hours_since_eq  Heures depuis la dernière égalisation
 * @return facteur ≥ 0,5 ; 1,0 = batterie récemment égalisée et peu en PSoC.
 */
inline float tech_Pb_psocFactor(float hours_in_psoc, float hours_since_eq) {
    if (!isfinite(hours_in_psoc) || hours_in_psoc < 0.0f) hours_in_psoc = 0.0f;
    if (!isfinite(hours_since_eq) || hours_since_eq < 0.0f) hours_since_eq = 0.0f;
    float psoc_penalty = 1.0f + (hours_in_psoc / 24.0f) * 0.30f;
    float jours = hours_since_eq / 24.0f;
    if (jours < 1.0f) jours = 1.0f;
    float eq_bonus = 1.0f - (30.0f / jours) * 0.30f;
    if (eq_bonus < 0.5f) eq_bonus = 0.5f;
    return psoc_penalty * eq_bonus;
}

/**
 * @brief Vitesse RELATIVE de corrosion de la grille (1,0 à 25 °C).
 *
 * La corrosion est une réaction thermiquement activée : ×2 par +10 °C
 * (Q10 = 2). Le facteur est RELATIF — il ordonne (plus chaud = pire), il ne
 * prédit pas une durée de vie : il n'y a pas de taux absolu calé ici.
 *
 * @param temp_c Température (°C)
 * @return vitesse relative ≥ 0 (1,0 à 25 °C).
 */
inline float tech_Pb_corrosionRate(float temp_c) {
    if (!isfinite(temp_c)) return 1.0f;
    float r = powf(2.0f, (temp_c - 25.0f) / 10.0f);
    if (!isfinite(r) || r < 0.0f) return 1.0f;
    return r;
}
