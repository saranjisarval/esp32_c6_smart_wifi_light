---
allowed-tools: Bash(ls:*), Bash(echo:*), Bash(test:*), Bash(cat:*)
description: Switch the active spec to a different firmware phase
argument-hint: <spec-id or phase-name>
---

## Available Phase Specs

!`ls -d spec/[0-9]*/ 2>/dev/null | sort`

## Current Active Spec

!`cat spec/.current-spec 2>/dev/null || echo "(none)"`

## Your Task

Switch to: **$ARGUMENTS**

1. Find the spec directory matching `$ARGUMENTS`:
   - Try exact match: `spec/$ARGUMENTS/`
   - Try prefix match: `spec/*-$ARGUMENTS/` (e.g. `004` matches `004-matter-bridge`)
2. Verify the directory exists
3. Update `spec/.current-spec` with the matched directory name
4. Show the status of the newly active spec:
   - Approval markers present
   - Pending tasks count
5. Display the next recommended action (`/spec:requirements`, `/spec:design`, `/spec:tasks`, or `/spec:implement`)

If no argument provided, list all available specs with their status.
