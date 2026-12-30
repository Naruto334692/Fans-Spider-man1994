# WorldSimulationPolicy — v2.5

Portable C++17 policy that selects a quality tier and update cadence for visual/material and secondary simulation requests. It is a scheduler/quality contract, **not** a replacement for Unreal rendering, Chaos, Groom, Niagara, or actual physics components.

## Feature catalog

| Feature | Meaning |
|---|---|
| InteriorMapping | Interior/parallax material pass; renderer-owned cadence |
| Cloth | Cloth/soft-body update budget |
| Skin | Skin shading/material quality, not biological skin physics |
| Grass, Leaves, Flowers | Vegetation wind/animation and material detail budget |
| Hair | Groom/card LOD and hair update budget |
| Asphalt | Layered road material detail, not deformable-road physics |
| Clouds | Weather/cloud update budget |
| Scales | Scale-pattern material quality, not separate scale-body simulation |
| EnemyQuality | Enemy mesh/animation presentation budget |
| Aerodynamics | Budget hint for aerodynamic force integration |
| BallPhysics | Budget hint for secondary ball simulation; authoritative collision stays active |
| ActionPhysics | Budget hint for physical animation/impact/ragdoll extras |
| EnvironmentPhysics | Budget hint for optional environmental reactions/destruction |
| ScreenSpaceReflections | SSR render pass; renderer-owned cadence |

## Policy behavior

- Deterministic priority: gameplay-critical, visibility/screen presence, projected size, importance, actor class, distance, then stable ID/feature tie-break.
- Quality degrades from requested tier to Low before an optional request is skipped.
- Total cost and active-feature count never exceed the supplied budget.
- Invisible non-critical requests are skipped. Distant on-screen requests can remain at Low.
- Simulation cadence is 16/33/66/100 ms for moving non-critical objects by distance, 250 ms for stationary cosmetic simulation, and 16/33 ms for gameplay-critical secondary simulation. Interior mapping, skin/asphalt material passes and SSR use 0 for renderer/material-pass cadence rather than Actor Tick.
- Invalid IDs, enum values, ranges or duplicate actor/feature pairs fail closed with all decisions Off.
- Duplicate detection is O(n log n); call from a batch quality manager, not every Actor Tick.

## Build and tests

```bash
./run_tests.sh
```

GCC/Clang use `-Wall -Wextra -Wpedantic -Werror -fno-exceptions`; MSVC uses `/W4 /WX`.
