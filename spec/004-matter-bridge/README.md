# Phase 004 — Matter Bridge

| Field | Value |
|---|---|
| Created | 2026-06-21 |
| Status | 🔄 In Progress — Next Active Phase |

## Status Checklist

- [ ] Requirements written
- [ ] Requirements approved
- [ ] Design written
- [ ] Design approved
- [ ] Tasks written
- [ ] Tasks approved
- [ ] Implementation complete

## Summary

Full Matter stack initialisation using Espressif `esp-matter` SDK. Registers the
Extended Color Light device type (0x010D) with On/Off, Level Control, Color Control
(HSV+CT+XY), OTA Requestor, and General Diagnostics clusters. Implements multi-fabric
support and loads the Device Attestation Certificate from the mfg NVS partition.

## Next Action

Run `/spec:requirements` to write the requirements.md for this phase.
