# Fans-Spider-man1994 — Web City Chronicles

Unofficial fan-made Unreal Engine 5.3 source prototype for PC. Not an official Marvel product; protected character models, voices and music are not included.

## Source snapshots and updates

- Full cumulative Unreal source snapshot through **v1.3**: ten chunks under `release/v1.3/`, reassembled by `Scripts/reassemble_v13_archive.py`.
- **v1.4/v1.5**: additive updates on top of that snapshot. v1.5 includes the latest `HeroCombatPolicy` core and Blueprint-facing `UHeroCombatComponent`; see `Design/CombatIntegration_v1.5_RU.md` and `release/v1.5/`.
- **v1.6**: new portable `CityActivityPolicy` module in `PrototypeModules/CityActivityPolicy/`; see `Design/CityActivity_v1.6_RU.md` and `release/v1.6/`.

## v1.6 city activity policy

The policy returns deterministic decisions for police dispatch/containment, incident-zone traffic and civilian reactions. It also scores mission completion using threat neutralization, rescues, collateral events and ignored incidents.

Build its portable test suite from the module directory:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

This version is a decision layer only. It does not yet spawn visible police vehicles, simulate moving traffic, animate civilians, generate NavMesh evacuation paths or automatically connect to the mission Blueprint.

## v1.5 combat integration

`UHeroCombatComponent` exposes Blueprint-callable APIs for confirmed combo hits, successful dodges, a consumable counter window, per-target web snare/stun and takedown eligibility. Blueprint events expose combo and control-state changes. The portable C++17 policy is mirrored in Unreal Private source and checked for byte-for-byte parity.

Animation montages, actual damage, Enhanced Input mapping and Enemy AI responses still require Blueprint wiring. The component is not automatically attached to an unknown hero character class.

## Verification limits

Portable CMake/CTest, strict-warning compilation, sanitizer checks and static adapter checks have been run. UnrealBuildTool/UnrealHeaderTool, Unreal Editor/PIE, Blueprint compilation, Unreal Automation Tests and a packaged Windows executable have not been run in the preparation environment. This repository contains source, not a verified executable.

For public/commercial release involving protected Marvel IP, obtain the appropriate licence or replace those elements with original IP.
