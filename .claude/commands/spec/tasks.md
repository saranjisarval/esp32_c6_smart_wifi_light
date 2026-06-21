---
allowed-tools: Bash(cat:*), Bash(test:*), Bash(ls:*), Bash(grep:*)
description: Create or review tasks.md for the active firmware phase (gated by design approval)
---

## Active Spec

!`cat spec/.current-spec 2>/dev/null || echo "No active spec."`

## Design Approval Gate

!`current=$(cat spec/.current-spec 2>/dev/null)
if [ -z "$current" ]; then echo "ERROR: No active spec."; exit 0; fi
if [ -f "spec/$current/.requirements-approved" ]; then echo "✅ requirements"; else echo "❌ requirements"; fi
if [ -f "spec/$current/.design-approved" ]; then echo "✅ design — proceed to tasks"; else echo "❌ design NOT approved. Run /spec:approve design first."; fi`

## Design Document

!`current=$(cat spec/.current-spec 2>/dev/null); cat spec/$current/design.md 2>/dev/null`

## Your Task

If design is approved, create `spec/<current>/tasks.md` with checkbox tasks.

Structure the tasks into 4 phases:

```markdown
# Tasks: <phase-name>

## Phase A — Interfaces (headers)
- [ ] Finalise public API in `include/<name>.h` with all REQ tags  [REQ-XXX-NNN]
- [ ] Review struct/enum definitions against schemas/device_state.json if applicable

## Phase B — Implementation (source files)
- [ ] Implement `src/<file>.c` — <brief description>  [REQ-XXX-NNN]
- [ ] (repeat for each .c file)

## Phase C — Tests
- [ ] Write `test/test_<name>.c` — unit tests for all public functions
- [ ] Verify `pytest tests/host/` passes

## Phase D — Integration & Compliance
- [ ] `idf.py build` passes with zero warnings
- [ ] `python tools/compliance_tracker/check_compliance.py` shows all phase REQs as Implemented
- [ ] On-device: flash to ESP32-C6 DevKit, verify behaviour matches spec requirement
- [ ] Update `spec/<current>/README.md` status checklist

## Notes
- Each task line MUST include the `[REQ-XXX-NNN]` tag it satisfies
- Mark tasks `[x]` as you complete them via `/spec:update-task`
- Commit after each Phase completion with message: "feat(<component>): Phase X complete — <summary>"
```

If `tasks.md` already exists, display it.
When satisfied, remind the user: run `/spec:approve tasks`
