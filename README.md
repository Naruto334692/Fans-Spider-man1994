# Fans-Spider-man1994 — Web City Chronicles

Unofficial fan-made Unreal Engine 5.3 source prototype for PC. Not an official Marvel product; protected character models, voices and music are not included.

## Latest incremental update: v2.0 combat hit windows

The v2.0 patch adds portable C++17 `CombatHitPolicy`, `UHeroCombatHitWindowNotifyState`, and Blueprint-callable damage-window APIs in `UHeroCombatComponent`. A Notify State opens/closes a bounded hit window; Blueprint trace/sweep code calls `TryApplyHitInActiveWindow`. Each target can be damaged at most once per window. `ApplyDamage` is authority-gated. See `Design/CombatHitWindows_v2.0_RU.md` and `release/v2.0/`.

The v2.0 package is an incremental overlay for the repository's current main branch (which includes v1.10 City Agent Routing); it is not a standalone Unreal project archive. It preserves the city routing/runtime and v1.8/v1.9 combat systems.

Build and test the portable hit policy from `PrototypeModules/CombatHitPolicy`:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

GNU/Clang builds enable strict warnings and `-fno-exceptions`. Attack multipliers currently start at Light 1.00x, Heavy 1.60x, Aerial 1.25x and Web 0.65x; these are prototype balance values. The v2.0 TAR.XZ is mirrored in `release/v2.0/patch.part*.b64` and can be reassembled/verified by running `python Scripts/reassemble_v20_patch.py` from the repository root.

## v1.10 City Agent Routing

The v1.10 patch adds portable police, traffic and civilian route/behavior policies plus Blueprint-facing `UCityAgentSubsystem`. It remains part of main and is not changed by v2.0; see `Design/CityAgents_v1.10_RU.md` and `release/v1.10/`.

## v1.9 combat animation routing

The v1.9 combat-animation patch adds `UHeroCombatAnimationComponent`, configurable montage slots, confirmed target hit reactions, a portable `CombatPresentationPolicy` and `OnCombatPresentationCue` events. See `Design/CombatAnimationIntegration_v1.9_RU.md` and `release/v1.9/`.

## Verification limits

Portable CMake/CTest, strict-warning, no-exceptions and ASan/UBSan checks have been run. Actual UHT/UBT compilation, Blueprint compilation, Editor/PIE, montage/Notify State playback, enemy health integration, multiplayer RPC/replication and packaged Windows build have not been performed. The repository snapshot lacks root `.uproject`, Target.cs and Build.cs scaffolding; this repository is source code, not a verified executable.

For public/commercial release involving protected Marvel IP, obtain the appropriate licence or replace those elements with original IP.
