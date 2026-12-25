# Fans-Spider-man1994 — Web City Chronicles

Unofficial fan-made Unreal Engine 5.3 source prototype for PC. Not an official Marvel product; protected character models, voices and music are not included.

## Source snapshots and updates

- Full cumulative Unreal source snapshot through **v1.3**: ten chunks under `release/v1.3/`, reassembled by `Scripts/reassemble_v13_archive.py`.
- **v1.4/v1.5**: additive updates on top of that snapshot. v1.5 includes the `HeroCombatPolicy` core and Blueprint-facing `UHeroCombatComponent`; see `Design/CombatIntegration_v1.5_RU.md` and `release/v1.5/`.
- **v1.6**: portable `CityActivityPolicy` module; see `Design/CityActivity_v1.6_RU.md`.
- **v1.7**: stateful `CityActivityRuntime` plus Blueprint-facing `UCityActivitySubsystem`; see `Design/CityActivity_v1.7_RU.md` and `release/v1.7/`.

## v1.7 city activity integration

The portable runtime emits change-only decisions for police, traffic and civilian behaviors. Police phase changes and full police response updates (dispatch count/containment flag) are detected separately. Mission events are de-duplicated by stable IDs, and completed mission scores are frozen.

The Unreal-facing `UCityActivitySubsystem` exposes the runtime through Blueprint functions and delegates. It does not automatically spawn police vehicles, move traffic actors, animate civilians or construct evacuation paths; those effects must be connected in the project's Blueprints/actors.

Build the portable module from its directory:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

Rebuild the cumulative v1.7 TAR.XZ stored in GitHub from its Base64 chunks:

```bash
python Scripts/reassemble_v17_patch.py
```

The script reads `release/v1.7/SHA256SUMS`, verifies the SHA-256 and checks required source files before accepting the archive. The ZIP and TAR.XZ checksums are also listed in that file.

## v1.5 combat integration

`UHeroCombatComponent` exposes Blueprint-callable APIs for confirmed combo hits, successful dodges, a consumable counter window, per-target web snare/stun and takedown eligibility. Animation montages, actual damage, Enhanced Input mapping and Enemy AI responses still require Blueprint wiring.

## Verification limits

Portable CMake/CTest, strict-warning, `-fno-exceptions`, sanitizer checks and static adapter checks have been run. The current repository snapshot includes source overlays but does not include the root `.uproject`, Target.cs or Build.cs files. UnrealBuildTool/UnrealHeaderTool, Editor/PIE, Blueprint compilation, Unreal Automation Tests and a packaged Windows executable therefore remain unverified. This repository is not a verified executable.

For public/commercial release involving protected Marvel IP, obtain the appropriate licence or replace those elements with original IP.
