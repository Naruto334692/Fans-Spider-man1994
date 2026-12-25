# City Activity Policy and Runtime — v1.7

Portable C++17 city-incident decision and runtime layer.

`CityActivityPolicy` maps an incident snapshot into deterministic police, traffic and civilian directives. `CityActivityRuntime` adds state-change detection and an idempotent mission event ledger.

## Runtime guarantees

- Repeated identical incident snapshots do not re-emit state-change events.
- Police response changes (phase, dispatched-unit count or containment flag) are detected independently from phase-only changes.
- Starting a new mission resets the mission ledger and causes the next city update to emit a fresh initial state.
- Rescue and collateral events are de-duplicated by stable, non-zero IDs.
- Completed mission scores are frozen; late events are rejected and repeated completion returns the same result.
- No engine, networking, world-clock or per-frame actor enumeration dependency exists in the portable library.

## Build and test

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

The Blueprint-facing adapter is `UCityActivitySubsystem` in `Source/WebCityChronicles`. It forwards state-change delegates but does not spawn vehicles, move traffic, animate civilians or create NavMesh routes; those are connected by project Blueprints/actors.
