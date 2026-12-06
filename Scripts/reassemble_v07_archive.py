#!/usr/bin/env python3
"""Reassemble and verify the cumulative v0.7 TAR.XZ archive."""
from __future__ import annotations
import hashlib, io, sys, tarfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
PARTS = ROOT / "release" / "v0.7"
OUTPUT = ROOT / "WebCityChronicles_UE5_3_Prototype_v0.7.tar.xz"
COUNT = 4
SIZE = 31_108
SHA256 = "1d9dd8b732d94b0d292c7ce20c434b5aba90dba66fbd0bac99ab72d01843b145"

def main() -> int:
    files = [PARTS / f"archive.part{i:02d}.bin" for i in range(1, COUNT + 1)]
    missing = [str(p) for p in files if not p.is_file()]
    if missing:
        print("Missing archive parts: " + ", ".join(missing), file=sys.stderr)
        return 2
    data = b"".join(p.read_bytes() for p in files)
    if len(data) != SIZE:
        print(f"Size mismatch: {len(data)} != {SIZE}", file=sys.stderr)
        return 3
    digest = hashlib.sha256(data).hexdigest()
    if digest != SHA256:
        print(f"SHA-256 mismatch: {digest}", file=sys.stderr)
        return 4
    try:
        with tarfile.open(fileobj=io.BytesIO(data), mode="r:xz") as archive:
            members = archive.getmembers()
            if not any(m.name.endswith(".uproject") for m in members):
                raise tarfile.TarError("missing .uproject")
    except (tarfile.TarError, OSError, EOFError) as exc:
        print(f"Archive check failed: {exc}", file=sys.stderr)
        return 5
    OUTPUT.write_bytes(data)
    print(f"OK: {OUTPUT} ({len(members)} entries, {len(data)} bytes)")
    print(f"SHA-256: {digest}")
    return 0

if __name__ == "__main__":
    raise SystemExit(main())
