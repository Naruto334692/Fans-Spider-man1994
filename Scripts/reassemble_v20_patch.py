#!/usr/bin/env python3
"""Reassemble and verify the split Web City Chronicles v2.0 TAR.XZ patch."""
from pathlib import Path
import argparse
import base64
import binascii
import hashlib
import lzma
import re
import sys
import tarfile

EXPECTED_SHA256 = "3229948cd0769f22d7ae1a6305a276c69e4c353e0f2c52aa13616eb05b7a65e5"
PART_RE = re.compile(r"patch\.part(\d{2,})\.b64$")
REQUIRED = {
    "Source/WebCityChronicles/Public/HeroCombatHitWindowNotifyState.h",
    "Source/WebCityChronicles/Private/HeroCombatHitWindowNotifyState.cpp",
    "PrototypeModules/CombatHitPolicy/tests/CombatHitPolicyTests.cpp",
    "Design/CombatHitWindows_v2.0_RU.md",
}

def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--parts", type=Path, default=Path("release/v2.0"))
    parser.add_argument("--output", type=Path, default=Path("WebCityChronicles_v2.0_combat_hit_windows.tar.xz"))
    args = parser.parse_args()
    if not args.parts.is_dir():
        print(f"ERROR: parts directory not found: {args.parts}", file=sys.stderr)
        return 2
    parts = []
    for path in args.parts.iterdir():
        match = PART_RE.fullmatch(path.name)
        if match and path.is_file():
            parts.append((int(match.group(1)), path))
    parts.sort(key=lambda item: item[0])
    if not parts or [idx for idx, _ in parts] != list(range(1, len(parts) + 1)):
        print("ERROR: archive parts missing or non-contiguous", file=sys.stderr)
        return 2
    try:
        encoded = "".join(path.read_text(encoding="ascii").strip() for _, path in parts)
        payload = base64.b64decode(encoded, validate=True)
    except (OSError, UnicodeError, binascii.Error, ValueError) as exc:
        print(f"ERROR: invalid Base64 chunks: {exc}", file=sys.stderr)
        return 3
    digest = hashlib.sha256(payload).hexdigest()
    if digest != EXPECTED_SHA256:
        print(f"ERROR: SHA-256 mismatch: {digest}", file=sys.stderr)
        return 4
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_bytes(payload)
    try:
        with lzma.open(args.output, "rb") as stream:
            while stream.read(1024 * 1024):
                pass
        with tarfile.open(args.output, "r:xz") as archive:
            names = {member.name for member in archive.getmembers()}
            for member in archive.getmembers():
                if member.isfile():
                    extracted = archive.extractfile(member)
                    if extracted is None:
                        raise tarfile.TarError(f"cannot read {member.name}")
                    extracted.read()
    except (OSError, EOFError, lzma.LZMAError, tarfile.TarError) as exc:
        args.output.unlink(missing_ok=True)
        print(f"ERROR: TAR.XZ validation failed: {exc}", file=sys.stderr)
        return 5
    if not REQUIRED.issubset(names):
        args.output.unlink(missing_ok=True)
        print(f"ERROR: archive missing {sorted(REQUIRED - names)}", file=sys.stderr)
        return 6
    print(f"PASS: {len(parts)} parts; {len(payload)} bytes; {len(names)} files")
    print(f"SHA-256: {digest}")
    print(f"Output: {args.output.resolve()}")
    return 0

if __name__ == "__main__":
    raise SystemExit(main())
