#!/usr/bin/env python3
"""Reassemble and verify the cumulative v1.0 Unreal Engine source archive."""
from __future__ import annotations

import hashlib
import io
import sys
import tarfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
PARTS_DIR = ROOT / "release" / "v1.0"
OUTPUT = ROOT / "WebCityChronicles_UE5_3_Prototype_v1.0.tar.xz"
PART_COUNT = 13
EXPECTED_SIZE = 49_912
EXPECTED_SHA256 = "553b0d947748e3c6ad66ac75fb1fef7821889e66e147483443e41d7271513d0a"


def main() -> int:
    parts = [PARTS_DIR / f"archive.part{index:02d}.bin" for index in range(1, PART_COUNT + 1)]
    missing = [str(path.relative_to(ROOT)) for path in parts if not path.is_file()]
    if missing:
        print("ERROR: missing archive parts: " + ", ".join(missing), file=sys.stderr)
        return 2

    data = b"".join(path.read_bytes() for path in parts)
    if len(data) != EXPECTED_SIZE:
        print(f"ERROR: size mismatch: expected {EXPECTED_SIZE}, got {len(data)}", file=sys.stderr)
        return 3

    actual_sha = hashlib.sha256(data).hexdigest()
    if actual_sha != EXPECTED_SHA256:
        print(f"ERROR: SHA-256 mismatch: {actual_sha}", file=sys.stderr)
        return 4

    try:
        with tarfile.open(fileobj=io.BytesIO(data), mode="r:xz") as archive:
            members = archive.getmembers()
            names = {member.name for member in members}
            required = (
                "WebCityChronicles_UE5_3/Source/WebCityChronicles/Public/EncounterWorldSubsystem.h",
                "WebCityChronicles_UE5_3/PrototypeModules/EncounterDirector/CMakeLists.txt",
            )
            if not any(name.endswith(".uproject") for name in names):
                raise tarfile.TarError("archive does not contain a .uproject file")
            for suffix in required:
                if not any(name.endswith(suffix) for name in names):
                    raise tarfile.TarError(f"archive is missing required file: {suffix}")
    except (tarfile.TarError, OSError, EOFError) as exc:
        print(f"ERROR: archive validation failed: {exc}", file=sys.stderr)
        return 5

    OUTPUT.write_bytes(data)
    print(f"OK: wrote {OUTPUT}")
    print(f"Parts: {PART_COUNT}; archive entries: {len(members)}")
    print(f"Size: {len(data)} bytes")
    print(f"SHA-256: {actual_sha}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
