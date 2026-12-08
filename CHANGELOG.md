# CHANGELOG

## 1.0 — Unreal Encounter Director integration
- Integrated portable C++17 Encounter Director into UE runtime through UTickableWorldSubsystem.
- Added a Pimpl wrapper to keep the portable core out of reflected UCLASS headers.
- City incident director now dispatches multi-wave encounters through the subsystem.
- Added wave progress, live enemy tracking, retry, active caps, intermission and one-shot completion.
- Added encounter cancellation / deinitialization cleanup and delegate unbinding.
- Added incident-to-wave adapter automation test source and lifecycle scenarios in manual test plan.
- Set Unreal module to C++17 and validate runtime/core source synchronization.
- Full cumulative TAR.XZ: 49,912 bytes; SHA-256 553b0d947748e3c6ad66ac75fb1fef7821889e66e147483443e41d7271513d0a; 13 archive chunks.
- Static validator, portable CMake/CTest, strict warnings, ASan/UBSan, JSON and archive integrity checks pass.
- UE 5.3 build/editor/PIE/Automation tests are not performed; environment lacks Unreal Engine.

## 0.9 — city incidents and campaign progression
- Added automatic city incidents, enemy archetypes, projectile attacks and boss progression.

## 0.8 — standalone Encounter Director core
- Added portable C++17 core for deterministic enemy-wave scheduling and tests.

## 0.7 — boss and combat update
- Added Armored Enforcer boss, three-hit combo and web snare.

## 0.6 — traversal update
- Refined web swing; added Wall Run and Wall Jump.

## 0.5 — local save/load
- Versioned save for hero transform, health and mission progress.

## 0.4 — HUD and pause; 0.3 — Spider-Sense; 0.2 — combat and rescue; 0.1 — initial UE 5.3 scaffold.

> Static validation does not establish a successful UE build or runtime.