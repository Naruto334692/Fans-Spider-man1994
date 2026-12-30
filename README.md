# Fans-Spider-man1994 — Web City Chronicles

Unofficial fan-made Unreal Engine 5.3 source prototype for PC. Not an official Marvel product; protected character models, voices and music are not included.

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

## v2.7 advanced world simulation and rendering

The v2.7 branch expands the world-quality scheduler from 25 to 55 profiles. New profiles cover rigid/soft bodies, Voronoi destruction, Verlet integration, ragdoll, time dilation, procedural terrain, triplanar materials, Gerstner waves, Fresnel reflections, GPU particles, atmospheric scattering, snow deformation/accumulation, micro-highlights, wind fields, suspension, aurora, heightmaps, texture splatting, impostors, inverse kinematics, raymarching, global illumination, procedural instancing, PBR textures, planar reflections, emissive bloom, volumetric light and color grading.

A new portable C++17 WorldEffectsAlgorithms module supplies reference Gerstner surface displacement, nearest-site Voronoi cell assignment for fracture planning, and analytic wind-field sampling. These are reference algorithms; the Voronoi routine does not itself fracture Chaos geometry. The scheduler only allocates quality/cadence and does not implement GPU render passes or physics solvers.

Run portable checks:
    bash run_tests_v2.7.sh

Actual Chaos, Niagara, materials, animation graphs, GPU profiling, UHT/UBT and packaged Windows build remain unverified without a complete Unreal project and content assets.

## v2.6 advanced rendering, particles and terrain

The v2.6 update expands the quality scheduler to 25 feature profiles: v2.5 systems plus cube shadow maps, Material Point Method, depth of field, hydraulic erosion, Poisson-disk sampling, gait blending, shell fur, soft particles and Behavior Tree update budgeting. The repeated Material Point Method request is represented once.

Portable C++17 TerrainAlgorithms includes deterministic Bridson Poisson-disk sampling, droplet-based hydraulic erosion on heightmaps and a 2D MLS-MPM reference time-step (quadratic B-spline P2G/G2P, elastic stress, APIC affine velocity, gravity and boundary collisions). UTerrainGenerationSubsystem exposes corresponding Blueprint calls. See Design/WorldVisualsPhysicsAndTerrain_v2.6_RU.md.

Run both portable test suites and static Unreal adapter checks:
    bash run_tests_v2.6.sh

Actual Unreal materials, Chaos/Groom/Niagara assets, GPU profiling and project packaging are not verified in this repository snapshot.

## v2.4 enemy squad tactics

The v2.4 patch adds portable C++17 EnemySquadPolicy and the Blueprint-facing UEnemySquadTacticsSubsystem. It coordinates attack slots for Grunt, Ranged, Bruiser and Boss members, queues excess attackers, selects flank/support roles and preserves attacks already in progress. It does not execute movement, Montages, stamina consumption or damage; Behavior Tree/StateTree/AI Controller logic must execute those decisions.

## Verification limits

Portable CMake/CTest, strict-warning, no-exceptions and ASan/UBSan checks have been run for incremental modules. Actual UHT/UBT compilation, Blueprint compilation, Editor/PIE, montage playback, enemy health integration, multiplayer RPC/replication and packaged Windows build have not been performed. The repository snapshot lacks root .uproject, Target.cs and Build.cs scaffolding; this repository is source code, not a verified executable.

For public/commercial release involving protected Marvel IP, obtain the appropriate licence or replace those elements with original IP.
