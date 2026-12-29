#!/usr/bin/env python3
"""Reassemble and verify the Web City Chronicles v2.3 source overlay."""
from __future__ import annotations

import base64
import hashlib
import io
import lzma
import re
import sys
import tarfile
from pathlib import Path, PurePosixPath

ROOT = Path(__file__).resolve().parents[1]
RELEASE_DIR = ROOT / "release" / "v2.3"
OUTPUT = RELEASE_DIR / "WebCityChronicles_v2.3_enemy_combat_ai.tar.xz"
EXPECTED_SHA256 = "aaf9ae40e4bfc71ab5fda248572b12351beabb4070637b0b16342ffd34275ad2"
EXPECTED_PARTS = 8


def main() -> int:
    found = {}
    pattern = re.compile(r"patch\.part(\d{2})\.b64$")
    for path in RELEASE_DIR.glob("patch.part*.b64"):
        match = pattern.fullmatch(path.name)
        if not match:
            raise ValueError(f"Unexpected part name: {path.name}")
        index = int(match.group(1))
        if index in found:
            raise ValueError(f"Duplicate part index: {index}")
        found[index] = path

    expected_indices = set(range(1, EXPECTED_PARTS + 1))
    if set(found) != expected_indices:
        raise ValueError(
            f"Missing/extra archive parts; expected 1..{EXPECTED_PARTS}, got {sorted(found)}"
        )

    encoded = "".join(found[i].read_text(encoding="ascii").strip() for i in range(1, EXPECTED_PARTS + 1))
    payload = base64.b64decode(encoded, validate=True)
    digest = hashlib.sha256(payload).hexdigest()
    if digest != EXPECTED_SHA256:
        raise ValueError(f"SHA-256 mismatch: expected {EXPECTED_SHA256}, got {digest}")

    # Validate XZ stream and all TAR member names before writing the reconstructed archive.
    lzma.decompress(payload)
    with tarfile.open(fileobj=io.BytesIO(payload), mode="r:xz") as archive:
        for member in archive.getmembers():
            member_path = PurePosixPath(member.name)
            if member_path.is_absolute() or ".." in member_path.parts:
                raise ValueError(f"Unsafe TAR path: {member.name}")

    OUTPUT.write_bytes(payload)
    print(f"OK: {OUTPUT}")
    print(f"Bytes: {len(payload)}")
    print(f"SHA-256: {digest}")
    print("XZ stream and TAR paths: valid")
    return 0


if __name__ == "__main__":
    try:
        raise SystemExit(main())
    except (OSError, ValueError, lzma.LZMAError, tarfile.TarError) as exc:
        print(f"ERROR: {exc}", file=sys.stderr)
        raise SystemExit(1)
