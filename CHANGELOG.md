# CHANGELOG — Web City Chronicles

## v2.8 — city life, skeletal animation and combat physics
- Added portable C++17 CityLifeCombatPolicy for five-level wanted heat, police witness dispatch and faster decay while hidden.
- Added skeleton locomotion blend, airborne pose and hit-reaction/full-body montage selection contracts.
- Added pedestrian crowd update/animation LOD; retains existing v1.10 traffic/civilian route policy as the routing foundation.
- Added deterministic facade material/damage variant selection by stable building ID.
- Added golden-hour warm-light, sun elevation and shadow-length reference curve.
- Added ballistic projectile kinematics and mass/speed/direction impact impulse.
- Added explosion impulse with radius-based falloff.
- Added strict C++17 CMake/CTest workflow and regression tests.
- Portable test: 1/1 PASS locally with GCC 14.2, -Wall -Wextra -Wpedantic -Werror and -fno-exceptions.
- Actual Unreal assets/runtime, police dispatch, vehicle traffic, collision traces, Chaos impulse application, UHT/UBT, PIE and Windows packaging remain unverified.

## v2.7 — advanced world simulation and rendering
- Expanded the quality scheduler to 55 feature profiles, adding rigid bodies, Voronoi destruction, soft bodies, Verlet, ragdoll, time dilation, procedural terrain, triplanar textures, Gerstner waves, Fresnel reflections, GPU particles, atmospheric scattering, snow, micro-highlights, wind, suspension, aurora, heightmaps, splatting, impostors, IK, raymarching, GI, procedural instancing, PBR, planar reflections, bloom, volumetric light and color grading.
- Added portable C++17 Gerstner-wave displacement, deterministic nearest-site Voronoi cell assignment for fracture planning, and analytic wind-field sampling.
- Extended Blueprint-facing world quality inputs and synchronized the portable policy mirror.
- Unreal UHT/UBT, Chaos/Niagara/material integration, GPU profiling and Windows packaging remain unverified.

## v2.6 — advanced rendering, particles and procedural terrain
- Expanded WorldSimulationPolicy from 16 to 25 feature profiles: cube shadow maps, Material Point Method, depth of field, hydraulic erosion, Poisson-disk sampling, gait blending, shell fur, soft particles and Behavior Tree update budgeting.
- Added deterministic Bridson-style PoissonDiskSampler with minimum separation, bounded grid dimensions, seed support and maximum-sample cap.
- Added droplet-based HydraulicErosion heightmap processing with bilinear gradients, sediment capacity, radial erosion brush, deposition, gravity and evaporation.
- Added 2D MLS-MPM reference step with quadratic B-spline P2G/G2P, corotated elastic stress, APIC affine velocity, gravity and boundary collision.
- Added Blueprint-facing UTerrainGenerationSubsystem APIs for Poisson samples, heightmap erosion and MPM particle steps.
- GCC 14/Clang 17 strict Release builds, CTest, ASan/UBSan and static source/adapter checks pass.
- Unreal runtime, GPU profiling, content passes and Windows packaging remain unverified.

## v2.5 — world visuals and physics budget
- Added portable C++17 WorldSimulationPolicy for 16 visual/material and secondary-simulation feature requests.
- Added Blueprint-facing UWorldSimulationQualitySubsystem for batched quality scheduling.
- Added Off/Low/Medium/High/Ultra tiers, estimated cost units, active-feature caps and distance-based update cadence.
- Added deterministic priority by gameplay-critical status, visibility, on-screen state, projected size, importance, actor class and stable IDs.
- Added quality fallback before skipping optional effects, renderer-owned cadence for SSR/interior mapping/material passes, and fail-closed validation.
- Kept authoritative gameplay collision/rigid-body physics separate from optional visual and secondary-effect budgets.
- Added GCC/Clang strict-warning, no-exceptions, CTest, ASan/UBSan and portable/Unreal source-parity checks.
- Portable and sanitizer CTest: PASS; Unreal integration remains unverified.

## v2.4 enemy squad tactics
- Added portable C++17 EnemySquadPolicy for deterministic group-level attack-slot allocation.
- Added a default two-new-attacker budget, bounded queued-attack delay and one flanker slot.
- Added attack prioritization by boss phase telegraph, threat priority, distance and stable member ID.
- Preserved committed in-progress attacks without retriggering; stun/death still interrupt.
- Added Flank, RangedSupport, Guard, Recover, Retreat and Reposition decisions.
- Added Blueprint-facing UEnemySquadTacticsSubsystem for batch calls from Behavior Tree/StateTree/squad manager.
- Release, strict-warning, -fno-exceptions, CTest, ASan/UBSan and portable/Unreal source-parity checks passed.

## v2.3 enemy combat AI and boss phases
See release notes and design documentation under Design/ and release/.

## Verification
Portable C++ tests do not establish successful Unreal compilation or runtime behavior. The root .uproject/Target.cs/Build.cs and required binary content are not present in the current repository snapshot.
