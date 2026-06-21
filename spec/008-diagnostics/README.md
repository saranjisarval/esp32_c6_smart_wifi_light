# Phase 008 — Diagnostics

| Field | Value |
|---|---|
| Created | 2026-06-21 |
| Status | ✅ Complete |

## Status Checklist

- [x] Requirements written
- [x] Requirements approved
- [x] Design written
- [x] Design approved
- [x] Tasks written
- [x] Tasks approved
- [x] Implementation complete

## Summary

Crash/watchdog reason logging to NVS on every boot, reboot count accumulation,
factory reset trigger, and Matter General Diagnostics cluster support.
diagnostics_init() is the first call in app_main to capture pre-crash context.
