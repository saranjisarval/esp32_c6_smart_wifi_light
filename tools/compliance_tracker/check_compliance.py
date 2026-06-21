#!/usr/bin/env python3
"""
check_compliance.py — SDD compliance tracker
Scans firmware/ source for /* REQ-XXX-NNN */ tags and generates
docs/compliance-matrix.csv showing implemented vs. unimplemented requirements.

Usage:
    python tools/compliance_tracker/check_compliance.py

Exit codes:
    0 — all MUST requirements implemented
    1 — one or more MUST requirements not yet tagged in code
"""

import re
import csv
import sys
from pathlib import Path

ROOT = Path(__file__).parent.parent.parent
SPEC_FILE = ROOT / "docs" / "smart-led-bulb-spec.md"
FIRMWARE_DIR = ROOT / "firmware"
OUTPUT_CSV = ROOT / "docs" / "compliance-matrix.csv"

REQ_PATTERN = re.compile(r"\bREQ-[A-Z]+-\d+\b")

PRIORITY_KEYWORDS = {
    "[MUST]": "MUST",
    "[SHOULD]": "SHOULD",
    "[COULD]": "COULD",
    "[WON'T": "WONT",
}


def extract_spec_requirements() -> dict:
    """Parse spec and return {req_id: {priority, summary}} for all REQ IDs."""
    reqs = {}
    with SPEC_FILE.open(encoding="utf-8") as f:
        lines = f.readlines()

    for i, line in enumerate(lines):
        for req_id in REQ_PATTERN.findall(line):
            if req_id not in reqs:
                priority = "UNKNOWN"
                for kw, pri in PRIORITY_KEYWORDS.items():
                    if kw in line:
                        priority = pri
                        break
                # Extract a short summary from the same table row
                summary = line.strip()[:80].replace(",", ";")
                reqs[req_id] = {
                    "priority": priority,
                    "summary": summary,
                    "impl_files": [],
                }
    return reqs


def scan_firmware_sources(reqs: dict) -> dict:
    """Grep all .c and .h files for REQ tags and record which files implement each."""
    extensions = {".c", ".h"}
    for src_file in FIRMWARE_DIR.rglob("*"):
        if src_file.suffix not in extensions:
            continue
        try:
            content = src_file.read_text(encoding="utf-8", errors="ignore")
        except OSError:
            continue

        for req_id in REQ_PATTERN.findall(content):
            if req_id in reqs:
                rel = str(src_file.relative_to(ROOT))
                if rel not in reqs[req_id]["impl_files"]:
                    reqs[req_id]["impl_files"].append(rel)
    return reqs


def write_csv(reqs: dict) -> None:
    OUTPUT_CSV.parent.mkdir(parents=True, exist_ok=True)
    with OUTPUT_CSV.open("w", newline="", encoding="utf-8") as f:
        writer = csv.writer(f)
        writer.writerow(["req_id", "priority", "status", "summary", "impl_files"])
        for req_id, data in sorted(reqs.items()):
            status = "Implemented" if data["impl_files"] else "Not Implemented"
            writer.writerow([
                req_id,
                data["priority"],
                status,
                data["summary"],
                "; ".join(data["impl_files"]),
            ])
    print(f"Compliance matrix → {OUTPUT_CSV}")


def report(reqs: dict) -> int:
    total = len(reqs)
    impl = sum(1 for d in reqs.values() if d["impl_files"])
    must_unimpl = [
        req_id for req_id, d in sorted(reqs.items())
        if not d["impl_files"] and d["priority"] in ("MUST", "UNKNOWN")
    ]

    print(f"\nTotal requirements: {total}")
    print(f"Implemented:        {impl}")
    print(f"Not implemented:    {total - impl}")

    if must_unimpl:
        print(f"\nUnimplemented MUST requirements ({len(must_unimpl)}):")
        for req_id in must_unimpl:
            print(f"  {req_id}  {reqs[req_id]['summary'][:60]}")
        return 1
    else:
        print("\nAll MUST requirements are tagged in code.")
        return 0


if __name__ == "__main__":
    reqs = extract_spec_requirements()
    reqs = scan_firmware_sources(reqs)
    write_csv(reqs)
    sys.exit(report(reqs))
