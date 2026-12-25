#!/usr/bin/env python3
"""Reassemble and verify the v1.7 cumulative TAR.XZ from GitHub Base64 parts."""
from pathlib import Path
import argparse
import base64
import hashlib
import lzma
import re
import sys
import tarfile

ARCHIVE_NAME = "WebCityChronicles_v1.7_cumulative.tar.xz"
PART_PATTERN = re.compile(r"patch\.part(\d{2})\.b64$")


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--parts", type=Path, default=Path("release/v1.7"))
    parser.add_argument("--checksums", type=Path, default=Path("release/v1.7/SHA256SUMS"))
    parser.add_argument("--output", type=Path, default=Path(ARCHIVE_NAME))
    args = parser.parse_args()

    chunks = sorted(
        ((int(match.group(1)), path) for path in args.parts.iterdir()
         if path.is_file() and (match := PART_PATTERN.fullmatch(path.name))),
        key=lambda item: item[0],
    )
    if not chunks or [number for number, _ in chunks] != list(range(1, len(chunks) + 1)):
        print("ERROR: v1.7 archive chunks are missing or not contiguous", file=sys.stderr)
        return 2

    expected = None
    if args.checksums.is_file():
        for line in args.checksums.read_text(encoding="ascii").splitlines():
            fields = line.split()
            if len(fields) == 2 and fields[1] == ARCHIVE_NAME:
                expected = fields[0].lower()
                break
    if not expected or not re.fullmatch(r"[0-9a-f]{64}", expected):
        print(f"ERROR: no valid SHA-256 entry for {ARCHIVE_NAME}", file=sys.stderr)
        return 3

    try:
        encoded = "".join(path.read_text(encoding="ascii").strip() for _, path in chunks)
        payload = base64.b64decode(encoded, validate=True)
    except (OSError, UnicodeError, ValueError) as exc:
        print(f"ERROR: invalid Base64 parts: {exc}", file=sys.stderr)
        return 4

    digest = hashlib.sha256(payload).hexdigest()
    if digest != expected:
        print(f"ERROR: SHA-256 mismatch: {digest}", file=sys.stderr)
        return 5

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
        print(f"ERROR: TAR.XZ validation failed: {exc}", file=sys.stderr)
        return 6

    required = {
        "WebCityChronicles_v1.7_cumulative/PrototypeModules/CityActivityPolicy/src/CityActivityRuntime.cpp",
        "WebCityChronicles_v1.7_cumulative/Source/WebCityChronicles/Public/CityActivitySubsystem.h",
        "WebCityChronicles_v1.7_cumulative/Design/CityActivity_v1.7_RU.md",
    }
    if not required.issubset(names):
        args.output.unlink(missing_ok=True)
        print("ERROR: archive is missing required v1.7 files", file=sys.stderr)
        return 7

    print(f"PASS: {len(chunks)} parts, {len(payload)} bytes, SHA-256 {digest}")
    print(f"Output: {args.output.resolve()}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
