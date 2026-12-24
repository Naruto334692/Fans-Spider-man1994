#!/usr/bin/env python3
"""Reassemble and validate the split v1.5 incremental patch archive."""
from pathlib import Path
import argparse, base64, hashlib, re, sys, zipfile

EXPECTED_SHA256 = "185636aef2745dcd94f67a0bc53873b0c2024cb3f22d5bd88f595b4918a9771e"
ARCHIVE_NAME = "WebCityChronicles_v1.5_incremental_patch.tar.xz"
PATTERN = re.compile(r"patch\.part(\d{2,})\.b64$")

def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--parts", type=Path, default=Path("release/v1.5"))
    parser.add_argument("--output", type=Path, default=Path(ARCHIVE_NAME))
    args = parser.parse_args()
    parts = sorted(((int(m.group(1)), p) for p in args.parts.iterdir()
                    if p.is_file() and (m := PATTERN.fullmatch(p.name))), key=lambda x: x[0])
    if not parts or [n for n, _ in parts] != list(range(1, len(parts) + 1)):
        print("ERROR: missing or non-contiguous v1.5 patch parts", file=sys.stderr); return 2
    try:
        payload = base64.b64decode("".join(p.read_text(encoding="ascii").strip() for _, p in parts), validate=True)
    except (ValueError, base64.binascii.Error) as exc:
        print(f"ERROR: invalid base64 part: {exc}", file=sys.stderr); return 3
    digest = hashlib.sha256(payload).hexdigest()
    if digest != EXPECTED_SHA256:
        print(f"ERROR: SHA-256 mismatch: {digest}", file=sys.stderr); return 4
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_bytes(payload)
    try:
        import lzma, tarfile
        with lzma.open(args.output, "rb") as stream:
            while stream.read(1024 * 1024): pass
        with tarfile.open(args.output, "r:xz") as archive:
            names = archive.getnames()
    except (OSError, EOFError, lzma.LZMAError, tarfile.TarError) as exc:
        args.output.unlink(missing_ok=True)
        print(f"ERROR: TAR.XZ validation failed: {exc}", file=sys.stderr); return 5
    required = {
        "Source/WebCityChronicles/Public/HeroCombatComponent.h",
        "Source/WebCityChronicles/Private/HeroCombatComponent.cpp",
        "PrototypeModules/HeroCombatPolicy/tests/HeroCombatPolicyTests.cpp",
        "Design/CombatIntegration_v1.5_RU.md",
    }
    if not required.issubset(set(names)):
        args.output.unlink(missing_ok=True)
        print("ERROR: archive is missing required v1.5 files", file=sys.stderr); return 6
    print(f"PASS: {len(parts)} parts, {len(payload)} bytes, SHA-256 {digest}, {len(names)} files")
    print(f"Output: {args.output.resolve()}")
    return 0

if __name__ == "__main__":
    raise SystemExit(main())
