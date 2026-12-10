# Web City Chronicles v1.3 — cumulative archive

This is the full cumulative Unreal Engine 5.3 C++ source project, including the v1.1 patrol/search AI, v1.2 tactical behaviors and v1.3 phase-specific boss attacks.

- Ten archive parts: `archive.part01.bin` through `archive.part10.bin`.
- Archive size: 78,580 bytes.
- SHA-256: `6ac17905494a2cf57d7e9391fc3d8413a00779a5169059b6c40eea573da7dbc0`.
- Reassembly tool: `Scripts/reassemble_v13_archive.py`.
- Detailed report: `TEST_RESULTS_v1.3.md`.

Download the ten `.bin` files into this directory and run from the repository root:

```bash
python Scripts/reassemble_v13_archive.py --parts release/v1.3 --output WebCityChronicles_UE5_3_Prototype_v1.3.tar.xz
```

The tool checks numbered parts, SHA-256, XZ/TAR integrity and required project members.

Unreal Engine 5.3 compilation, Editor/PIE playtesting and Unreal Automation Tests are not claimed. The archive is source code, not a packaged executable.
