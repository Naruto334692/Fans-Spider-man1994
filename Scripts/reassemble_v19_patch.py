#!/usr/bin/env python3
"""Reassemble and verify the split Web City Chronicles v1.9 patch."""
from pathlib import Path
import argparse
import base64
import binascii
import hashlib
import lzma
import re
import sys
import tarfile

EXPECTED_SHA256 = "a6c16d7c67435875b845c516924e7b4a6368ac81fe0642779c54a7d1ecc36c4f"
PART_RE = re.compile(r"patch\.part(\d{2,})\.b64$")
REQUIRED = {
    "Source/WebCityChronicles/Public/HeroCombatAnimationComponent.h",
    "Source/WebCityChronicles/Private/HeroCombatAnimationComponent.cpp",
    "PrototypeModules/CombatPresentationPolicy/tests/CombatPresentationPolicyTests.cpp",
    "Design/CombatAnimationIntegration_v1.9_RU.md",
}

def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--parts", type=Path, default=Path("release/v1.9"))
    parser.add_argument("--output", type=Path, default=Path("WebCityChronicles_v1.9_animation_patch.tar.xz"))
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
    if not parts or [index for index, _ in parts] != list(range(1, len(parts) + 1)):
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
            names = set(archive.getnames())
    except (OSError, EOFError, lzma.LZMAError, tarfile.TarError) as exc:
        args.output.unlink(missing_ok=True)
        print(f"ERROR: TAR.XZ invalid: {exc}", file=sys.stderr)
        return 5
    if not REQUIRED.issubset(names):
        args.output.unlink(missing_ok=True)
        print(f"ERROR: missing {sorted(REQUIRED - names)}", file=sys.stderr)
        return 6
    print(f"PASS: {len(parts)} parts; {len(payload)} bytes; {len(names)} archive entries")
    print(f"SHA-256: {digest}")
    print(f"Output: {args.output.resolve()}")
    return 0

if __name__ == "__main__":
    raise SystemExit(main())
