# Tasks: Diagnostics

## Phase A — Interfaces
- [x] diagnostics.h — diagnostics_init, get_reboot_count, factory_reset  [REQ-FW-020 REQ-FW-022]
- [x] crash_log.h — crash_log_record_reboot, get_count  [REQ-FW-021]

## Phase B — Implementation
- [x] diagnostics.c — boot reason check, crash_log_record_reboot call  [REQ-FW-020 REQ-FW-021]
- [x] crash_log.c — NVS namespace "crash_log", reboot count + reason  [REQ-FW-021]

## Phase C — Tests
- [ ] test_diagnostics.c — mock NVS, verify reboot count increments  [REQ-FW-021]

## Phase D — Integration & Compliance
- [x] idf.py build passes
- [x] diagnostics REQ IDs tagged in source
- [ ] On-device: force watchdog reset, verify crash_log NVS entry on next boot  [REQ-FW-021]
