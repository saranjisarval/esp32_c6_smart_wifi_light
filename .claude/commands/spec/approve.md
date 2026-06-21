---
allowed-tools: Bash(cat:*), Bash(test:*), Bash(touch:*), Bash(ls:*), Bash(echo:*)
description: Approve a phase document and unlock the next step
argument-hint: requirements | design | tasks
---

## Active Spec

!`cat spec/.current-spec 2>/dev/null || echo "No active spec."`

## Current Approval Status

!`current=$(cat spec/.current-spec 2>/dev/null)
if [ -z "$current" ]; then echo "No active spec."; exit 0; fi
echo "Spec: $current"
if [ -f "spec/$current/.requirements-approved" ]; then echo "✅ requirements"; else echo "⬜ requirements"; fi
if [ -f "spec/$current/.design-approved" ]; then echo "✅ design"; else echo "⬜ design"; fi
if [ -f "spec/$current/.tasks-approved" ]; then echo "✅ tasks"; else echo "⬜ tasks"; fi`

## Your Task

Phase to approve: **$ARGUMENTS**

1. Read `spec/<current>/$ARGUMENTS.md` and verify it is complete:
   - `requirements`: all REQ IDs for this phase are listed with priorities
   - `design`: architecture, API contract, and testing strategy are documented
   - `tasks`: all tasks have `[REQ-XXX-NNN]` tags and cover Phases A–D

2. If the document passes review, create the approval marker:
   - `touch spec/<current>/.$ARGUMENTS-approved`

3. Update `spec/<current>/README.md` status checklist (mark the approved item `[x]`)

4. Guide the user to the next step:
   - After `requirements` approved → run `/spec:design`
   - After `design` approved → run `/spec:tasks`
   - After `tasks` approved → run `/spec:implement`

If $ARGUMENTS is not one of `requirements`, `design`, `tasks` — list valid options.
