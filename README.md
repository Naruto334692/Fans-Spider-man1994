## T3 Code — Windows + Android first-run (v2.9.13)

Added a practical first-run checklist for T3 Code desktop, Codex CLI, GitHub authentication and Android remote access through T3 Connect. It uses Supervised permissions and device approval by default. This is external developer tooling, not a game runtime dependency.

- [First-run checklist](Design/T3CodeFirstRun_v2.9.13_RU.md)
- [Agent workflow and security](Design/T3CodeWorkflow_v2.9.12_RU.md)
- [T3 Code upstream](https://github.com/4biddencode/t3code)

**Status:** documentation only. The user's PC, Codex login, GitHub connection and Android pairing have not been tested.

---

## T3 Code — agent workflow (v2.9.12)

T3 Code is documented as an optional external control plane for local coding agents. It is not a Godot runtime dependency and its source is not vendored into this game repository. See [Design/T3CodeWorkflow_v2.9.12_RU.md](Design/T3CodeWorkflow_v2.9.12_RU.md) for setup, isolated worktrees, security rules and verification criteria.

Upstream: https://github.com/4biddencode/t3code

**Status:** integration documentation committed; local installation, provider sign-in, agent execution and Godot 4.8 import/build have not been verified.

---

## 3D toolchain update — 1 January 2027

**NPC / reconstruction / generation toolchain added to the Godot 4.8 project branch.**
- Blender: added a basic humanoid armature + automatic-weight helper for fictional NPC meshes. It is a rig starter; weights and deformation must be reviewed.
- Nerfstudio: added city capture → Nerfacto/Splatfacto reconstruction instructions. Use the result as reference/backdrop; rebuild collision-ready geometry in Blender.
- Microsoft TRELLIS family: added integration notes for TRELLIS, TRELLIS.2 and TRELLIS.3. TRELLIS.3 remains experimental while pretrained checkpoint availability is approval-gated.
- Added a unified Russian pipeline document and a Python syntax CI workflow.

No external model repositories or multi-GB weights were copied into the game repo. No training, asset generation, Blender rig execution or Godot import test is claimed yet.

---

## Текущий статус проекта — 31 декабря 2026

**Основной движок: Godot 4.8-stable (PC / Forward+).** Миграция игры и встроенного редактора карты уже объединена в PR #10. Unreal-материалы из старых этапов — историческая справка, они не считаются перенесёнными в Godot.

Текущая ветка разработки: [PR #9 — Godot, C++ Simulation Core и GPU](https://github.com/Naruto334692/Fans-Spider-man1994/pull/9), остаётся черновиком до проверки расширения на платформах и реального GPU.

Последние этапы:
- v2.9.8 — переносимое C++17 Simulation Core и compute shader исходники; C++ Configure/Build/CTest проходят в GitHub Actions. Полная GPU-симуляция и бенчмарки не подтверждены.
- v2.9.9 — первый Godot GDExtension bridge и Windows/Linux CI-сборка; сборочные задачи запущены, готовые бинарные библиотеки и загрузка в Godot пока не подтверждены.
- v2.9.10 — конвейер Tencent Hunyuan3D → Blender → GLB для Godot, набор промптов городских ассетов и Blender script syntax CI. Реальные задания Tencent и Blender GPU/render тесты не выполнены без доступа к аккаунту и целевому оборудованию.

Документация производственного конвейера: `ArtPipeline/TencentHunyuan3D/README_RU.md`.

---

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


## v2.9.15 — Crayon Humans NPC pipeline

Добавлена инструкция по использованию внешнего Crayon Humans для создания человекоподобных NPC и экспорта GLB/LOD в Blender и Godot 4.8. Описаны проверка гуманоидного скелета, skin weights, 52 лицевых shape keys, анимаций, одежды, LOD и лицензий CC BY 4.0. Внешний инструмент остаётся отдельным upstream-проектом; его исходники и игровые NPC-модели в этот коммит не включены. См. `ArtPipeline/CrayonHumans/README_RU.md`.


## v2.9.16 — Crayon Humans GLB preflight

Добавлены read-only валидатор экспортированных GLB, шесть unit-тестов и GitHub Actions workflow. Валидатор проверяет контейнер glTF 2.0, целостность ссылок на buffers/accessors/meshes/skins/animations, наличие скелета и 52 лицевых morph targets по запрошенным флагам, а также порядок LOD по приблизительному количеству треугольников. Обновлена русская инструкция по реальному пути Godot add-on, In place/root motion и проверке `crayon-rig.mjs check`.

- Инструкция: `ArtPipeline/CrayonHumans/README_RU.md`
- Валидатор: `ArtPipeline/CrayonHumans/validate_crayon_glb.py`
- Тесты: `ArtPipeline/CrayonHumans/tests/test_validate_crayon_glb.py`
- CI: `.github/workflows/crayon-glb-preflight.yml`

Это preflight, а не замена Blender review/Godot import test. Проверка на реальных Crayon-экспортах и Godot 4.8 ещё не выполнена.


## v2.9.17 — Civilian NPC runtime prototype

Added a Godot 4.8 civilian pedestrian profile and runtime controller with waypoint patrol, smoothed walk/run movement, turn response, side-collision reaction hooks, imported Crayon scene support and distance-based switching across four separately exported LOD scenes. Added an isolated greybox preview scene and a Godot headless CI workflow with profile validation tests. The placeholder is not a final character model; real Crayon GLBs, animation names, deformation, navmesh and crowd avoidance still require in-engine validation. See `Design/CivilianNpcRuntime_v2.9.17_RU.md`.


## v2.9.18 — Unity agent tools, GameDev Skills and Yarn Spinner

- Added `AGENTS.md` with engine lock and GameDev router instructions for Godot 4.8.
- Added a pinned Yarn Spinner for Godot (GDScript) installer and a Russian civilian first-meeting conversation with a separate preview scene.
- Connected Yarn's `gesture` command to the civilian NPC controller; an imported model may provide a `Wave` clip, otherwise the greybox uses a procedural arm wave.
- Added a third-party attribution register.
- Unity Agent Plugin is documented as an optional Unity 6 agent tool only; it is not a Godot runtime dependency.
- Yarn NPC runtime gesture is covered by a separate Godot SceneTree integration test; GitHub Actions run 53312312139 passed 12/12 resource/bytecode checks and 3/3 runtime gesture checks on Godot 4.8. Local Windows add-on installation still requires the documented .NET 10 / C++ toolchain.
- GitHub Actions temporarily builds the pinned Yarn NativeAOT compiler outside the project and then runs Godot headless import and scene/dialogue tests. The Windows setup script requires .NET 10 and Visual Studio C++ Build Tools. Upstream add-on source is not vendored in this game repository.

See `Design/AgentToolchain_Unity_GamedevSkills_YarnSpinner_v2.9.18_RU.md`.
