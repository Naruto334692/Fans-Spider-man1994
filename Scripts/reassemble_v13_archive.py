#!/usr/bin/env python3
"""Reassemble and validate the split Web City Chronicles v1.3 source archive."""
from __future__ import annotations

import argparse
import base64
import binascii
import hashlib
import lzma
import re
import sys
import tarfile
from pathlib import Path

PART_PATTERN = re.compile(r"archive\.part(\d{2,})\.(bin|b64)$")
ARCHIVE_NAME = "WebCityChronicles_UE5_3_Prototype_v1.3.tar.xz"
REQUIRED_MEMBERS = (
    "/WebCityChronicles.uproject",
    "/Source/WebCityChronicles/Private/WebBossCharacter.cpp",
    "/Source/WebCityChronicles/Private/WebCityHUD.cpp",
    "/PrototypeModules/EnemyAI/CMakeLists.txt",
    "/PrototypeModules/EnemyAI/tests/EnemyTacticsPolicyTests.cpp",
    "/TEST_RESULTS_v1.3.md",
)


def read_expected_hash(checksum_file: Path) -> str | None:
    if not checksum_file.is_file():
        return None
    for line in checksum_file.read_text(encoding="utf-8").splitlines():
        fields = line.strip().split()
        if len(fields) >= 2 and fields[-1].lstrip("*") == ARCHIVE_NAME:
            digest = fields[0].lower()
            if re.fullmatch(r"[0-9a-f]{64}", digest):
                return digest
    return None


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--parts", type=Path, default=Path("release/v1.3"),
                        help="directory containing archive.partNN.bin or archive.partNN.b64 and optional SHA256SUMS")
    parser.add_argument("--output", type=Path, default=Path(ARCHIVE_NAME))
    parser.add_argument("--expected-sha256", default=None,
                        help="expected SHA-256; defaults to the archive entry in --parts/SHA256SUMS")
    args = parser.parse_args()

    if not args.parts.is_dir():
        print(f"ERROR: parts directory does not exist: {args.parts}", file=sys.stderr)
        return 2

    discovered: list[tuple[int, Path]] = []
    for path in args.parts.iterdir():
        match = PART_PATTERN.fullmatch(path.name)
        if match and path.is_file():
            discovered.append((int(match.group(1)), path))
    discovered.sort(key=lambda item: item[0])
    if not discovered:
        print(f"ERROR: no archive parts found in {args.parts}", file=sys.stderr)
        return 2

    actual_indices = [number for number, _ in discovered]
    if actual_indices != list(range(1, len(discovered) + 1)):
        print(f"ERROR: archive parts are not contiguous: {actual_indices}", file=sys.stderr)
        return 2

    expected_hash = args.expected_sha256 or read_expected_hash(args.parts / "SHA256SUMS")
    digest = hashlib.sha256()
    args.output.parent.mkdir(parents=True, exist_ok=True)
    with args.output.open("wb") as destination:
        for _, part in discovered:
            encoded_or_raw = part.read_bytes()
            try:
                data = base64.b64decode(b"".join(encoded_or_raw.split()), validate=True) if part.suffix == ".b64" else encoded_or_raw
            except (binascii.Error, ValueError) as exc:
                args.output.unlink(missing_ok=True)
                print(f"ERROR: invalid base64 in {part.name}: {exc}", file=sys.stderr)
                return 3
            digest.update(data)
            destination.write(data)

    actual_hash = digest.hexdigest()
    if expected_hash and actual_hash.lower() != expected_hash.lower():
        args.output.unlink(missing_ok=True)
        print(f"ERROR: SHA-256 mismatch: expected {expected_hash}, got {actual_hash}", file=sys.stderr)
        return 3

    try:
        with lzma.open(args.output, "rb") as compressed:
            while compressed.read(1024 * 1024):
                pass
        with tarfile.open(args.output, "r:xz") as archive:
            names = archive.getnames()
    except (lzma.LZMAError, tarfile.TarError, OSError) as exc:
        args.output.unlink(missing_ok=True)
        print(f"ERROR: archive integrity check failed: {exc}", file=sys.stderr)
        return 4

    normalized = {"/" + name.strip("/") for name in names}
    missing = [member for member in REQUIRED_MEMBERS
               if not any(name.endswith(member) for name in normalized)]
    if missing:
        args.output.unlink(missing_ok=True)
        print(f"ERROR: archive is missing required v1.3 files: {missing}", file=sys.stderr)
        return 5

    print(f"Reassembled {len(discovered)} parts ({args.output.stat().st_size} bytes)")
    print(f"SHA-256: {actual_hash}")
    print(f"Validated {len(names)} archive entries and required v1.3 files")
    print(f"Output: {args.output.resolve()}")
    if expected_hash is None:
        print("WARNING: no expected SHA-256 was supplied or found in SHA256SUMS", file=sys.stderr)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
