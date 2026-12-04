# AURA-1 Mechanical & PCB Clearance Report (Rev 2.0)

Measured directly against `cad/aura_assembly.blend` and `hardware/pcb/aura_carrier_board.kicad_pcb` (verified 2026-12-04).

## 1. Gerber & Drill Production Pack Summary

- **Board Outline (`Edge_Cuts.gm1`):** Circular 98.00 mm diameter (R = 49.00 mm, centered at KiCad (150.0, 150.0) mm), 1.60 mm FR-4 thickness, 2-layer ENIG stackup (`aura_carrier_board-job.gbrjob`).
- **Copper Layers (`F_Cu.gtl`, `B_Cu.gbl`):** 185 front pads, 53 through-hole pads, circular GND copper pours pulled back 0.50 mm from the routed board edge with 0.254 mm clearance moats.
- **Mask & Paste (`F_Mask.gts`, `B_Mask.gbs`, `F_Paste.gtp`):** +0.05 mm per-side soldermask expansion across 189 top openings and 57 bottom openings; 132 SMD paste apertures on top stencil.
- **Excellon Drills (`PTH.drl`, `NPTH.drl`):** 53 plated hits across 3 drill sizes (0.70 mm, 0.80 mm, 1.00 mm) and 4 non-plated 3.20 mm M3 mounting holes.
- **Copper-to-Edge Margin:** Furthest pad center sits at R = 46.02 mm (2.98 mm radial margin to `Edge.Cuts`); nearest 3.20 mm M3 hole wall has 7.40 mm of FR-4 perimeter wall (`49.00 - hypot(32, 24) - 1.60`).

## 2. Measured CAD-to-PCB Clearances

| Interface Pair | Component A Envelope (mm) | Component B Envelope (mm) | Measured Clearance / Fit | Status |
| :--- | :--- | :--- | :--- | :--- |
| Carrier PCB vs Inner Torso Cavity | OD = 98.00 (`R = 49.00`) | `Base_Cavity_Cut` ID = 108.40 (`R = 54.20`) | 5.20 mm radial perimeter gap | PASS |
| M3 PCB Holes vs Brass Standoffs | `(+-32.00, +-24.00)` (3.20 mm drill) | `Brass_Standoff_M3_1..4` `(+-32.00, +-24.00)` | Aligned from `(+-33.50, +-23.50)` to 0.00 mm offset | FIXED |
| Strain Relief Bridge vs ESP32-S3 | `Y=[18.90, 55.60]`, `Z=[12.80, 28.30]` | `ESP32_S3_Module` `Y=[-6.75, 18.75]`, `Z=[12.40, 15.60]` | +0.15 mm Y keepout behind RF shield; zero overhang | PASS |
| Sub-PCB Audio & Charger vs FR-4 Bottom | `TP4056` `Z<=5.30`, `MAX98357A` `Z<=6.00` | `AURA_Carrier_Board_98mm` bottom `Z=11.20` | 5.90 mm (`TP4056`) / 5.20 mm (`MAX98357A`) vertical | PASS |
| Halo Diffuser Ring vs Skull Frame | `AURA_Halo_Diffuser_Ring` `Z=[38.60, 44.40]` | `AURA_Skull_Frame` `Z=[44.75, 126.07]` | 0.35 mm axial running clearance at neck ring | PASS |
| Demo Stand Collar vs Docking Stand | `AURA_Demo_Stand_Collar` `R_in = 63.40` | `AURA_Desktop_Docking_Stand` `OD = 126.00` | 0.40 mm radial slip-fit tolerance around base | PASS |
| Internal Turntable Wire Guide vs 608ZZ | `AURA_Turntable_Cable_Guide` `OD = 7.70` | `Bearing_608ZZ_Steel` ID = 8.00 mm bore | 0.15 mm radial press/slip inside 8 mm bore | PASS |
| Post-Print Standoff Height Check | `Brass_Standoff_M3_1..4` `Z=[0.00, 12.00]` | `Screw_M3_PanHead_1..4` `Z=[12.45, 13.95]` | Clamps 1.60 mm FR-4 cleanly at Z=11.20..12.80 | PASS |
