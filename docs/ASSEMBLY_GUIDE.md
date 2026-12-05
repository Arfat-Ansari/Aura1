# AURA-1 Hardware Assembly Guide & Wiring Harness Manual (Rev 2.0)

Author: Arfat Ansari  
Hardware Baseline: Rev 2.0 Circular Carrier PCB (`98.00 mm` OD) & Blender Assembly `cad/aura_assembly.blend`  
Firmware Pin Sync: `firmware/include/pin_map.h`

---

## 1. Pre-Build Inspection & Print Manifest

Inspect all 15 `printready` STL parts under `cad/` before starting mechanical build. Remove any support brims around the `608ZZ` bearing bore, M3 countersinks, and magnetic visor pockets cleanly with a deburring tool.

| Build Stage | STL File (`cad/`) | Key Mechanical Interface |
| :--- | :--- | :--- |
| **Stage 1: Torso Base & Power** | `aura_base_chassis_printready.stl` | `108.40 mm` cavity, `28 mm` front speaker baffle, 18650 cradle |
| **Stage 1: Torso Base & Power** | `aura_battery_door_printready.stl` | Bottom magnetic access hatch with grip ribs & foam pad |
| **Stage 1: Torso Base & Power** | `aura_strain_clamp_printready.stl` | Rear M2 top clamp bar (`+-20.5, 23.5 mm`) + rear SW3 housing |
| **Stage 2: Neck Gimbal & Halo** | `aura_servo_bracket_printready.stl` | Internal `3x MG90S` neck mount plate above carrier PCB |
| **Stage 2: Neck Gimbal & Halo** | `aura_turntable_bearing_printready.stl` | `608ZZ` press-fit race (`Z = 33.0..40.0 mm`) |
| **Stage 2: Neck Gimbal & Halo** | `aura_halo_diffuser_printready.stl` | Frosted diffuser over 12x `WS2812B` ring (`0.35 mm` below skull) |
| **Stage 2: Neck Gimbal & Halo** | `aura_cable_guides_printready.stl` | `7.70 mm` OD neck sleeve (`0.15 mm` radial slip inside `608ZZ`) |
| **Stage 2: Neck Gimbal & Halo** | `aura_torso_cowl_printready.stl` | Mid-body cowling jacket with 4x side louvers & rear port |
| **Stage 3: Head & Optics** | `aura_skull_head_printready.stl` | Eye sockets, `0.8 mm` ToF septum baffle, 4x corner magnets |
| **Stage 3: Head & Optics** | `aura_face_visor_printready.stl` | Magnetic smoked/matte front visor cowling |
| **Stage 3: Head & Optics** | `aura_skull_cap_printready.stl` | Top dome with copper foil crown pocket + 3x rear vent slots |
| **Stage 4: Booth & Test Jigs** | `aura_desk_stand_printready.stl` | Weighted desktop stand (`126.0 mm` OD) with acoustic notch |
| **Stage 4: Booth & Test Jigs** | `aura_demo_stand_printready.stl` | `0.40 mm` slip-fit M4 demo collar around desk stand |
| **Stage 4: Booth & Test Jigs** | `aura_travel_cradle_printready.stl` | Exhibition transit cradle locking neck gimbal during travel |
| **Stage 4: Booth & Test Jigs** | `aura_post_jig_printready.stl` | M4 bolt-on optical paddle jig for `VL53L1X` POST bench checks |

### Required Hardware & Fasteners
- `4x` M3 x 12 mm brass hexagonal standoffs + `4x` M3 pan-head machine screws (Carrier PCB to Base)
- `4x` M2 x 6 mm machine screws (`MAX98357A` breakout bosses + Strain Relief clamp bar)
- `4x` M4 x 12 mm socket screws (Demo Stand Collar / Optical POST Jig ears)
- `1x` 608ZZ deep-groove steel bearing (`22 mm` OD x `8 mm` ID x `7 mm` thick)
- `3x` TowerPro MG90S metal-gear micro servos + carbon-fiber pushrods + `4x` brass ball links
- `4x` 6x2 mm cylindrical N52 neodymium magnets (Visor + Skull corner pairs) + `2x` door magnets
- Wire stock: `22 AWG` silicone wire for `+5V_SERVO` / `VBAT_CELL` / `SPK`; `28 AWG` silicone ribbon for `SPI2`, `SPI3`, `I2C`, `I2S`, and servo signals (flexible enough for full 3-DOF neck gimbal tilt and pan without binding).

---

## 2. Stage 1: Base Chassis, Speaker, 18650 Bay & 98mm Carrier PCB

![Stage 1 Base Chassis and 98mm Carrier PCB](../images/aura_day27_1_stage1_base_pcb_color.png)

1. **Mount the 28mm 4-Ohm Acoustic Speaker:**
   - Seat the speaker gasket (`Speaker_Acoustic_Gasket`) inside the front circular recess behind the 9-slot acoustic grill (`X = [-14, 14]`, `Y = [-47.6, -18.4] mm`).
   - Route the twisted 22 AWG speaker leads cleanly up toward `J10`.
2. **Install Sub-PCB Modules (`TP4056` & `MAX98357A`):**
   - Bolt the `MAX98357A` breakout module onto its M2 chassis bosses at `X = -33.5 mm` and `-20.5 mm`, `Y = 7.0 mm` (max height `Z = 6.00 mm`, leaving `5.20 mm` vertical clearance beneath the PCB).
   - Seat the `TP4056` charger carrier in the rear-lower bay (`Y = 29.5..53.5 mm`, `Z <= 5.30 mm`, `5.90 mm` below PCB) and route the SPDT rear power toggle (`Power_Switch_Bezel`) and optical lightpipes (`Cal_Lightpipe_Profile`, `Cal_Lightpipe_Status`) cleanly into the rear chassis ports.
3. **Install Brass Standoffs & 98mm Carrier PCB:**
   - Thread all `4x` M3 brass standoffs into the base bosses at exact `(+-32.00, +-24.00) mm` coordinates (`Z = 0.00..12.00 mm`).
   - Lower the circular `98.00 mm` Rev 2.0 Carrier PCB onto the standoffs (`5.20 mm` radial clearance to the `108.40 mm` inner wall). Align `J1` (USB-C) and `SW3` (`6x6 mm` right-angle button) directly with the rear chassis cutouts (`Y = +54..57 mm`), then torque `4x` M3 pan-head screws.
4. **Secure the Strain Relief Bridge:**
   - Place `aura_strain_clamp_printready.stl` across `Y = 18.9..55.6 mm` behind the `ESP32-S3-WROOM-1-N16R8` RF shield (`+0.15 mm` horizontal keepout behind the antenna zone) and fasten the top clamp bar with `2x` M2 bolts (`+-20.5, 23.5 mm`).
5. **18650 Battery Cradle:**
   - Insert the protected 3000mAh `18650` cell from the bottom service hatch (`aura_battery_door_printready.stl`), verify polarity, and keep `J12` (`JST-PH 2.0mm`) unplugged until Stage 4 bench shorts checks pass.

---

## 3. Stage 2: 3-DOF Neck Gimbal, 608ZZ Bearing & WS2812B Halo Ring

![Stage 2 Neck Gimbal and 608ZZ Turntable](../images/aura_day27_2_stage2_neck_gimbal_color.png)

1. **Neck Servo Plate (`aura_servo_bracket_printready.stl`):**
   - Mount the three `MG90S` servos (Pan at center turntable axis, Tilt-Left and Tilt-Right symmetrically aft/lateral) and pre-center all servo splines to `90 deg` PWM before installing horns.
2. **608ZZ Turntable & Wire Spine Sleeve (`aura_turntable_bearing_printready.stl`, `aura_cable_guides_printready.stl`):**
   - Press-fit the `608ZZ` steel bearing into the upper turntable race (`Z = 33.00..40.00 mm`).
   - Thread the `7.70 mm` OD cylindrical cable guide sleeve through the `8.00 mm` inner bearing bore (`0.15 mm` radial clearance). Never pull taut sharp bends across the bearing inner lip.
   - Mount the `AS5600` 12-bit magnetic encoder PCB over the pan shaft magnet and plug its 4-pin harness into `J9`.
3. **WS2812B Halo & Optical Diffuser (`aura_halo_diffuser_printready.stl`):**
   - Seat the 12-LED `WS2812B` ring cleanly on top of the neck bezel (`R = 46.0 mm`), route its 3-pin cable (`GND`, `+5V_SERVO`, `GPIO 38`) down to `J11`, and snap the frosted diffuser ring over it (`0.35 mm` axial gap beneath `AURA_Skull_Frame` at `Z = 44.40 mm`).
4. **Pushrod Linkages:**
   - Snap the two carbon pushrods onto the lower servo ball links (`(+-22, -14, 64) mm`) and upper skull receiver ball links (`(+-24, -10, 78) mm`) around the central gimbal pillar (`Z = 72.0 mm` pivot center).

---

## 4. Stage 3: Head Optics (`GC9A01`, `VL53L1X`, `INMP441`) & Magnetic Visor

![Stage 3 Head Optics and Magnetic Visor](../images/aura_day27_3_stage3_head_optics_color.png)

1. **Dual 1.28" GC9A01 IPS Displays:**
   - Seat Left and Right `GC9A01` breakout boards into `aura_skull_head_printready.stl` eye brackets. Route flexible `28 AWG` 8-wire SPI looms cleanly down the central cable spine to `J5` (`SPI2` Left) and `J6` (`SPI3` Right).
2. **ST VL53L1X Time-of-Flight Forehead Sensor:**
   - Mount the `VL53L1X` module inside the forehead pocket behind the dual-aperture silicone optical gasket (`0.8 mm` optical crosstalk baffle between Tx emitter and Rx receiver lenses) and route its 6-wire harness to `J7`.
3. **Dual INMP441 MEMS Spatial Microphones:**
   - Press the Left and Right `INMP441` cans flush into their silicone acoustic gaskets aligned to the side pinholes, setting `L/R` select pins opposite (`GND` = Left channel, `3V3` = Right channel) on the shared `I2S` mic loom to `J8`.
4. **Capacitive Crown Foil & Skull Cap (`aura_skull_cap_printready.stl`):**
   - Bond the copper foil touch plate under the crown dome recess, solder a single thin silicone lead from `Touch_Wire_Terminal_Lug` down to `TP1` (`GPIO 1` / `TOUCH1`), and snap `aura_skull_cap_printready.stl` closed.
5. **Magnetic Front Visor (`aura_face_visor_printready.stl`):**
   - Verify matching North/South magnet polarity across all 4 corner pockets so the visor snaps squarely into alignment without repelling.

---

## 5. Stage 4: Authoritative Wiring Harness & Header Pinout Reference

![Wire Harness Routing X-Ray](../images/aura_day27_4_harness_routing_xray.png)

Route all head looms (`J5`, `J6`, `J7`, `J8`) bundled cleanly inside `aura_cable_guides_printready.stl` down through the central `608ZZ` hollow shaft (`20 mm` slack service loop above the Strain Relief clamp bar so full `-25/+25 deg` pitch and `+-65 deg` pan never tug any JST/header crimps).

| Header | Target Subsystem | Pin-by-Pin Order (`Pin 1 -> N`) | Firmware GPIO (`pin_map.h`) | Wire Spec |
| :--- | :--- | :--- | :--- | :--- |
| **`J1`** | USB-C 16-Pin Sink | `GND`, `VBUS_RAW`, `CC1`, `D+`, `D-`, `CC2` | `GPIO 20 (D+)`, `GPIO 19 (D-)` | PCB direct (`F1` 2A PTC + `D2` TVS) |
| **`J2`** | Pan Servo (`MG90S`) | `1: GND`, `2: +5V_SERVO`, `3: PWM` | `GPIO 4` (`AURA_PIN_SERVO_PAN`) | `26-28 AWG` 3-pin servo loom |
| **`J3`** | Tilt-L Servo (`MG90S`) | `1: GND`, `2: +5V_SERVO`, `3: PWM` | `GPIO 5` (`AURA_PIN_SERVO_TILT_L`) | `26-28 AWG` 3-pin servo loom |
| **`J4`** | Tilt-R Servo (`MG90S`) | `1: GND`, `2: +5V_SERVO`, `3: PWM` | `GPIO 6` (`AURA_PIN_SERVO_TILT_R`) | `26-28 AWG` 3-pin servo loom |
| **`J5`** | Left `GC9A01` LCD (`SPI2`) | `1: GND`, `2: +3V3`, `3: SCLK`, `4: MOSI`, `5: RST`, `6: DC`, `7: CS`, `8: LEDK` | `12, 11, 14, 9, 10, 48(PWM)` | `28 AWG` 8-wire silicone ribbon |
| **`J6`** | Right `GC9A01` LCD (`SPI3`) | `1: GND`, `2: +3V3`, `3: SCLK`, `4: MOSI`, `5: RST`, `6: DC`, `7: CS`, `8: LEDK` | `18, 17, 14, 16, 15, 48(PWM)` | `28 AWG` 8-wire silicone ribbon |
| **`J7`** | `VL53L1X` ToF Sensor | `1: +3V3`, `2: GND`, `3: SCL`, `4: SDA`, `5: INT`, `6: XSHUT` | `42, 41, 47, 2` | `28 AWG` 6-wire head loom |
| **`J8`** | Dual `INMP441` Mics | `1: SCK`, `2: WS`, `3: DIN`, `4: GND`, `5: +3V3`, `6: GND` | `40, 39, 7` | `28 AWG` 6-wire head loom |
| **`J9`** | `AS5600` Pan Encoder | `1: +3V3`, `2: GND`, `3: SDA`, `4: SCL` | `41 (SDA)`, `42 (SCL)` | `28 AWG` 4-wire I2C loom |
| **`J10`** | `28mm 4-Ohm` Speaker | `1: SPK_P`, `2: SPK_N` | Driven via `MAX98357A` (`21, 43, 44`) | `22 AWG` twisted pair |
| **`J11`** | `WS2812B` 12-LED Halo | `1: GND`, `2: +5V_SERVO`, `3: DATA` | `GPIO 38` (`AURA_PIN_HALO_DATA`) | `24 AWG` 3-wire halo loom |
| **`J12`** | `18650` 3.7V Li-Ion Cell | `1: VBAT_CELL (+)`, `2: GND (-)` | `GPIO 3` (100k/100k `BATT_ADC`) | `22 AWG` `JST-PH 2.0mm` |
| **`TP1`** | Crown Copper Touch Foil | `1: TOUCH_HEAD` | `GPIO 1` (`AURA_PIN_HEAD_TOUCH`) | Single `28 AWG` flexible lead |

> WARNING: Confirm `GPIO 26..37` are left completely unconnected on any breakout rework; those lines drive the ESP32-S3 Octal PSRAM and Quad Flash.  
> WARNING: Double-check `J12` polarity (`Pin 1 = VBAT+`, `Pin 2 = GND`) before plugging in the 18650 Li-Ion pack, as JST-PH polarity varies across third-party battery holders.

---

## 6. Stage 5: Orthographic Stackup, First Power-On & Final Exhibition Closure

![Side Orthographic Stackup Blueprint](../images/aura_day27_5_side_ortho_stackup_cad.png)

1. **Dry Multimeter Pre-Power Check:**
   - With USB-C and `J12` battery disconnected, probe continuity across `+3V3` to `GND` and `+5V_SERVO` to `GND`. Confirm resistance is in kiloohms (charging `470 uF` cap ramps upward cleanly) and never shorted.
2. **Power-Up & Boot POST Verification:**
   - Leave `aura_torso_cowl_printready.stl` off initially. Plug a `5V 3A` USB-C supply into `J1` (`D2` USBLC6 protects D+/D-).
   - Monitor Serial (`115200` baud) during boot to verify `AuraPostSelfTest::runFullSuite()`:
     - `[PASS]` I2C ACK on `0x29` (`VL53L1X`), `0x6B` (`QMI8658C`), `0x36` (`AS5600`)
     - `[PASS]` `SPI2` & `SPI3` GC9A01 initialization & backlight `GPIO 48` PWM gate
     - `[PASS]` Crown touch noise `< 6%` pk-pk + servo micro-sweep holding `>= 3.25 V`
     - Halo ring flashes **emerald green (`0x00FF88`)** on clean pass.
   - Optionally attach `aura_post_jig_printready.stl` onto the front Demo Collar M4 ears to run fixed-distance `VL53L1X` ToF verification and confirm live telemetry via `http://<aura-ip>/api/post`.
3. **Final Jacket Closure & Desktop Stand:**
   - Snap `aura_torso_cowl_printready.stl` over the carrier perimeter locking the 4 cowl tabs, connect `J12` (`18650` battery), close the magnetic bottom hatch (`aura_battery_door_printready.stl`), and seat AURA-1 into `aura_desk_stand_printready.stl` (and `aura_demo_stand_printready.stl` bolted down with `4x M4` screws for booth exhibition).

![Completed Desktop Build](../images/aura_day27_6_complete_bench_build_cad.png)
