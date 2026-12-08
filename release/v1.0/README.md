# WEB CITY CHRONICLES — full cumulative project v1.0

Full Unreal Engine 5.3 source snapshot and integrated portable Encounter Director module.

Reassemble from repository root:
```bash
python Scripts/reassemble_v10_archive.py
```

Expected size: 49,912 bytes
Expected SHA-256: `553b0d947748e3c6ad66ac75fb1fef7821889e66e147483443e41d7271513d0a`

The archive is split into 13 binary chunks. The script checks the chunks, SHA-256, .uproject, UE world subsystem and portable core before writing the TAR.XZ.

This is source, not a compiled game. UE 5.3 build, Editor launch, PIE and Unreal Automation Tests remain unverified.