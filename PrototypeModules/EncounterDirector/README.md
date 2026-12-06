# Encounter Director — prototype module 0.8

A small, deterministic C++17 gameplay core for scheduling enemy waves. It is intentionally independent of Unreal headers so the rules can be compiled and tested on a normal C++ toolchain before an Unreal 5.3 adapter is added.

## Responsibilities

- Starts a validated multi-wave encounter.
- Spawns immediately when a slot is available, then respects each wave's spawn interval.
- Never exceeds the configured active-enemy cap (the caller supplies the current living-enemy count).
- Pauses the spawn timer while the cap is reached.
- Retries failed spawn callbacks without dropping the pending enemy.
- Waits until all enemies from the current wave are defeated before entering intermission.
- Reports Complete only after the final wave has been cleared.
- Ignores negative, infinite, and NaN frame deltas.

## Build and test

From this directory, run:
- cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
- cmake --build build --config Release
- ctest --test-dir build --output-on-failure

A standard C++17 compiler and CMake 3.16+ are required.

## Unreal Engine 5.3 integration contract

The module is not yet wired into the Unreal project. The intended adapter is a UWorldSubsystem or an encounter component that:

1. Owns one EncounterDirector instance for an encounter.
2. Calls Tick(DeltaSeconds, TrackedAliveEnemyCount, SpawnCallback) from the authoritative game world.
3. Resolves EnemySpawnRequest::archetypeId through a UDataTable or primary data assets.
4. Uses SpawnActorDeferred / FinishSpawning for the selected enemy class and returns true only after a valid actor has been created.
5. Tracks spawned actors and removes them from the active set on defeat or destruction.
6. Exposes GetCurrentWaveNumber, GetPendingSpawnCount, and state for the HUD.

Do not call the spawn callback on a client. The callback should fail safely when the world, spawn class, or spawn location is unavailable; the director will retry after the configured delay.

## Important boundary

This module is a tested gameplay core, not a compiled Unreal plugin or a playable build. UE 5.3 integration, asset setup, visual effects, animation, and in-editor tests are still required.
