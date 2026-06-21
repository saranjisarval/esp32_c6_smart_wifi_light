---
allowed-tools: Bash(cat:*), Bash(test:*), Bash(ls:*), Bash(grep:*)
description: Start or continue implementation of the active firmware phase
argument-hint: <optional: phase-letter A|B|C|D>
---

## Active Spec

!`cat spec/.current-spec 2>/dev/null || echo "No active spec."`

## All Approvals Gate

!`current=$(cat spec/.current-spec 2>/dev/null)
if [ -z "$current" ]; then echo "No active spec."; exit 0; fi
req=$(test -f "spec/$current/.requirements-approved" && echo "✅" || echo "❌")
des=$(test -f "spec/$current/.design-approved"     && echo "✅" || echo "❌")
tsk=$(test -f "spec/$current/.tasks-approved"      && echo "✅" || echo "❌")
echo "$req requirements  $des design  $tsk tasks"
if [ ! -f "spec/$current/.requirements-approved" ] || [ ! -f "spec/$current/.design-approved" ] || [ ! -f "spec/$current/.tasks-approved" ]; then
    echo "Run /spec:approve for each unapproved phase before implementing."
fi`

## Pending Tasks

!`current=$(cat spec/.current-spec 2>/dev/null)
echo "=== UNCOMPLETED TASKS ==="
grep '^\- \[ \]' spec/$current/tasks.md 2>/dev/null | head -25
echo ""
echo "=== COMPLETED TASKS ==="
grep '^\- \[x\]' spec/$current/tasks.md 2>/dev/null | wc -l | xargs echo "completed:"
grep '^\- \[ \]' spec/$current/tasks.md 2>/dev/null | wc -l | xargs echo "remaining:"`

## Design Reference

!`current=$(cat spec/.current-spec 2>/dev/null); cat spec/$current/design.md 2>/dev/null | head -50`

## CLAUDE.md — Key Constraints

!`grep -A 10 "Key Spec Constraints" CLAUDE.md 2>/dev/null | head -15`

## Your Task

All approvals must be in place. Then:

1. If `$ARGUMENTS` is a phase letter (A/B/C/D), focus on that phase's tasks only.
   Otherwise, start from the first uncompleted task in tasks.md.

2. Work through tasks **sequentially** — complete and verify one before starting the next.

3. For every function you implement:
   - Add `/* REQ-XXX-NNN */` tag in the header declaration AND the .c file
   - Follow CLAUDE.md coding conventions (C99, no heap in lighting path, etc.)

4. After completing each Phase (A/B/C/D):
   - Run `idf.py build` — must produce zero warnings
   - Run `python tools/compliance_tracker/check_compliance.py`
   - Mark completed tasks `[x]` via `/spec:update-task`
   - Commit: `feat(<component>): Phase X complete — <summary>`

5. After all tasks are `[x]`:
   - Run final compliance check
   - Flash to ESP32-C6 DevKit and verify on-device behaviour
   - Update `spec/<current>/README.md` status → Implementation complete ✅
