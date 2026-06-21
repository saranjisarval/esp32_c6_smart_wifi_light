# Tasks: Project Scaffold

## Phase A — Interfaces
- [x] Create CLAUDE.md with REQ→component map and traceability convention  [REQ-FW-003]
- [x] Create firmware/main/app_config.h — board-specific GPIO/LEDC constants  [REQ-ELEC-022 REQ-ELEC-023]

## Phase B — Implementation
- [x] firmware/CMakeLists.txt — ESP-IDF + esp-matter project  [REQ-FW-004]
- [x] firmware/partitions.csv — dual-bank OTA partition table  [REQ-OTA-001]
- [x] firmware/sdkconfig.defaults — ESP32-C6 baseline config  [REQ-SEC-002 REQ-SEC-003]
- [x] firmware/Kconfig.projbuild — feature flags (LOCAL_API, ENERGY_METERING, EFFECTS)  [REQ-FW-006]
- [x] firmware/main/main.c — component init entry point  [REQ-FW-003]
- [x] schemas/device_state.json — verbatim from spec §8.3  [REQ-APP-003]
- [x] schemas/ota_manifest.json — verbatim from spec §9.3  [REQ-OTA-006]
- [x] All 7 component CMakeLists.txt stubs  [REQ-FW-003]

## Phase C — Tests
- [x] No unit tests for scaffold (build system only)

## Phase D — Integration & Compliance
- [x] Compliance tracker tool created: tools/compliance_tracker/check_compliance.py
- [x] OTA manifest generator: tools/ota_manifest_gen/gen_manifest.py  [REQ-OTA-006]
- [x] .devcontainer/Dockerfile with pinned ESP-IDF v5.4.1 + esp-matter v1.4.0  [REQ-FW-004]
