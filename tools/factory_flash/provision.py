#!/usr/bin/env python3
"""
provision.py — Factory NVS provisioning for per-unit data
Writes device-unique data to the mfg NVS partition:
  - Device serial number / Matter Device ID
  - Matter Device Attestation Certificate (DAC) + private key
  - Matter Certificate Declaration (CD)
  - Product Attestation Intermediate (PAI) certificate

REQ-MATTER-009: unique DAC + CD provisioned per unit during manufacturing
REQ-SEC-004: unique, immutable device identity — no shared keys across batches

WARNING: This script is a STUB. Full implementation requires:
  1. CSA PAA agreement and DAC issuance pipeline
  2. Integration with your HSM/PKI for DAC signing
  3. Serial number database and uniqueness enforcement

Usage (production):
    python tools/factory_flash/provision.py \\
        --port /dev/ttyUSB0 \\
        --serial SLB-2026-000001 \\
        --dac-cert certs/SLB-2026-000001_DAC.der \\
        --dac-key  certs/SLB-2026-000001_DAC_key.der \\
        --cd-cert  certs/CD.der \\
        --pai-cert certs/PAI.der
"""

import argparse
import sys
from pathlib import Path


def main() -> None:
    p = argparse.ArgumentParser(description="Factory NVS provisioning (REQ-MATTER-009)")
    p.add_argument("--port",     required=True,             help="Serial port e.g. /dev/ttyUSB0")
    p.add_argument("--serial",   required=True,             help="Unique device serial number")
    p.add_argument("--dac-cert", required=True, type=Path,  help="DAC certificate (DER)")
    p.add_argument("--dac-key",  required=True, type=Path,  help="DAC private key (DER) — handle with care")
    p.add_argument("--cd-cert",  required=True, type=Path,  help="Certificate Declaration (DER)")
    p.add_argument("--pai-cert", required=True, type=Path,  help="PAI certificate (DER)")
    p.add_argument("--dry-run",  action="store_true",       help="Validate inputs only, do not flash")
    args = p.parse_args()

    for field, path in [("--dac-cert", args.dac_cert), ("--dac-key", args.dac_key),
                        ("--cd-cert", args.cd_cert), ("--pai-cert", args.pai_cert)]:
        if not path.exists():
            print(f"ERROR: {field} not found: {path}")
            sys.exit(1)

    print(f"Provisioning device serial: {args.serial}")
    print(f"  DAC cert:  {args.dac_cert} ({args.dac_cert.stat().st_size} bytes)")
    print(f"  DAC key:   {args.dac_key}  ({args.dac_key.stat().st_size} bytes)")
    print(f"  CD cert:   {args.cd_cert}  ({args.cd_cert.stat().st_size} bytes)")
    print(f"  PAI cert:  {args.pai_cert} ({args.pai_cert.stat().st_size} bytes)")

    if args.dry_run:
        print("Dry run — not flashing.")
        return

    print("\nSTUB: Full implementation pending CSA PAA agreement + esptool NVS flash integration.")
    print("Reference: https://docs.espressif.com/projects/esp-matter/en/latest/esp32/developing.html#manufacturing")
    # TODO (Phase 7 / production):
    # 1. Generate NVS partition binary using esp-matter mfg tool:
    #    esp-matter/tools/mfg_tool/mfg_tool.py
    # 2. Flash mfg partition using esptool:
    #    esptool.py --port PORT write_flash MFG_PARTITION_OFFSET mfg.bin
    sys.exit(0)


if __name__ == "__main__":
    main()
