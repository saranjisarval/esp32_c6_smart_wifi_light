# Tasks: Python Tooling

## Phase A — Interfaces
- [x] Define compliance CSV output schema: req_id, priority, status, summary, impl_files

## Phase B — Implementation
- [x] check_compliance.py — spec REQ extraction + firmware grep + CSV output  [All REQs]
- [x] gen_manifest.py — OTA manifest generation + ECDSA P-256 signature  [REQ-OTA-006]
- [x] provision.py — factory NVS stub with argument validation  [REQ-MATTER-009 REQ-SEC-004]
- [x] requirements-tools.txt — cryptography, pytest, pytest-embedded

## Phase C — Tests
- [ ] test_gen_manifest.py — verify manifest JSON schema + base64 signature format  [REQ-OTA-006]
- [ ] test_check_compliance.py — verify REQ extraction from mock spec  [All REQs]

## Phase D — Integration & Compliance
- [x] check_compliance.py runs end-to-end on current codebase
- [ ] gen_manifest.py tested with a real firmware binary and signing key
- [ ] provision.py --dry-run validates all certificate arguments correctly
