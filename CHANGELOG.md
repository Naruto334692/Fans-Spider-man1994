# CHANGELOG — Web City Chronicles

## v1.9 — combat animation routing and HUD cues
- Added UHeroCombatAnimationComponent with BeginPlay delegate binding and EndPlay cleanup.
- Added configurable montage slots for combo steps, finisher, counter-ready, counterattack, target hit reaction, web snare, stun and two-actor takedown.
- Added RegisterHeroHitAgainst(Target) for confirmed hit events and victim reaction montage.
- Added portable CombatPresentationPolicy mirrored byte-for-byte into Unreal Private source.
- Added OnCombatPresentationCue with combo index, target, duration and priority metadata for HUD/Blueprint.
- Portable Release, strict-warning, -fno-exceptions, CTest and ASan/UBSan checks passed; static adapter validation passed.
- Actual UE build, Blueprint compile and montage playback remain unverified; project scaffolding and montage assets are absent.

## v1.8 — one-shot combat actions and exception-free policy
- Added one-use counter window consumption, one takedown per stun episode and animation-lock queries.
- Added exception-free configuration validation with fail-closed behavior.
- Added strict-warning -fno-exceptions build and regression tests.

## v1.7 — City Activity Runtime and Unreal subsystem adapter
- Added stateful city activity runtime, change-only notifications and mission event de-duplication.
- Added Blueprint-facing UCityActivitySubsystem.

## v1.6 — City Activity Policy
- Added deterministic police, traffic, civilian and mission scoring decisions.

## v1.5 — Blueprint-facing combat adapter
- Added UHeroCombatComponent for combo progression, dodge/counter window, per-target web snare/stun and takedown eligibility.

## v1.4 — standalone hero combat policy
- Added portable C++17 combo, counter, snare, stun and takedown rules.

## v1.3 and earlier
See release notes and folders under release/ for boss, enemy AI, encounter, traversal, save/load, HUD and city incident milestones.

> Portable tests and static source validation do not establish successful Unreal compilation or runtime behavior.
