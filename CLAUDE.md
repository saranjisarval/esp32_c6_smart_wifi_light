# Claude Code — Spec-Driven Development Guide
# Smart LED Bulb (ESP32-C6, RGBCCT, Matter/WiFi)
# Spec: docs/smart-led-bulb-spec.md  SPEC-SLB-A60E27-RGBCCT-001 v1.0.0

## Project Identity

This project uses **Spec-Driven Development (SDD)**. The file `docs/smart-led-bulb-spec.md`
is the authoritative source of truth. Every implementation decision must trace back to a
Requirement ID (`REQ-<CATEGORY>-<NUMBER>`). Never modify the spec file. Never add a feature
that is not backed by a REQ ID.

## Hardware Platform

- **SoC**: Espressif ESP32-C6 (RISC-V, 160 MHz, WiFi 6 + 802.15.4 + BLE 5.0)
- **Dev board**: ESP32-C6 DevKit (official Espressif board) — `app_config.h` is the only
  board-specific file; swap it for the production PCB without touching any other source
- **Flash**: 8 MB (dual-bank OTA requires headroom for Matter stack ~1.5 MB per slot)
- **SDK**: ESP-IDF + esp-matter (latest stable, pinned in `.devcontainer/Dockerfile`)
- **RTOS**: FreeRTOS (via ESP-IDF)

## REQ-ID → Component Mapping

Use this table to find where to implement any requirement. All implementation lives under
`firmware/components/`. When implementing a requirement, tag the responsible function with
`/* REQ-XXX-NNN */` in its declaration AND in the .c file at the point of implementation.

| Category | REQ IDs | Component directory | Key files |
|---|---|---|---|
| Lighting control | REQ-FW-010..014, REQ-ELEC-022,023 | `lighting_control/` | dimming_curve, cct_mixer, rgb_mapper, scene_engine |
| Matter clusters | REQ-MATTER-001..009, REQ-FW-003 | `matter_bridge/` | clusters/on_off, level_control, color_control |
| Device state | §8.3 state model, REQ-FW-012 | `device_state/` | device_state, nvs_persistence |
| OTA updates | REQ-OTA-001..008 | `ota_manager/` | ota_manager, manifest_parser, ota_scheduler |
| Connectivity | REQ-CONN-001..010, REQ-FW-030,031 | `connectivity/` | wifi_manager, thread_manager, mdns_service |
| Security | REQ-SEC-001..011 | `security/` | secure_boot_config, nvs_encryption |
| Diagnostics | REQ-FW-020..022 | `diagnostics/` | diagnostics, crash_log |

## Traceability Convention (MANDATORY)

Every function that implements a requirement MUST carry the REQ tag in its declaration:

```c
// In header (.h):
/* REQ-FW-010 */ uint16_t dimming_curve_percent_to_duty(uint8_t percent);

// In source (.c) at the implementation:
/* REQ-FW-010: CIE 1931 perceptual lightness curve (L*) mapped to 14-bit PWM duty */
uint16_t dimming_curve_percent_to_duty(uint8_t percent) { ... }
```

The compliance tracker (`tools/compliance_tracker/check_compliance.py`) greps for these
tags and generates `docs/compliance-matrix.csv`. A build is not considered "done" until
every MUST requirement appears in the matrix as Implemented.

Multiple REQ IDs may be tagged on a single function (space-separated on the same comment
line): `/* REQ-FW-010 REQ-ELEC-022 */`

## Coding Conventions

- **Language**: C99 for all firmware; Python 3.10+ for host tools
- **No heap allocation at runtime** in lighting-critical paths; use static buffers or
  pre-allocated pools. `malloc`/`calloc` only during init phase.
- **No blocking calls in ISR context**. Use `portYIELD_FROM_ISR()` pattern.
- **Error handling**: `ESP_ERROR_CHECK()` for fatal init paths; `ESP_LOGE` + graceful
  degradation for runtime errors (never `abort()` during lamp operation).
- **Constants**: use `#define` for hardware constants in `app_config.h`;
  use `static const` for lookup tables in source files.
- **Comments**: only where WHY is non-obvious. REQ tags are not comments — they are
  traceability markers and are always required.
- **MISRA-adjacent**: no implicit integer coercions, explicit casts, no VLAs, no
  `goto` except in error-unwind patterns.

## Build Commands

```bash
# Set up environment (run once per shell session)
. $IDF_PATH/export.sh
export ESP_MATTER_PATH=/opt/esp-matter

# Full build
cd firmware && idf.py build

# Flash + monitor (ESP32-C6 DevKit connected via USB)
idf.py -p /dev/ttyUSB0 flash monitor

# Host-side unit tests (no hardware required)
pytest tests/host/ -v

# Compliance check — must pass before any PR
python tools/compliance_tracker/check_compliance.py
```

## Definition of Done (per component)

A component is complete when ALL of the following are true:

1. `idf.py build` succeeds with zero warnings for that component
2. All `/* REQ-XXX-NNN */` tags are present for every MUST requirement in the component's scope
3. `python tools/compliance_tracker/check_compliance.py` shows all component REQs as Implemented
4. Unit tests in `components/<name>/test/` pass under `pytest tests/host/`
5. No hardcoded credentials, keys, or device-specific values (all in `app_config.h` or NVS)

## Component Dependency Order (init sequence)

```
diagnostics_init()          ← captures prior crash reason before anything else
  → nvs_flash_init()        ← NVS required by everything below
  → security_nvs_encryption_init()
  → device_state_init()     ← restores last state (REQ-FW-012)
  → lighting_control_init() ← configures LEDC PWM channels
  → matter_bridge_init()    ← starts Matter stack, registers clusters
  → connectivity_init()     ← WiFi + Thread + mDNS
  → ota_manager_init()      ← background OTA check task
```

## Key Spec Constraints to Remember

- **PWM frequency**: ≥2000 Hz (REQ-ELEC-022) — `APP_LEDC_FREQUENCY_HZ 2000`
- **PWM resolution**: 14-bit preferred (REQ-ELEC-023) — `APP_LEDC_DUTY_RES LEDC_TIMER_14_BIT`
- **Dimming range**: 1%–100% (REQ-ELEC-011) — never drive to 0 while logically "on"
- **Standby power**: ≤0.5 W (REQ-ELEC-006) — keep WiFi/Thread in low-power mode when idle
- **CCT range**: 2700K–6500K (REQ-PHOT-004) — mireds: 153 (6500K) to 370 (2700K)
- **Power-on default**: restore last state (REQ-FW-012) — read from NVS before lighting init
- **OTA rollback**: 5-minute boot health window (REQ-OTA-001)
- **Local API (REQ-FW-030)**: DEFERRED — gated behind `CONFIG_LOCAL_API` Kconfig flag

## Deferred Features

These are spec'd but not in scope for Phase 1–10 of this implementation:
- `CONFIG_LOCAL_API=n` — local MQTT/HTTP bridge (REQ-FW-030) — implement after Matter stable
- `CONFIG_ENERGY_METERING=n` — power metering (REQ-FW-040, COULD)
- NFC commissioning (REQ-MATTER-005, COULD)

## Schemas

`schemas/device_state.json` and `schemas/ota_manifest.json` are extracted verbatim from the
spec (§8.3 and §9.3 respectively). These are canonical. If the spec changes, update the
schemas and re-derive the C structs in `device_state/include/device_state.h`.

## Factory & Certification Notes (human tasks — not Claude's scope)

- Matter DAC provisioning: requires CSA PAA agreement + factory NVS flash (`tools/factory_flash/provision.py` is the stub)
- UKCA/RF/LM-79 certification: physical lab testing
- LED driver IC selection and thermal DFMEA: vendor deliverable
- eFuse burning for secure boot: done via `espsecure.py` during production, not at dev time
