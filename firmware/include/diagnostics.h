/*
 * diagnostics.h - AURA 1 4-Hour Thermal Run & Self-Diagnostics Telemetry Engine
 * Arfat Ansari | Nov 2026
 *
 * Monitors ESP32-S3 hardware health during extended continuous showcase operation:
 * - On-die temperature sensor monitoring (peak C, EMA trend, thermal warnings)
 * - MG90S actuator thermal duty-cycle estimation with graceful slew derating
 * - Dual-core FreeRTOS loop execution jitter & stack high-water mark profiling
 * - I2C bus recovery check for VL53L1X (0x29) and QMI8658C (0x6B)
 * - 32-entry circular diagnostic telemetry ring buffer for SoftAP Web JSON export
 */

#ifndef AURA_DIAGNOSTICS_H
#define AURA_DIAGNOSTICS_H

#include <Arduino.h>
#include <Wire.h>
#include <esp_system.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include "sensors.h"

#define DIAG_RING_CAPACITY      32
#define DIAG_SAMPLE_INTERVAL_MS 5000
#define DIAG_TEMP_THROTTLE_C    72.0f
#define DIAG_TEMP_RECOVER_C     64.0f
#define DIAG_SERVO_LOAD_MAX     85.0f

struct ThermalLogEntry {
    uint32_t uptimeSec;
    float    chipTempC;
    float    servoThermalLoadPct;
    uint32_t freeHeapBytes;
    bool     thermalThrottled;
};

struct SystemDiagnosticsSnapshot {
    uint32_t uptimeSec;
    float    chipTempC;
    float    peakTempC;
    float    servoThermalLoadPct;
    bool     thermalThrottled;
    float    kinematicSlewScale;
    uint32_t core0LoopMaxUs;
    uint32_t core1LoopMaxUs;
    uint32_t minFreeHeapBytes;
    uint32_t core0StackFreeWords;
    uint32_t core1StackFreeWords;
    bool     tofOnline;
    bool     imuOnline;
    uint32_t i2cRecoveryCount;
};

class AuraDiagnostics {
private:
    SystemDiagnosticsSnapshot snap;
    ThermalLogEntry ringBuf[DIAG_RING_CAPACITY];
    uint8_t  ringHead;
    uint8_t  ringCount;
    uint32_t lastSampleMs;
    uint32_t lastTempPollMs;
    uint32_t lastCore0Us;
    uint32_t lastCore1Us;
    float    prevPanDeg;
    float    prevPitchDeg;

    bool pingI2CDevice(uint8_t addr) {
        Wire.beginTransmission(addr);
        return (Wire.endTransmission() == 0);
    }

    void pushRingSample() {
        ThermalLogEntry &e = ringBuf[ringHead];
        e.uptimeSec           = snap.uptimeSec;
        e.chipTempC           = snap.chipTempC;
        e.servoThermalLoadPct = snap.servoThermalLoadPct;
        e.freeHeapBytes       = esp_get_free_heap_size();
        e.thermalThrottled    = snap.thermalThrottled;

        ringHead = (ringHead + 1) % DIAG_RING_CAPACITY;
        if (ringCount < DIAG_RING_CAPACITY) {
            ringCount++;
        }
    }

public:
    AuraDiagnostics() :
        ringHead(0), ringCount(0), lastSampleMs(0), lastTempPollMs(0),
        lastCore0Us(0), lastCore1Us(0), prevPanDeg(0.0f), prevPitchDeg(0.0f) {
        memset(&snap, 0, sizeof(snap));
        memset(ringBuf, 0, sizeof(ringBuf));
        snap.chipTempC          = 36.0f;
        snap.peakTempC          = 36.0f;
        snap.kinematicSlewScale = 1.0f;
        snap.minFreeHeapBytes   = 327680;
    }

    void init() {
        lastSampleMs   = millis();
        lastTempPollMs = lastSampleMs;
        snap.tofOnline = pingI2CDevice(ADDR_VL53L1X);
        snap.imuOnline = pingI2CDevice(ADDR_QMI8658C);
        Serial.printf("[AURA DIAG] Online | ToF(0x29): %s | IMU(0x6B): %s | Heap: %lu B\n",
                      snap.tofOnline ? "OK" : "ERR",
                      snap.imuOnline ? "OK" : "ERR",
                      (unsigned long)esp_get_free_heap_size());
    }

    // Call from Core 0 loop with current actuator angles and FreeRTOS task handles
    void updateCore0(uint32_t now, uint32_t execUs, float panDeg, float pitchDeg,
                     TaskHandle_t h0, TaskHandle_t h1) {
        snap.uptimeSec = now / 1000UL;
        if (execUs > snap.core0LoopMaxUs) {
            snap.core0LoopMaxUs = execUs;
        }
        uint32_t heapNow = esp_get_minimum_free_heap_size();
        if (heapNow < snap.minFreeHeapBytes || snap.minFreeHeapBytes == 0) {
            snap.minFreeHeapBytes = heapNow;
        }
        if (h0) snap.core0StackFreeWords = (uint32_t)uxTaskGetStackHighWaterMark(h0);
        if (h1) snap.core1StackFreeWords = (uint32_t)uxTaskGetStackHighWaterMark(h1);

        // Estimate actuator thermal buildup from instantaneous angular slew work
        float slewWork = fabsf(panDeg - prevPanDeg) + fabsf(pitchDeg - prevPitchDeg);
        prevPanDeg = panDeg;
        prevPitchDeg = pitchDeg;

        float heatGain = slewWork * 0.24f;
        float passiveCool = 0.08f; // Passive cooling per 20ms tick (~4%/s recovery)
        snap.servoThermalLoadPct = constrain(snap.servoThermalLoadPct + heatGain - passiveCool, 0.0f, 100.0f);

        // Poll internal ESP32-S3 die temperature every 500ms
        if (now - lastTempPollMs >= 500) {
            lastTempPollMs = now;
            float t = temperatureRead();
            if (t > -20.0f && t < 125.0f) {
                snap.chipTempC = (snap.chipTempC * 0.7f) + (t * 0.3f);
                if (snap.chipTempC > snap.peakTempC) {
                    snap.peakTempC = snap.chipTempC;
                }
            }

            // Hysteresis thermal protection for sustained 4-hour booth runs
            if (!snap.thermalThrottled &&
                (snap.chipTempC >= DIAG_TEMP_THROTTLE_C || snap.servoThermalLoadPct >= DIAG_SERVO_LOAD_MAX)) {
                snap.thermalThrottled = true;
                snap.kinematicSlewScale = 0.65f;
                Serial.printf("[AURA DIAG] Thermal derating ENGAGED (Temp: %.1f C, Load: %.1f%%)\n",
                              snap.chipTempC, snap.servoThermalLoadPct);
            } else if (snap.thermalThrottled &&
                       (snap.chipTempC <= DIAG_TEMP_RECOVER_C && snap.servoThermalLoadPct < 50.0f)) {
                snap.thermalThrottled = false;
                snap.kinematicSlewScale = 1.0f;
                Serial.println("[AURA DIAG] Thermal derating RELEASED - nominal speed restored");
            }
        }

        // Periodic 5-second ring snapshot + I2C device health check
        if (now - lastSampleMs >= DIAG_SAMPLE_INTERVAL_MS) {
            lastSampleMs = now;
            snap.tofOnline = pingI2CDevice(ADDR_VL53L1X);
            snap.imuOnline = pingI2CDevice(ADDR_QMI8658C);
            if (!snap.tofOnline || !snap.imuOnline) {
                // Re-initialize Wire clock state to recover wedged slave pull-downs
                Wire.end();
                Wire.begin(PIN_I2C_SDA, PIN_I2C_SCL, 400000);
                snap.i2cRecoveryCount++;
            }
            pushRingSample();
        }
    }

    // Call from Core 1 loop to measure real-time render + kinematics execution time
    void recordCore1Exec(uint32_t execUs) {
        if (execUs > snap.core1LoopMaxUs) {
            snap.core1LoopMaxUs = execUs;
        }
    }

    String buildDiagnosticsJson() const {
        String json = "{";
        json += "\"uptime_s\":" + String(snap.uptimeSec) + ",";
        json += "\"chip_temp_c\":" + String(snap.chipTempC, 1) + ",";
        json += "\"peak_temp_c\":" + String(snap.peakTempC, 1) + ",";
        json += "\"servo_load_pct\":" + String(snap.servoThermalLoadPct, 1) + ",";
        json += "\"throttled\":" + String(snap.thermalThrottled ? "true" : "false") + ",";
        json += "\"slew_scale\":" + String(snap.kinematicSlewScale, 2) + ",";
        json += "\"core0_max_us\":" + String(snap.core0LoopMaxUs) + ",";
        json += "\"core1_max_us\":" + String(snap.core1LoopMaxUs) + ",";
        json += "\"min_heap_b\":" + String(snap.minFreeHeapBytes) + ",";
        json += "\"stack0_free\":" + String(snap.core0StackFreeWords) + ",";
        json += "\"stack1_free\":" + String(snap.core1StackFreeWords) + ",";
        json += "\"tof_ok\":" + String(snap.tofOnline ? "true" : "false") + ",";
        json += "\"imu_ok\":" + String(snap.imuOnline ? "true" : "false") + ",";
        json += "\"i2c_recoveries\":" + String(snap.i2cRecoveryCount) + ",";
        json += "\"log_samples\":" + String(ringCount);
        json += "}";
        return json;
    }

    const SystemDiagnosticsSnapshot& getSnapshot() const { return snap; }
    float getKinematicSlewScale() const { return snap.kinematicSlewScale; }
    bool  isThermalThrottled() const { return snap.thermalThrottled; }
    float getChipTempC() const { return snap.chipTempC; }
};

#endif // AURA_DIAGNOSTICS_H
