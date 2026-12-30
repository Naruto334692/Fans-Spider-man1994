# Fans-Spider-man1994 — Web City Chronicles

## v2.9 — Godot 4.8 full engine migration (in progress)

The project target is now Godot 4.8 Stable for both the game and its integrated city editor. Unreal Engine 5.3 is no longer the target for new work; legacy Unreal-specific source and design notes are retained as historical/reference material until individually ported.

Initial Godot project: `GodotProject/project.godot`.
- Main scene and Forward+ rendering configuration.
- City-map JSON loader and validator.
- Procedural blockout for roads, sidewalks, building volumes, trees, props and 12 local test lights.
- Editor dock plugin for validating a city-map JSON file and importing its blockout into the current 3D scene with Undo/Redo.
- 135 × 135 meter sample city with 2-, 3-, 5- and 11-floor building examples.
- Python contract validation in `Tools/validate_godot_city_map.py`.

Open with Godot 4.8 Stable: `godot --path GodotProject`.
Run the data contract check: `python Tools/validate_godot_city_map.py`.

This is an early source scaffold. The blockout uses primitive meshes; actual PBR assets, facade/interior shaders, custom tree LOD meshes, traffic, pedestrian AI, advanced physics, volumetric weather and packaged game builds are not yet implemented or verified. See `Design/GodotMigration_v2.9_RU.md`.


## Latest incremental update: v2.8 city life, animation and combat physics

Added portable C++17 CityLifeCombatPolicy reference module:
- Wanted level and heat decay policy (five levels).
- Skeleton locomotion blend and hit-reaction selection.
- Crowd animation/update LOD for pedestrians; existing v1.10 route decisions remain the traffic foundation.
- Deterministic facade material/damage variant selection.
- Golden-hour warm-light/sun/shadow reference curve.
- Ballistic projectile trajectory and mass/speed impact impulse.
- Explosion impulse with radius-based falloff.

Build/test:
    cmake -S PrototypeModules/CityLifeCombatPolicy -B build/v2.8 -DCMAKE_BUILD_TYPE=Release
    cmake --build build/v2.8 --parallel
    ctest --test-dir build/v2.8 --output-on-failure

These are portable policy/reference algorithms, not complete Unreal assets or runtime systems. Police spawning, actual traffic/vehicles, skeletal meshes/Animation Blueprints, facade materials, collision traces, damage application and Chaos impulses still require UE integration and content. See Design/CityLifeAnimationCombat_v2.8_RU.md.


Legacy Unreal Engine 5.3 fan-prototype sources are retained for historical reference only. The active game target is Godot 4.8. This is not an official Marvel product; protected character models, voices and music are not included.

## Latest incremental update: v2.7 advanced world simulation and rendering

The v2.7 branch expands the world-quality scheduler from 25 to 55 profiles. New profiles cover rigid/soft bodies, Voronoi destruction, Verlet integration, ragdoll, time dilation, procedural terrain, triplanar materials, Gerstner waves, Fresnel reflections, GPU particles, atmospheric scattering, snow deformation/accumulation, micro-highlights, wind fields, suspension, aurora, heightmaps, texture splatting, impostors, inverse kinematics, raymarching, global illumination, procedural instancing, PBR textures, planar reflections, emissive bloom, volumetric light and color grading.

A new portable C++17 WorldEffectsAlgorithms module supplies reference Gerstner surface displacement, nearest-site Voronoi cell assignment for fracture planning, and analytic wind-field sampling. These are reference algorithms; the Voronoi routine does not itself fracture Chaos geometry. The scheduler only allocates quality/cadence and does not implement GPU render passes or physics solvers.

Run portable checks:
```bash
bash run_tests_v2.7.sh
```

Actual Chaos, Niagara, materials, animation graphs, GPU profiling, UHT/UBT and packaged Windows build remain unverified without a complete Unreal project and content assets.

## v2.6 advanced rendering, particles and terrain

The v2.6 update expands the quality scheduler to 25 feature profiles: v2.5 systems plus cube shadow maps, Material Point Method, depth of field, hydraulic erosion, Poisson-disk sampling, gait blending, shell fur, soft particles and Behavior Tree update budgeting. The repeated Material Point Method request is represented once.

Portable C++17 `TerrainAlgorithms` includes deterministic Bridson Poisson-disk sampling, droplet-based hydraulic erosion on heightmaps and a 2D MLS-MPM reference time-step (quadratic B-spline P2G/G2P, elastic stress, APIC affine velocity, gravity and boundary collisions). `UTerrainGenerationSubsystem` exposes corresponding Blueprint calls. See `Design/WorldVisualsPhysicsAndTerrain_v2.6_RU.md`.

Run both portable test suites and static Unreal adapter checks:

```bash
bash run_tests_v2.6.sh
```

This is source/integration work, not a finished rendering/physics content package: actual Unreal materials, Chaos/Groom/Niagara assets, GPU profiling and project packaging are not verified in this repository snapshot.

## v2.4 enemy squad tactics

The v2.4 patch adds portable C++17 `EnemySquadPolicy` and the Blueprint-facing `UEnemySquadTacticsSubsystem`. It coordinates attack slots for Grunt, Ranged, Bruiser and Boss members, queues excess attackers, selects flank/support roles and preserves attacks already in progress. It does not execute movement, Montages, stamina consumption or damage; Behavior Tree/StateTree/AI Controller logic must execute those decisions.

Build the portable module from `PrototypeModules/EnemySquadPolicy`:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

See `Design/EnemySquadTactics_v2.4_RU.md` for the Blueprint and Behavior Tree/StateTree handoff. The local delivery includes ZIP/TAR.XZ incremental overlays with SHA-256 checksums; binary assets are not committed in the GitHub release folder.

## v2.3 enemy combat AI and boss phases

The v2.3 source overlay defines portable C++17 EnemyCombatAIPolicy and the Blueprint-facing UEnemyCombatAIComponent. Four archetypes are supported: Grunt, Ranged, Bruiser and Boss. The policy chooses Wait, Recover, Block, Dodge, Counter, Attack, Reposition or Retreat using distance, line of sight, hero attack telegraph/active state, threat type, stun, airborne state, health and stamina. Bosses use three health phases (66% and 33% thresholds) with phase-specific attack telegraphs and cooldowns. See Design/EnemyCombatAI_v2.3_RU.md and release/v2.3/.

The historical v2.3 archive mirror was removed from the current branch after a reconstruction failed XZ/SHA-256 verification. Do not treat the old parts as a validated executable source archive. The v2.4 patch is an additive change over the current repository state and does not replace v2.3 code.

## v2.2 enemy reactions

The v2.2 patch adds portable C++17 EnemyReactionPolicy for Flinch, HeavyStagger, AirLaunch, WebBind and Knockdown. Reaction selection runs after positive server-authoritative ApplyDamage and considers attack type, airborne targets and the Boss actor tag. See Design/EnemyReactions_v2.2_RU.md and release/v2.2/.

## v2.1 aerial combos

The v2.1 patch adds portable C++17 AerialComboPolicy and Blueprint-facing aerial-combo control in UHeroCombatComponent. A chain advances only after positive ApplyDamage from an Aerial hit window while the owning ACharacter is falling. See release/v2.1/.

## v2.0 combat hit windows

The v2.0 patch adds portable C++17 CombatHitPolicy, UHeroCombatHitWindowNotifyState and Blueprint-callable damage-window APIs in UHeroCombatComponent. See Design/CombatHitWindows_v2.0_RU.md and release/v2.0/.

## Verification limits

Portable CMake/CTest, strict-warning, no-exceptions and ASan/UBSan checks have been run for the incremental modules. Actual UHT/UBT compilation, Blueprint compilation, Editor/PIE, montage playback, enemy health integration, multiplayer RPC/replication and packaged Windows build have not been performed. The repository snapshot lacks root .uproject, Target.cs and Build.cs scaffolding; this repository is source code, not a verified executable.

For public/commercial release involving protected Marvel IP, obtain the appropriate licence or replace those elements with original IP.
