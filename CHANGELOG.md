# CHANGELOG — Web City Chronicles

## v1.4 — combo, counter and web takedown policy
- Added portable C++17 HeroCombatPolicy for combo chains, dodge counter windows, web snare, stun and takedown eligibility.
- Added CMake/CTest and sanitizer coverage; this is a standalone module, not yet wired into Unreal runtime.

## v1.3 — boss telegraph and phase-specific attacks
- Added visible warning windows and recovery windows before boss attacks.
- Added phase-specific heavy strike, sweep and ground-slam patterns.
- Recheck distance and line of sight at impact; jumping avoids ground slam.
- Web snare cancels an attack in preparation; HUD shows attack cue/countdown.
- Added portable C++17 BossCombatPolicy, CTest and Unreal Automation test source.
- Published a cumulative source snapshot under `release/v1.3/` (10 binary parts); SHA-256: 6ac17905494a2cf57d7e9391fc3d8413a00779a5169059b6c40eea573da7dbc0.
- Portable tests and static validation passed; full UE build/PIE/Automation tests remain unrun.

## v1.2 — tactical enemy behaviors
- Added flanking decisions, telegraphed enemy attacks and recovery behavior.
- Added cover-seeking for ranged enemies and richer civilian reactions.

## v1.1 — patrol, search and civilian reactions
- Added enemy patrol/search behaviors, NavMesh-based pursuit and group attack coordination.
- Added civilian flee/reaction behaviors.

## v1.0 — Unreal Encounter Director integration
- Integrated portable C++17 Encounter Director into UE runtime through UTickableWorldSubsystem.
- Added wave progress, live enemy tracking, retry, active caps, intermission and one-shot completion.
- City incident director now dispatches multi-wave encounters through the subsystem.
- Added encounter cancellation/deinitialization cleanup and delegate unbinding.

## v0.9 — city incidents and campaign progression
- Added automatic city incidents, enemy archetypes, projectile attacks and boss progression.

## v0.8 — standalone Encounter Director core
- Added portable C++17 core for deterministic enemy-wave scheduling and tests.

## v0.7 — boss and combat update
- Added Armored Enforcer boss, three-hit combo and web snare.

## v0.6 — traversal update
- Refined web swing; added Wall Run and Wall Jump.

## v0.5 — local save/load
- Versioned save for hero transform, health and mission progress.

## v0.4 — HUD and pause; v0.3 — Spider-Sense; v0.2 — combat and rescue; v0.1 — initial UE 5.3 scaffold.

> Static validation and portable tests do not establish a successful UE build or runtime.
