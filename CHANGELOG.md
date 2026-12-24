# CHANGELOG — Web City Chronicles

## v1.6 — City Activity Policy
- Added a portable C++17 city incident response policy.
- Added deterministic police phases: monitoring, en route, containment and investigation.
- Added traffic decisions for emergency yielding, slowing, rerouting and stop-and-hold.
- Added civilian cautious, shelter, flee and resume responses with safe-route checks.
- Added mission outcome scoring for threat neutralization, civilian rescues, collateral and ignored incidents.
- Added CMake/CTest, strict-warning and sanitizer verification.
- This is a decision core only; visible Unreal actors and Blueprint wiring are not yet implemented.

## v1.5 — Blueprint-facing combat adapter
- Added `UHeroCombatComponent` for combo progression, confirmed dodge/counter window, per-target web snare/stun and takedown eligibility.
- Added Blueprint delegates for HUD and animation graph wiring.
- Mirrored the portable combat policy into Unreal Private source and added a parity/static validator.
- Fixed the combo boundary: a hit after Finisher starts a new series instead of emitting another Finisher.
- Added manual Blueprint integration instructions and explicit UE build/test limitations.

## v1.4 — standalone hero combat policy
- Added portable C++17 rules for combo progression, dodge-counter timing, web snare, stun and web-takedown eligibility.
- Added CMake/CTest and sanitizer coverage. v1.4 was standalone; v1.5 adds the Unreal-facing component adapter.

## v1.3 — boss telegraph and phase-specific attacks
- Added visible warning windows and recovery windows before boss attacks.
- Added phase-specific heavy strike, sweep and ground-slam patterns.
- Recheck distance and line of sight at impact; jumping avoids ground slam.
- Web snare cancels an attack in preparation; HUD shows attack cue/countdown.
- Added portable C++17 BossCombatPolicy, CTest and Unreal Automation test source.
- Published a cumulative source snapshot under `release/v1.3/` (10 binary parts); SHA-256: `6ac17905494a2cf57d7e9391fc3d8413a00779a5169059b6c40eea573da7dbc0`.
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
- City incident director dispatches multi-wave encounters through the subsystem.

> Portable tests and static validation do not establish a successful UE build or runtime.
