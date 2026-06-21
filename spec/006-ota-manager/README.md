# Phase 006 — OTA Manager

| Field | Value |
|---|---|
| Created | 2026-06-21 |
| Status | 🔶 Partial — manifest parser + scheduler done; HTTPS + sig verify pending |

## Status Checklist

- [ ] Requirements written
- [ ] Requirements approved
- [ ] Design written
- [ ] Design approved
- [ ] Tasks written
- [ ] Tasks approved
- [ ] Implementation complete

## Already Implemented (scaffold)
- `manifest_parser.c` — JSON parsing of OTAManifest schema  [REQ-OTA-006]
- `ota_scheduler.c` — 2am–5am local-time window check  [REQ-OTA-005]
- `ota_manager.c` — rollback watchdog, A/B partition framework  [REQ-OTA-001]

## Remaining Work
- HTTPS OTA image download via Matter OTA Requestor cluster  [REQ-OTA-002]
- ECDSA P-256 image signature verification (mbedTLS)  [REQ-OTA-003]
- Staged rollout support  [REQ-OTA-007]
- Full test_manifest_parser.c + test_ota_rollback.c  [REQ-QA-006]

## Key REQs
REQ-OTA-001..008
