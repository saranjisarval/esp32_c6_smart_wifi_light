---
allowed-tools: Bash(cat:*), Bash(test:*), Bash(ls:*), Bash(grep:*)
description: Create or review requirements.md for the active firmware phase
---

## Active Spec

!`cat spec/.current-spec 2>/dev/null || echo "No active spec. Run /spec:new <phase-name> first."`

## Phase Directory Contents

!`current=$(cat spec/.current-spec 2>/dev/null); ls -1 spec/$current/ 2>/dev/null`

## CLAUDE.md REQ → Component Mapping

!`grep -A 30 "REQ-ID → Component Mapping" CLAUDE.md 2>/dev/null | head -35`

## Your Task

Read the active spec name from the output above, then:

**If `requirements.md` does NOT exist in that directory:**

Create `spec/<current>/requirements.md` with these sections:

```markdown
# Requirements: <phase-name>

## Spec Reference
- Product spec: docs/smart-led-bulb-spec.md
- Document ID: SPEC-SLB-A60E27-RGBCCT-001

## Requirements Covered by This Phase

List each REQ ID this phase implements, copied from the product spec.
Format:
| REQ ID | Priority | Requirement Summary | Component |
|---|---|---|---|
| REQ-XXX-NNN | MUST | ... | firmware/components/... |

## Source of REQ IDs for This Phase

Cross-reference the CLAUDE.md component mapping table to identify which
REQ IDs belong to this phase's component(s).

## User Stories (if applicable)
- As a user, I want [feature] so that [benefit]

## Functional Requirements
(derived from spec REQ IDs above)

## Non-Functional Requirements
(performance, timing, memory constraints from spec)

## Out of Scope for This Phase
(deferred items, Kconfig-gated features)

## Success Criteria
(how to verify this phase is complete — compile, tests pass, compliance check)
```

**If `requirements.md` already exists:**

Display it and offer suggestions for improvement. Check that:
- All REQ IDs for this phase are listed
- Priority (MUST/SHOULD/COULD) is correct per the product spec
- Success criteria include `python tools/compliance_tracker/check_compliance.py`

When satisfied, remind the user: run `/spec:approve requirements`
