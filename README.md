# Fans-Spider-man1994 — Web City Chronicles

Unofficial fan-made Unreal Engine 5.3 source prototype for PC. This is not an official Marvel product and does not include protected character models, voices or music.

## Latest cumulative source snapshot: v1.3

The complete cumulative UE source project is stored under `release/v1.3/` in ten binary chunks (`archive.part01.bin` … `archive.part10.bin`). The repository root's historical source files remain the v1.0 baseline; the v1.3 archive is the authoritative full project snapshot and includes the intervening v1.1 and v1.2 work.

Download all ten parts into `release/v1.3/`, then run from the repository root:

```bash
python Scripts/reassemble_v13_archive.py --parts release/v1.3 --output WebCityChronicles_UE5_3_Prototype_v1.3.tar.xz
```

The script verifies the archive SHA-256, XZ/TAR integrity and required project files. Expected SHA-256:

`6ac17905494a2cf57d7e9391fc3d8413a00779a5169059b6c40eea573da7dbc0`

See [v1.3 release notes](release/v1.3/RELEASE_NOTES_v1.3_RU.md), [test results](release/v1.3/TEST_RESULTS_v1.3.md) and [checksum](release/v1.3/SHA256SUMS).

## v1.3 gameplay update

- Phase-specific boss attacks with visible telegraph and dodge window.
- Phase 1 heavy strike; phase 2 alternating sweep/heavy strike; phase 3 ground slam/sweep/heavy strike sequence.
- Impact checks range and line of sight again; jumping avoids the ground slam.
- Web snare cancels a pending boss attack.
- HUD displays the prepared attack and countdown.
- Portable C++17 boss-combat policy shared with Unreal runtime, with CTest and Unreal Automation test source.

The cumulative source keeps traversal, web swing, wall run/jump, save/load, missions, city incidents, civilians, enemy archetypes, patrol/search/flanking, cover behavior, group attack slots, Spider-Sense, combo and the three-phase boss.

## Validation scope

Portable CMake/CTest, strict compiler warnings, AddressSanitizer/UndefinedBehaviorSanitizer, static project validation, source parity and archive integrity passed.

**UnrealBuildTool/UnrealHeaderTool compilation, Unreal Editor/PIE playtesting and Unreal Automation Test execution have not been performed** because Unreal Engine 5.3 is not installed in the preparation environment. This repository release is source code, not a packaged Windows executable.

For a public or commercial release using protected Marvel characters/branding, obtain the appropriate licence or replace those elements with original IP.
