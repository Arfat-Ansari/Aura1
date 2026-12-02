/*
 * balance_validator.h - AURA 1 Center-of-Gravity Physics & Power-Path Validation
 * Arfat Ansari | Dec 2026
 *
 * Performs continuous physical stability modeling and AO3401A switchover checks:
 * - Real-time 3-DOF projected head + visor Center-of-Gravity (CoG) calculation
 * - Evaluates overturning lever arm against both base (52mm) and Demo Stand Collar (64mm)
 * - Estimates continuous MG90S tilt servo gravitational load (N*mm)
 * - Aggregates USB-C <-> 18650 AO3401A power-path switchover voltage sag telemetry
 */

#ifndef AURA_BALANCE_VALIDATOR_H
#define AURA_BALANCE_VALIDATOR_H

#include <Arduino.h>
#include <math.h>

// Measured CAD assembly masses & support radii (grams / millimeters)
static const float AURA_HEAD_MASS_G         = 130.0f;  // Skull + visor + dual IPS + mics
static const float AURA_BASE_MASS_G         = 245.0f;  // Chassis + 18650 cell + demo stand collar
static const float AURA_HEAD_COM_HEIGHT_MM  = 21.5f;   // CoM above spherical 608ZZ pivot
static const float AURA_HEAD_COM_FWD_MM     = -6.0f;   // Forward visor/display bias (Y axis)
static const float AURA_BASE_RADIUS_MM      = 52.0f;   // Standalone base radius
static const float AURA_COLLAR_RADIUS_MM    = 64.0f;   // Weighted exhibition Demo Stand Collar
static const float AURA_GRAVITY_MM_S2       = 9806.65f;
static const float AURA_MAX_SAFE_TORQUE_NMM = 110.0f;  // ~1.12 kg*cm continuous dual-pushrod cap

struct BalanceSnapshot {
    float    cogXMm;
    float    cogYMm;
    float    cogRadialMm;
    float    tiltTorqueNmm;
    float    staticMarginBase;
    float    staticMarginCollar;
    bool     dynamicOverload;
    bool     powerPathHealthy;
    uint32_t switchoverCount;
    float    maxSwitchoverSagMv;
    bool     isBalanced;
};

class AuraBalanceValidator {
private:
    BalanceSnapshot snap;
    bool            demoCollarDocked;
    uint32_t        lastLogMs;

public:
    AuraBalanceValidator() : demoCollarDocked(true), lastLogMs(0) {
        memset(&snap, 0, sizeof(snap));
        snap.staticMarginBase   = 10.0f;
        snap.staticMarginCollar = 12.0f;
        snap.powerPathHealthy   = true;
        snap.isBalanced         = true;
    }

    void init(bool withDemoCollar = true) {
        demoCollarDocked = withDemoCollar;
        lastLogMs = millis();
        Serial.printf("[AURA BAL] Physics Validator online | Support R=%.1fmm | Head=%.0fg Base=%.0fg\n",
                      demoCollarDocked ? AURA_COLLAR_RADIUS_MM : AURA_BASE_RADIUS_MM,
                      AURA_HEAD_MASS_G, AURA_BASE_MASS_G);
    }

    void setDemoCollarDocked(bool docked) {
        demoCollarDocked = docked;
    }

    // Update CoG projection & power-path validation at 50Hz
    void update(float panDeg, float pitchDeg, float rollDeg,
                uint32_t switchoverCount, float maxSagMv, bool pathHealthy,
                uint32_t now) {
        const float deg2rad = 0.0174532925f;
        float panR   = panDeg   * deg2rad;
        float pitchR = pitchDeg * deg2rad;
        float rollR  = rollDeg  * deg2rad;

        // Local rotated head CoM offset in neck coordinates
        float localX = AURA_HEAD_COM_HEIGHT_MM * sinf(rollR);
        float localY = AURA_HEAD_COM_FWD_MM * cosf(pitchR) - AURA_HEAD_COM_HEIGHT_MM * sinf(pitchR);

        // Rotate horizontal lever into torso frame using head pan angle
        float headWorldX = localX * cosf(panR) - localY * sinf(panR);
        float headWorldY = localX * sinf(panR) + localY * cosf(panR);

        // System total CoG horizontal eccentricity (weighted by total mass)
        float totalMassG = AURA_HEAD_MASS_G + AURA_BASE_MASS_G;
        snap.cogXMm = (headWorldX * AURA_HEAD_MASS_G) / totalMassG;
        snap.cogYMm = (headWorldY * AURA_HEAD_MASS_G) / totalMassG;
        snap.cogRadialMm = sqrtf(snap.cogXMm * snap.cogXMm + snap.cogYMm * snap.cogYMm);

        // Overturning gravitational torque acting on tilt servo pushrod assembly (mN*m == N*mm)
        float headLeverMm = sqrtf(localX * localX + localY * localY);
        snap.tiltTorqueNmm = (AURA_HEAD_MASS_G * 0.001f) * 9.80665f * headLeverMm;

        float safeR = fmaxf(snap.cogRadialMm, 0.25f);
        snap.staticMarginBase   = AURA_BASE_RADIUS_MM / safeR;
        snap.staticMarginCollar = AURA_COLLAR_RADIUS_MM / safeR;

        snap.dynamicOverload     = (snap.tiltTorqueNmm > AURA_MAX_SAFE_TORQUE_NMM);
        snap.powerPathHealthy    = pathHealthy;
        snap.switchoverCount     = switchoverCount;
        snap.maxSwitchoverSagMv  = maxSagMv;

        float activeMargin = demoCollarDocked ? snap.staticMarginCollar : snap.staticMarginBase;
        snap.isBalanced = (activeMargin >= 3.0f) && !snap.dynamicOverload && snap.powerPathHealthy;

        if (!snap.isBalanced && (now - lastLogMs >= 2000)) {
            lastLogMs = now;
            Serial.printf("[AURA BAL WARN] r=%.2fmm | margin=%.2fx | torque=%.1fNmm | sag=%.0fmV\n",
                          snap.cogRadialMm, activeMargin, snap.tiltTorqueNmm, snap.maxSwitchoverSagMv);
        }
    }

    float getRecommendedTiltScale() const {
        if (!snap.powerPathHealthy || snap.dynamicOverload) {
            return 0.72f;
        }
        float activeMargin = demoCollarDocked ? snap.staticMarginCollar : snap.staticMarginBase;
        if (activeMargin < 4.0f) {
            return 0.85f;
        }
        return 1.0f;
    }

    String buildBalanceJson() const {
        String json = "{";
        json += "\"cog_x_mm\":" + String(snap.cogXMm, 2) + ",";
        json += "\"cog_y_mm\":" + String(snap.cogYMm, 2) + ",";
        json += "\"cog_r_mm\":" + String(snap.cogRadialMm, 2) + ",";
        json += "\"tilt_torque_nmm\":" + String(snap.tiltTorqueNmm, 1) + ",";
        json += "\"margin_base\":" + String(snap.staticMarginBase, 2) + ",";
        json += "\"margin_collar\":" + String(snap.staticMarginCollar, 2) + ",";
        json += "\"switchovers\":" + String(snap.switchoverCount) + ",";
        json += "\"max_sag_mv\":" + String(snap.maxSwitchoverSagMv, 0) + ",";
        json += "\"power_path_ok\":" + String(snap.powerPathHealthy ? "true" : "false") + ",";
        json += "\"balanced\":" + String(snap.isBalanced ? "true" : "false");
        json += "}";
        return json;
    }

    const BalanceSnapshot& getSnapshot() const { return snap; }
    bool  isBalanced() const { return snap.isBalanced; }
    float getStaticMarginCollar() const { return snap.staticMarginCollar; }
};

#endif // AURA_BALANCE_VALIDATOR_H
