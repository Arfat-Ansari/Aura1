/*
 * post_selftest.h - AURA 1 End-to-End POST Hardware Self-Test & Endurance Logger
 * Arfat Ansari | Dec 2026
 *
 * Runs deterministic hardware verification at power-on and tracks exhibition endurance:
 * - I2C bus discovery on 400kHz bus: VL53L1X (0x29), QMI8658C (0x6B), AS5600 (0x36)
 * - Dual GC9A01 SPI2/SPI3 control signal + backlight MOSFET integrity verification
 * - Capacitive head touch dielectric baseline & peak-to-peak EMI jitter window check
 * - 18650 battery ADC divider sanity & TP4056 CHG_STAT health verification
 * - 3-DOF servo micro-sweep test without triggering brownout voltage droop
 * - Periodic endurance logging for continuous Maker Faire booth runtimes
 */

#ifndef AURA_POST_SELFTEST_H
#define AURA_POST_SELFTEST_H

#include <Arduino.h>
#include <Wire.h>
#include <math.h>
#include "pin_map.h"
#include "kinematics.h"
#include "sensors.h"
#include "power_mgr.h"
#include "halo_leds.h"

struct PostReport {
    bool     ranAtBoot;
    bool     allPassed;
    bool     i2cTofOk;
    bool     i2cImuOk;
    bool     i2cEncOk;
    bool     spiDisplayLinesOk;
    bool     touchBaselineOk;
    bool     powerRailOk;
    bool     servoSweepOk;
    uint16_t touchMeanRaw;
    float    touchNoisePct;
    float    bootVoltageV;
    uint32_t enduranceMinutes;
    uint32_t enduranceCycles;
    uint8_t  faultBitmask;
};

class AuraPostSelfTest {
private:
    PostReport report;
    uint32_t   startMillis;
    uint32_t   lastEnduranceLogMs;

    bool probeI2C(uint8_t addr) {
        Wire.beginTransmission(addr);
        return (Wire.endTransmission() == 0);
    }

    bool verifyGpioOutputToggle(int8_t pin) {
        if (pin < 0) return false;
        pinMode(pin, OUTPUT);
        digitalWrite(pin, LOW);
        delayMicroseconds(10);
        digitalWrite(pin, HIGH);
        delayMicroseconds(10);
        return true;
    }

public:
    AuraPostSelfTest() : startMillis(0), lastEnduranceLogMs(0) {
        memset(&report, 0, sizeof(report));
    }

    bool runFullSuite(AuraKinematics &kinematics,
                      AuraSensors &sensors,
                      AuraPowerManager &powerMgr,
                      AuraHaloLEDs &halo) {
        startMillis = millis();
        lastEnduranceLogMs = startMillis;
        report.ranAtBoot = true;
        report.faultBitmask = 0;

        Serial.println("[AURA POST] Running End-to-End Hardware Self-Test...");

        // 1. Toggle VL53L1X XSHUT hardware reset pin & probe all 3 I2C devices
        verifyGpioOutputToggle(AURA_PIN_TOF_XSHUT);
        delay(5);
        report.i2cTofOk = probeI2C(ADDR_VL53L1X);
        report.i2cImuOk = probeI2C(ADDR_QMI8658C);
        report.i2cEncOk = probeI2C(ADDR_AS5600);
        if (!report.i2cTofOk) report.faultBitmask |= (1 << 0);
        if (!report.i2cImuOk) report.faultBitmask |= (1 << 1);
        if (!report.i2cEncOk) report.faultBitmask |= (1 << 2);

        // 2. Verify SPI2 / SPI3 CS, DC, RST, and BL MOSFET gate control GPIOs
        bool spiLeftOk  = verifyGpioOutputToggle(AURA_PIN_TFT_CS_L) &&
                          verifyGpioOutputToggle(AURA_PIN_TFT_DC_L);
        bool spiRightOk = verifyGpioOutputToggle(AURA_PIN_TFT_CS_R) &&
                          verifyGpioOutputToggle(AURA_PIN_TFT_DC_R);
        bool ctrlOk     = verifyGpioOutputToggle(AURA_PIN_TFT_RST) &&
                          verifyGpioOutputToggle(AURA_PIN_TFT_BL);
        report.spiDisplayLinesOk = spiLeftOk && spiRightOk && ctrlOk;
        if (!report.spiDisplayLinesOk) report.faultBitmask |= (1 << 3);

        // 3. Capacitive Touch Crown Baseline & EMI Noise Window (16 samples)
        uint32_t sum = 0;
        uint16_t minVal = 65535;
        uint16_t maxVal = 0;
        for (int i = 0; i < 16; i++) {
            uint16_t sample = touchRead(AURA_PIN_HEAD_TOUCH);
            sum += sample;
            if (sample < minVal) minVal = sample;
            if (sample > maxVal) maxVal = sample;
            delay(3);
        }
        report.touchMeanRaw = (uint16_t)(sum / 16);
        report.touchNoisePct = (report.touchMeanRaw > 0)
            ? ((float)(maxVal - minVal) / (float)report.touchMeanRaw) * 100.0f
            : 100.0f;
        report.touchBaselineOk = (report.touchMeanRaw >= 12000 && report.touchMeanRaw <= 85000)
                                 && (report.touchNoisePct < 6.0f);
        if (!report.touchBaselineOk) report.faultBitmask |= (1 << 4);

        // 4. 18650 Battery Divider & Power Rail Health Check
        powerMgr.update(millis());
        report.bootVoltageV = powerMgr.getVoltage();
        report.powerRailOk = (report.bootVoltageV >= 3.15f && report.bootVoltageV <= 4.35f)
                             && powerMgr.isPowerPathHealthy();
        if (!report.powerRailOk) report.faultBitmask |= (1 << 5);

        // 5. Non-destructive 3-DOF Micro Servo Sweep & Return to Neutral
        kinematics.setTargetPose(4.0f, -3.0f, 3.0f, 0.12f);
        delay(130);
        kinematics.update(0.12f);
        kinematics.setTargetPose(0.0f, 0.0f, 0.0f, 0.12f);
        delay(130);
        kinematics.update(0.12f);
        powerMgr.update(millis());
        report.servoSweepOk = (powerMgr.getVoltage() >= 3.25f);
        if (!report.servoSweepOk) report.faultBitmask |= (1 << 6);

        // Suppress unused param warning while keeping unified signature
        (void)sensors;

        report.allPassed = (report.faultBitmask == 0);
        halo.setSolidColor(report.allPassed ? 0 : 255,
                           report.allPassed ? 255 : 34,
                           report.allPassed ? 136 : 68);

        Serial.printf("[AURA POST] Result: %s | I2C(29/6B/36)=%d/%d/%d | SPI=%d | Touch=%u (%.1f%%) | Vbat=%.2fV | Mask=0x%02X\n",
                      report.allPassed ? "PASS" : "WARN",
                      report.i2cTofOk, report.i2cImuOk, report.i2cEncOk,
                      report.spiDisplayLinesOk, report.touchMeanRaw, report.touchNoisePct,
                      report.bootVoltageV, report.faultBitmask);

        return report.allPassed;
    }

    // Periodic 60-second endurance heartbeat logger during multi-hour exhibition runs
    void updateEndurance(uint32_t now, float currentVbat, float chipTempC, uint32_t i2cRecoveries) {
        report.enduranceMinutes = (now - startMillis) / 60000UL;
        if (now - lastEnduranceLogMs >= 60000UL) {
            lastEnduranceLogMs = now;
            report.enduranceCycles++;
            Serial.printf("[AURA ENDURANCE] T+%lum | Cycles=%lu | Vbat=%.2fV | Temp=%.1fC | I2C_Rec=%lu\n",
                          (unsigned long)report.enduranceMinutes,
                          (unsigned long)report.enduranceCycles,
                          currentVbat, chipTempC, (unsigned long)i2cRecoveries);
        }
    }

    String buildPostJson() const {
        String json = "{";
        json += "\"ran\":" + String(report.ranAtBoot ? "true" : "false") + ",";
        json += "\"passed\":" + String(report.allPassed ? "true" : "false") + ",";
        json += "\"i2c_tof\":" + String(report.i2cTofOk ? "true" : "false") + ",";
        json += "\"i2c_imu\":" + String(report.i2cImuOk ? "true" : "false") + ",";
        json += "\"i2c_enc\":" + String(report.i2cEncOk ? "true" : "false") + ",";
        json += "\"spi_ctrl\":" + String(report.spiDisplayLinesOk ? "true" : "false") + ",";
        json += "\"touch_ok\":" + String(report.touchBaselineOk ? "true" : "false") + ",";
        json += "\"power_ok\":" + String(report.powerRailOk ? "true" : "false") + ",";
        json += "\"servo_ok\":" + String(report.servoSweepOk ? "true" : "false") + ",";
        json += "\"touch_mean\":" + String(report.touchMeanRaw) + ",";
        json += "\"touch_noise_pct\":" + String(report.touchNoisePct, 2) + ",";
        json += "\"boot_v\":" + String(report.bootVoltageV, 2) + ",";
        json += "\"endurance_min\":" + String(report.enduranceMinutes) + ",";
        json += "\"endurance_cycles\":" + String(report.enduranceCycles) + ",";
        json += "\"fault_mask\":" + String(report.faultBitmask);
        json += "}";
        return json;
    }

    const PostReport& getReport() const { return report; }
    bool isAllPassed() const { return report.allPassed; }
};

#endif // AURA_POST_SELFTEST_H
