# CHANGELOG

## 0.5 — local save/load
- Versioned SaveGame stores map, hero transform, controller rotation, health and mission progress.
- F5 quick-save / F9 quick-load; validates save version, map, transform and health.
- Restores partial mission progress and broadcasts updated objective state.
- Added automation test sources for save defaults and mission progress round-trip.
- Updated HUD hints, README and manual test plan.
- Archive is stored as four binary Git blobs and reconstructed with Scripts/reassemble_archive.py.
- Local archive SHA-256: b84f4e58350a224e4a87cc95f81efdf2888b238029fcfe5354e6ab1e67daf5f6.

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
