# WEB CITY CHRONICLES — Godot migration decision and architecture v2.9.3

Status: approved project direction; architecture/design document only. This commit does not contain a runnable Godot project, scenes, imported assets, shaders, or tested gameplay code.

## 1. Engine decision

The entire project moves to Godot 4.x:
- the PC game runtime;
- the in-editor city/map authoring tool;
- gameplay, animation, physics, rendering, UI, and build pipeline.

Unreal Engine 5.3 is no longer the target. Existing portable C++ policy modules and engine-neutral specifications are reference material, not proof of Godot integration. Do not copy Unreal-specific classes, Blueprints, Chaos, Niagara, or material graphs as if they were portable.

Pin one exact Godot 4.x release and renderer in the repository before implementation. Initial renderer evaluation: Forward+ for desktop visual quality; retain a Compatibility profile only if the minimum PC requires it. Record the chosen version in project.godot and CI once a real project exists.

## 2. Proposed repository layout

    project.godot
    addons/city_map_editor/
      plugin.cfg
      plugin.gd
      docks/
      inspectors/
      tools/
      validators/
    scenes/
      world/
      city/
      buildings/
      roads/
      props/
      characters/
      vehicles/
      ui/
    scripts/
      world/
      city/
      gameplay/
      ai/
      physics/
      rendering/
      editor_data/
    resources/
      city/
      buildings/
      roads/
      weather/
      time_of_day/
      gameplay/
    assets/
      meshes/
      materials/
      textures/
      animations/
      audio/
    tests/
      unit/
      integration/
      map_fixtures/
    docs/

This is the target layout, not a claim that these files already exist.

## 3. Godot map editor

Implement the map editor as a Godot EditorPlugin with @tool scripts, a dock and viewport tools, not as a separate game executable in the first iteration.

Editor capabilities:
- create/select/move/rotate/duplicate/delete objects with snapping;
- draw road and sidewalk splines and set width, lane count, surface and height profile;
- draw building footprints and set 2/3/5/11 floors, floor height, entrances, facade module and material variants;
- place trees, lamps, poles, signs, bus stops and courtyard props;
- sculpt terrain height/roughness and paint slope/surface masks;
- set time-of-day and weather preview profiles;
- show counts for buildings, roads, total road length in km, props, foliage and NPC spawn markers;
- validate missing resources, duplicate IDs, invalid transforms, spline self-intersections and out-of-bounds placements;
- save/load a versioned CityMap Resource.

Editor data must be separated from runtime nodes. A map resource stores stable IDs and authoring parameters; an importer/builder converts it into PackedScenes, MultiMeshInstance3D batches, collision shapes and navigation data. Never make the saved map depend on transient editor node paths.

## 4. Portable map data

Use versioned Godot Resources (.tres/.res) as the native authoring format. Add JSON import/export for interchange and automated fixtures. Use glTF 2.0 for mesh asset interchange where appropriate.

All transforms use metres, with a documented origin and axis convention. Every object has a stable UUID, type, resource reference, transform, sector ID, collision category and LOD policy. Roads use spline control points and lane metadata. Buildings use footprints, floor count, floor height, module IDs and entry points. Terrain stores height data and masks separately from metadata.

The 135 × 135 m prototype district remains the first acceptance map: one street, an intersection, a turn into a courtyard, modular buildings, sidewalks, street furniture, vegetation and a countryside edge.

## 5. Runtime scene architecture

Proposed runtime root:
- WorldRoot: world streaming and global services;
- CityDistrict: generated district sectors;
- EnvironmentController: sun, sky, fog, clouds and weather;
- TrafficController and PedestrianController: spawn budgets and distance tiers;
- WantedSystem: threat level and response state;
- PlayerCharacter: movement, traversal, combat and camera;
- MissionDirector and RPGProgression: missions, XP, levels, stats and skills;
- UI root: HUD, map, inventory, pause and editor diagnostics when enabled.

Use signals and typed Resources for subsystem boundaries. Avoid a single monolithic world script. Keep deterministic policy/math functions independent from scene nodes so they can be unit-tested.

## 6. Rendering and performance plan

Godot equivalents must be implemented and profiled individually; feature names in the earlier specification are requirements, not proof that the selected renderer provides an identical Unreal feature.

Evaluation order:
1. PBR materials, normal/roughness/AO maps, image-based lighting, soft shadows, tone mapping and color grading.
2. Facade interior-mapping shader, emissive windows and snow response.
3. LOD/visibility ranges, MultiMesh foliage and compatible facade batching.
4. Screen-space/planar reflection alternatives, Fresnel water and refraction.
5. Volumetric fog, clouds, atmospheric scattering, bloom and GPU particles.
6. Advanced raymarching, subsurface effects, displacement and custom shadow techniques only after measured need.

Tree triangle targets remain LOD0 10,001; LOD1 1,914; LOD2 452 per tree instance. They are alternative LODs. A distant facade one-mesh/one-draw-call target applies only to compatible batches, not the entire city.

The 12-light figure is a design budget to profile, not a promise that 12 shadow-casting lights are free. Prefer baked/static lighting or clustered/limited dynamic lights where appropriate. Track draw calls, visible instances, triangles, CPU/GPU frame time, physics time and memory.

## 7. Physics and simulation

Start with Godot's built-in physics bodies, character controller, ray/shape queries and vehicle prototype. Add custom modules only when built-in capabilities fail a measured requirement.

Separate systems:
- character/action and ball physics;
- projectile and impact response;
- radial explosion falloff;
- vehicle suspension and road roughness response;
- ragdoll;
- cloth/Verlet;
- soft-body or MPM experiments;
- Voronoi destruction;
- snow deformation/accumulation, wind and blizzard;
- terrain erosion and Poisson-disk placement.

The 135 × 135 m active simulation zone remains the target. Outside it, reduce update rates and use simplified representations. Do not enable every expensive simulation simultaneously.

## 8. Gameplay migration

Port behavior as tested rules, not line-by-line engine code:
- player movement/traversal and combat state machines;
- enemy squad tactics, attack windows, aerial combo and boss phases;
- civilian/traffic/pedestrian behavior tiers;
- wanted heat and response policy;
- RPG XP, levels, attributes, skills and damage formulas;
- save/load schema and mission state.

Keep existing portable policy modules as reference specifications. Reimplement adapters in GDScript or a Godot-compatible native extension only after deciding whether a native extension is justified.

## 9. Milestones and acceptance

A. Godot project skeleton: opens in the pinned editor; CI headless import succeeds.
B. Map data model and validator: round-trip save/load; reject duplicate IDs and invalid references.
C. Editor MVP: draw one road, place one 2-floor and one 11-floor building, save and reopen the district.
D. Runtime builder: generate the 135 × 135 m block from the saved map with correct units and stable IDs.
E. Player and traversal: controllable character, camera, collision and save/load smoke tests.
F. City simulation: one traffic loop, pedestrian route, wanted-state transition and performance counters.
G. Visual/physics passes: add features in measured order, with quality presets and regression tests.

Do not mark a milestone complete until the relevant Godot editor/headless test actually passes. A design document or CI workflow alone is not a playable build.

## 10. Superseding note

This decision supersedes the engine-uncertain statements in Design/CityWorldSpec_v2.9.1_RU.md and the proposed engine-neutral exchange-only approach in Design/MapExchangeContract_v2.9.2_RU.md. Keep both documents as historical requirements/reference; use this Godot decision as the implementation direction.
