# Fans-Spider-man1994 — Web City Chronicles

Unofficial fan-made Unreal Engine 5.3 source prototype for PC. Not an official Marvel product; protected character models, voices and music are not included.

## Source snapshots and updates

- Full cumulative Unreal source snapshot through **v1.3**: ten chunks under `release/v1.3/`, reassembled by `Scripts/reassemble_v13_archive.py`.
- **v1.4/v1.5**: additive updates on top of that snapshot. v1.5 includes the latest `HeroCombatPolicy` core and Blueprint-facing `UHeroCombatComponent`; see `Design/CombatIntegration_v1.5_RU.md` and `release/v1.5/`.
- The v1.5 TAR.XZ patch is split into four Base64 text parts under `release/v1.5/`. Reassemble from repository root:

```bash
python Scripts/reassemble_v15_patch.py --parts release/v1.5 --output WebCityChronicles_v1.5_incremental_patch.tar.xz
```

  The script checks the archive SHA-256 and required patch files. Apply it over a restored v1.3 source snapshot; it is not a standalone complete project archive.

## v1.5 combat integration

`UHeroCombatComponent` exposes Blueprint-callable APIs for confirmed combo hits, successful dodges, a consumable counter window, per-target web snare/stun and takedown eligibility. Blueprint events expose combo and control-state changes. The portable C++17 policy is mirrored in Unreal Private source and checked for byte-for-byte parity.

Animation montages, actual damage, Enhanced Input mapping and Enemy AI responses still require Blueprint wiring. The component is not automatically attached to an unknown hero character class.

## Verification limits

Portable CMake/CTest, strict-warning compilation, sanitizer checks and static adapter checks have been run. UnrealBuildTool/UnrealHeaderTool, Unreal Editor/PIE, Blueprint compilation, Unreal Automation Tests and a packaged Windows executable have not been run in the preparation environment. This repository contains source, not a verified executable.

For public/commercial release involving protected Marvel IP, obtain the appropriate licence or replace those elements with original IP.
