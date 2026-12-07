# AURA-1 Master Showcase Video Script, Exhibition Pitch & Booth Operations Guide

Author: Arfat Ansari  
Target Exhibition: Maker Faire Shenzhen 2026 (`Hack Club Fallen` Showcase)  
Firmware Baseline: ESP32-S3 Dual-Core (`v1.0` Pre-Freeze, SoftAP `192.168.4.1`, `PROFILE_SHENZHEN_EXPO`)

---

## 1. Elevator Pitch & Booth Hooks

### 15-Second Hallway Hook (Passersby)
> "This is AURA 1, an open-hardware desktop companion built on a custom circular ESP32-S3 carrier PCB. It tracks sound with dual MEMS mics, reads hand gestures with a forehead laser sensor, and purrs at 25 Hz on a zero-load 608ZZ bearing neck when you pet its head."

### 60-Second Reviewer & Maker Technical Pitch
1. **Why I Built It:** Commercial desktop robots feel stiff or cost hundreds of dollars. AURA 1 runs under 320 RMB (~$44.45 USD) in Shenzhen self-printed parts with full KiCad schematics, Gerbers, 15 print-ready STLs, and C++ firmware.
2. **Zero-Load 3-DOF Mechanical Neck:** The head weight rides on a central 608ZZ steel bearing turntable so three MG90S servos only apply torque via carbon pushrods and brass ball links, smoothed by 50 Hz cubic interpolation.
3. **Mixed-Signal Hardware Reliability:** A custom 98 mm 2-layer carrier PCB splits inductive 5V servo/LED power (backed by a 470 uF low-ESR capacitor, SS34 Schottky, and 2.0 A PTC fuse) from a low-noise Silergy SY8089 3.3V buck rail, with AO3401A power-path switchover to an 18650 Li-Ion battery.
4. **Live Exhibition Readiness:** A rear GPIO 13 button (`SW3`) toggles into `PROFILE_SHENZHEN_EXPO` for noisy halls, while `http://192.168.4.1/` serves real-time telemetry, balance diagnostics, and boot POST self-test JSON.

---

## 2. Live Exhibition Feature Demo Cue Sheet (90-Second Flow)

![Booth Exhibition Hero on Demo Stand Collar](../images/aura_day29_1_booth_showcase_hero_color.png)

| Time Cue | Visitor / Presenter Action | Observed Hardware & Firmware Response | Underlying Module |
| :--- | :--- | :--- | :--- |
| **0:00 - 0:15** | Power on or trigger reboot (`SW1`) | Halo flashes emerald (`0x00FF88`) on clean POST (`I2C 0x29/0x6B/0x36`, `SPI2/3`, servos >= `3.25V`); dual 240x240 IPS eyes wake at `60 FPS`. | `post_selftest.h`, `display_eyes.h` |
| **0:15 - 0:30** | Hold hand `15-40 cm` in front of forehead lens & swipe left/right | `VL53L1X` ToF spots visitor (`50 Hz`), locks smooth gaze tracking, or plays shy peek-a-boo when covered closely. | `gesture_engine.h`, `servo_smooth.h` |
| **0:30 - 0:45** | Snap fingers or speak to AURA-1's left or right side | Dual `INMP441` I2S mics compute interaural level difference and rotate the `608ZZ` pan base toward speaker. | `audio_dsp.h`, `kinematics.h` |
| **0:45 - 1:00** | Gently stroke the top skull dome (`GPIO 1` crown foil pad) | Eyes squint into happy arches (`MOOD_HAPPY`), halo warms amber, `MAX98357A` plays harmonic warble synced with `25 Hz` (`0.65-1.85 deg`) servo purr. | `petting_purr.h`, `voice_synth.h` |
| **1:00 - 1:15** | Unplug USB-C rear cable cleanly | `AO3401A` P-FET switches seamlessly onto internal `3000mAh` `18650` cell with zero ESP32-S3 brownout. | `power_mgr.h` |
| **1:15 - 1:30** | Detach front magnetic visor (`aura_face_visor_printready.stl`) + show SoftAP UI | Reveals recessed dual circular LCD bezels & ToF optical septum; phone browser shows live `/api/telemetry`, `/api/balance`, and `/api/post`. | `web_dashboard.h`, `nvs_calibration.h` |

---

## 3. Showcase Video Production Script (90 Seconds, 16:9 Landscape)

| Shot # | Time | Visual Framing & Camera Action | Voiceover / On-Screen Callout |
| :---: | :---: | :--- | :--- |
| **Shot 1** | 0:00 - 0:10 | Tight front 3/4 bench shot of AURA-1 waking up (`aura_day29_1`). Visor blinks awake, halo sweeps cyan. | "Meet AURA 1 -- an open-source 3-DOF companion robot built for Maker Faire Shenzhen 2026." |
| **Shot 2** | 0:10 - 0:24 | Side cutaway / snap-off magnetic visor revealing circular `GC9A01` screens & `VL53L1X` ToF sensor. | "Most small desk robots snap like toys. AURA 1 rides on a 608ZZ turntable with cubic ease-in motion." |
| **Shot 3** | 0:24 - 0:40 | Hand waves across forehead ToF + finger snap left/right; robot smoothly pans and nods. | "Laser distance sensing at 50 Hz and stereo INMP441 mics let AURA track visitors in real time." |
| **Shot 4** | 0:40 - 0:54 | Finger strokes skull crown; zoom onto happy squinted eyes + subtle `25 Hz` vibro-purr + amber halo. | "Stroke the crown capacitive foil and it purrs at 25 Hz through both audio and servo dither." |
| **Shot 5** | 0:54 - 1:10 | Quick pan to exploded CAD / Rev 2.0 `98mm` PCB overlay (`ESP32-S3`, `SY8089`, `TP4056`, `MAX98357A`). | "Powered by a custom 98mm circular PCB with ESD protection, 3.3V buck isolation, and auto battery switchover." |
| **Shot 6** | 1:10 - 1:22 | Pull USB-C cable while running; show phone browser on `192.168.4.1` displaying live telemetry & NVS profiles. | "Runs untethered on 18650 Li-Ion with one-click NVS Shenzhen Expo tuning over SoftAP." |
| **Shot 7** | 1:22 - 1:30 | AURA-1 packed inside `aura_travel_cradle_printready.stl`, then final wave on the booth collar + GitHub link. | "All KiCad Gerbers, 15 STLs, firmware, and assembly guides are open-source. Come see AURA 1 live." |

---

## 4. Maker Faire Shenzhen Booth Operations & Daily SOP

### A. Morning Pre-Open Bench Check (5 Minutes)
![Pre-Open Optical POST Jig Setup](../images/aura_day29_3_bench_calibration_jig_color.png)

1. Verify `aura_demo_stand_printready.stl` collar is bolted cleanly onto the tabletop demo base using `4x M4` socket screws (`0.40 mm` collar slip-fit engaged).
2. Snap `aura_post_jig_printready.stl` with matte-white paddle (`Post_Jig_Target_Insert`) onto the front M4 ears and power up from `5V 3A` USB-C tether.
3. Confirm Halo pulses **emerald green** (`POST PASS`) and verify `http://192.168.4.1/api/post` reports `0` hardware faults (`VL53L1X`, `QMI8658C`, `AS5600`, touch noise `< 6%`). Remove the optical jig before visitors arrive.
4. Confirm rear tactile button `SW3` (`GPIO 13`) is in **`PROFILE_SHENZHEN_EXPO`** (Slot 1: `#40EBFF` high-visibility cyan glow, touch threshold `0.68` to ignore humid hall false triggers).

### B. Crowd Fault & Recovery Cheat Sheet

| Symptom Observed at Booth | Likely Cause | 10-Second Recovery Action |
| :--- | :--- | :--- |
| Halo flashes **crimson (`0xFF2244`)** at boot | Loose I2C jumper (`J7` ToF / `J9` Encoder) after transport | Power off, pop off visor/cowl, check `J7`/`J9` seating (`http://192.168.4.1/api/post`), reboot (`SW1`). |
| Crown petting feels oversensitive in crowded/humid hall | Ambient static / sweaty palm drift on `GPIO 1` foil | Short-press `SW3` (`GPIO 13`) to ensure `PROFILE_SHENZHEN_EXPO` (`0.68` threshold), or tune live via `192.168.4.1`. |
| Head nods slightly sluggish after 3+ hours nonstop | Active thermal slew derating (`diagnostics.h` protection) | Check `192.168.4.1/api/diagnostics` or give servos a 2-minute idle break on `5V 3A` USB-C. |
| Eyes freeze on dark screen when cable bumped | Weak USB-A wall brick or unseated `J12` battery lead | Switch to dedicated `5V 3A` USB-C adapter (`J1`) and verify `18650` cell voltage (`> 3.5V`) in telemetry. |

### C. Overnight Packing & Transit Protocol

![Transit Cradle Protective Mode](../images/aura_day29_2_transit_cradle_mode_color.png)

1. Slide Rear SPDT Power Switch OFF and confirm bottom magnetic battery hatch (`aura_battery_door_printready.stl`) is closed or remove the `18650` cell inside an insulated case for air transit compliance.
2. Lower AURA-1 straight into `aura_travel_cradle_printready.stl` until both foam-lined twin gooseneck towers (`Cradle_Foam_Bumper_L/R`) brace the skull sides (`0` neck gimbal bending load).

![Transit Cradle Side Orthographic Clearance](../images/aura_day29_5_transit_cradle_ortho_cad.png)
![Optical Test Jig Co-Axial Alignment CAD](../images/aura_day29_6_post_jig_optical_alignment_cad.png)
