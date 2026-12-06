# CHANGELOG

## 0.8 — standalone encounter director core
- Added a portable C++17 Encounter Director for deterministic enemy-wave scheduling.
- Added active-enemy caps and paused spawn timers at the cap.
- Added retry handling for failed spawn callbacks without dropping pending enemies.
- Added wave-clear checks, intermissions, and a final Complete state.
- Added four configurable enemy archetypes in JSON.
- Added CMake test target and five automated test groups.
- Verified with CMake/CTest, strict compiler warnings, AddressSanitizer, UndefinedBehaviorSanitizer, and JSON parsing.
- Not yet integrated into the Unreal Engine 5.3 project. The full UE project snapshot remains v0.7.
- Published as an incremental module update, not as a replacement cumulative Unreal project archive.

## 0.7 — boss and combat update
- Added original Armored Enforcer boss with 600 HP and three health-driven phases.
- Boss phases increase chase speed and attack damage and reduce attack cooldown.
- Added three-hit player combo with 1.0x / 1.25x / 1.70x damage scaling and 1.05-second chain window.
- Added R-key web snare for regular enemies and a shorter resistance window for the boss.
- Boss health/phase HUD and Spider-Sense boss highlighting.
- Added Unreal Automation Test sources for boss phase resolution and combo scaling.
- Updated input config, validator, README and manual test plan.
- Cumulative TAR.XZ: 31,108 bytes; SHA-256 1d9dd8b732d94b0d292c7ce20c434b5aba90dba66fbd0bac99ab72d01843b145; 4 archive chunks.

## 0.6 — traversal update
- Refined pendulum swing using bounded substeps and tangential acceleration.
- Added Wall Run and Wall Jump with traversal tests.

## 0.5 — local save/load
- Versioned SaveGame stores map, hero transform, controller rotation, health and mission progress.

## 0.4 — native HUD and pause
- Added mission/health HUD and Escape pause.

## 0.3 — Spider-Sense threat scan
- Added Q-key threat scan and temporary enemy highlight.

## 0.2 — combat and rescue loop
- Added player health, enemy pursuit/attack, civilian rescue and mission progression tests.

## 0.1 — initial UE 5.3 C++ scaffold
- Added third-person hero, prototype web swing, objectives and city blockout.

> Static validation does not confirm an Unreal Engine build or runtime. UE 5.3 compilation and in-editor testing remain unverified.
