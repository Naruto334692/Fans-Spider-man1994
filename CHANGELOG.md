# CHANGELOG

## 0.5 — local save/load
- Versioned save model stores map, hero transform, controller rotation, health and mission progress.
- F5 quick-save and F9 quick-load use Unreal SaveGameToSlot/LoadGameFromSlot.
- Load validates save version, map identity, transform and health.
- Restoring progress normalizes objective state and rejects invalid objective indexes.
- Added automation tests for save object defaults and mission progress round-trip.
- Updated HUD hints, README and manual test plan.
- Static structural validator passes; Unreal build/runtime tests remain unverified.

## 0.4 — native HUD and pause
- Added mission title, current objective, health bar and Spider-Sense cooldown HUD.
- Added Escape pause/resume.

## 0.3 — Spider-Sense threat scan
- Added Q-key threat scan and temporary enemy highlight.

## 0.2 — combat and rescue loop
- Added player health, enemy pursuit/attack, civilian rescue and mission progression tests.

## 0.1 — initial UE 5.3 C++ scaffold
- Added third-person hero, prototype web swing, mission objectives and city blockout.
