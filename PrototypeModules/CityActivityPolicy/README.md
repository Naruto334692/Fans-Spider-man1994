# City Activity and Agent Policy — v1.10

Portable C++17 city simulation decisions, mission tracking and agent routing.

## Included policy layers

- `CityActivityPolicy`: base police phase, traffic directive, civilian response and mission scoring rules (v1.6).
- `CityActivityRuntime`: change-only state notifications and idempotent mission event ledger (v1.7).
- `CityAgentPolicy`: police route selection, traffic speed/yield decisions and safe civilian shelter/evacuation route selection (v1.10).

## Safety rules

- Police routes must be unblocked and marked `safe_for_police`.
- Civilian routes must be unblocked, marked `safe_for_civilians`, and have available capacity.
- When no safe route exists, police hold and civilians shelter in place.
- Route scoring uses a 64-bit cost to avoid overflow and stable RouteId tie-breaking for equal scores.
- Invalid policy configuration fails closed.

## Build and test

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

CMake uses `/W4 /WX` on MSVC and `-Wall -Wextra -Wpedantic -Werror` on GCC/Clang. The module itself supports `-fno-exceptions` in GCC/Clang builds.

## Unreal integration boundary

`UCityAgentSubsystem` is a Blueprint-facing bridge. It consumes route candidates prepared by the game/nav layer and returns decisions. It does not create police cars, simulate vehicle physics, generate NavMesh paths, spawn shelters or animate NPCs. Those effects must be wired to existing Unreal actors and Blueprints.
