# AURA-1 Hack Club Fallen & Maker Faire Shenzhen 2026 Submission Checklist

Author: Arfat Ansari  
Target Deadline: December 9, 2026  
Repository: `https://github.com/Arfat-Ansari/Aura1.git` (`main` branch, base freeze tag `v1.0` + `v1.0.1` Submission Day QA)

---

## Final Pre-Submission Verification Matrix (Dec 09, 2026)

| Category | Verified Artifacts | Verification Result |
| :--- | :--- | :--- |
| **Firmware Source (`firmware/`)** | `21` header modules under `firmware/include/` + `src/main.cpp` + `platformio.ini` | `[PASS]` Authoritative `pin_map.h`, `GPIO 26..37` PSRAM isolated, 100% pure ASCII across all 22 files |
| **Carrier PCB Layout (`hardware/pcb/`)** | `aura_carrier_board.kicad_pcb`, `.kicad_sch`, `.kicad_pro`, `.epro`, `aura_carrier_board_easyeda.zip` | `[PASS]` 0 DRC errors (`drc_report_final.txt`), 98.00 mm diameter circular 2-layer board |
| **Manufacturing Pack (`hardware/pcb/gerber/`)** | 11 RS-274X Gerber/Excellon files + `aura_carrier_board_gerbers.zip` | `[PASS]` All copper/mask/paste/silk/outline + PTH (`53` hits) & NPTH (`4x 3.2mm` M3) files present |
| **JLCPCB SMT Assembly (`jlcpcb_bom.csv`, `jlcpcb_cpl.csv`)** | `49` individual component rows matching `aura_carrier_board.kicad_pcb` `1:1` | `[PASS]` Zero coordinate drifts (`R <= 45.65 mm`) after Dec 09 centroid reconciliation |
| **3D Print CAD (`cad/*.stl`, `*.step`, `aura_assembly.blend`)** | `15` watertight `printready` STL files + `15` ISO-10303-21 `.step` files + Blender 4.2 assembly | `[PASS]` M3 standoffs concentric at `(+-32.00, +-24.00) mm`; verified `5.20 mm` PCB wall gap |
| **Clearances & Assembly Docs (`docs/`, `hardware/pcb/`)** | `mechanical_clearance_report.md`, `docs/ASSEMBLY_GUIDE.md`, `docs/DEMO_SCRIPT.md` | `[PASS]` Reconciled India (`Rs 6,145 INR`) & Shenzhen (`320 RMB`) BOM, 0 broken relative links |
| **Repo Hygiene (`git ls-files`)** | `README.md` + `images/` (`aura_day9` through `aura_dec09`) | `[PASS]` Zero `.py` scripts tracked/present in repo tree; zero emojis; pure ASCII verified |
