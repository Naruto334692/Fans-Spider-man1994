# CHANGELOG

## 0.9 — city incidents and campaign progression
- Added Unreal-specific CityIncidentDirector, auto-created by the game mode when absent from the level.
- Director waits for Chapter 1 completion, then starts the Chapter 2 incident objective.
- Added three randomized incident compositions: street robbery, armored patrol, and ambush.
- Added Scout, Bruiser, and Ranged enemy archetypes with distinct combat stats.
- Added a physical projectile actor for ranged enemy attacks with pawn damage and world blocking.
- Starts the Armored Enforcer boss encounter after two incidents are completed.
- Restores completed-incident count from saved mission objective progress.
- Added incident and campaign progression automation test sources, static validator checks, documentation and cumulative archive.
- Bundles portable C++17 Encounter Director module from v0.8; it remains a separate core and is not directly wired to the Unreal-specific incident director.
- Full cumulative TAR.XZ: 43,764 bytes; SHA-256 06d798f00e0a30739e29354e7196c5cf1526153419eff7f2606d3da682065707; 15 binary parts.

## 0.8 — standalone Encounter Director core
- Added portable C++17 core for deterministic enemy-wave scheduling.
- Added active-enemy caps, retry handling, intermissions and final completion state.
- Added four configurable enemy archetypes and CMake/CTest tests.
- This module is independent and is not yet a compiled Unreal plugin.

## 0.7 — boss and combat update
- Added original Armored Enforcer boss with 600 HP and three health-driven phases.
- Added three-hit player combo with 1.0x / 1.25x / 1.70x damage scaling.
- Added R-key web snare for enemies and boss, plus boss health/phase HUD.
- Added automation test sources for boss phase resolution and combo scaling.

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
