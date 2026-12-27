# Identification en ligne — AFFRLS et EKF d'état

**Versions** : v1.6.6 (durci v1.6.8 / v1.6.9)  
**Fichiers** : `src/RlsIdentifier.h` (AFFRLS) · `src/SocEkf.h` (EKF d'état)

---

## Pourquoi identifier ?

Le modèle Thévenin a besoin de paramètres **inconnus à froid** : `R0`, `R1`, `τ1`.
Plutôt que de les fixer une fois pour toutes, la bibliothèque les **estime en
ligne** à partir des mesures `(V_t, I)`, puis injecte le résultat dans l'EKF d'état
et dans la correction OCV.

---

## 1. AFFRLS — `RlsIdentifier`

**Moindres carrés récursifs à facteur d'oubli adaptatif** (AFFRLS) sur un
régresseur ARX. Il identifie `R0`, `R1`, `τ1`.

### Modèle ARX (`y = V_terminal − OCV`)

```
y(k) = a1·y(k−1) + R0·I(k) + (b1 − a1·R0)·I(k−1)
θ = [ θ0 , θ1 , θ2 ] = [ a1 , R0 , b1 − a1·R0 ]
φ = [ y(k−1) , I(k) , I(k−1) ]
```

### Mise à jour RLS (facteur d'oubli λ)

```
K = P·φ / (λ + φᵀ·P·φ)
e = y − φᵀ·θ
θ ← θ + K·e
P ← (P − K·φᵀ·P) / λ
```

### Facteur d'oubli **adaptatif**

```
λ = λ_min + (λ_max − λ_min)·e^(−κ·|e|)     borné à [λ_min ; λ_max]
```
Erreur forte ⇒ `λ → λ_min` (adaptation rapide) ; erreur faible ⇒ `λ → λ_max` (lissage).

### Extraction des paramètres physiques

```
R1 = b1 / (1 − a1)          b1 = θ2 + a1·θ1
τ1 = −Δt / ln(a1)
```

### Bornes et gardes

```
R0 ∈ [0,05 ; 2,0] Ω    τ1 ∈ [2 ; 60] s    R1 ∈ [0 ; _r1Max]  (_r1Max = 0,5 Ω)
a1 ∈ [1e−6 ; 0,999999]    trace(P) ≤ 1e7  (au-delà : reset())
```

### Excitation (sinon gel)

Deux critères, pour capter aussi les **rampes lentes** (charge solaire ≈ 0,0018 A/s) :

```
court    : |I(k) − I(k−1)|  ≥ seuil_adaptatif   (clamp(6·jitter, _dIThr ; _dIThrMax))
long     : |I(k) − I(k−60)| ≥ seuil_fenêtre_longue
échelon  : |I(k) − I(k−1)|  ≥ _dIThrStep  ⇒ ouvre la fenêtre d'identification de τ
```

### API

| Méthode | Rôle |
|---|---|
| `begin()` / `update(Vt, I, ocv, dt)` | init / un pas (retourne `true` si mis à jour) |
| `setBounds(r0_min, r0_max, tau_min, tau_max)` | bornes R0, τ |
| `setR1Max(ohm)` | borne R1 (v1.6.8, défaut 0,5 Ω) |
| `setExcitationThreshold` / `setLongWindowThreshold` / `setAdaptiveMax` / `setStepThreshold` | seuils d'excitation |
| `getR0()` / `getR1()` / `getTau1()` | paramètres identifiés (bornés) |
| `getR1Raw()` | R1 **brute** (diagnostic, v1.6.9) |
| `isR0Saturated()` / `isR1Saturated()` / `isTauSaturated()` | paramètre en **butée** (v1.6.9) |
| `isValid()` | `false` dès qu'un paramètre est **en butée** (modèle inexploitable) |
| `getUpdates()` / `getLambda()` / `getR0Step()` | diagnostic |

> ⚠️ **Ne pas se contenter de `_updates ≥ 5`** (bug v1.6.8) : un paramètre
> **saturé** signifie que le modèle n'est pas identifié et ne doit pas être injecté
> dans l'EKF ni dans la correction OCV. `isValid()` le détecte.

---

## 2. EKF d'état — `SocEkf`

Filtre de Kalman étendu à état `x = [SoC, V1, V2]` (SoC en **fraction** 0-1),
observation `Vt = OCV(SoC) + I·R0 + V1 + V2`.

### Prédiction

```
SoC(k) = clamp( SoC(k−1) + (I·η·Δt/3600)/C_ref , 0 ; 1 )
V1(k)  = clamp( a1·V1(k−1) + R1·(1 − a1)·I , −5 ; 5 )
V2(k)  = clamp( a2·V2(k−1) + R2·(1 − a2)·I , −5 ; 5 )
P ← A·P·Aᵀ + Q          A = diag(1, a1, a2)
```

### Correction

```
V̂ = OCV(SoC) + I·R0 + V1 + V2
innovation = V_mesuré − V̂
H = [ ∂OCV/∂s , 1 , 1 ]     (dérivée numérique centrée)
S = H·P·Hᵀ + R_eff
K = P·Hᵀ / S
x ← clamp(x + K·innovation, …)
P ← (I − K·H)·P     puis symétrisation + garde (diagonale ≥ 0 sinon reset())
```

### Confiance

```
σ = √S , z = |innovation|/σ , confiance = 1/(1 + z) ∈ [0 ; 1]
```

### Réglages

- `setEfficiency(eta_chg, eta_dis)` (**v1.6.9**) : applique le **même η** que le
  compteur coulomb à `dSOC/dt` — sans cela, l'EKF intègre `I` brut alors que le
  compteur intègre `I·η` → divergence d'un facteur 1/η (1,9× à 5 A).
- `setVoltageCorrection(false)` : prédiction seule (l'EKF suit le coulomb), à
  utiliser tant que les paramètres Thévenin ne sont pas identifiés.
- Bruit de mesure effectif : `R_eff = R·r_scale`, amplifié si `|I| > 0,2 A`
  (R0 incertain sous charge ⇒ l'EKF fait davantage confiance au coulomb).

### API

`begin()` / `setInitialSoC()` / `setParams(r0,r1,tau1,r2,tau2)` /
`setCapacity()` / `setNoise()` / `setVoltageCorrection()` / `setEfficiency()` /
`update(model, vt, I, temp, dt)` / `getSoC()` / `getConfidence()`.
