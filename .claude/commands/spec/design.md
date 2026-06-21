---
allowed-tools: Bash(cat:*), Bash(test:*), Bash(ls:*), Bash(grep:*)
description: Create or review design.md for the active firmware phase (gated by requirements approval)
---

## Active Spec

!`cat spec/.current-spec 2>/dev/null || echo "No active spec."`

## Requirements Approval Gate

!`current=$(cat spec/.current-spec 2>/dev/null)
if [ -z "$current" ]; then
    echo "ERROR: No active spec. Run /spec:new first."
    exit 0
fi
if [ -f "spec/$current/.requirements-approved" ]; then
    echo "✅ Requirements approved — proceed to design"
else
    echo "❌ Requirements NOT approved. Run /spec:approve requirements first."
fi`

## Existing Requirements

!`current=$(cat spec/.current-spec 2>/dev/null); cat spec/$current/requirements.md 2>/dev/null | head -60`

## Component Files Already in Place

!`current=$(cat spec/.current-spec 2>/dev/null)
phase=$(echo $current | sed 's/^[0-9]*-//')
find firmware/components/$phase/ -type f 2>/dev/null | sort | head -30`

## CLAUDE.md — Coding Conventions & Init Order

!`grep -A 15 "Coding Conventions" CLAUDE.md 2>/dev/null | head -20`

## Your Task

If requirements are approved, create `spec/<current>/design.md` with these sections:

```markdown
# Design: <phase-name>

## Overview
One-paragraph description of what this phase builds and why.

## Architecture Diagram (ASCII)
Show how this component fits into the overall system.
Reference firmware/main/main.c init order from CLAUDE.md.

## Component Structure
List files to be implemented with purpose:
- firmware/components/<name>/include/*.h  — public API
- firmware/components/<name>/src/*.c      — implementation
- firmware/components/<name>/test/        — unit tests

## Key Algorithms / Data Structures
Describe non-obvious logic (e.g., CIE L* curve, mired conversion).
Include any lookup tables or state machine diagrams.

## REQ-ID → Implementation Mapping
| REQ ID | Implementation location | Notes |
|---|---|---|
| REQ-XXX-NNN | firmware/components/xxx/src/file.c:function_name | ... |

## API Contract
Public header functions with their REQ tags (copy from the .h file).

## Dependencies
- Other components this phase depends on (init order)
- External ESP-IDF / esp-matter APIs used

## Testing Strategy
- Host-side unit tests (no hardware): firmware/components/<name>/test/
- On-device tests: tests/target/
- Compliance verification: python tools/compliance_tracker/check_compliance.py

## Risks & Mitigations
Any non-obvious implementation risks specific to this phase.
```

If `design.md` already exists, display it and check completeness.
When satisfied, remind the user: run `/spec:approve design`
