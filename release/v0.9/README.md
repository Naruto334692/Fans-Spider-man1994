# WEB CITY CHRONICLES — full cumulative project v0.9

This directory contains a 15-part TAR.XZ archive of the complete cumulative Unreal Engine 5.3 source snapshot, including the portable C++17 Encounter Director module introduced in v0.8.

Run from repository root:
```bash
python Scripts/reassemble_v09_archive.py
```

Expected size: 43,764 bytes
Expected SHA-256: `06d798f00e0a30739e29354e7196c5cf1526153419eff7f2606d3da682065707`

The reconstruction script verifies all parts, size, SHA-256, .uproject and the bundled portable C++17 module before writing the archive.

This is source code, not a compiled game. Unreal Engine 5.3 build, editor launch and gameplay tests remain unverified.
