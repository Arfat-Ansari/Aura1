/*
 * pin_map.h - AURA 1 Authoritative Carrier Board Rev 2.0 GPIO Matrix
 * Arfat Ansari | Dec 2026
 *
 * Single source of truth reconciling firmware peripherals with the
 * 98.0mm Carrier PCB (hardware/pcb/aura_carrier_board.kicad_pcb) and
 * full electrical schematic (hardware/schematics/aura_schematic_full.png).
 *
 * CRITICAL: GPIO 26..37 are strictly reserved for internal Octal SPI PSRAM
 * and Quad Flash inside ESP32-S3-WROOM-1-N16R8 and must NEVER be wired.
 */

#ifndef AURA_PIN_MAP_H
#define AURA_PIN_MAP_H

// Touch & Capacitive Sensing
#define AURA_PIN_HEAD_TOUCH       1   // TOUCH1 capacitive dome pad

// Optical Proximity & ToF (ST VL53L1X)
#define AURA_PIN_TOF_XSHUT        2   // Hardware shutdown (10k pull-up)
#define AURA_PIN_TOF_INT          47  // Ranging interrupt / wake source

// Power, Charging & User Calibration Control
#define AURA_PIN_BATT_ADC         3   // 100k/100k 1% cell sense divider (ADC1_CH2)
#define AURA_PIN_CHG_STAT         8   // TP4056 active-low CHRG status
#define AURA_PIN_CAL_PROFILE_BTN  13  // Rear tactile Profile / Factory Reset button

// 3-DOF Neck Kinematics PWM (MG90S LEDC Ch0..Ch2, 100 Ohm series)
#define AURA_PIN_SERVO_PAN        4
#define AURA_PIN_SERVO_TILT_L     5
#define AURA_PIN_SERVO_TILT_R     6

// Dual Independent 80MHz SPI Display Buses (GC9A01 240x240 IPS)
#define AURA_PIN_SPI2_MOSI        11
#define AURA_PIN_SPI2_SCLK        12
#define AURA_PIN_LCD_L_CS         10
#define AURA_PIN_LCD_L_DC         9
#define AURA_PIN_LCD_RST          14  // Shared hardware LCD reset

#define AURA_PIN_SPI3_MOSI        17
#define AURA_PIN_SPI3_SCLK        18
#define AURA_PIN_LCD_R_CS         15
#define AURA_PIN_LCD_R_DC         16
#define AURA_PIN_LCD_BL_PWM       48  // 2N7002 N-MOSFET backlight dimming gate

// Dual INMP441 I2S MEMS Spatial Microphones
#define AURA_PIN_MIC_DIN          7
#define AURA_PIN_MIC_WS           39
#define AURA_PIN_MIC_SCK          40

// MAX98357A Class-D I2S Speaker Amplifier (3.2W)
#define AURA_PIN_SPK_DIN          21
#define AURA_PIN_SPK_LRC          43
#define AURA_PIN_SPK_BCLK         44

// Fast-Mode I2C Sensor Bus (400 kHz: VL53L1X 0x29, QMI8658C 0x6B, AS5600 0x36)
#define AURA_PIN_I2C_SDA          41
#define AURA_PIN_I2C_SCL          42

// WS2812B 12-LED Neck Halo (RMT Ch0, 100 Ohm series)
#define AURA_PIN_HALO_DATA        38

#endif // AURA_PIN_MAP_H
