# AURA 1 - Autonomous Desktop Companion Robot

Author: Arfat Ansari  
Target: Maker Faire Shenzhen 2026 / Hack Club Fallen

![AURA-1 Full 3D Assembly](images/aura_dec09_1_submission_hero_color.png)

Hi, this is AURA 1, my open-source desktop companion robot project. I wanted to build a small animatronic robot to keep on my desk that actually reacts when you are working or talking next to it, instead of just sitting there like a normal plastic statue.

Most commercial desktop robots cost hundreds of dollars, and the cheaper DIY kits usually move like jerky toy servos snapping from angle to angle. My main goal with AURA 1 was to make an affordable companion robot using an ESP32-S3 with smooth 3-axis head motion, two circular color eye screens, laser distance sensing, sound tracking, and a custom circular PCB inside the base.

> **Honest Note on How This Project Was Built:** I designed and built all the 3D CAD parts, mechanical fits, custom KiCad/EasyEDA carrier PCB layout, wiring, and main firmware structure manually across this month. I did take about **10 to 20% help from AI** for a few things, mainly to understand tricky math concepts, debug FreeRTOS timings faster, and save time on repetitive setup work so I could finish everything cleanly before the deadline. Everything else was put together by me, and I used **grammerly** to clean up the spelling and sentences in this README.

---

## What It Does

- **Smooth 3-DOF Neck Motion:** The head moves in pan, pitch, and roll using three `MG90S` metal gear servos connected with carbon fiber pushrods and brass ball joints. The whole head sits on a central `608ZZ` steel bearing turntable so the servo horns do not carry the weight directly, and `servo_smooth.h` runs cubic easing at 50Hz so movements look soft instead of twitchy.
- **Petting and 25Hz Purr Feedback:** There is a copper foil touch pad hidden inside the top skull dome (`GPIO 1`). When you pet its head, the eyes squint into happy arches, the neck halo glows warm amber, and the servos do a tiny 25Hz vibration paired with a low purring sound so it almost feels like petting a cat.
- **Dual Round Color Eyes:** Two `GC9A01` 1.28-inch 240x240 circular IPS displays running over separate `SPI2` and `SPI3` buses. The pupils dilate with room brightness, blink naturally, and glance toward sounds or hands.
- **Laser Proximity and Gestures:** An `ST VL53L1X` time-of-flight laser sensor behind the forehead baffle reads distance up to 4 meters and splits its array into left/right zones for hand swipe tracking and peek-a-boo reactions.
- **Sound Reactive & Stereo Tracking:** Two `INMP441` digital I2S MEMS mics placed 80mm apart across the head compare left vs right volume so AURA 1 turns toward voices or claps, plus a `28mm` speaker in the base powered by a `MAX98357A` I2S amp for Wall-E style chirps and purrs.
- **12-LED Halo Ring & Custom Carrier PCB:** A 12-LED `WS2812B` ring sits under a frosted diffuser around the neck, and everything plugs into my `98mm` Rev 2.0 2-layer circular carrier PCB with a `SY8089` 3.3V buck regulator, `470uF` reservoir cap, `USBLC6` ESD protection, `TP4056` USB-C charging, and `AO3401A` automatic battery switchover to a `3000mAh 18650` cell.

---

## Project Folder Map

All hardware files, 3D printable STLs, documentation, and firmware are included inside this repo:

- **`cad/`**: Full Blender master assembly (`aura_assembly.blend`), **15 print-ready STL parts**, and **15 matching ISO-10303-21 `.step` CAD files**:
  - Core shell & mechanics: `aura_base_chassis_printready.stl`, `aura_skull_head_printready.stl`, `aura_servo_bracket_printready.stl`, `aura_turntable_bearing_printready.stl`, `aura_face_visor_printready.stl`, `aura_skull_cap_printready.stl`, `aura_halo_diffuser_printready.stl`, `aura_torso_cowl_printready.stl`, `aura_cable_guides_printready.stl`, `aura_battery_door_printready.stl`, `aura_strain_clamp_printready.stl`
  - Stands & testing jigs: `aura_desk_stand_printready.stl`, `aura_demo_stand_printready.stl`, `aura_travel_cradle_printready.stl`, `aura_post_jig_printready.stl`
- **`hardware/`**:
  - `circuit_architecture.md`: Full power tree, LCSC part breakdown, and buck converter design math.
  - `pcb/`: Complete KiCad 7/8 & EasyEDA Pro source files (`aura_carrier_board.kicad_pcb`, `.kicad_sch`, `.kicad_pro`, `.epro`, `aura_carrier_board_easyeda.zip`), `aura_carrier_board_gerbers.zip` + unpacked `gerber/` production files, `drc_report_final.txt` (0 errors), `jlcpcb_bom.csv` & `jlcpcb_cpl.csv` (49 parts matched 1:1), `mechanical_clearance_report.md`, and `aura_pcb_populated_3d.blend`.
  - `schematics/`: `aura_carrier_board.kicad_sch` and `aura_schematic_full.png`.
- **`firmware/`**: PlatformIO ESP32-S3 codebase (`platformio.ini`, `src/main.cpp`, and 21 modular header files under `firmware/include/` including `pin_map.h`, `kinematics.h`, `servo_smooth.h`, `display_eyes.h`, `audio_dsp.h`, `gesture_engine.h`, `petting_purr.h`, `voice_synth.h`, `halo_leds.h`, `power_mgr.h`, `behavior_engine.h`, `exploration_engine.h`, `espnow_mesh.h`, `web_dashboard.h`, `sleep_manager.h`, `nvs_calibration.h`, `diagnostics.h`, `balance_validator.h`, and `post_selftest.h`).
- **`docs/`**: Step-by-step build & wiring book ([`docs/ASSEMBLY_GUIDE.md`](docs/ASSEMBLY_GUIDE.md)), live exhibition booth script & SOP ([`docs/DEMO_SCRIPT.md`](docs/DEMO_SCRIPT.md)), and pre-submission QA checklist ([`docs/SUBMISSION_CHECKLIST.md`](docs/SUBMISSION_CHECKLIST.md)).
- **`images/`**: Complete daily CAD wireframe, cutaway, exploded, and full-robot Blender renders (`aura_day8` through `aura_dec09`).

---

## Hardware and Pinout (`firmware/include/pin_map.h`)

All wiring follows `pin_map.h` so nothing touches the `GPIO 26..37` Octal PSRAM/Flash pins inside the `ESP32-S3-WROOM-1-N16R8`:

| Subsystem | ESP32-S3 GPIO Pins | Bus / Hardware Notes |
|---|---|---|
| 3-DOF Neck Servos (`J2-J4`) | `GPIO 4` (Pan), `GPIO 5` (Tilt-L), `GPIO 6` (Tilt-R) | 50Hz PWM (`LEDC`) on `MG90S` headers |
| Left Eye Display (`J5`, `SPI2`) | `MOSI 11`, `SCLK 12`, `CS 10`, `DC 9`, `RST 14` | 80MHz SPI DMA (`GC9A01` 240x240) |
| Right Eye Display (`J6`, `SPI3`) | `MOSI 17`, `SCLK 18`, `CS 15`, `DC 16`, `RST 14` | Independent second 80MHz SPI bus |
| LCD Backlight PWM Gate | `GPIO 48` (`Q2` 2N7002 N-MOSFET) | Shared cathode dimming (`35-100%`) |
| `VL53L1X` Laser ToF (`J7`) | `SDA 41`, `SCL 42`, `XSHUT 2`, `INT 47` | 400kHz I2C (`0x29`), `0.8mm` optical septum |
| `QMI8658C` IMU & `AS5600` (`J9`) | `SDA 41`, `SCL 42` | Shared 400kHz I2C (`0x6B` IMU, `0x36` Encoder) |
| Dual `INMP441` Mics (`J8`, `I2S0`) | `DIN 7`, `WS 39`, `SCK 40` | Left mic `L/R=GND`, Right mic `L/R=3V3` |
| `MAX98357A` Amp (`J10`, `I2S1`) | `DIN 21`, `LRC 43`, `BCLK 44` | Drives `28mm` 4-Ohm front speaker |
| `WS2812B` 12-LED Halo (`J11`) | `GPIO 38` | RMT single-wire data over 5V servo rail |
| Crown Touch & Rear Controls | `GPIO 1` (Touch `TP1`), `GPIO 13` (`SW3` Button) | Capacitive foil + Expo Profile toggle button |
| Battery Sense & Charge Status | `GPIO 3` (`BATT_ADC`), `GPIO 8` (`CHG_STAT`) | 100k/100k 1% divider (`J12`) & `TP4056` status |

---

## How Everything Fits Together Mechanically & Electrically

Instead of wiring loose jumper breadboards inside a tiny body, all electronics bolt onto the `98.0mm` circular carrier PCB seated in the base chassis tub.

1. **Power Stage & Clean Audio Enclosure:**
   - A rear `16-pin USB-C` port (`J1`) feeds a `2.0A` PTC fuse (`F1`), `USBLC6` ESD chip (`D2`), and `SS34` diode (`D1`) into an `AO3401A` P-MOSFET auto power-path circuit (`Q1`) so unplugging USB-C switches cleanly onto the bottom `18650 3000mAh` cell without rebooting the ESP32-S3.
   - A `SY8089` buck converter steps power to a steady `3.3V` logic rail, while a `470uF` bulk capacitor keeps servo current spikes from browning out the screen or MCU.
   - In the lower front tub, a `28mm` speaker sits tilted 20 degrees toward a 9-slot sound grill next to the `MAX98357A` amp, with `TP4056` charging and a magnetic quick-swap battery hatch (`aura_battery_door_printready.stl`) underneath.

2. **Neck Gimbal, Optics & Magnetic Visor:**
   - All head display, ToF, mic, and touch wires pass cleanly upward through a smoothed cable sleeve (`aura_cable_guides_printready.stl`) inside the hollow `8mm` bore of the `608ZZ` bearing, clamped underneath by an internal strain-relief arch (`aura_strain_clamp_printready.stl`) that clears the ESP32-S3 Wi-Fi antenna.
   - Four `N52` magnets hold the dark front visor (`aura_face_visor_printready.stl`) onto the skull so you can pop the face off without screws to swap a screen or clean the `VL53L1X` window.
   - For desk stability and exhibition travel, there is a weighted docking base (`aura_desk_stand_printready.stl`), a bolt-down exhibition collar (`aura_demo_stand_printready.stl`), a foam-lined transit lock cradle (`aura_travel_cradle_printready.stl`), and a snap-on calibration target paddle (`aura_post_jig_printready.stl`).

3. **Gerber Pack, Standoff Alignment & Hardware Build Book:**
   - Exported the full RS-274X Gerber and Excellon drill package into [`hardware/pcb/aura_carrier_board_gerbers.zip`](hardware/pcb/aura_carrier_board_gerbers.zip) and aligned the four CAD brass `M3` standoffs from `(+-33.5, +-23.5)` to `(+-32.0, +-24.0)` mm to match the PCB mounting holes with `0.00mm` offset (`5.20mm` radial clearance inside the `108.4mm` inner torso wall). Full measurements are in [`hardware/pcb/mechanical_clearance_report.md`](hardware/pcb/mechanical_clearance_report.md).
   - Step-by-step print ordering, fastener torque, `J1`-`J12` pinout tables, and multimeter checks are in [`docs/ASSEMBLY_GUIDE.md`](docs/ASSEMBLY_GUIDE.md).

![AURA-1 Clearance X-Ray View](images/aura_day26_4_clearance_xray.png)
![AURA-1 Head Optics and Visor Assembly](images/aura_day27_3_stage3_head_optics_color.png)

---

## Firmware Highlights

1. **Dual-Core FreeRTOS Split (`firmware/src/main.cpp`):**
   - **Core 0** handles `50Hz` sensor polling (`VL53L1X` gestures, `INMP441` I2S audio DSP, `GPIO 1` touch filtering, `ADC` battery tracking), `ESP-NOW` peer robot greetings (`espnow_mesh.h`), and the onboard `SoftAP` Wi-Fi dashboard (`AURA-1-COMPANION` at `192.168.4.1`).
   - **Core 1** runs smooth `60 FPS` dual `GC9A01` eye animations (`display_eyes.h`), `50Hz` cubic kinematics (`kinematics.h`, `servo_smooth.h`), autonomous desk fidgets + drowsy/deep sleep cycles down to `11.4mA` (`sleep_manager.h`, `behavior_engine.h`), and procedural I2S sound synthesis (`voice_synth.h`).
2. **Calibration, Safety & Boot Self-Test:**
   - **Live SoftAP & NVS Profiles (`web_dashboard.h`, `nvs_calibration.h`):** Tune servo center trims (`-15` to `+15 deg`), halo colors, and switch between `PROFILE_DESK_QUIET` (Slot 0) and `PROFILE_SHENZHEN_EXPO` (Slot 1, tuned touch threshold `0.68`) via browser or the rear `GPIO 13` button (`SW3`).
   - **CoG Balance, Thermal Derating & Boot POST (`balance_validator.h`, `diagnostics.h`, `post_selftest.h`):** Watches center-of-gravity stability, softens servo speed if die temp crosses `72 deg C`, and runs an automated boot check across `I2C` (`0x29`, `0x6B`, `0x36`), `SPI2`/`SPI3`, crown noise (`< 6%`), and battery sag (`>= 3.25V`), flashing emerald green on pass (`GET /api/post`, `/api/balance`, `/api/diagnostics`).
3. **Exhibition Script (`docs/DEMO_SCRIPT.md`) & Checklist (`docs/SUBMISSION_CHECKLIST.md`):**
   - Includes a 90-second live demo cue sheet, video shot list, morning POST jig SOP, quick troubleshooting steps, and final verification matrix.

![AURA-1 Transit Cradle View](images/aura_day29_2_transit_cradle_mode_color.png)

---

## Bill of Materials and Sourcing Budget (Rev 2.0 Reconciled)

I put together both **India (INR)** DIY pricing and **Shenzhen / Huaqiangbei & JLCPCB/LCSC (RMB / USD)** costs so makers anywhere can build AURA 1. All Carrier PCB parts match the verified 49-row `hardware/pcb/jlcpcb_bom.csv` and `jlcpcb_cpl.csv` manifests (`84 INR = 1 USD`, `7.20 RMB = 1 USD`).

### 1. 3D Printed Parts (`15` STLs in `cad/`)
- Total net print weight across all 15 `printready` STLs (chassis, skull, visor, cowling, diffuser, desk stand, demo collar, travel cradle, POST test jig): `~460g` Tough PLA / PETG (`~520g` including brims/supports).
- **Self-Printed (1 kg Spool):** `Rs 510 INR` (`$6.05 USD`) in India (@ Rs 1,100/kg) / `28 RMB` (`$3.90 USD`) in Shenzhen (@ 60 RMB/kg).
- **Commercial 3D Print Bureau:** `Rs 2,450 INR` (`$29.15 USD`) via Robu 3D / Think3D India / `120 RMB` (`$16.65 USD`) via JLC3DP Shenzhen.

### 2. Custom Rev 2.0 `98mm` Carrier PCB & SMT (`hardware/pcb/`)
- Generated from `hardware/pcb/aura_carrier_board_gerbers.zip`, `jlcpcb_bom.csv` (49 rows), and `jlcpcb_cpl.csv`.
- Includes `ESP32-S3-WROOM-1-N16R8` (`C2913200`), `SY8089AAAC` (`C2837340`), `TP4056` (`C16581`), `AO3401A` (`C15127`), `MAX98357AETE+T` (`C910544`), `USBLC6-2SC6` (`C7519`), `SS34` (`C8678`), `2.0A` PTC fuse (`C182442`), `USB-C` (`C7416410`), `2.2uH` inductor (`C107297`), `470uF` cap (`C331393`), LEDs, switches, and `J2..J12`.
- **Per-Board Share (5-board batch):** `Rs 1,260 INR` (`$15.00 USD` India DIY LCSC/local assembly) / `126 RMB` (`$17.50 USD` JLCPCB Econ PCBA + stencil share).

### 3. Off-Board Modules, Optics, Actuators & Hardware

| Subsystem / Line Item | Qty | India Retail (INR) | Shenzhen / Huaqiangbei (RMB) | Where to Source |
| :--- | :---: | :---: | :---: | :--- |
| `GC9A01` 1.28" 240x240 Circular IPS LCD | 2 | Rs 988 | 38 RMB | Robu.in / Evelta (IN) ; Taobao / HQB SEG (SZ) |
| `VL53L1X` Laser ToF Ranging Module | 1 | Rs 589 | 16 RMB | Robu.in / Thingbits (IN) ; LCSC / HQB (SZ) |
| `INMP441` I2S Digital MEMS Microphone | 2 | Rs 280 | 12 RMB | ElectronicsComp / Robu (IN) ; HQB (SZ) |
| `AS5600` 12-Bit Magnetic Pan Encoder | 1 | Rs 165 | 6 RMB | Quartz / Robu (IN) ; Taobao / LCSC (SZ) |
| `QMI8658C` 6-Axis IMU Breakout | 1 | Rs 260 | 10 RMB | Evelta / Robu (IN) ; LCSC / HQB (SZ) |
| Copper Crown Foil + `SPDT` Slide Switch | 1+1 | Rs 75 | 4 RMB | Local shop (IN) ; HQB SEG (SZ) |
| `MG90S` Metal-Gear Micro Servo | 3 | Rs 780 | 27 RMB | Robu.in / FlyRobo (IN) ; TowerPro HQB (SZ) |
| `608ZZ` Steel Bearing + Carbon Rods + Ball Links | 1+2+4 | Rs 313 | 11 RMB | Hobby store (IN) ; SEG Bearing Hall (SZ) |
| `28mm` 4-Ohm 2W Speaker + `12-LED WS2812B` Ring | 1+1 | Rs 205 | 10 RMB | Robu.in / Local audio (IN) ; HQB Audio Stall (SZ) |
| `18650` 3.7V 3000mAh Protected Li-Ion Cell | 1 | Rs 260 | 14 RMB | Robu.in (IN) ; EVE / Lishen HQB (SZ) |
| `M3`/`M2`/`M4` Standoffs + `10x` N52 Magnets + Silicone Wire | Set | Rs 460 | 18 RMB | BoltStore / MagnetIndia (IN) ; SEG Fastener Hall (SZ) |
| **Off-Board Electronics & Mechanics Subtotal** | - | **Rs 4,375 INR** | **166 RMB ($23.05)** | `3,915 INR` modules/power + `460 INR` hardware |

### 4. Total Cost Summary (Per Robot)

| Build Path | Printing | Rev 2.0 Carrier PCB | Off-Board & Hardware | Verified Total |
| :--- | :---: | :---: | :---: | :---: |
| **India Maker Lab (Self-Printed + DIY Carrier)** | Rs 510 | Rs 1,260 | Rs 4,375 | **Rs 6,145 INR (~$73.15 USD)** |
| **India Turnkey Commercial 3D Bureau** | Rs 2,450 | Rs 1,260 | Rs 4,375 | **Rs 8,085 INR (~$96.25 USD)** |
| **Shenzhen Maker Expo (Self-Print + JLCPCB + HQB)** | 28 RMB | 126 RMB | 166 RMB | **320 RMB (~$44.45 USD)** |
| **Shenzhen Turnkey (JLC3DP + JLCPCB + HQB)** | 120 RMB | 126 RMB | 166 RMB | **412 RMB (~$57.20 USD)** |

![AURA-1 Full Exploded BOM Stack](images/aura_day28_3_full_exploded_bom_kit_color.png)

---

## Building and Flashing Firmware

1. Install Visual Studio Code and the PlatformIO IDE extension.
2. Clone this repo:
   ```bash
   git clone https://github.com/Arfat-Ansari/Aura1.git
   ```
3. Open the `firmware` folder inside VS Code and plug in the ESP32-S3 over USB-C.
4. Build and flash:
   ```bash
   pio run --target upload
   ```
5. Open serial monitor at `115200` baud to check boot POST logs:
   ```bash
   pio device monitor -b 115200
   ```

![AURA-1 Final v1 Release View](images/aura_day30_1_v1_release_hero_color.png)

---

## Author

**Arfat Ansari**  
Built for **Maker Faire Shenzhen 2026** and **Hack Club Fallen** (tags `v1.0` / `v1.0.1`).
