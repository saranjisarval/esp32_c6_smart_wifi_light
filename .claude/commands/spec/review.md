---
allowed-tools: Bash(cat:*), Bash(test:*), Bash(ls:*), Bash(grep:*), Bash(find:*)
description: Review the active phase — spec docs or implementation against requirements
---

## Active Spec

!`cat spec/.current-spec 2>/dev/null || echo "No active spec."`

## Approval Status

!`current=$(cat spec/.current-spec 2>/dev/null)
if [ -z "$current" ]; then echo "No active spec."; exit 0; fi
req=$(test -f "spec/$current/.requirements-approved" && echo "✅" || echo "❌")
des=$(test -f "spec/$current/.design-approved"       && echo "✅" || echo "❌")
tsk=$(test -f "spec/$current/.tasks-approved"        && echo "✅" || echo "❌")
echo "$req requirements  $des design  $tsk tasks"
echo ""
done=$(grep -c '^\- \[x\]' "spec/$current/tasks.md" 2>/dev/null || echo 0)
total=$(grep -c '^\- \[' "spec/$current/tasks.md" 2>/dev/null || echo 0)
echo "Task progress: $done / $total"`

## Your Task

**If all three phases are approved (implementation review):**

1. Read `spec/<current>/requirements.md`, `design.md`, and `tasks.md`
2. Find the component source files listed in the design:
   `find firmware/components/<phase-component>/ -name "*.c" -o -name "*.h" | sort`
3. Verify compliance — for each REQ ID in requirements.md, confirm:
   - The `/* REQ-XXX-NNN */` tag appears in the corresponding source file
   - The implementation is substantive (not just a TODO stub for MUST requirements)
4. Run: `python tools/compliance_tracker/check_compliance.py`
5. Report: pass/fail for each REQ, with file:line reference for found implementations

**If specs are still being written (spec review):**

1. Show the first un-approved phase document
2. Check completeness against the template in the corresponding command file
3. Suggest any missing REQ IDs by cross-referencing CLAUDE.md component mapping
4. If satisfied: `run /spec:approve <phase>`
