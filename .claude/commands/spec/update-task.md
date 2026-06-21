---
allowed-tools: Bash(cat:*), Bash(grep:*), Bash(test:*), Write
description: Mark a task as complete in the active phase tasks.md
argument-hint: <task description or task number>
---

## Active Spec

!`cat spec/.current-spec 2>/dev/null || echo "No active spec."`

## Current Uncompleted Tasks

!`current=$(cat spec/.current-spec 2>/dev/null)
grep -n '^\- \[ \]' spec/$current/tasks.md 2>/dev/null | head -20`

## Progress Summary

!`current=$(cat spec/.current-spec 2>/dev/null)
done=$(grep -c '^\- \[x\]' spec/$current/tasks.md 2>/dev/null || echo 0)
total=$(grep -c '^\- \[' spec/$current/tasks.md 2>/dev/null || echo 0)
echo "Completed: $done / $total"`

## Your Task

Task to mark complete: **$ARGUMENTS**

1. Find the task in `spec/<current>/tasks.md` that matches `$ARGUMENTS`
   (by description keyword or line number)
2. Change `- [ ]` to `- [x]` for that task using the Write tool
3. Show updated progress: `X / Y tasks complete`
4. Recommend the next uncompleted task to work on
5. If all tasks in a Phase section (A/B/C/D) are complete, suggest:
   - Running `idf.py build` (Phases B/C)
   - Running `python tools/compliance_tracker/check_compliance.py` (Phase D)
   - Committing the phase work
