# Fans-Spider-man1994 — Web City Chronicles

Unofficial fan-made Unreal Engine 5.3 source prototype for PC. This is not an official Marvel product and does not include protected character models, voices or music.

## Latest cumulative Unreal source snapshot: v1.3
The complete cumulative UE source project through v1.3 is stored under `release/v1.3/` in ten binary chunks. Reassemble it with:

```bash
python Scripts/reassemble_v13_archive.py --parts release/v1.3 --output WebCityChronicles_UE5_3_Prototype_v1.3.tar.xz
```

Expected SHA-256: `6ac17905494a2cf57d7e9391fc3d8413a00779a5169059b6c40eea573da7dbc0`.

## Incremental v1.4 module
The new standalone `PrototypeModules/HeroCombatPolicy/` adds portable C++17 rules for combo progression, dodge-counter windows, web snare, stun and web takedown eligibility. Build/test instructions are in that module's README. The v1.4 policy is not yet integrated into the Unreal runtime; the v1.3 archive remains the latest cumulative full-project snapshot.

## Validation limits
Portable CMake/CTest and sanitizer tests are not a substitute for UnrealBuildTool/UnrealHeaderTool compilation, Unreal Editor/PIE playtesting or Unreal Automation Tests. No packaged Windows executable is included.

For public/commercial release using protected Marvel characters or branding, obtain the appropriate licence or replace those elements with original IP.
