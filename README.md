# Fans-Spider-man1994 — Web City Chronicles

Unofficial fan-made Unreal Engine 5.3 source prototype for PC. Not an official Marvel product; protected character models, voices and music are not included.

## Source snapshots and updates

- Full cumulative Unreal source snapshot through v1.3: ten chunks under release/v1.3/, reassembled by Scripts/reassemble_v13_archive.py.
- v1.4/v1.5: HeroCombatPolicy and the Blueprint-facing UHeroCombatComponent; see Design/CombatIntegration_v1.5_RU.md and release/v1.5/.
- v1.6: portable City Activity Policy; see Design/CityActivity_v1.6_RU.md.
- v1.7: stateful CityActivityRuntime plus Blueprint-facing UCityActivitySubsystem; see Design/CityActivity_v1.7_RU.md and release/v1.7/.
- v1.8: updated one-shot combat actions and exception-free HeroCombatPolicy; see Design/CombatIntegration_v1.8_RU.md and release/v1.8/.

## v1.7 city activity integration

The portable runtime emits change-only decisions for police, traffic and civilian behaviors. Police phase changes and full police response updates (dispatch count/containment flag) are detected separately. Mission events are de-duplicated by stable IDs, and completed mission scores are frozen.

The Unreal-facing UCityActivitySubsystem exposes the runtime through Blueprint functions and delegates. It does not automatically spawn police vehicles, move traffic actors, animate civilians or construct evacuation paths; those effects must be connected in project Blueprints/actors.

Build the portable city-activity module from PrototypeModules/CityActivityPolicy using its CMake instructions. Rebuild the cumulative v1.7 TAR.XZ from GitHub parts with python Scripts/reassemble_v17_patch.py; the script verifies release/v1.7/SHA256SUMS.

## v1.8 combat integration

UHeroCombatComponent now exposes TryBeginCounterAttack(Target) to atomically consume the dodge-counter window and TryBeginWebTakedown(Target) to start one takedown for a stun episode. IsWebTakedownActive(Target) allows Blueprint AI/HUD to synchronize the animation lock. New delegates report counterattack and takedown starts.

HeroCombatPolicy validates configuration without exceptions and fails closed if invalid. The standalone C++17 module is built with strict warnings and -fno-exceptions. Animation montages, actual damage, Enhanced Input mapping and Enemy AI effects remain Blueprint responsibilities.

Build/test the combat module from PrototypeModules/HeroCombatPolicy:

    cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
    cmake --build build --parallel
    ctest --test-dir build --output-on-failure

## Verification limits

Portable CMake/CTest, strict-warning, no-exceptions and sanitizer checks have been run. The current repository snapshot includes source overlays but lacks the root .uproject, Target.cs and Build.cs files. UnrealBuildTool/UnrealHeaderTool, Editor/PIE, Blueprint compilation, Unreal Automation Tests and a packaged Windows executable therefore remain unverified. This repository is not a verified executable.

For public/commercial release involving protected Marvel IP, obtain the appropriate licence or replace those elements with original IP.
