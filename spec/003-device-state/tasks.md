# Tasks: Device State Model

## Phase A — Interfaces
- [x] device_state.h — device_state_t struct mirrors schemas/device_state.json  [REQ-FW-012]
- [x] color_mode_t, color_rgb_t enums/structs defined

## Phase B — Implementation
- [x] device_state.c — init, mutex-guarded setters, factory reset  [REQ-FW-012 REQ-FW-022]
- [x] nvs_persistence.c — NVS namespace "bulb_state", load/save/erase  [REQ-FW-012 REQ-SEC-003]

## Phase C — Tests
- [ ] test_device_state.c — test init, set_on_off, set_cct, set_rgb, factory_reset  [REQ-FW-012]

## Phase D — Integration & Compliance
- [x] idf.py build passes with zero warnings
- [x] All device state REQ IDs tagged in source
- [ ] On-device: power-cycle test — state persists across mains interruption  [REQ-FW-012]
