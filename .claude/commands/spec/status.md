---
allowed-tools: Bash(cat:*), Bash(ls:*), Bash(grep:*), Bash(test:*), Bash(find:*), Bash(echo:*)
description: Show status dashboard for all firmware phase specs
---

## Active Spec

!`cat spec/.current-spec 2>/dev/null || echo "(none)"`

## Phase Status Dashboard

!`echo "ID   | Phase Name                | Req | Des | Tsk | Tasks Done"
echo "-----|---------------------------|-----|-----|-----|------------"
for dir in $(ls -d spec/[0-9]*/ 2>/dev/null | sort); do
    name=$(basename $dir)
    req=$(test -f "$dir.requirements-approved" && echo "✅" || echo "⬜")
    des=$(test -f "$dir.design-approved"       && echo "✅" || echo "⬜")
    tsk=$(test -f "$dir.tasks-approved"        && echo "✅" || echo "⬜")
    done_count=$(grep -c '^\- \[x\]' "$dir/tasks.md" 2>/dev/null || echo 0)
    total_count=$(grep -c '^\- \[' "$dir/tasks.md" 2>/dev/null || echo 0)
    active=$(test "$(cat spec/.current-spec 2>/dev/null)" = "$name" && echo " ◀ ACTIVE" || echo "")
    printf "%-6s| %-25s | %s   | %s   | %s   | %s/%s%s\n" "$name" "" "$req" "$des" "$tsk" "$done_count" "$total_count" "$active"
done`

## Compliance Coverage

!`python3 tools/compliance_tracker/check_compliance.py 2>/dev/null | tail -10 || echo "Run: python tools/compliance_tracker/check_compliance.py"`

## Next Recommended Actions

!`current=$(cat spec/.current-spec 2>/dev/null)
if [ -z "$current" ]; then
    echo "No active spec. Run /spec:new <phase-name> to start."
    exit 0
fi
echo "Active: $current"
if [ ! -f "spec/$current/.requirements-approved" ]; then
    echo "→ Next: /spec:requirements  (write requirements.md)"
elif [ ! -f "spec/$current/.design-approved" ]; then
    echo "→ Next: /spec:design        (write design.md)"
elif [ ! -f "spec/$current/.tasks-approved" ]; then
    echo "→ Next: /spec:tasks         (write tasks.md)"
else
    remaining=$(grep -c '^\- \[ \]' "spec/$current/tasks.md" 2>/dev/null || echo 0)
    if [ "$remaining" -gt 0 ]; then
        echo "→ Next: /spec:implement     ($remaining tasks remaining)"
    else
        echo "→ Phase $current COMPLETE. Run /spec:switch <next-phase> to continue."
    fi
fi`
