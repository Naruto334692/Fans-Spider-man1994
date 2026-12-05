#!/usr/bin/env python3
"""Reassemble and verify the v0.5 Unreal Engine project archive from Git blobs."""
from __future__ import annotations

import hashlib
import sys
import tarfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
PARTS_DIR = ROOT / "release" / "v0.5"
OUTPUT = ROOT / "WebCityChronicles_UE5_3_Prototype_v0.5.tar.xz"
EXPECTED_SIZE = 23_032
EXPECTED_SHA256 = "b84f4e58350a224e4a87cc95f81efdf2888b238029fcfe5354e6ab1e67daf5f6"
EXPECTED_PARTS = 4


def main() -> int:
    parts = sorted(PARTS_DIR.glob("archive.part*.bin"))
    if len(parts) != EXPECTED_PARTS:
        print(
            f"ERROR: expected {EXPECTED_PARTS} archive parts in {PARTS_DIR}, "
            f"found {len(parts)}",
            file=sys.stderr,
        )
        return 2

    data = b"".join(part.read_bytes() for part in parts)
    actual_sha = hashlib.sha256(data).hexdigest()
    if len(data) != EXPECTED_SIZE:
        print(f"ERROR: size mismatch: {len(data)} bytes", file=sys.stderr)
        return 3
    if actual_sha != EXPECTED_SHA256:
        print(f"ERROR: SHA-256 mismatch: {actual_sha}", file=sys.stderr)
        return 4

    try:
        with tarfile.open(fileobj=__import__("io").BytesIO(data), mode="r:xz") as archive:
            members = archive.getmembers()
            if not members:
                raise tarfile.TarError("archive contains no entries")
    except (tarfile.TarError, OSError, EOFError) as exc:
        print(f"ERROR: archive validation failed: {exc}", file=sys.stderr)
        return 5

    OUTPUT.write_bytes(data)
    print(f"OK: wrote {OUTPUT}")
    print(f"Entries: {len(members)}")
    print(f"Size: {len(data)} bytes")
    print(f"SHA-256: {actual_sha}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
