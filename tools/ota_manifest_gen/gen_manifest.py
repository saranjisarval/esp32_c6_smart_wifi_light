#!/usr/bin/env python3
"""
gen_manifest.py — OTA manifest generator + signer
Produces a signed JSON manifest per schemas/ota_manifest.json (spec §9.3).
REQ-OTA-006: machine-readable manifest with ECDSA P-256 signature.

Usage:
    python tools/ota_manifest_gen/gen_manifest.py \\
        --image firmware/build/smart_led_bulb.bin \\
        --firmware-version 1.2.3 \\
        --hw-revision PCB-REVA \\
        --min-bootloader 0.1.0 \\
        --signing-key ota_signing_key.pem \\
        --output dist/manifest_1.2.3.json

Generate a new signing key (run once — store securely, never commit):
    openssl ecparam -name prime256v1 -genkey -noout -out ota_signing_key.pem
    openssl ec -in ota_signing_key.pem -pubout -out ota_signing_key_pub.pem
"""

import argparse
import hashlib
import json
import base64
import sys
from pathlib import Path


def sha256_file(path: Path) -> str:
    h = hashlib.sha256()
    data = path.read_bytes()
    h.update(data)
    return h.hexdigest()


def sign_digest(hex_digest: str, key_path: Path) -> str:
    try:
        from cryptography.hazmat.primitives import hashes, serialization
        from cryptography.hazmat.primitives.asymmetric import ec
    except ImportError:
        print("ERROR: 'cryptography' package required. Install with: pip install cryptography")
        sys.exit(1)

    key_bytes = key_path.read_bytes()
    private_key = serialization.load_pem_private_key(key_bytes, password=None)
    signature = private_key.sign(bytes.fromhex(hex_digest), ec.ECDSA(hashes.SHA256()))
    return base64.b64encode(signature).decode("ascii")


def main() -> None:
    p = argparse.ArgumentParser(
        description="Generate and sign an OTA firmware manifest (REQ-OTA-006)"
    )
    p.add_argument("--image",             required=True, type=Path,  help="Path to firmware .bin image")
    p.add_argument("--firmware-version",  required=True,             help="Semantic version e.g. 1.2.3")
    p.add_argument("--hw-revision",       required=True,             help="Hardware revision e.g. PCB-REVA")
    p.add_argument("--min-bootloader",    required=True,             help="Minimum bootloader version")
    p.add_argument("--signing-key",       required=True, type=Path,  help="PEM private key (ECDSA P-256)")
    p.add_argument("--output",            required=True, type=Path,  help="Output manifest JSON path")
    p.add_argument("--release-notes-url", default=None,              help="URL to release notes")
    p.add_argument("--mandatory",         action="store_true",        help="Force update flag (security patches)")
    args = p.parse_args()

    if not args.image.exists():
        print(f"ERROR: image not found: {args.image}")
        sys.exit(1)
    if not args.signing_key.exists():
        print(f"ERROR: signing key not found: {args.signing_key}")
        sys.exit(1)

    image_sha256 = sha256_file(args.image)
    signature    = sign_digest(image_sha256, args.signing_key)

    manifest = {
        "manifestVersion":      "1.0",
        "hardwareRevision":     args.hw_revision,
        "firmwareVersion":      args.firmware_version,
        "minBootloaderVersion": args.min_bootloader,
        "imageSha256":          image_sha256,
        "imageSizeBytes":       args.image.stat().st_size,
        "signature":            signature,
    }
    if args.release_notes_url:
        manifest["releaseNotesUrl"] = args.release_notes_url
    if args.mandatory:
        manifest["mandatory"] = True

    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")

    print(f"Manifest written: {args.output}")
    print(f"  firmwareVersion: {args.firmware_version}")
    print(f"  imageSha256:     {image_sha256[:16]}...")
    print(f"  imageSizeBytes:  {manifest['imageSizeBytes']}")
    print(f"  mandatory:       {manifest.get('mandatory', False)}")


if __name__ == "__main__":
    main()
