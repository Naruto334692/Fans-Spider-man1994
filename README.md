# Fans-Spider-man1994 — Web City Chronicles

Unofficial fan-made Unreal Engine 5.3 source prototype for PC. Not an official Marvel product; protected character models, voices and music are not included.

## Latest incremental update: v2.2 enemy reactions

The v2.2 patch adds portable C++17 EnemyReactionPolicy for Flinch, HeavyStagger, AirLaunch, WebBind and Knockdown. Reaction selection runs after positive server-authoritative ApplyDamage and considers attack type, airborne targets and the Boss actor tag. The Blueprint event OnHeroEnemyReactionRequested carries bounded stun/knockback values and an animation-interruption flag; UHeroCombatAnimationComponent selects configurable enemy reaction Montages. Blueprint owns actual LaunchCharacter movement so AI/root motion/arena limits can be respected. See Design/EnemyReactions_v2.2_RU.md and release/v2.2/.

Download the incremental archive: release/v2.2/WebCityChronicles_v2.2_enemy_reactions.tar.xz. Extract at the repository root, then run Scripts/apply_v22_reactions.py, Scripts/validate_v22_reactions.py and Scripts/test_v22_patcher.py. Build/test PrototypeModules/EnemyReactionPolicy with CMake. The archive is not a standalone Unreal project or executable.

## Latest incremental update: v2.1 aerial combos

The v2.1 patch adds portable C++17 `AerialComboPolicy` and Blueprint-facing aerial-combo control in `UHeroCombatComponent`. A chain advances only after positive `ApplyDamage` from an `Aerial` hit window while the owning `ACharacter` is falling. It exposes `BeginAerialCombo`, `EndAerialCombo`, `GetAerialComboStep`, `IsAerialComboActive` and `OnAerialComboChanged`. The default chain is four successful hits, 1400 ms timeout and 100 ms minimum interval. See `release/v2.1/`.

Apply the v2.1 adapter to a v2.0-compatible checkout with the scripts in the v2.1 package:

```bash
python Scripts/apply_v21_aerial_combo.py
python Scripts/validate_v21_aerial_combo.py
cmake -S PrototypeModules/AerialComboPolicy -B build-aerial -DCMAKE_BUILD_TYPE=Release
cmake --build build-aerial --parallel
ctest --test-dir build-aerial --output-on-failure
```

The archive is an incremental source overlay, not a standalone Unreal project. Download `release/v2.1/WebCityChronicles_v2.1_aerial_combo.tar.xz` from this repository.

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
