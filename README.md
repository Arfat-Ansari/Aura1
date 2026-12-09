# AURA 1 - Autonomous Desktop Companion Robot

Author: Arfat Ansari
Target: Maker Faire Shenzhen 2026 / Hack Club Fallen

This is AURA 1, my autonomous companion robot project. I am building this because I wanted an animatronic companion sitting on my desk that actually feels responsive and alive when I am working or talking, instead of just sitting there like a static piece of plastic.

Most commercial desktop robots either cost hundreds of dollars or their neck movements look so jerky and robotic like a toy servo snapping around. My goal with AURA 1 is to build an open hardware companion robot with smooth organic motion, expressive circular color screens, real time laser distance sensing, and sound reactivity, all running on an ESP32-S3 microcontroller.

## What It Does

- 3-DOF Kinematic Head: The head moves in 3 axes (pan left/right, pitch up/down, roll tilt sideways) driven by three TowerPro MG90S metal gear servos linked with carbon fiber pushrods and brass ball joints on a central 608ZZ bearing turntable.
- Capacitive Petting and Purr: A capacitive touch zone across the skull top detects human hand petting. When stroked, the servos do a subtle 25Hz haptic purr vibration, the eyes squint into happy anime arches, and the neck halo glows warm amber.
- Dual Round Color Eyes: Two GC9A01 1.28 inch 240x240 circular IPS LCD screens running at 60 FPS over dual SPI channels. The eyes have animated pupils that dilate, blink, and track movement with natural saccades.
- Laser Distance Perception: An ST VL53L1X time-of-flight laser distance sensor on the forehead reads ranges up to 4 meters, so the robot knows when someone is sitting in front of it and turns to look at them.
- Sound Reactive: An INMP441 I2S digital MEMS microphone streams audio over DMA with real time FFT beat detection, allowing the robot to nod or react to music and voices.
- Emotion Halo: A 12-LED WS2812B RGB halo ring around the neck turntable gives ambient emotional color feedback.
- Custom Power Stage: High efficiency Silergy SY8089 synchronous step-down buck converter stepping 5V down to a stable 3.3V logic rail with under 2mV ripple, paired with a 470uF low-ESR bulk reservoir capacitor and Schottky diode isolation so servo stall current spikes never drop the logic rail or reset the microcontroller.

## Project Structure

```text
Aura1/
  cad/
    aura_base_chassis_printready.stl      # Base chassis with PCB standoffs and inspection cutout
    aura_skull_head_printready.stl        # Head skull frame with eye recesses and ToF mount
    aura_servo_bracket_printready.stl     # Internal neck servo mounting plate with M2 screw bosses
    aura_turntable_bearing_printready.stl # 608ZZ bearing turntable with central wire pass-through
    aura_face_visor_printready.stl        # Magnetic front face visor cowling with 4x magnet pockets
    aura_skull_cap_printready.stl         # Upper skull dome cap with touch pad mount and rear vents
    aura_halo_diffuser_printready.stl     # Neck turntable halo light optical diffuser ring
    aura_torso_cowl_printready.stl        # Torso mid-body cosmetic enclosure jacket with cooling louvers
    aura_cable_guides_printready.stl      # Turntable neck cable harness guide and strain relief sleeve
    aura_desk_stand_printready.stl        # Anti-vibration desktop weighted docking stand with acoustic cutout
    aura_battery_door_printready.stl      # Quick-release magnetic battery service hatch door
    aura_strain_clamp_printready.stl      # Internal chassis wire strain-relief bridge and calibration switch mount
    aura_travel_cradle_printready.stl     # Snap-fit transit travel cradle and gimbal neck stabilization dock
    aura_demo_stand_printready.stl        # M4-bolted exhibition booth retention collar around desktop stand
    aura_post_jig_printready.stl          # Detachable front M4 optical calibration target paddle jig
    aura_assembly.blend                   # Full Blender 4.2 parametric 3D CAD assembly
  docs/
    ASSEMBLY_GUIDE.md                     # Illustrated stage-by-stage assembly and J1-J12 harness manual
    DEMO_SCRIPT.md                        # 90-second live cue sheet, video storyboard, and booth SOP
    SUBMISSION_CHECKLIST.md               # Final pre-submission QA matrix across CAD, PCB, and firmware
  hardware/
    circuit_architecture.md               # Complete electrical power and PCB design specification
    pcb/
      aura_carrier_board.kicad_pcb        # Production KiCad 2-layer carrier board layout (0 DRC)
      aura_carrier_board.kicad_sch        # Complete KiCad 7/8 electrical schematic (125 symbols, 224 wires)
      aura_carrier_board.kicad_pro        # KiCad/EasyEDA Pro import project linking schematic and PCB
      aura_carrier_board.epro             # EasyEDA Pro project metadata descriptor
      aura_carrier_board_easyeda.zip      # Complete zipped KiCad/EasyEDA source archive
      aura_carrier_board_gerbers.zip      # Production RS-274X Gerber + Excellon drill pack
      gerber/                             # Unpacked 2-layer Gerber, mask, silk, paste, and drill files
      mechanical_clearance_report.md      # Verified CAD-to-PCB alignment and clearance audit table
      aura_pcb_populated_3d.blend         # Populated 3D carrier motherboard Blender CAD model
      jlcpcb_bom.csv                      # SMT manufacturing BOM with LCSC part numbers
      jlcpcb_cpl.csv                      # SMT Pick-and-Place component centroid coordinates
      aura_pcb_layout_2d.png              # 2D PCB layout blueprint
      drc_report_final.txt                # Zero DRC verification report
    schematics/
      aura_carrier_board.kicad_sch        # Importable schematic source file (KiCad / EasyEDA Pro)
      aura_schematic_full.png             # System electrical reference sheet
  firmware/
    platformio.ini                        # PlatformIO configuration for ESP32-S3
    include/
      servo_smooth.h                    # Cubic easing servo motion engine
      display_eyes.h                    # Dual GC9A01 60 FPS eye rendering and saccades
      kinematics.h                      # 3-DOF spherical pushrod kinematics math
      emotion_engine.h                  # State machine for idle, alert, and tracking behaviors
      petting_purr.h                    # Capacitive touch filtering and 25Hz purr vibration
      sensors.h                         # VL53L1X ToF, touch, and microphone polling
      halo_leds.h                       # 12-LED WS2812B RGB halo animations
      audio_dsp.h                       # INMP441 I2S microphone sampling and FFT
      gesture_engine.h                  # ST VL53L1X multi-zone optical gesture and peek-a-boo
      power_mgr.h                       # 18650 Li-ion battery ADC monitoring and power states
      behavior_engine.h                 # Autonomous desktop personality and sleep/wake engine
      exploration_engine.h              # Autonomous environmental exploration and ambient gaze engine
      espnow_mesh.h                     # Multi-robot ESP-NOW peer handshake and swarm interaction
      web_dashboard.h                   # Wireless SoftAP telemetry and calibration dashboard
      sleep_manager.h                   # Deep-sleep power optimization and sub-12mA wake stubs
      nvs_calibration.h                 # Wear-leveled NVS flash calibration trims and dual profiles
      diagnostics.h                     # Continuous 4-hour thermal burn-in monitor and FreeRTOS profiling
      balance_validator.h               # Center-of-gravity kinematics balance and sag margin validator
      post_selftest.h                   # Boot-time I2C, SPI2/3, touch EMI, and servo micro-sweep POST
      pin_map.h                         # Authoritative Rev 2.0 PCB-to-firmware GPIO pin matrix
    src/
      main.cpp                          # Dual-core FreeRTOS main loop and task scheduler
  images/
    aura_day23_1_color_petting_affection_pose.png # AURA-1 in warm golden-amber capacitive petting affection pose
    aura_day23_2_color_rev2_pcb_populated_macro.png # Close-up of populated Rev 2.0 carrier motherboard inside lower tub
    aura_day23_3_color_affection_curious_lean.png # Post-petting fond lean expression driven by affectionCharge decay
    aura_day23_4_design_rev2_pcb_wireframe.png # 3D CAD wireframe blueprint of populated Rev 2.0 carrier motherboard
    aura_day23_5_design_rev2_pcb_routing_2d.png # Rev 2.0 98mm 2-layer circular carrier PCB blueprint with 39 BOM parts
    aura_day23_6_design_exploded_rev2_board_iso.png # Exploded CAD isometric stack highlighting Rev 2.0 carrier hardware
    aura_day22_1_color_travel_cradle_showcase.png # AURA-1 locked inside protective transit travel cradle and gimbal yoke
    aura_day22_2_color_gimbal_lock_closeup.png # Macro closeup of gooseneck side bumper pads and rear USB-C burn-in window
    aura_day22_3_color_thermal_burnin_active.png # Warm amber thermal-monitoring aura pulse during continuous bench burn-in
    aura_day22_4_design_travel_cradle_wireframe.png # CAD orthographic wireframe of transit cradle shell, TPU pads, and vent slots
    aura_day22_5_design_thermal_airflow_cutaway.png # Cross-section cutaway proving convection airflow and rear port clearance
    aura_day22_6_design_exploded_transit_stack_iso.png # Exploded CAD stack from cradle feet through chassis, bridge, and cowl
    aura_day21_1_color_nvs_calibration_showcase.png # AURA-1 aligned at zero datum alongside SoftAP NVS calibration telemetry
    aura_day21_2_color_strain_bridge_closeup.png # Macro inside torso showing strain-relief arch bridge and M3 standoff mounting
    aura_day21_3_color_expo_profile_active.png # Active Shenzhen Expo booth profile with electric cyan halo and alert pose
    aura_day21_4_design_strain_clamp_wireframe.png # CAD wireframe blueprint of strain-relief bridge, saddle channels, and lightpipes
    aura_day21_5_design_internal_routing_cutaway.png # Internal chassis stack cutaway verifying ESP32-S3 RF and bearing clearance
    aura_day21_6_design_exploded_cal_chassis_iso.png # Exploded CAD view of base, carrier PCB, strain bridge, clamp bar, and cowl
    aura_day20_1_color_sleep_mode_showcase.png # AURA-1 in quiescent deep-sleep standby with dimmed halo and drooped head pose
    aura_day20_2_color_battery_door_closeup.png # Undercarriage macro closeup of magnetic quick-release battery service door
    aura_day20_3_color_wake_stub_reaction.png # Instantaneous capacitive wake event transitioning companion to active tracking
    aura_day20_4_design_battery_door_wireframe.png # Technical orthographic wireframe of battery hatch showing N52 magnet pockets and hinge tabs
    aura_day20_5_design_deep_sleep_power_cutaway.png # Section cutaway highlighting power rail gating and RTC controller domains
    aura_day20_6_design_exploded_battery_chassis_iso.png # Exploded CAD view of 18650 cell, EVA foam pad, magnetic door, and chassis floor
    aura_day19_1_color_multi_robot_showcase.png # Dual AURA-1 robots interacting over low-latency ESP-NOW peer mesh
    aura_day19_2_color_desk_stand_closeup.png # Macro beauty closeup of weighted desktop docking stand
    aura_day19_3_color_peer_sync_halo_pose.png # Robot responding to peer social greeting with electric violet halo
    aura_day19_4_design_desk_stand_wireframe.png # CAD technical elevation showing acoustic notch and ballast cavity
    aura_day19_5_design_peer_rf_architecture.png # CAD cutaway view of ESP32-S3 inverted-F antenna RF clearance
    aura_day19_6_design_exploded_stand_chassis_iso.png # Exploded CAD view of silicone pads, stand, and chassis
    aura_day18_1_color_exploration_showcase.png # Robot in active inquisitive environmental exploration pose
    aura_day18_2_color_cable_guide_closeup.png # Macro beauty closeup of turntable cable guide sleeve
    aura_day18_3_color_ambient_tracking_pose.png # Robot adapting to room lighting with wide curious gaze
    aura_day18_4_design_cable_guide_wireframe.png # CAD technical elevation of cable guide bellmouth and flange
    aura_day18_5_design_neck_wiring_cutaway.png # CAD cutaway showing wire harness protected inside 608ZZ bore
    aura_day18_6_design_exploded_neck_assembly.png # Exploded CAD view of base, bearing, guide sleeve, turntable
    aura_day17_1_color_dualcore_showcase.png # Full robot in active dual-core FreeRTOS multitasking pose
    aura_day17_2_color_torso_cowl_closeup.png # Macro closeup of torso mid-body cowl and cooling louvers
    aura_day17_3_color_freertos_task_telemetry.png # Robot next to telemetry monitor showing Core 0 and Core 1 load
    aura_day17_4_design_torso_cowl_wireframe.png # CAD technical elevation view of torso cowl geometry
    aura_day17_5_design_dualcore_task_architecture.png # CAD cutaway view showing internal dual-core carrier PCB
    aura_day17_6_design_exploded_torso_assembly.png # Exploded CAD view of torso chassis, cowl, diffuser, turntable
    aura_day16_1_color_halo_diffuser_showcase.png # Full robot with frosted halo diffuser glowing neon cyan
    aura_day16_2_color_dashboard_phone_view.png # Macro beauty shot of robot on desk next to phone UI
    aura_day16_3_color_live_trim_pose.png       # Robot responding to wireless calibration with purple aura
    aura_day16_4_design_diffuser_ring_wireframe.png # CAD elevation & optical wall thickness of diffuser ring
    aura_day16_5_design_neck_turntable_diffuser_cutaway.png # CAD cutaway showing LED ring inside channel
    aura_day16_6_design_exploded_chassis_diffuser_iso.png # Exploded CAD view of base, ring, diffuser, bearing
    aura_day15_1_color_petting_purr_showcase.png # Full robot in happy petting state with amber glow
    aura_day15_2_color_skull_dome_rear_iso.png  # Color 3/4 rear isometric view of skull dome & vents
    aura_day15_3_color_head_complete_assembly.png # Beauty perspective shot of fully enclosed head
    aura_day15_4_design_skull_cap_wireframe.png # CAD top elevation & curvature analysis of skull dome
    aura_day15_5_design_touch_pad_cutaway.png   # CAD cutaway showing internal capacitive copper sensor
    aura_day15_6_design_head_snap_fit_iso.png   # CAD exploded view of 4x snap tabs and skull interface
    aura_day14_1_color_visor_showcase.png       # Full finished robot showcase with magnetic visor
    aura_day14_2_color_visor_detachment.png     # Perspective view showing magnetic snap pins and modularity
    aura_day14_3_color_deep_sleep_pose.png      # Color render of autonomous deep sleep pose with drooped head
    aura_day14_4_design_visor_front_wireframe.png # CAD front engineering layout of bezels and apertures
    aura_day14_5_design_magnet_pockets_iso.png  # CAD rear view of visor magnet pockets and locating pins
    aura_day14_6_design_exploded_head_assembly.png # CAD exploded view of skull, screens, magnets, and visor
    aura_day13_1_color_untethered_showcase.png  # Full untethered cordless robot showcase render
    aura_day13_2_color_usbc_rear_closeup.png    # Macro closeup of rear USB-C charging port and power switch
    aura_day13_3_color_low_battery_reaction.png # Color render of low-battery tired eye droop and amber warning
    aura_day13_4_design_battery_cradle_cutaway.png # CAD cutaway showing 18650 cell in cradle and TP4056
    aura_day13_5_design_power_stage_layout.png  # Top-down CAD engineering view of complete power stage layout
    aura_day13_6_design_rear_port_iso.png       # Isometric CAD view of rear chassis skirt and ports
    aura_day12_1_color_gesture_showcase.png     # Full robot interactive optical gesture showcase render
    aura_day12_2_color_optical_baffle_closeup.png # Macro closeup of forehead optical ToF sensor and septum
    aura_day12_3_design_optical_cutaway.png     # CAD cutaway showing internal VL53L1X board and gasket
    aura_day12_4_design_multizone_geometry.png  # Front engineering CAD view showing multi-zone optical geometry
    aura_day12_5_color_peekaboo_reaction.png    # Color render showing shy peek-a-boo interaction pose
    aura_day12_6_design_optical_module_iso.png  # CAD isometric engineering view of forehead optical module
    aura_day11_1_color_spatial_tracking.png     # Full showcase render with spatial sound tracking pose
    aura_day11_2_color_mic_port_closeup.png     # Macro closeup of stereo acoustic mic port on visor
    aura_day11_3_design_stereo_mic_cutaway.png  # CAD cutaway showing internal INMP441 board and gasket
    aura_day11_4_design_spatial_acoustic_baseline.png # Front engineering CAD view of 80mm acoustic baseline
    aura_day10_full_showcase.png          # Day 10 full robot showcase render with acoustic speaker grill
    aura_day10_speaker_closeup.png        # Day 10 macro view of 9-slot acoustic sound grill
    aura_day10_cad_acoustic_cavity.png    # Day 10 CAD cutaway showing internal 28mm speaker pocket
    aura_day10_cad_max98357a_mount.png    # Day 10 CAD view of MAX98357A amplifier floor standoffs
    aura_day9_full_showcase.png           # Full 3/4 showcase render in happy resting pose
    aura_day9_petting_amber_glow.png      # Warm amber halo glow during petting reaction
    aura_day9_head_touchpad_closeup.png   # Close-up of head touch zone and happy eye displays
    aura_day9_turntable_assembly.png      # Technical view of 608ZZ bearing turntable
    aura_day9_purr_kinematics.png         # Frontal view showing neck tilt and purr flutter
    aura_day8_full_showcase.png           # Day 8 full showcase render
    aura_day8_eye_closeup.png             # Day 8 eye closeup
    aura_day8_internal_bracket.png        # Day 8 internal servo bracket
  .gitignore
  README.md
```

## Hardware and Components

1. Microcontroller: ESP32-S3-WROOM-1-N16R8 (Xtensa Dual-Core 240MHz, 16MB Flash, 8MB PSRAM)
2. Displays: 2x GC9A01 1.28 inch 240x240 Round IPS LCD Modules (SPI)
3. Actuators: 3x TowerPro MG90S Metal Gear Micro Servos (1x Pan, 2x Differential Tilt)
4. Bearing: 1x 608ZZ Radial Ball Bearing (8mm ID, 22mm OD, 7mm Height)
5. Linkages: 2x 2.0mm Carbon Fiber Pushrods with M2 Brass Ball Joints
6. Distance Sensor: ST VL53L1X Time-of-Flight Laser Sensor (I2C)
7. Audio: TDK InvenSense INMP441 Omnidirectional Digital I2S MEMS Microphone
8. Emotion Lighting: 12x WS2812B 5050 Addressable RGB LEDs
9. Power Converter: Silergy SY8089 2A 1.5MHz Synchronous Step-Down Buck Converter (5V to 3.3V)
10. Capacitors: 470uF 16V Low-ESR Bulk Electrolytic + 2x 22uF X5R Ceramic Smoothing
11. Hardware: M3 Brass Threaded Inserts, M3 Brass Hex Standoffs, M2 Mounting Screws

## Pinout and Wiring

ESP32-S3 GPIO mapping for the carrier board:

| Function | GPIO Pin | Bus / Protocol | Notes |
|---|---|---|---|
| Servo Pan | GPIO 4 | LEDC PWM Ch0 | Base horizontal turntable |
| Servo Tilt Left | GPIO 5 | LEDC PWM Ch1 | Left pushrod actuator |
| Servo Tilt Right | GPIO 6 | LEDC PWM Ch2 | Right pushrod actuator |
| Left Eye MOSI | GPIO 11 | SPI2 (FSPI) | Shared SPI data line |
| Left Eye SCLK | GPIO 12 | SPI2 (FSPI) | Shared SPI clock line |
| Left Eye CS | GPIO 13 | GPIO Out | Chip select left display |
| Right Eye CS | GPIO 14 | GPIO Out | Chip select right display |
| Display DC | GPIO 9 | GPIO Out | Shared Data/Command select |
| Display RST | GPIO 10 | GPIO Out | Shared Hardware reset |
| Display Backlight | GPIO 21 | LEDC PWM Ch3 | 2N7002 MOSFET brightness control |
| I2C SDA (Sensors) | GPIO 47 | I2C Bus | 4.7k pull-up to 3.3V |
| I2C SCL (Sensors) | GPIO 48 | I2C Bus | 4.7k pull-up to 3.3V |
| VL53L1X XSHUT | GPIO 2 | GPIO Out | Sensor hardware enable |
| VL53L1X INT | GPIO 18 | GPIO Interrupt | New measurement alert |
| I2S Mic SCK (Clock) | GPIO 40 | I2S Audio In | Shared bit clock for dual INMP441 mics |
| I2S Mic WS (L/R) | GPIO 38 | I2S Audio In | Shared word select line |
| I2S Mic SD (Data) | GPIO 39 | I2S Audio In | Time-multiplexed stereo I2S data in |
| Mic Left L/R Pin | GND | Hardware Tie | Configures left mic to left I2S slot |
| Mic Right L/R Pin | 3.3V | Hardware Tie | Configures right mic to right I2S slot |
| RGB Halo Ring | GPIO 48 | RMT Peripheral | WS2812B 800kHz single-wire data |
| Touch Head Petting | GPIO 1 | Capacitive Touch | Touch 1 sensing through skull |
| I2S Speaker BCLK | GPIO 42 | I2S Audio Out | Bit clock line to MAX98357A amplifier |
| I2S Speaker LRCLK | GPIO 41 | I2S Audio Out | Word select line to MAX98357A amplifier |
| I2S Speaker DIN | GPIO 21 | I2S Audio Out | Serial PCM audio data to MAX98357A amplifier |
| Battery Voltage Sense | GPIO 3 | ADC1_CH2 | 100k/100k precision voltage divider (2.0x ratio) |
| TP4056 Charge Status | GPIO 8 | GPIO In | Active-low charging indicator from TP4056 STAT |

## Voice and Acoustic Subsystem

AURA 1 features a fully procedural voice engine and dedicated hardware acoustic subsystem:

1. Acoustic Hardware Enclosure:
   - 28mm 4-ohm 3W micro-speaker mounted with a 20-degree forward tilt toward the desktop surface.
   - 9-slot radial acoustic sound grill cut into the lower front perimeter of the base chassis to project sound outward without muffling.
   - Enclosed resonance chamber baffle providing back-volume isolation to eliminate acoustic phase cancellation and preserve warm low-mid harmonics.
   - Dedicated chassis floor boss mounting for a MAX98357A I2S Class D mono amplifier breakout board right beside the main circular carrier PCB.

2. Procedural Speech Synthesis (firmware/include/voice_synth.h):
   - Generates responsive robotic vocalizations in real time directly on the ESP32-S3 using mathematical frequency sweeps, harmonic overtone mixing, and ADSR amplitude envelopes.
   - Sound categories:
     * Happy Chirp: Ascending Wall-E style cheerful arpeggio trill with 22Hz vibrato.
     * Curious Trill: Inquisitive rising inflection for when objects are detected nearby.
     * Purr Warble: Warm 25Hz amplitude-modulated harmonic drone synced with physical servo petting.
     * Startled Squeak: Fast exponential downward drop for sudden loud noises or table impacts.
     * Confirm Chime: Clean two-tone musical bell (C6 to G6) acknowledging voice input.
     * Sleep Sigh: Slow descending filtered sine breath when the robot drifts to sleep.
   - Zero SD-card overhead: All audio is synthesized algorithmically in RAM and streamed over I2S DMA buffers.

3. Audio-Reactive Expressions:
   - Real-time amplitude envelope tracking (`getAudioLevel()`) and pitch detection (`getPitchRatio()`).
   - The dual GC9A01 eye displays dynamically squash and lift on high vocal notes.
   - The 12-LED neck halo ring flares in brightness synchronously with robot vocal volume.

## 3D Printing

All main structural parts are in the cad directory and ready to slice:

1. Base Chassis (`aura_base_chassis_printready.stl`):
   - Material: PETG (recommended for strength around the bearing pocket)
   - Layer height: 0.20mm
   - Perimeters: 3 or 4 walls
   - Infill: 25% gyroid
   - Note: Features 9 precision acoustic sound slots on the lower front skirt, an internal 28mm speaker pocket with sealing gasket ridge, mounting standoffs for the MAX98357A amplifier, a horizontal 18650 Li-ion battery retaining cradle with snap-fit ribs, rear USB-C charging receptacle cutout, power slide switch pocket, and 4x M3 PCB standoffs matching EasyEDA coordinates (64.0mm x 48.0mm).

## Battery Power and Charging Subsystem

AURA 1 is completely untethered and cordless, powered by an internal rechargeable lithium-ion power stage:

1. 18650 Battery Cell and Retention:
   - Houses a standard 18650 3.7V 3000mAh cylindrical Li-ion cell seated horizontally across the center-rear floor of the base chassis.
   - The chassis floor features molded semi-circular cradle ribs and flexible snap-fit retention clips to secure the cell against high-velocity head pan inertia without rattling.
   - A dedicated rear skirt aperture accommodates a flush USB-C charging port and miniature SPDT slide power switch.

2. Charge Management and Power Architecture:
   - TP4056 1A constant-current / constant-voltage (CC/CV) lithium charge management IC with internal thermal regulation and automatic recharge threshold.
   - Powers the high-efficiency Silergy SY8089 synchronous step-down buck converter to step battery voltage (3.2V - 4.2V) to a stable 3.3V logic rail.
   - Dedicated 470uF low-ESR bulk reservoir capacitor absorbs dynamic current spikes drawn by the three metal-gear servos so the ESP32-S3 microcontroller never experiences brownout resets.

3. Voltage Sensing and Low-Battery Protection (firmware/include/power_mgr.h):
   - 100k / 100k precision 1% resistor voltage divider connects the battery rail to ESP32-S3 ADC1_CH2 (GPIO 3).
   - A 50Hz rolling exponential moving average filter (alpha = 0.05) filters out high-frequency servo noise and transient voltage sags.
   - Multi-segment linear interpolation calculates battery state-of-charge percentage (100% at 4.20V down to 0% at 3.25V).
   - State machine triggers low-power behaviors:
     * Normal State (> 3.42V): Full interactive animation, vibrant cyan neck halo.
     * Low Battery State (3.25V - 3.42V): Robot enters tired mood (`MOOD_LOW_BATTERY`), cocks head down, eyes droop with sleepy heavy squinting, and neck halo pulses a gentle amber warning.
     * Critical Cutoff (< 3.25V): Disables servo PWM signals, saves perception state, and enters deep sleep to prevent battery over-discharge damage.

2. Head Skull (`aura_skull_head_printready.stl`):
   - Material: Tough PLA or PETG (White)
   - Layer height: 0.16mm or 0.20mm
   - Infill: 20% gyroid
   - Note: Features curved 7.5mm bevels for an aerodynamic helmet profile with recessed mounting pockets for the dual GC9A01 displays, twin 1.8mm acoustic microphone ports on the visor temples at an 80mm baseline, internal silicone vibration damping gasket seats, and mounting slots for dual INMP441 MEMS sensor boards.

## Spatial Hearing and Directional Sound Localization

AURA 1 uses a stereo pair of TDK InvenSense INMP441 omnidirectional I2S digital MEMS microphones to track sounds and orient its head toward whoever is speaking:

1. Acoustic Baseline and Mechanical Isolation:
   - Microphones are spaced 80mm apart across the visor temples (X = -40.0mm and X = +40.0mm at eye height Z = 84.0mm).
   - Each microphone communicates with the outside world through a 1.8mm acoustic aperture pinhole surrounded by a protective bezel ring.
   - 2.5mm silicone vibration decoupling gaskets sit between the INMP441 PCB and the 3D-printed skull wall, isolating the MEMS sensing element from mechanical servo vibration transmitted through the neck frame.

2. Digital Signal Processing (firmware/include/audio_dsp.h):
   - Both microphones share the I2S clock lines (SCK on GPIO 40, WS on GPIO 38) and time-multiplex their 24-bit audio data onto a single shared SD line (GPIO 39).
   - An adaptive noise floor tracker continuously learns ambient background room noise using an exponential decay filter (decay factor 0.995).
   - Real-time Interaural Level Difference (ILD) calculation compares the root-mean-square energy between left and right channels:
     `ILD = (EnergyRight - EnergyLeft) / (EnergyRight + EnergyLeft)`
   - Computes sound arrival azimuth from -90 degrees (full left) to +90 degrees (full right).
   - A 0.14 ILD deadband threshold filters out ambient room reflections and servo motor hum so the head does not jitter unnecessarily.

3. Auditory Gaze Tracking (firmware/include/emotion_engine.h):
   - When a sudden sound, voice, or clap exceeds the noise floor threshold, the robot transitions to listening mode (`MOOD_LISTENING`).
   - The neck pan servo rotates smoothly to center the robot on the sound source.
   - The head cocks with an inquisitive roll angle (8.5 degrees tilt toward the sound origin).
   - The dual GC9A01 pupils dart toward the speaker (+-2.5mm saccadic pupil translation) before the neck finishes turning, replicating natural human auditory gaze reflexes.

## Optical Gesture Recognition and Multi-Zone ToF Interaction

AURA 1 uses the multi-zone Region of Interest (ROI) capabilities of the ST VL53L1X time-of-flight laser sensor on its forehead to achieve optical swipe and proximity gesture recognition without requiring an onboard camera:

1. Anti-Crosstalk Optical Baffle Hardware:
   - In real-world ToF ranging, infrared light from the 940nm VCSEL laser emitter can scatter through front cover materials directly into the SPAD receiver array, producing severe distance errors (optical cross-talk).
   - A dedicated 0.8mm vertical dividing septum is molded between the Tx and Rx optical channels at the forehead aperture, providing total physical photon isolation.
   - Chamfered conical aperture bezels (27-degree FOV matching the sensor cone) prevent internal chassis reflections.
   - An internal black silicone optical gasket seals the VL53L1X module against the inner skull wall.

2. Multi-Zone Spatial Scanning (firmware/include/gesture_engine.h):
   - The 16x16 SPAD array is dynamically re-addressed at 50Hz, alternating between a Left zone (center SPAD 199, 8x16 matrix) and a Right zone (center SPAD 231, 8x16 matrix).
   - By tracking temporal entry deltas between the two zones (40ms to 450ms window), the firmware identifies horizontal hand swipe directions:
     * Left-to-right swipe (`GESTURE_SWIPE_RIGHT`): Robot follows the user hand motion with a smooth pan right and curious double-chirp.
     * Right-to-left swipe (`GESTURE_SWIPE_LEFT`): Robot smoothly turns its neck left to follow the gesture.

3. Interactive Peek-a-boo Game:
   - When a user puts their hand over the robot eyes and forehead (< 60mm distance across both zones for > 250ms), the robot enters peek-a-boo cover state (`GESTURE_PEEKABOO_COVER`). The head lowers slightly and the dual GC9A01 eyes squint closed with a quiet inquisitive trill.
   - When the user suddenly pulls their hand away (`GESTURE_PEEKABOO_REVEAL`), the robot springs up (+12 degrees pitch), pupils dilate wide in excitement, the 12-LED neck halo pulses bright violet, and a celebratory Wall-E style chirp plays.

3. Internal Servo Bracket (`aura_servo_bracket_printready.stl`):
   - Material: Tough PLA or PETG
   - Layer height: 0.16mm
   - Infill: 30% gyroid
   - Note: Features 3x pockets to secure MG90S servos rigidly inside the neck with M2 screw bosses and a central cable channel for display ribbon cables.

4. Turntable Bearing Mount (`aura_turntable_bearing_printready.stl`):
   - Material: PETG
   - Layer height: 0.16mm
   - Infill: 40% gyroid for rigid bearing retention
   - Note: Houses the central 608ZZ radial bearing with a 6.0mm hollow center channel for display and sensor wiring pass-through.

5. Magnetic Face Visor Cowling (`aura_face_visor_printready.stl`):
   - Material: Matte Dark PETG or Tough PLA
   - Layer height: 0.16mm
   - Infill: 30% gyroid
   - Note: Features 4x internal neodymium magnet pockets (3.0mm diameter x 1.5mm depth) for tool-less snap-fit removal, twin 26.5mm circular eye bezels with 45-degree chamfers, VL53L1X laser aperture slot, and dual microphone acoustic horn entry ports.

6. Upper Skull Dome Cap (`aura_skull_cap_printready.stl`):
   - Material: Tough White PLA or PETG
   - Layer height: 0.16mm
   - Infill: 25% gyroid
   - Note: Encloses the top crown and rear of the head with 4x internal snap-fit tabs, internal 42x34mm capacitive touch foil mounting pocket, and rear horizontal ventilation slots.

7. Neck Halo Light Diffuser Ring (`aura_halo_diffuser_printready.stl`):
   - Material: Translucent or Frosted White PETG
   - Layer height: 0.16mm (concentric wall alignment for maximum light diffusion)
   - Infill: 100% solid thin-wall (1.4mm thickness)
   - Note: Encloses the 12x WS2812B RGB halo ring around the neck turntable with a convex toroidal diffusing crown, blending point-source glare into a continuous 360-degree neon aura.

8. Torso Mid-Body Outer Shell (`aura_torso_cowl_printready.stl`):
   - Material: Tough White PLA or PETG
   - Layer height: 0.20mm
   - Perimeters: 3 walls
   - Infill: 20% gyroid
   - Note: Wraps the midsection between the chassis base tub and halo diffuser ring with 45-degree angled side cooling louvers for ESP32-S3 and buck converter thermal venting, rear USB-C and power service aperture, and 4x internal snap tabs.

9. Turntable Neck Cable Harness Guide (`aura_cable_guides_printready.stl`):
   - Material: Tough PLA or PETG (Black or Slate)
   - Layer height: 0.16mm
   - Perimeters: 4 walls (for rigid strain relief)
   - Infill: 40% gyroid
   - Note: Sleeves cleanly through the 8.0mm bore of the 608ZZ radial bearing with smooth 1.0mm bell-mouthed entry and exit flares to prevent wire chafing during continuous 180-degree pan rotation, featuring an upper mounting collar with zip-tie anchor slots and lower retaining shoulder.

10. Anti-Vibration Desktop Weighted Stand (`aura_desk_stand_printready.stl`):
    - Material: Matte Dark Slate PLA or PETG
    - Layer height: 0.20mm
    - Perimeters: 4 walls
    - Infill: 30% gyroid
    - Note: Circular 126mm docking collar with 0.4mm slip-fit taper cupping the lower chassis tub, 46mm front acoustic cutout unblocking the 9-slot speaker grill, rear USB-C power notch, 4x bottom silicone elastomer feet sockets, and internal annular ballast groove accommodating 120g of steel ballast to lower the center of gravity and eliminate desk slip during aggressive head acceleration.

11. Quick-Release Magnetic Battery Service Door (`aura_battery_door_printready.stl`):
    - Material: Tough White PLA or PETG
    - Layer height: 0.16mm (for precision fit along perimeter sealing lip)
    - Perimeters: 3 walls
    - Infill: 20% gyroid
    - Note: Snap-and-latch maintenance hatch (71.2mm x 24.2mm x 2.4mm) covering the undercarriage 18650 Li-ion battery compartment. Integrates 2x N52 neodymium magnet pockets (5.1mm dia x 2.2mm depth), 2x rear alignment interlocking tabs, ergonomic textured thumb grip bevel, and recess for internal 1.0mm EVA anti-vibration cell clamping pad. Enables rapid battery replacement without chassis disassembly.

12. Internal Chassis Strain-Relief Bridge (`aura_strain_clamp_printready.stl`):
    - Material: Dark Slate PETG or Tough PLA
    - Layer height: 0.16mm
    - Perimeters: 4 walls
    - Infill: 30% gyroid
    - Note: Spanning structural cable bridge (74.2mm span across 67mm rear M3 PCB standoff pitch) arched at Z=22mm to maintain 6.4mm RF keepout clearance above the ESP32-S3 antenna and 6.5mm vertical clearance below the 608ZZ bearing neck turntable. Integrates 3 serrated harness channels (servo bundle, 10-wire shielded SPI/I2C head trunk, I2S/touch leads) secured under a dual M2 screw-down clamp bar, plus a rear cantilever cradle for a 6x6mm tactile profile reset pushbutton and dual polycarbonate optical status lightpipes.

13. Neck-Locking Transit Travel Cradle (`aura_travel_cradle_printready.stl`):
    - Material: Charcoal Matte PETG (paired with Shore 95A Safety-Amber TPU bumper inserts)
    - Layer height: 0.20mm
    - Perimeters: 4 walls
    - Infill: 25% gyroid
    - Note: Protective socket cup (R=57.8mm inner pocket, 135mm overall collar) with twin symmetrical gooseneck towers locking the skull/neck gimbal against luggage transit shear loads. Integrates underside triple convection vent channels, front speaker acoustic window, rear USB-C/GPIO-13 burn-in cutout, and dual strap slots for travel pack securing.

## Bill of Materials and Real-World Manufacturing Budget (Rev 2.0 Reconciled)

AURA 1 is designed to stay buildable for students and solo makers whether sourcing locally in **India (INR)** or ordering factory SMT + local modules in **Shenzhen / Huaqiangbei & JLCPCB/LCSC (RMB / USD)**. All Carrier PCB parts match the verified 49-row `hardware/pcb/jlcpcb_bom.csv` and `jlcpcb_cpl.csv` manifests (`84 INR = 1 USD`, `7.20 RMB = 1 USD` reference rates).

### 1. 3D Printed Enclosure, Gimbals & Stand Kit (`15` STLs in `cad/`)
- Total net print mass across all 15 `printready` STL files (chassis, skull, visor, cowling, diffuser, desk stand, demo collar, travel cradle, POST test jig): `~460g` Tough PLA / PETG (`~520g` with brims and supports).
- **Self-Printed (1 kg Spool):** `Rs 510 INR` (`$6.05 USD`) in India (@ Rs 1,100/kg) / `28 RMB` (`$3.90 USD`) in Shenzhen (@ 60 RMB/kg).
- **Commercial 3D Print Bureau:** `Rs 2,450 INR` (`$29.15 USD`) via Robu 3D / Think3D India / `120 RMB` (`$16.65 USD`) via JLC3DP Shenzhen.

### 2. Custom Rev 2.0 `98mm` Carrier PCB & Factory SMT (`hardware/pcb/`)
- Generated from `hardware/pcb/aura_carrier_board_gerbers.zip`, `jlcpcb_bom.csv` (49 line items), and `jlcpcb_cpl.csv`.
- Includes soldered `ESP32-S3-WROOM-1-N16R8` (`C2913200`), `SY8089AAAC` 3.3V 2A buck (`C2837340`), `TP4056` charger (`C16581`), `AO3401A` power-path P-FET (`C15127`), `MAX98357AETE+T` Class-D amp (`C910544`), `USBLC6-2SC6` TVS (`C7519`), `SS34` (`C8678`), `2.0A` PTC fuse (`C182442`), `USB-C` (`C7416410`), `2.2uH` inductor (`C107297`), `470uF` cap (`C331393`), dual status LEDs, `SW1..SW3`, and headers `J2..J12`.
- **Single-Unit Amortized Cost (5-board batch):** `Rs 1,260 INR` (`$15.00 USD` India DIY LCSC/local assembly) / `126 RMB` (`$17.50 USD` JLCPCB Econ PCBA + stencil share).

### 3. Itemized Off-Board Modules, Optics, Actuators & Hardware

| Subsystem / Line Item | Qty | India Retail (INR) | Shenzhen / Huaqiangbei (RMB) | Primary Sourcing Channels |
| :--- | :---: | :---: | :---: | :--- |
| `GC9A01` 1.28" 240x240 Circular IPS LCD | 2 | Rs 988 | 38 RMB | Robu.in / Evelta (IN) ; Taobao / HQB SEG (SZ) |
| `VL53L1X` Laser ToF Ranging Module | 1 | Rs 589 | 16 RMB | Robu.in / Thingbits (IN) ; LCSC / HQB (SZ) |
| `INMP441` I2S Digital MEMS Microphone | 2 | Rs 280 | 12 RMB | ElectronicsComp / Robu (IN) ; HQB (SZ) |
| `AS5600` 12-Bit Magnetic Pan Encoder | 1 | Rs 165 | 6 RMB | Quartz / Robu (IN) ; Taobao / LCSC (SZ) |
| `QMI8658C` 6-Axis IMU Breakout | 1 | Rs 260 | 10 RMB | Evelta / Robu (IN) ; LCSC / HQB (SZ) |
| Copper Crown Foil Electrode + `SPDT` Switch | 1+1 | Rs 75 | 4 RMB | Local electronics shop (IN) ; HQB SEG (SZ) |
| `MG90S` Metal-Gear Micro Servo | 3 | Rs 780 | 27 RMB | Robu.in / FlyRobo (IN) ; TowerPro HQB (SZ) |
| `608ZZ` Steel Bearing + Carbon Rods + Ball Links | 1+2+4 | Rs 313 | 11 RMB | Hobby/Hardware store (IN) ; SEG Bearing Hall (SZ) |
| `28mm` 4-Ohm 2W Speaker + `12-LED WS2812B` Ring | 1+1 | Rs 205 | 10 RMB | Robu.in / Local audio (IN) ; HQB Audio Stall (SZ) |
| `18650` 3.7V 3000mAh Protected Li-Ion Cell | 1 | Rs 260 | 14 RMB | Robu.in / Batteries (IN) ; EVE / Lishen HQB (SZ) |
| `M3`/`M2`/`M4` Standoffs + `10x` N52 Magnets + Silicone Wire | Set | Rs 460 | 18 RMB | BoltStore / MagnetIndia (IN) ; SEG Fastener Hall (SZ) |
| **Off-Board Electronics & Mechanics Subtotal** | - | **Rs 4,375 INR** | **166 RMB ($23.05)** | `3,915 INR` modules/power + `460 INR` hardware |

### 4. Reconciled Total Per-Unit Build Cost Summary

| Build Path | Printing | Rev 2.0 Carrier PCB | Off-Board & Hardware | Verified Total |
| :--- | :---: | :---: | :---: | :---: |
| **India Maker Lab (Self-Printed + DIY Carrier)** | Rs 510 | Rs 1,260 | Rs 4,375 | **Rs 6,145 INR (~$73.15 USD)** |
| **India Turnkey Commercial 3D Bureau** | Rs 2,450 | Rs 1,260 | Rs 4,375 | **Rs 8,085 INR (~$96.25 USD)** |
| **Shenzhen Maker Expo (Self-Print + JLCPCB + HQB)** | 28 RMB | 126 RMB | 166 RMB | **320 RMB (~$44.45 USD)** |
| **Shenzhen Turnkey (JLC3DP + JLCPCB + HQB)** | 120 RMB | 126 RMB | 166 RMB | **412 RMB (~$57.20 USD)** |

![AURA-1 Day 28 Complete Reconciled BOM & Hardware Stack](images/aura_day28_3_full_exploded_bom_kit_color.png)

## Magnetic Face Visor and Cosmetic Cowling

A key aesthetic and functional milestone of AURA 1 is the modular front faceplate:

1. Tool-Less Magnetic Snap Retention:
   - The front face visor (`aura_face_visor_printready.stl`) mounts using four miniature nickel-plated N52 neodymium disc magnets (3mm diameter x 1.5mm thickness) pressed into matching rear cavities on the visor and front bosses on the skull frame.
   - Two tapered self-centering locating guide pins on the rear face eliminate rotational shear and ensure instant alignment without tools or exposed screw heads.

2. Optical Masking and Acoustic Horn Ports:
   - The GC9A01 circular IPS display modules use rectangular PCB carrier boards with exposed mounting ears. The visor provides 26.5mm circular openings with 45-degree inward chamfered bezels, seamlessly hiding the board corners while leaving the full active circular display area exposed.
   - A 16mm x 7.5mm pill-slot cutout aligns with the forehead VL53L1X ToF laser sensor and its anti-crosstalk septum.
   - Two 1.8mm acoustic horn ports with 45-degree sound entry chamfers route external audio cleanly to the internal INMP441 MEMS microphones.

## Autonomous Desktop Companion Behavior Engine

In addition to interactive reactive states, AURA 1 implements an autonomous desktop personality and tiered sleep cycle (`firmware/include/behavior_engine.h`):

1. Ambient Curiosity and Fidgets (`BEHAVIOR_IDLE_EXPLORE` / `BEHAVIOR_FIDGET`):
   - When no direct user input is detected, the robot executes organic micro-saccades, glancing across the desk, stretching its neck in subtle pan/pitch offsets (-14 to +14 degrees), and observing its environment.

2. Tiered Sleep Cycle (`BEHAVIOR_DROWSY` / `BEHAVIOR_DEEP_SLEEP`):
   - After 2 minutes of idle inactivity, the robot transitions into drowsy mode: eyelids droop by 50-80%, the head sags downward (-6 to -14 degrees), and the neck halo dims into a soft indigo glow.
   - After 4 minutes of inactivity, the robot enters deep sleep: eye screens display restful shut curves, head rests in full low posture, and the 12-LED neck halo pulses in a slow 0.1Hz sinusoidal cyan breathing wave.

3. Startled Wake Reflex (`BEHAVIOR_STARTLED_WAKE`):
   - High-energy audio transients (desk knock, clap, loud speech via INMP441) or sudden proximity deltas (> 180mm sudden hand approach via VL53L1X) instantly wake the robot.
   - The head snaps up (+12 degrees pitch) within 15ms, eyes dilate wide (1.35x), the halo flashes alert gold, and an audible wake chime sounds before settling into active engagement.

## Upper Skull Dome and Capacitive Touch Petting Subsystem

AURA 1 features an organic top skull dome shell that fully encloses the head while providing interactive tactile petting sensing (`firmware/include/petting_purr.h`):

1. Curved Head Enclosure (`aura_skull_cap_printready.stl`):
   - The dome mates seamlessly with the front magnetic face visor and skull frame, completing the head enclosure without visible external hardware.
   - Four internal snap-fit tabs lock into matching detents on the skull frame rim for tool-free assembly and maintenance.
   - Three rear horizontal ventilation slots (32mm x 2mm) provide thermal convective exhaust for the internal ESP32-S3 and GC9A01 LCD driver circuits.

2. Capacitive Touch Sensing and Baseline Calibration:
   - A 42mm x 34mm copper foil electrode is secured inside a recessed mounting pocket directly beneath the 2.2mm top skull dome wall, connected to ESP32-S3 Touch Pad GPIO 1.
   - Startup calibration takes 25 averaged readings to establish ambient baseline capacitance, with an adaptive low-pass filter (alpha = 0.22) and slow baseline tracking (0.003 adaptation rate) to compensate for ambient humidity and temperature changes.

3. Haptic Purr Flutter and Expressive Reactions:
   - When a human hand strokes the top of the skull dome, the touch reading drops by > 28%, triggering the petting engine.
   - The neck pitch and roll servos execute a 25Hz micro-dither flutter that ramps smoothly from +/-0.65 degrees up to +/-1.85 degrees over 1.5 seconds of sustained petting, creating a physical vibration that feels like a cat purring beneath the user hand.
   - The dual GC9A01 circular screens animate into happy anime squint arches, the 12-LED neck halo pulses warm golden-amber, and the I2S sound synthesizer emits a gentle warbling purr.

## Wireless Web Telemetry and Companion Calibration Dashboard

To eliminate repeated USB tethering and firmware reflashing during kinematics tuning, AURA 1 hosts an onboard zero-install web interface (`firmware/include/web_dashboard.h`):

1. SoftAP Wireless Architecture:
   - The ESP32-S3 broadcasts its own independent Wi-Fi Access Point (`AURA-1-COMPANION`, default IP: `192.168.4.1`). Any phone, tablet, or laptop can connect directly without requiring a local router or internet access.
   - A responsive dark-mode HTML/JS single-page application is stored directly in internal flash memory (PROGMEM) and delivered via a lightweight asynchronous web server.

2. Real-Time Telemetry and Expressive Testing:
   - Live sensor telemetry (battery voltage, battery percentage, VL53L1X laser distance in millimeters, sound level, and current emotional state) updates over JSON REST polling at 400ms intervals.
   - Interactive touch buttons allow testing emotions (Happy Purr, Curious Head Tilt, Startle Reflex, Sleep Mode) and custom halo aura colors on demand.

3. Wireless 3-DOF Kinematic Calibration:
   - Dedicated live sliders allow real-time zero-point trimming for pan, pitch, and roll servos (-15.0 to +15.0 degrees) without restarting the robot.
   - Trim offsets can be saved permanently to non-volatile flash storage with a single tap.

## Dual-Core FreeRTOS Master Scheduler Architecture

To prevent high-bandwidth SPI DMA eye rendering (60 FPS across two 240x240 circular IPS displays) from starving the I2C sensor pipeline or dropping audio packets, AURA 1 splits firmware execution across both Xtensa LX7 240MHz cores (`firmware/src/main.cpp`):

1. CORE 0 (Priority 4 - Perception, Communications, and Telemetry):
   - 50Hz Sensor Engine (`sensorEngine.update()`): Non-blocking polling of the ST VL53L1X time-of-flight laser ranging sensor, optical gestures, and INMP441 digital MEMS microphone audio peaks.
   - Capacitive Touch Petting: Fast sampling of top skull foil electrode with adaptive ambient humidity tracking.
   - Power Management (`powerManager.update()`): 18650 Li-ion battery voltage monitoring via ADC1_CH2 and TP4056 hardware charging pin state.
   - SoftAP Web Server (`webDashboard.update()`): Serves the dark-mode configuration web app, handles WebSocket/REST client telemetry streaming, and updates kinematic trim values.
   - Thread-Safe Mutex State Publishing: Writes a synchronized snapshot of sensor and power readings into `sharedSensorData` using FreeRTOS binary mutex protection (`xSemaphoreTake(sensorMutex, 4ms)`).

2. CORE 1 (Priority 5 - Real-Time Visuals, Motion, and Actuation):
   - Dual 60 FPS Eye Rendering (`eyeEngine.update()`): Zero-copy SPI DMA graphics pipeline with dynamic saccades, pupil dilation, dynamic blinking, and happy squint animations.
   - 3-DOF Kinematic Pipeline (`kinematics.update()`): Spherical pushrod geometry with cubic ease-in/out motion smoothing and haptic purr dither injection.
   - Autonomous Behavior Engine (`behaviorEngine.update()`): Ambient desktop exploration, idle fidgets, tiered sleep cycle (drowsy and deep sleep), and startled wake reflex.
   - Emotion Engine (`emotionEngine.processPerception()`): Real-time perceptual state machine driving WS2812B halo lighting and procedural I2S audio vocal synthesis.

3. Concurrency Safety and Watchdog Recovery:
   - Lock-Free / Mutex Architecture: Core 1 reads from `sharedSensorData` with a non-blocking 3ms timeout, ensuring frame rendering is never delayed by sensor bus stalls.
   - FreeRTOS Task Watchdog Timer (TWDT): Both tasks subscribe to the hardware watchdog with a 3.0-second panic reset timeout, providing automatic recovery against transient I2C bus locks.

## Autonomous Environmental Exploration and Ambient Gaze Engine

To bring AURA 1 to life as an authentic curious desktop companion when not directly interacting with the user, the firmware runs an autonomous environmental exploration engine (`firmware/include/exploration_engine.h`):

1. Desktop Saccade and Fixation Waypoints:
   - Evaluates a dynamic triangular probability distribution across the desktop work field (-35.0 to +35.0 degrees pan, -12.0 to +15.0 degrees pitch), favoring natural workspace gaze points.
   - Organic fixation dwells range from 800ms to 2400ms before smoothly saccading to the next waypoint.
   - When inspecting nearby objects (< 450mm via VL53L1X), calculates an inquisitive roll tilt (-8.0 to +8.0 degrees) to simulate curious head-cocking.

2. Ambient Room Illumination Adaptation:
   - Continuously monitors the ambient photon count rate from the ST VL53L1X time-of-flight sensor (`ambientCount`).
   - Automatically modulates the dual GC9A01 LCD backlight brightness (GPIO 21 PWM) from 35% in dark rooms to 100% in direct sunlight.
   - Adapts eye pupil dilation biologically: dilating wide (1.30x) in dim evening ambient light and contracting (0.75x) in bright room lighting.

3. Acoustic Orientation Lock and Thermal Governor:
   - Localized directional sound transients from the stereo INMP441 microphones instantly interrupt ambient exploration, snapping the robot head toward the sound source and holding gaze for 1.8 to 3.5 seconds.
   - A cumulative angular motion tracker automatically enforces 1.5-second peaceful rests every 350 degrees of continuous travel, keeping servo motor core temperatures strictly below 45 deg C.

## Multi-Robot ESP-NOW Peer Handshake and Swarm Interaction

For interactive group showcases and maker exhibits, AURA 1 implements an ad-hoc 2.4GHz peer mesh protocol (`firmware/include/espnow_mesh.h`) requiring zero Wi-Fi routers or network infrastructure:

1. Sub-2ms Datagram Protocol:
   - Uses Espressif ESP-NOW running directly on Core 0 to broadcast lightweight 16-byte fixed-size binary packets.
   - Packet payload conveys peer validation magic (0xA1), unique robot instance ID, sequence number, mood state, 2-axis gaze angles (pan and pitch), WS2812B halo hue, battery percentage, and social action codes.

2. Peer Discovery and Proximity Table:
   - Continuously listens for nearby AURA 1 units, maintaining a local dynamic peer table of up to 4 robots with last-seen timestamps and signal strength (RSSI).
   - Automatically prunes stale peers that move out of RF range (> 4.5s absence).

3. Coordinated Social Behaviors:
   - Reciprocal Eye Contact: When Peer Robot B transmits its gaze heading, Robot A calculates relative orientation, turning its head to meet Robot B's gaze.
   - Synchronized Halo Breathing: Nearby units lock their WS2812B halo lighting into a shared electric violet or cyan pulse wave during social interactions.
   - Greeting Chimes: Triggers answering Wall-E style harmonic chirps and happy eye squints via the MAX98357A voice synthesizer upon peer discovery.
   - Anti-Collision Backoff: Randomized transmission intervals prevent packet collisions when multiple robots operate in close proximity at booth exhibits.

## Deep Sleep Power Optimization and Sub-12mA Wake Stubs

To maximize untethered operating time on a single 3000mAh 18650 Li-ion charge, AURA 1 incorporates an intelligent multi-tiered power gating architecture managed by `sleep_manager.h`:

1. Quiescent Current Optimization:
   - Full active tracking and dual display animation consumes ~185mA - 240mA continuous current.
   - When no user proximity or acoustic stimulus is detected for 120 seconds, the companion enters a drooped resting pose and transitions to light sleep.
   - After 300 seconds of continued quiescence, the robot initiates deep-sleep mode, cutting system current draw down to 11.4mA quiescent current, delivering over 260 hours of standby life.

2. Hardware Rail Gating and Peripheral De-Energization:
   - Servo H-Bridge De-Energization: Disables LEDC PWM timers and detaches GPIO pins (`ledcDetachPin`) for all three MG90S metal-gear servos. This eliminates holding coil drive and static H-bridge quiescent drain (~18mA per servo).
   - Display Deep Sleep Command: Issues hardware SPI sleep sequence (`0x10 SLPIN`, `0x28 DISPOFF`) to both GC9A01 LCD controllers, followed by driving CS, DC, and RST control lines low to prevent parasitic leakage current through protection clamping diodes.
   - Audio and Illumination Gating: BCLK and LRCLK clocks to the INMP441 I2S microphone are gated, the MAX98357A I2S amplifier is held in shutdown via GPIO clamp, and the WS2812B RMT peripheral clock is powered down.

3. RTC Fast Memory State Preservation:
   - Retains mechanical trim offsets (`rtcSavedPanTrim`, `rtcSavedPitchTrim`), emotional valence (`rtcSavedMood`), and cumulative sleep cycles (`rtcSleepCycleCount`) inside the ESP32-S3 RTC Fast Memory bank (8KB) across deep-sleep cycles.
   - Enables instantaneous wake-up without homing clicks, calibration buzzes, or emotional state reset.

4. Tri-Source Autonomous Wake Stubs:
   - Capacitive Touch Wake: Copper foil sensor under the upper skull cap dome triggers RTC IO interrupt immediately upon human touch.
   - Optical Proximity Wake: ST VL53L1X time-of-flight sensor autonomous low-power ranging mode asserts interrupt pin when human motion is detected within 250mm.
   - USB-C VBUS Insertion Wake: Hardware comparator monitors 5V VBUS rail, instantly waking the robot into a cheerful battery charging animation upon cable connection.

5. Quick-Release Magnetic Battery Door:
   - Undercarriage maintenance door (`cad/aura_battery_door_printready.stl`, 71.2mm x 24.2mm x 2.4mm) secured by two 5x2mm N52 neodymium disc magnets paired with dual interlocking chassis retention tabs.
   - Includes internal 1.0mm EVA foam cell cushion that eliminates cell rattling while absorbing mechanical shocks from desktop vibrations.
   - Allows toolless 18650 cell swapping in under 5 seconds without unscrewing the base chassis or disturbing internal wiring.

## Non-Volatile Calibration Profiles and Internal Wire Strain Relief

Mechanical servo spline tolerances make every MG90S horn sit a few degrees off-center at power-on. AURA 1 pairs wear-leveled NVS Flash calibration storage (`nvs_calibration.h`) with a rigid internal wiring strain-relief bridge (`aura_strain_clamp_printready.stl`):

1. CRC32-Verified NVS Trim Storage (`nvs_calibration.h`):
   - Persists +/-15.0 deg mechanical zero trims for Pan, Tilt-L, and Tilt-R differential axes inside dedicated ESP32-S3 Preferences flash partitions.
   - Protects calibration structs with hardware ROM CRC32 validation (`esp_rom_crc32_le`) so corrupted power-loss frames safely recover defaults.
   - Uses a 1200ms debounced dirty-flag commit strategy so real-time SoftAP dashboard slider adjustments update `AuraKinematics::setTrimOffsets()` instantly in RAM without premature flash wear.

2. Dual Profile Architecture (Desk Quiet vs. Shenzhen Expo):
   - Profile 0 (`PROFILE_DESK_QUIET`): Cyan halo (`#00D9F2`), gentler servo easing (`0.12`), and standard 300s deep-sleep idle timeout for bedroom/desk use.
   - Profile 1 (`PROFILE_SHENZHEN_EXPO`): High-visibility booth glow (`#40EBFF`), faster servo agility (`0.18`), tuned capacitive touch rejection threshold (`0.68`), and extended 600s sleep window for noisy maker exhibits.
   - Accessible both via the SoftAP web UI (`/api/profile`, `/api/save_nvs`, `/api/reset_nvs`) and physically through a rear 6x6mm tactile pushbutton on `GPIO 13` (short press toggles slot, 2.5s hold restores factory center trims).

3. Spanning Wire Strain-Relief Bridge and Lightpipes (`cad/aura_strain_clamp_printready.stl`):
   - Bolts onto the two rear M3 carrier board standoffs (`X = +/-33.5mm, Y = +23.5mm`), bridging high above the ESP32-S3 inverted-F Wi-Fi/ESP-NOW antenna keepout zone.
   - Separates high-current MG90S servo PWM wires from the 10-conductor shielded display/ToF harness and I2S audio/touch leads inside serrated saddle grooves before passing upward into the central `608ZZ` neck bore.
   - Extends a rear service cradle positioning the calibration button and two 2.0mm polycarbonate status lightpipes flush above the rear USB-C cutout.

## Continuous Thermal Burn-In Diagnostics and Transit Cradle

To guarantee hardware survivability both during continuous 4-hour Maker Faire booth demonstrations and inside luggage in transit to Shenzhen, AURA 1 pairs a real-time diagnostic watchdog (`diagnostics.h`) with a protective gimbal-locking transit dock (`cad/aura_travel_cradle_printready.stl`):

1. Real-Time Thermal and RTOS Health Telemetry (`diagnostics.h`):
   - Internal Die Temperature & Servo Duty Modeling: Polls the ESP32-S3 temperature sensor every 500ms and integrates actuator slew work continuously. Above 72.0 deg C die temperature or 85% servo thermal load, `AuraDiagnostics` engages soft kinematic slew derating (`0.65x`) until cooling hysteresis crosses below 64.0 deg C.
   - FreeRTOS Timing & Stack Watermarks: Profiles microsecond loop jitter (`core0LoopMaxUs`, `core1LoopMaxUs`), minimum heap free watermark, and task stack headroom (`uxTaskGetStackHighWaterMark`).
   - Autonomous I2C Bus Recovery: Periodically pings the VL53L1X (`0x29`) and QMI8658C (`0x6B`) sensors; automatically resets Wire clock state if an ESD spike wedges SDA low.
   - Exposed live via SoftAP JSON endpoint `GET /api/diagnostics` alongside a 32-entry circular thermal ring buffer.

2. Snap-Fit Transit Cradle and Tethered Burn-In Dock (`cad/aura_travel_cradle_printready.stl`):
   - Dual rigid PETG gooseneck towers lined with deformable TPU bumper inserts cradle the lower skull cheeks, preventing impact shocks from back-driving the 3-DOF spherical pushrods and MG90S gear teeth in transit.
   - Triple under-floor convection slots and full front/rear acoustic and USB-C cutouts allow AURA 1 to run extended tethered thermal endurance runs inside the cradle without thermal throttling.

## Production Carrier Board PCB and Manufacturing Hardware (Rev 2.0)

The complete electrical design and verified manufacturing files for the AURA 1 Rev 2.0 circular carrier motherboard are provided in the `hardware/` directory and strictly locked to `firmware/include/pin_map.h`:

1. Motherboard Specifications (`hardware/pcb/`):
   - Full KiCad / EasyEDA-Pro importable project trio: `aura_carrier_board.kicad_sch`, `aura_carrier_board.kicad_pro`, and `aura_carrier_board.kicad_pcb` (`File -> Import -> KiCad` in EasyEDA Pro).
   - Circular 98.0mm diameter form factor seated directly inside the lower base chassis tub.
   - 4x M3 mounting hole pattern on a 64.0mm x 48.0mm grid matching standard PCB standoffs.
   - Fully routed 2-layer Rev 2.0 design passing Design Rule Check with 0 errors (`hardware/pcb/drc_report_final.txt`).
   - Expanded 49-line-item JLCPCB factory SMT assembly files (`hardware/pcb/jlcpcb_bom.csv` & `jlcpcb_cpl.csv` matched 1:1 to `aura_carrier_board.kicad_pcb`): integrates `ESP32-S3-WROOM-1-N16R8`, `SY8089AAAC`, `TP4056` 1A Li-Ion charger, `AO3401A` P-MOSFET auto power-path selector, `MAX98357AETE+T` Class-D speaker amp, `USBLC6-2SC6` ESD TVS array, `SS34` Schottky, `2.0A` PTC fuse, GPIO 13 tactile calibration switch (`SW3`), dual lightpipe LEDs (`LED1/LED2`), and 10k GPIO 45 flash strapping protection.

2. Electrical Power, Signal Integrity, and Affection Tuning (`hardware/circuit_architecture.md`):
   - `AO3401A` P-MOSFET seamlessly switches between USB-C 5V VBUS (for continuous Maker Faire booth power while charging) and the 18650 cell (`<1us` switchover) without brownout resets.
   - Reconciled 100% conflict-free GPIO matrix via `pin_map.h` across both 80MHz SPI eye controllers (`SPI2`/`SPI3`), I2S MEMS mic array (`I2S0`), I2S Class-D speaker synth (`I2S1`), and 400kHz I2C sensors.
   - Companion Bonding & Affection Matrix (`petting_purr.h`, `emotion_engine.h`): Accumulates `affectionCharge` (`0.0 - 1.0`) during capacitive stroking, driving gentle `5.5 deg` fond head leans, extended happy afterglow transitions, and stroke-velocity 25Hz purr amplitude boost.

## Center-of-Gravity Physics Balance and Exhibition Demo Stand Collar

To guarantee tip-proof stability during vigorous Maker Faire booth demonstrations and seamless USB-C <-> 18650 power transitions:

1. **Real-Time CoG Balance & Power-Path Validator (`firmware/include/balance_validator.h`, `power_mgr.h`):**
   - Continuously projects the 130g head assembly center-of-gravity (`cogXMm`, `cogYMm`) from live 3-DOF pan/pitch/roll angles across the base (`R = 52mm`) and exhibition Demo Stand Collar (`R = 64mm`) support footprints.
   - Evaluates continuous MG90S gravitational pushrod torque (`N*mm`) and scales kinematic slew smoothly if simultaneous tilt momentum and battery sag approach safety thresholds.
   - Monitors a 250ms transient capture window across every USB-C plug/unplug transition to confirm `AO3401A` + `SS34` power-path switchovers remain well above the 3.35V brownout guardrail.

2. **Bolt-Down Exhibition Demo Stand Collar (`cad/aura_demo_stand_printready.stl`):**
   - Precision 0.4mm slip-fit perimeter collar (`OD = 148mm`) cradling the weighted `AURA_Desktop_Docking_Stand` with four integrated M4 tabletop mounting ears (`R = 80.5mm`), an acoustic wave-guide notch (`46mm`) preserving front speaker projection, and a rear braided USB-C cable lock cutout (`30mm`).

## End-to-End POST Hardware Self-Test & Endurance Logging

Before launching the Core 1 real-time animation loop, AURA 1 runs a deterministic boot-time Power-On Self-Test (`firmware/include/post_selftest.h`) across all carrier buses and actuators:

1. **Automated Hardware Bus & Sensor Audit (`AuraPostSelfTest::runFullSuite()`):**
   - **I2C Discovery (400kHz):** Pulses `VL53L1X` `XSHUT` and confirms ACK responses on `0x29` (VL53L1X), `0x6B` (QMI8658C), and `0x36` (AS5600).
   - **SPI2/SPI3 & Backlight Gate:** Exercises dual GC9A01 CS/DC/RST control pins and PWM MOSFET gate lines prior to DMA display initialization.
   - **Capacitive Touch Noise Window & Servo Micro-Sweep:** Captures 16 raw crown touch samples to flag EMI noise (`> 6%` pk-pk), verifies `18650` battery divider headroom, and performs a safe micro-sweep while holding `>= 3.25V`.
   - **Visual Status & Web JSON Endpoints:** Flashes emerald Halo on clean `PASS` (`0x00FF88`), crimson (`0xFF2244`) on any fault bitmask, logs 60-second endurance heartbeats, and serves live diagnostics via `/api/post` and `/api/balance`.

2. **Detachable Optical Calibration Test Jig (`cad/aura_post_jig_printready.stl`):**
   - Two M4 mounting arms lock onto the front Demo Stand Collar ears without obstructing the acoustic slot, positioning a rigid matte-white optical target paddle directly in front of the visor `VL53L1X` aperture for repeatable bench tests.

## Gerber Production Pack and Final Mechanical Clearances

Before sending the carrier board out for fabrication, I generated the full RS-274X Gerber and Excellon drill package directly from `hardware/pcb/aura_carrier_board.kicad_pcb` and checked every mechanical fit inside the Blender assembly:

1. **Production Gerber & Drill Bundle (`hardware/pcb/gerber/`, `hardware/pcb/aura_carrier_board_gerbers.zip`):**
   - Includes all 2-layer copper (`F_Cu.gtl`, `B_Cu.gbl`), soldermask (`F_Mask.gts`, `B_Mask.gbs`), top stencil paste (`F_Paste.gtp`), silkscreen (`F_Silkscreen.gto`, `B_Silkscreen.gbo`), 98.0 mm circular `Edge_Cuts.gm1`, plated/non-plated Excellon drills (`PTH.drl`: 53 hits across 0.7/0.8/1.0 mm, `NPTH.drl`: 4x 3.2 mm M3 mounting holes), and `aura_carrier_board-job.gbrjob`.
   - Verified furthest copper pad center sits at R = 46.02 mm (2.98 mm edge clearance) with 7.40 mm of FR-4 wall around the M3 mounting holes.

2. **Full CAD-to-PCB Clearance Check (`hardware/pcb/mechanical_clearance_report.md`):**
   - Caught and fixed a 1.58 mm X/Y mismatch where the four CAD `M3` brass standoffs sat at `(+-33.5, +-23.5)` instead of the PCB's `(+-32.0, +-24.0)` mounting holes, aligning both parts to 0.00 mm concentric offset.
   - Confirmed 5.20 mm radial PCB-to-torso clearance inside the 108.4 mm inner cavity, 5.20-5.90 mm vertical clearance above the `TP4056` and `MAX98357A` breakout boards, 0.35 mm neck halo running clearance under the skull frame, and 0.40 mm slip-fit collar tolerance on the desktop stand.

![AURA-1 Day 26 Gerber Pack & Clearances Render](images/aura_day26_4_clearance_xray.png)

## Hardware Assembly Guide and Wiring Harness Manual

For anyone building AURA 1 from the `cad/` STL files and the `98.00 mm` Rev 2.0 carrier PCB, the full illustrated step-by-step build book is now documented in [`docs/ASSEMBLY_GUIDE.md`](docs/ASSEMBLY_GUIDE.md):

1. **Mechanical Build Stages (`cad/*.stl`, `15` Print-Ready Parts):**
   - Covers Stage 1 base chassis acoustic gasket seating, sub-PCB mounting (`TP4056` and `MAX98357A`), aligned `(+-32.00, +-24.00) mm` M3 standoffs, Strain Relief clamp assembly, Stage 2 `608ZZ` bearing & neck pushrod installation, Stage 3 dual `GC9A01` / `VL53L1X` / `INMP441` optics installation, and `18650` Li-Ion door closure.
2. **Pin-for-Pin Wiring Harness & Pre-Power Bench Checks (`J1`-`J12`, `TP1`, `pin_map.h`):**
   - Maps all 12 carrier board headers and crown copper foil pad (`GPIO 1`) with exact pin ordering, wire gauges (`22 AWG` power/speaker vs `28 AWG` silicone flex looms through the `7.70 mm` neck cable guide sleeve), polarity warnings (`J12`), and the dry multimeter + Boot POST verification checklist prior to snapping the torso cowling shut.

![AURA-1 Day 27 Head Optics & Magnetic Visor Assembly](images/aura_day27_3_stage3_head_optics_color.png)

## Showcase Demo Script and Exhibition Booth Guide

For live Maker Faire Shenzhen booth operations and showcase filming, see [`docs/DEMO_SCRIPT.md`](docs/DEMO_SCRIPT.md):

- **Pitch & Live Feature Flow:** 15-second and 60-second pitches paired with a 90-second 6-step interaction cue sheet (`POST` boot, `VL53L1X` ToF tracking, `INMP441` stereo sound turn, `25 Hz` capacitive crown purr, `AO3401A` USB-unplug battery demo, and `192.168.4.1` SoftAP UI).
- **Video Shot List & Daily SOP:** Shot-by-shot 90-second video storyboard, morning `aura_post_jig_printready.stl` optical POST check, `SW3` (`GPIO 13`) `PROFILE_SHENZHEN_EXPO` switch checklist, crowd fault recovery table, and overnight locking inside `aura_travel_cradle_printready.stl`.

![AURA-1 Day 29 Maker Faire Exhibition Transit Cradle](images/aura_day29_2_transit_cradle_mode_color.png)

## Release v1.0 Freeze and Maker Faire Shenzhen 2026 Readiness

Tag `v1.0` marks the final pre-exhibition freeze for Hack Club Fallen and Maker Faire Shenzhen 2026 after a full repository verification pass:

- **Firmware & Hardware Freeze:** All 21 C++ modular headers and `src/main.cpp` are frozen against `firmware/include/pin_map.h` (`GPIO 26..37` Octal PSRAM isolation enforced), with 100% pure ASCII encoding validated across every source file, KiCad source, Gerber/Excellon output, CSV BOM/CPL, and markdown doc.
- **Complete Self-Contained Build Package:** Includes all 15 `printready` STL files in `cad/`, RS-274X Gerbers (`hardware/pcb/aura_carrier_board_gerbers.zip`), EasyEDA/KiCad sources (`hardware/pcb/aura_carrier_board_easyeda.zip`), 49-part reconciled `jlcpcb_bom.csv`/`jlcpcb_cpl.csv`, mechanical clearance audit (`hardware/pcb/mechanical_clearance_report.md`), illustrated wiring guide (`docs/ASSEMBLY_GUIDE.md`), reconciled India/Shenzhen BOM, live booth cue sheet (`docs/DEMO_SCRIPT.md`), and pre-submission QA matrix (`docs/SUBMISSION_CHECKLIST.md`).

![AURA-1 v1.0 Final Release Showcase](images/aura_day30_1_v1_release_hero_color.png)

## Building and Flashing Firmware

1. Install Visual Studio Code and the PlatformIO IDE extension.
2. Clone this repository:
   ```bash
   git clone https://github.com/Arfat-Ansari/Aura1.git
   ```
3. Open the `firmware` folder inside Visual Studio Code.
4. Connect the ESP32-S3 over native USB.
5. Build and upload using PlatformIO:
   ```bash
   pio run --target upload
   ```
6. Open the serial monitor at 115200 baud to view system initialization:
   ```bash
   pio device monitor -b 115200
   ```

## Motion and Kinematics

The neck uses an inverted spherical 3-DOF gimbal. A central 608ZZ bearing handles all radial and axial forces so the servo horns never carry the physical weight of the head.

Instead of snapping directly to target angles, the firmware in `servo_smooth.h` runs cubic ease-in and ease-out interpolation at 50Hz. This keeps the angular velocity under 180 degrees per second with exponential damping, preventing servo jitter and making head turns look organic and lifelike.

## Author

Arfat Ansari
Project for Maker Faire Shenzhen 2026 and Hack Club Fallen.
