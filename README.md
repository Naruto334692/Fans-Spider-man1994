# Fans-Spider-man1994 — Web City Chronicles

Unofficial fan-made Unreal Engine 5.3 source prototype for PC. Not an official Marvel product; protected character models, voices and music are not included.

## Latest incremental update: v1.10

The v1.10 City Agent Routing patch adds portable C++17 decision rules for police routes, traffic control and civilian shelter/evacuation. A Blueprint-facing `UCityAgentSubsystem` exposes these decisions. It preserves the existing v1.8 combat reliability and v1.9 combat-animation work; see `Design/CityAgents_v1.10_RU.md`.

The v1.10 archive is an incremental overlay for the current main branch after v1.9, not a standalone Unreal project. Apply it over the current repository source. Its portable policy lives in `PrototypeModules/CityActivityPolicy`.

Build and test the portable module:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

CMake uses `/W4 /WX` for MSVC and strict GCC/Clang warnings. The tested Linux build also uses `-fno-exceptions`.

Reassemble the v1.10 cumulative incremental TAR.XZ from the ten Base64 chunks and verify the SHA-256:

```bash
python Scripts/reassemble_v110_patch.py
```

The corresponding ZIP/TAR.XZ checksums are recorded in `release/v1.10/SHA256SUMS`.

## v1.9 combat animation routing

The v1.9 combat-animation patch adds `UHeroCombatAnimationComponent`, configurable montage slots, confirmed target hit reactions, a portable `CombatPresentationPolicy` and `OnCombatPresentationCue` events. It is incremental over the v1.8 source state; see `Design/CombatAnimationIntegration_v1.9_RU.md` and `release/v1.9/`.

## v1.8 combat reliability

The v1.8 combat update adds one-use counter-window consumption, one takedown per stun episode, animation-lock queries and exception-free configuration validation; see `Design/CombatIntegration_v1.8_RU.md` and `release/v1.8/`.

## Verification limits

Portable CMake/CTest, strict-warning, `-fno-exceptions`, sanitizer runs and static source checks passed. Actual UHT/UBT compilation, Blueprint compilation, Editor/PIE, montage playback, actor movement and packaged Windows build have not been performed. The repository snapshot lacks root `.uproject`, Target.cs and Build.cs scaffolding; the project is source code, not a verified executable.

For public/commercial release involving protected Marvel IP, obtain the appropriate licence or replace those elements with original IP.
