# Requirements: Project Scaffold

## Spec Reference
- Product spec: docs/smart-led-bulb-spec.md
- Document ID: SPEC-SLB-A60E27-RGBCCT-001

## Requirements Covered by This Phase

| REQ ID | Priority | Requirement Summary | Component |
|---|---|---|---|
| REQ-FW-003 | MUST | Modular firmware architecture — separate radio, Matter, lighting, OTA, vendor bridge | firmware/main/main.c + components/ |
| REQ-FW-004 | MUST | Full source code delivery with reproducible build environment | .devcontainer/Dockerfile |
| REQ-FW-006 | MUST | Semantic version string readable via Matter Basic Information cluster | firmware/Kconfig.projbuild |
| REQ-OTA-001 | MUST | Dual-bank A/B firmware storage with automatic rollback | firmware/partitions.csv |
| REQ-OTA-006 | MUST | Machine-readable OTA manifest (JSON schema) | schemas/ota_manifest.json |
| REQ-ELEC-022 | MUST | PWM frequency ≥1000 Hz (set to 2000 Hz) | firmware/main/app_config.h |
| REQ-ELEC-023 | MUST | Independent 8-bit minimum (14-bit used) per-channel resolution | firmware/main/app_config.h |

## Success Criteria
- `idf.py build` configures without errors (toolchain resolution)
- `python tools/compliance_tracker/check_compliance.py` runs and produces compliance-matrix.csv
- All 7 component directories present with CMakeLists.txt
- schemas/ contain valid JSON matching spec §8.3 and §9.3
