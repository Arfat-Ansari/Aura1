/*
 * nvs_calibration.h - AURA 1 Persistent NVS Calibration & Profile Manager
 * Arfat Ansari | Nov 2026
 *
 * Implements wear-leveled Non-Volatile Storage (NVS) persistence on ESP32-S3:
 * - Stores 3-DOF mechanical servo zero-trims (pan, pitch, roll +/-15 deg)
 * - Dual user-selectable personality & booth profiles:
 *   * Profile 0 (Desk Quiet): balanced idle timers, gentle saccades, cyan halo
 *   * Profile 1 (Shenzhen Expo): exhibition high-alert tracking, rapid chimes
 * - CRC32 hardware checksum verification to protect against partial power-loss
 * - Debounced 1.2s dirty-flag commit strategy prevents flash wear on live trims
 * - Physical rear calibration button (GPIO 13): short press swaps profiles,
 *   long press (>2.5s) resets active profile to verified factory zero trims
 */

#ifndef AURA_NVS_CALIBRATION_H
#define AURA_NVS_CALIBRATION_H

#include <Arduino.h>
#include <Preferences.h>
#include <esp_rom_crc.h>
#include "pin_map.h"

// Free ESP32-S3 GPIO mounted behind rear service port bezel
#define PIN_CAL_PROFILE_BTN    AURA_PIN_CAL_PROFILE_BTN

#define AURA_CAL_MAGIC         0x41555241UL  // "AURA"
#define AURA_CAL_VERSION       2
#define NVS_COMMIT_DEBOUNCE_MS 1200

enum AuraCalibrationProfileId : uint8_t {
    PROFILE_DESK_QUIET    = 0,
    PROFILE_SHENZHEN_EXPO = 1,
    PROFILE_COUNT         = 2
};

struct AuraCalibrationData {
    uint32_t magic;
    uint16_t version;
    uint8_t  profileId;
    float    panTrimDeg;
    float    pitchTrimDeg;
    float    rollTrimDeg;
    uint8_t  haloR;
    uint8_t  haloG;
    uint8_t  haloB;
    float    touchSensitivity;
    uint16_t idleSleepDelaySec;
    float    motionSmoothness;
    uint32_t writeCount;
    uint32_t crc32;
};

class AuraNvsCalibration {
private:
    Preferences prefs;
    AuraCalibrationData currentData;
    uint8_t activeProfileSlot;
    bool dirtyPending;
    uint32_t lastDirtyMs;
    bool btnPrevPressed;
    uint32_t btnPressStartMs;
    bool longPressHandled;

    uint32_t computeChecksum(const AuraCalibrationData &d) const {
        // Compute CRC32 across all fields excluding trailing crc32 member
        return esp_rom_crc32_le(0, reinterpret_cast<const uint8_t *>(&d),
                                sizeof(AuraCalibrationData) - sizeof(uint32_t));
    }

    const char* getSlotNamespace(uint8_t slot) const {
        return (slot == PROFILE_SHENZHEN_EXPO) ? "aura_prof1" : "aura_prof0";
    }

    void populateDefaults(uint8_t slot, AuraCalibrationData &out) const {
        out.magic   = AURA_CAL_MAGIC;
        out.version = AURA_CAL_VERSION;
        out.profileId = slot;
        out.panTrimDeg   = 0.0f;
        out.pitchTrimDeg = 0.0f;
        out.rollTrimDeg  = 0.0f;
        out.writeCount   = 1;

        if (slot == PROFILE_SHENZHEN_EXPO) {
            out.haloR = 64;
            out.haloG = 235;
            out.haloB = 255;
            out.touchSensitivity  = 0.68f;
            out.idleSleepDelaySec = 600;
            out.motionSmoothness  = 0.18f;
        } else {
            out.haloR = 0;
            out.haloG = 217;
            out.haloB = 242;
            out.touchSensitivity  = 0.72f;
            out.idleSleepDelaySec = 300;
            out.motionSmoothness  = 0.12f;
        }
        out.crc32 = computeChecksum(out);
    }

    bool loadSlotFromFlash(uint8_t slot) {
        if (!prefs.begin(getSlotNamespace(slot), true)) {
            populateDefaults(slot, currentData);
            return false;
        }

        size_t storedLen = prefs.getBytesLength("blob");
        AuraCalibrationData loaded;
        bool valid = false;

        if (storedLen == sizeof(AuraCalibrationData)) {
            prefs.getBytes("blob", &loaded, sizeof(AuraCalibrationData));
            uint32_t expectedCrc = computeChecksum(loaded);
            if (loaded.magic == AURA_CAL_MAGIC &&
                loaded.version == AURA_CAL_VERSION &&
                loaded.crc32 == expectedCrc) {
                valid = true;
            }
        }
        prefs.end();

        if (valid) {
            currentData = loaded;
            return true;
        }

        populateDefaults(slot, currentData);
        saveNow();
        return false;
    }

public:
    AuraNvsCalibration() :
        activeProfileSlot(PROFILE_DESK_QUIET),
        dirtyPending(false),
        lastDirtyMs(0),
        btnPrevPressed(false),
        btnPressStartMs(0),
        longPressHandled(false) {
        populateDefaults(PROFILE_DESK_QUIET, currentData);
    }

    void init() {
        pinMode(PIN_CAL_PROFILE_BTN, INPUT_PULLUP);

        if (prefs.begin("aura_sys", true)) {
            activeProfileSlot = prefs.getUChar("slot", PROFILE_DESK_QUIET);
            prefs.end();
        }
        if (activeProfileSlot >= PROFILE_COUNT) {
            activeProfileSlot = PROFILE_DESK_QUIET;
        }

        bool loadedOk = loadSlotFromFlash(activeProfileSlot);
        Serial.printf("[AURA NVS] Loaded Profile %u (%s) | Pan: %.1f Pitch: %.1f Roll: %.1f | Writes: %lu\n",
                      activeProfileSlot,
                      loadedOk ? "CRC OK" : "Initialized Defaults",
                      currentData.panTrimDeg,
                      currentData.pitchTrimDeg,
                      currentData.rollTrimDeg,
                      (unsigned long)currentData.writeCount);
    }

    void setTrims(float panDeg, float pitchDeg, float rollDeg) {
        currentData.panTrimDeg   = constrain(panDeg, -15.0f, 15.0f);
        currentData.pitchTrimDeg = constrain(pitchDeg, -15.0f, 15.0f);
        currentData.rollTrimDeg  = constrain(rollDeg, -15.0f, 15.0f);
        markDirty();
    }

    void setHaloColor(uint8_t r, uint8_t g, uint8_t b) {
        currentData.haloR = r;
        currentData.haloG = g;
        currentData.haloB = b;
        markDirty();
    }

    void setTouchSensitivity(float thresholdRatio) {
        currentData.touchSensitivity = constrain(thresholdRatio, 0.50f, 0.90f);
        markDirty();
    }

    void markDirty() {
        dirtyPending = true;
        lastDirtyMs = millis();
    }

    bool saveNow() {
        currentData.magic   = AURA_CAL_MAGIC;
        currentData.version = AURA_CAL_VERSION;
        currentData.profileId = activeProfileSlot;
        currentData.writeCount++;
        currentData.crc32 = computeChecksum(currentData);

        if (!prefs.begin(getSlotNamespace(activeProfileSlot), false)) {
            Serial.println("[AURA NVS] Error opening profile namespace for write");
            return false;
        }
        size_t written = prefs.putBytes("blob", &currentData, sizeof(AuraCalibrationData));
        prefs.end();

        dirtyPending = false;
        if (written == sizeof(AuraCalibrationData)) {
            Serial.printf("[AURA NVS] Committed Profile %u (CRC: 0x%08lX, Writes: %lu)\n",
                          activeProfileSlot,
                          (unsigned long)currentData.crc32,
                          (unsigned long)currentData.writeCount);
            return true;
        }
        return false;
    }

    bool switchProfile(uint8_t newSlot) {
        if (newSlot >= PROFILE_COUNT) return false;
        if (dirtyPending) {
            saveNow();
        }
        activeProfileSlot = newSlot;
        if (prefs.begin("aura_sys", false)) {
            prefs.putUChar("slot", activeProfileSlot);
            prefs.end();
        }
        bool ok = loadSlotFromFlash(activeProfileSlot);
        Serial.printf("[AURA NVS] Switched to Profile %u (%s)\n",
                      activeProfileSlot,
                      (activeProfileSlot == PROFILE_SHENZHEN_EXPO) ? "SHENZHEN EXPO" : "DESK QUIET");
        return ok;
    }

    void resetActiveProfileToDefaults() {
        populateDefaults(activeProfileSlot, currentData);
        saveNow();
        Serial.printf("[AURA NVS] Profile %u reset to factory zero trims\n", activeProfileSlot);
    }

    // Call from Core 0 telemetry loop to handle debounced commits and rear button
    void update(uint32_t now) {
        if (dirtyPending && (now - lastDirtyMs >= NVS_COMMIT_DEBOUNCE_MS)) {
            saveNow();
        }

        bool btnPressed = (digitalRead(PIN_CAL_PROFILE_BTN) == LOW);
        if (btnPressed && !btnPrevPressed) {
            btnPressStartMs = now;
            longPressHandled = false;
        } else if (btnPressed && !longPressHandled && (now - btnPressStartMs >= 2500)) {
            resetActiveProfileToDefaults();
            longPressHandled = true;
        } else if (!btnPressed && btnPrevPressed) {
            if (!longPressHandled && (now - btnPressStartMs >= 45)) {
                uint8_t nextSlot = (activeProfileSlot == PROFILE_DESK_QUIET)
                                   ? PROFILE_SHENZHEN_EXPO
                                   : PROFILE_DESK_QUIET;
                switchProfile(nextSlot);
            }
        }
        btnPrevPressed = btnPressed;
    }

    const AuraCalibrationData& getData() const { return currentData; }
    uint8_t getActiveProfile() const { return activeProfileSlot; }
    float getPanTrim() const { return currentData.panTrimDeg; }
    float getPitchTrim() const { return currentData.pitchTrimDeg; }
    float getRollTrim() const { return currentData.rollTrimDeg; }
    bool isDirty() const { return dirtyPending; }
};

#endif // AURA_NVS_CALIBRATION_H
