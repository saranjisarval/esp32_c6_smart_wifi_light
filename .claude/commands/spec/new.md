---
allowed-tools: Bash(ls:*), Bash(echo:*), Bash(date:*), Bash(mkdir:*), Bash(test:*)
description: Create a new firmware phase spec directory
argument-hint: <phase-name>
---

## Current Specs

!`ls -d spec/[0-9]*/ 2>/dev/null | sort`

## Create New Phase Spec

Phase name argument: $ARGUMENTS

Your task:

1. Count the existing numbered spec directories to determine the next ID (format: `001`, `002`, ...)
2. Create the directory `spec/<ID>-$ARGUMENTS/`
3. Update `spec/.current-spec` with the new directory name
4. Create `spec/<ID>-$ARGUMENTS/README.md` with this content:
   - Feature: $ARGUMENTS
   - Created: (current date)
   - Status checklist:
     - [ ] Requirements written
     - [ ] Requirements approved
     - [ ] Design written
     - [ ] Design approved
     - [ ] Tasks written
     - [ ] Tasks approved
     - [ ] Implementation complete
5. Remind the user to run `/spec:requirements` next to define the REQ IDs this phase covers

Reference `CLAUDE.md` → "REQ-ID → Component Mapping" table to help identify which
requirements belong to the new phase.
