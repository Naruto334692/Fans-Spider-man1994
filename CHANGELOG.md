## v2.9.18 — Yarn Spinner CI final verification
- GitHub Actions run `53312312139` completed successfully on the explicit NPC command binding commit.
- NativeAOT Linux compiler build, Godot 4.8 import and Yarn dialogue compilation passed.
- NPC/dialogue resources and compiled Yarn bytecode: **12/12 PASS**.
- Runtime preview command dispatch to civilian NPC: **3/3 PASS**; the selected NPC receives `wave`.
- Remaining: Windows installer not executed on the user's PC; no real Crayon GLB, Editor visual review or packaged Windows build.

## v2.9.18 — Explicit Yarn NPC command binding
- Replaced discovery-dependent instance command registration with an explicit `DialogueRunner.add_command("gesture", Callable(civilian, "play_dialogue_gesture"))` binding to the active NPC.
- Simplified the Yarn command to `<<gesture wave>>`; the controller records the gesture and plays the imported Wave clip or greybox fallback.
- The runtime integration test remains enabled and must pass on the latest commit before the gesture pipeline is considered verified.

## v2.9.18 — Yarn command discovery ordering
- Deferred the civilian dialogue preview start until after YarnDialogueRunner's own deferred auto-discovery, preventing the first `gesture` command from racing the discovery pass.
- Kept the preview's explicit `discovery_root = ".."` and the headless runtime test's `current_scene` assignment.
- The integration test must pass on the latest commit before this NPC dialogue interaction is marked verified.

## v2.9.18 — Yarn runtime command verification
- Added `last_dialogue_gesture` diagnostic state to the civilian NPC controller so the instance command can be tested without depending on animation playback.
- Added `tests/godot/civilian_dialogue_runtime_test.gd`: instantiates the dialogue preview and verifies the NPC is present and receives Yarn's `gesture` command.
- Extended Godot NPC validation workflow to run the dialogue runtime integration test after the 12 profile/import/bytecode checks.
- Confirmed from upstream Yarn source: non-static `_yarn_command_*` methods are registered as instance commands; first Yarn argument resolves a node by name and remaining arguments go to the method. `<<gesture CivilianNPC wave>>` matches `_yarn_command_gesture(gesture: String)`.

## v2.9.18 NativeAOT compiler and dialogue verification update
- Replaced the mismatched `ysc` NuGet fallback: package 3.3.3 reported internal compiler 3.3.2 while the pinned add-on explicitly requires ysc 3.3.4+.
- GitHub Actions now builds the add-on's official NativeAOT compiler using its `native/build.sh linux` and pinned Yarn Spinner source commit, then imports the dialogue project with the native compiler.
- Windows installer now builds `ysc-native-windows-x64.exe` with the official `native/build.sh windows`; requires .NET 10 SDK, Git Bash and Visual Studio C++ Build Tools.
- Expanded Godot tests to check that the Yarn compiled bytecode is non-empty and that the compiled graph contains the `Start` node, so an importer warning can no longer pass silently.
- The previous run completed with a successful Godot process but logged a compiler version error; it is not counted as a successful Yarn compile.

## v2.9.18 CI fixes
- Corrected the packed waypoint data in `scenes/npc/civilian_npc.tscn` to Godot's serialized flat-component `PackedVector3Array` representation.
- Moved the temporary Yarn checkout outside the Godot project root. This prevents Yarn's editor YSLS scanner from trying to parse the upstream repository's GUT test scripts without the GUT dependency.
- Added .NET SDK 8 and official `ysc` 3.3.3 fallback compiler to GitHub Actions for Linux x86_64. The Yarn project file uses format version 5 and therefore needs a Yarn 3.3-compatible compiler; official docs currently recommend ysc 3.3.3.
- Updated the CI to compile Yarn projects during Godot import before running the 10 NPC/dialogue checks.

## v2.9.18 — Unity agent tools, GameDev Skills and Yarn Spinner
- Added root `AGENTS.md` instructing Codex/T3 Code to use the GameDev Skills router and preserve Godot 4.8.
- Added a PowerShell installer that obtains the official Yarn Spinner Godot GDScript add-on at a pinned upstream commit, copies only `addons/yarn_spinner`, and installs the YSPL licence.
- Added a Russian branching civilian conversation, Yarn Project resource, standalone preview scene and GDScript startup bridge.
- Added the NPC's Yarn auto-discovered `gesture` command with imported `Wave` animation support and greybox fallback.
- Enabled Yarn Spinner in `project.godot`; clean checkouts must run the setup script before opening the project.
- Updated GitHub Actions to temporarily fetch the pinned Yarn dependency and run Godot 4.8 headless import plus NPC/Yarn resource tests.
- Documented Unity Agent Plugin as an optional Unity 6-only coding-agent extension, not an NPC runtime or a Godot add-on.
- Third-party licence, attribution and AI-training restrictions are recorded. No Unity Editor installation, user workstation installation, real Crayon NPC model or visual scene playtest is claimed.

## v2.9.17 — Civilian NPC runtime prototype
- Added a data-driven civilian archetype resource with movement, animation, model and LOD configuration validation.
- Added a CharacterBody3D pedestrian controller with waypoint patrol, direct fallback for navmesh-free preview, NavigationAgent3D path support, acceleration, turning, animation-name mapping, side-collision reaction timing and four-scene LOD switching.
- Added a greybox NPC scene with procedural placeholder gait and a separate preview level; the main game scene is unchanged.
- Added six initial profile checks and a Godot 4.8 headless CI workflow; expanded the suite to eight checks by loading both NPC scenes. The extended run is pending.
- Real Crayon exports, imported animation clips, cloth/skin deformation, navmesh routing and crowd avoidance are not verified by this prototype.

## v2.9.16 — Crayon Humans GLB preflight and Godot handoff
- Added a standard-library Python validator for GLB v2 structure, buffer/accessor references, meshes, skin references, animations, morph target counts and LOD triangle-count ordering.
- Added six synthetic unit tests, including malformed-header rejection, skinned/animated fixture checks, 52 morph-target gating and LOD ordering.
- Added GitHub Actions workflow using Python 3.11 for py_compile and unittest discovery.
- Expanded the Russian Crayon Humans guide with the upstream Godot add-on install flow, In place vs root motion, GLB axis/unit conventions, official rig-check command and explicit Godot 4.8 verification gap.
- No production character asset was generated or imported; the validator is not a substitute for deformation, cloth, animation-quality or Godot runtime tests.

## v2.9.15 — Crayon Humans NPC authoring pipeline
- Added `ArtPipeline/CrayonHumans/README_RU.md` with the Crayon Humans → Blender → Godot 4.8 NPC workflow.
- Documented GLB and LOD 0–3 export, skeleton/skin-weight/face-shape checks, animation validation, and attribution/licence handling.
- Kept Crayon Humans as a separate upstream dependency; no third-party source, generated character assets, or successful runtime import is claimed.
- Runtime verification pending: no Crayon character has yet been generated/imported into Blender or Godot in this environment.

## v2.9.13 — T3 Code first-run checklist

- Added Windows desktop + Codex CLI + GitHub + Android/T3 Connect setup steps.
- Added safe first-run test, Supervised permission mode, approval for new devices and acceptance checklist.
- Updated the v2.9.12 workflow guide with current upstream install, remote-access and source-control instructions.
- Documentation only: no user device installation, provider authorization, Android pairing or agent run was performed.

## v2.9.12 — T3 Code agent workflow

- Added Russian integration guide for using T3 Code as an external coding-agent control plane with this Godot 4.8 project.
- Documented isolated Git worktrees, agent role separation, local verification commands, approval-first security and acceptance criteria.
- T3 Code source is not copied into the game repository and is not a runtime dependency.
- Documentation only: local T3 Code installation, provider authorization, agent execution and Godot import/build were not run or verified.

## v2.9.11 — Blender NPC, Nerfstudio and TRELLIS
- Added Blender humanoid NPC rig helper with a starter skeleton and automatic weights.
- Added Nerfstudio city capture/reconstruction instructions using Nerfacto and Splatfacto; documented the distinction between Gaussian Splat/NeRF output and collision-ready game geometry.
- Added Microsoft TRELLIS family integration guidance for classic TRELLIS, TRELLIS.2 PBR asset generation and experimental TRELLIS.3 geometry refinement.
- Added unified Russian production pipeline and CI syntax/doc validation.
- No upstream repositories or model weights vendored; no GPU training, generation job, rig execution or Godot runtime import claimed.

## v2.9.10 — Tencent Hunyuan3D and Blender asset pipeline
- Added a repeatable Tencent Hunyuan3D 3.1 → Blender 5.2 LTS → Godot 4.8 asset workflow.
- Added Russian prompts for original city buildings, corner shops, unbranded late-1990s vehicles, street props, foliage and generic rig-ready NPCs.
- Added Blender background processor for GLB/glTF/FBX/OBJ import, normal cleanup, optional hard-surface bevel, Weighted Normal, PBR texture wiring, separate static-mesh LOD GLBs, .blend source and JSON report.
- Configured Cycles path tracing, optional hardware GPU backend selection and animation motion blur preview; GPU selection falls back to CPU when no supported device is detected.
- Added Python syntax CI. No Tencent generation job or Blender scene/render test is claimed without account access, input references and Blender/GPU runtime.

## v2.9.9 — Godot GDExtension bridge
- Added the first C++ GDExtension-facing WCCSimulationBridge for bounded 120 Hz fixed-step advancement, light-driven local-time mapping and GPU capacity planning.
- Pinned the godot-cpp binding to 10.0.1-stable and the Godot 4.8 API.
- Added Windows/Linux GitHub Actions build matrix.
- GPU RenderingDevice dispatch, simulation buffer ownership, platform artifact loading and target-GPU profiling remain pending until both native builds and headless Godot tests pass.

# CHANGELOG — Web City Chronicles

## v2.9 — Godot 4.8 migration foundation
- Selected Godot 4.8 Stable as the only target engine for the game and city editor.
- Added a Godot project, main scene, Forward+ rendering configuration and a starter environment.
- Added a validated JSON city-map document loader with Y-up / XZ-plan coordinates in meters.
- Added primitive blockout generation for road segments, modular building volumes, trees, props and up to 12 point lights.
- Added a Godot Editor dock plugin to validate external city-map JSON documents.
- Added the 135 × 135 m sample map with 2-, 3-, 5- and 11-floor building examples and tree LOD triangle targets.
- Added a dependency-free Python data validator and a GitHub Actions validation workflow.
- Godot editor import, GDScript parsing, runtime, native extension build and desktop export are not yet verified.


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
- Added advanced-profile regression tests; full CI results pending.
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
- Added GCC/Clang strict-warning, no-exceptions, CTest, ASan/UBSan and static adapter/source parity checks.
- Portable tests and sanitizer CTest: PASS; Unreal integration remains unverified.

## v2.4 — enemy squad tactics
- Added portable C++17 EnemySquadPolicy for deterministic group-level attack-slot allocation.
- Added a default two-new-attacker budget, bounded queued-attack delay and one flanker slot.
- Added attack prioritization by boss phase telegraph, threat priority, distance and stable member ID.
- Preserved committed in-progress attacks without retriggering; stun/death still interrupt.
- Added Flank, RangedSupport, Guard, Recover, Retreat and Reposition decisions.
- Added Blueprint-facing UEnemySquadTacticsSubsystem for batch calls from Behavior Tree/StateTree/squad manager.
- Added Release, strict-warning, -fno-exceptions, CTest, ASan/UBSan and portable/Unreal source-parity checks.
- Portable and sanitizer CTest: 1/1 PASS; static adapter checks PASS.
- Unreal UHT/UBT/PIE, BT/StateTree runtime and Windows packaging remain unverified.

## v2.3 — enemy combat AI and boss phases
- Added portable C++17 EnemyCombatAIPolicy for four archetypes and eight tactical decisions: wait, recover, block, dodge, counter, attack, reposition and retreat.
- Added attack/defense cooldowns, stamina-cost/recovery outputs, line-of-sight and range handling, stun recovery, airborne tracking and monotonic-clock validation.
- Added three boss health phases with phase-specific telegraphs, cooldowns and committed-attack counters.
- Added Blueprint-facing UEnemyCombatAIComponent; no per-frame tick, direct movement or attack side-effects are performed by the policy adapter.
- Added safe idempotent mirror installer, static validator, patcher fixture tests and Russian Behavior Tree/StateTree integration guide.
- Portable C++17 Release, strict warnings, -fno-exceptions, CTest, ASan/UBSan, v2.2 reaction-policy regression, and patcher/static checks pass; Unreal runtime remains unverified.

## v2.2 — enemy reactions and animation routing
- Added portable C++17 EnemyReactionPolicy for flinch, heavy stagger, aerial launch, web bind and knockdown selection.
- Reaction selection is gated by positive confirmed damage and considers attack class, target airborne state and Boss actor tag.
- Added bounded stun/knockback parameters and Blueprint event OnHeroEnemyReactionRequested.
- Added configurable enemy reaction Montage slots and reaction-specific montage interruption.
- Knockback is exposed as a scalar to enemy Blueprint movement logic; the adapter does not apply generic physics impulses.
- Release/strict-warning/no-exceptions build, CTest, ASan/UBSan and patcher fixture/static validation pass; Unreal runtime remains unverified.

## v2.1 — aerial combo chains
- Added portable C++17 AerialComboPolicy with bounded combo length, timeout, minimum inter-hit interval and finisher state.
- Added Blueprint-facing BeginAerialCombo, EndAerialCombo, GetAerialComboStep, IsAerialComboActive and OnAerialComboChanged.
- Aerial combo advances only after positive ApplyDamage from an Aerial hit window while the owner CharacterMovementComponent reports IsFalling.
- Added guarded adapter patch script, static source validator and Russian integration guide.
- Portable Release C++17 build, strict warnings, -fno-exceptions, CTest and ASan/UBSan tests pass; UE runtime remains unverified.

## v2.0 — combat hit windows and damage registration
- Added portable C++17 CombatHitPolicy for Notify State-driven hit windows, damage scaling, per-window target de-duplication and target caps.
- Added UHeroCombatHitWindowNotifyState and Blueprint-facing Begin/End/TryApply APIs in UHeroCombatComponent.
- Damage is applied through UGameplayStatics::ApplyDamage only on Authority; successful damage reuses combo/animation events.
- Added Light/Heavy/Aerial/Web prototype damage scales and input bounds.
- Portable Release, strict-warning, -fno-exceptions, CTest and ASan/UBSan checks pass; static adapter checks pass.
- Actual Unreal build, Blueprint collision traces, enemy health integration, PIE and Windows packaging remain unverified.

## v1.10 — City Agent Routing
- Added portable C++17 police, traffic and civilian route/behavior decisions.
- Added risk-aware safe police route selection and deterministic tie-breaking.
- Added police respond, contain, investigate, return-to-patrol and fail-safe hold modes.
- Added traffic slowdown, emergency yielding, safe detour and stop-and-hold outputs with speed profiles.
- Added civilian cautious, shelter-seeking, evacuation and shelter-in-place decisions.
- Civilian paths require safety, no blockage and remaining capacity.
- Added Blueprint-facing UCityAgentSubsystem.
- Added MSVC /W4 /WX and strict GCC/Clang warning support in CMake.
- Portable Release, no-exceptions and ASan/UBSan CTest: 3/3 PASS; static adapter checks PASS.
- Unreal UHT/UBT/PIE and packaged EXE remain unverified.

## v1.9 — combat animation routing and HUD cues
- Added UHeroCombatAnimationComponent with BeginPlay delegate binding and EndPlay cleanup.
- Added configurable montage slots for combo steps, finisher, counter-ready, counterattack, target hit reaction, web snare, stun and two-actor takedown.
- Added RegisterHeroHitAgainst(Target) for confirmed hit events and victim reaction montage.
- Added portable CombatPresentationPolicy mirrored byte-for-byte into Unreal Private source.
- Added OnCombatPresentationCue with combo index, target, duration and priority metadata for HUD/Blueprint.
- Portable Release, strict-warning, -fno-exceptions, CTest and ASan/UBSan checks passed; static adapter validation passed.
- Actual UE build, Blueprint compile and montage playback remain unverified; project scaffolding and montage assets are absent.

## v1.8 — one-shot combat actions and exception-free policy
- Added one-use counter window consumption, one takedown per stun episode and animation-lock queries.
- Added exception-free configuration validation with fail-closed behavior.
- Added strict-warning -fno-exceptions build and regression tests.

## v1.7 — City Activity Runtime and Unreal subsystem adapter
- Added stateful city activity runtime, change-only notifications and mission event de-duplication.
- Added Blueprint-facing UCityActivitySubsystem.

## v1.6 — City Activity Policy
- Added deterministic police, traffic, civilian and mission scoring decisions.

## v1.5 — Blueprint-facing combat adapter
- Added UHeroCombatComponent for combo progression, dodge/counter window, per-target web snare/stun and takedown eligibility.

## v1.4 — standalone hero combat policy
- Added portable C++17 combo, counter, snare, stun and takedown rules.

## v1.3 and earlier
See release notes and folders under release/ for boss, enemy AI, encounter, traversal, save/load, HUD and city incident milestones.

> Portable tests and static source validation do not establish successful Unreal compilation or runtime behavior.
