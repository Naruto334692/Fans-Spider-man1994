# Fans-Spider-man1994 — Web City Chronicles

Unofficial fan-made Unreal Engine 5.3 source prototype for PC. Not an official Marvel product; protected character models, voices and music are not included.

## Latest incremental update: v1.9

The v1.9 combat-animation patch adds UHeroCombatAnimationComponent, which listens to UHeroCombatComponent events and plays configured hero/target AnimMontages; RegisterHeroHitAgainst(Target) for confirmed hit reactions; a portable CombatPresentationPolicy for montage selection and HUD priority; and OnCombatPresentationCue for Blueprint/UI events.

The patch is incremental over the v1.8 source state, not a standalone Unreal project. Apply the four-part TAR.XZ from release/v1.9 over the v1.8 source tree. Reassemble it using Scripts/reassemble_v19_patch.py. Configure Montage assets and compatible Skeleton/AnimBP in Unreal Editor as described in Design/CombatAnimationIntegration_v1.9_RU.md.

Build the portable presentation module from PrototypeModules/CombatPresentationPolicy:

    cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
    cmake --build build --parallel
    ctest --test-dir build --output-on-failure

GNU/Clang builds use strict warnings and -fno-exceptions.

## Verification limits

Portable CMake/CTest, sanitizer runs and static source checks passed. Actual UHT/UBT compilation, Blueprint compilation, Editor/PIE, montage playback, Skeleton/AnimBP slot/root-motion compatibility and packaged Windows build have not been performed. The repository snapshot lacks root .uproject, Target.cs and Build.cs scaffolding and does not contain animation assets.

For public/commercial release involving protected Marvel IP, obtain the appropriate licence or replace those elements with original IP.
