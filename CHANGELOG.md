# CHANGELOG

## 0.6 — traversal update
- Refined pendulum swing using bounded substeps and tangential acceleration.
- Rope tension removes outward radial velocity without cancelling tangential momentum.
- Added custom Wall Run movement mode and Wall Jump.
- E enters/holds wall run near a valid vertical wall; releasing E exits.
- Space during wall run launches away from the contact surface.
- Added movement tuning parameters and traversal automation tests.
- Updated HUD, README and manual test plan.
- Full source archive stored in 21 binary parts; reconstruction verifies 30,532 bytes and SHA-256 before writing the TAR.XZ file.
- Local archive SHA-256: 6177341ba560ddff8ceb825217f3c2f8334734074868ed5a67b19ede0bf26b88.

## 0.5 — local save/load
- Versioned SaveGame stores map, hero transform, controller rotation, health and mission progress.
- F5 quick-save / F9 quick-load; validates save version, map, transform and health.
- Added automation test sources for save defaults and mission progress round-trip.

## 0.4 — native HUD and pause
- Added mission title, current objective, health bar and Spider-Sense HUD.
- Added Escape pause/resume.

## 0.3 — Spider-Sense threat scan
- Added Q-key threat scan and temporary enemy highlight.

## 0.2 — combat and rescue loop
- Added player health, enemy pursuit/attack, civilian rescue and mission progression tests.

## 0.1 — initial UE 5.3 C++ scaffold
- Added third-person hero, prototype web swing, mission objectives and city blockout.

> Static validation does not confirm an Unreal Engine build or runtime. UE 5.3 compilation and in-editor testing remain unverified.
