# WEB CITY CHRONICLES — agent instructions

## Project identity and engine lock
- This repository is the PC game WEB CITY CHRONICLES.
- Runtime and map editor target **Godot 4.8-stable**. Do not create or migrate runtime gameplay to Unity or Unreal unless the user explicitly changes the engine decision.
- Check `project.godot` and `godot/ENGINE_VERSION.md` before choosing APIs.
- For every game-development task, load the `router` skill first and follow the Godot skill it selects. The recommended skill source is `gamedev-skills/awesome-gamedev-agent-skills`.
- Preserve existing project work and test scope. Prefer focused changes to the affected Godot scenes, scripts and resources.

## Tool boundaries
- **Unity Agent Plugin** is an optional agent plugin for separate Unity 6 projects. It is not a Godot plugin, not a runtime package, and must not be applied to this repository's Godot scripts.
- Unity's NavMeshAgent, Animator, GameObject and ScriptableObject APIs are not interchangeable with Godot's NavigationAgent3D, AnimationPlayer/AnimationTree, Node3D and Resource APIs.
- Crayon Humans is an external authoring tool. Import exported GLB/LOD assets only after licence, rig, scale, animation and deformation checks.
- Yarn Spinner is the selected branching dialogue workflow. Use the official Godot GDScript add-on, not its Unity package.

## NPC conventions
- The current civilian prototype uses `CharacterBody3D`, `CivilianNpcProfile`, `NavigationAgent3D`, and `AnimationPlayer`.
- Export Crayon locomotion **In place** while the Godot controller owns movement.
- Treat direct waypoint movement as preview-only. Production city movement uses a baked NavigationRegion3D and validated paths.
- No production NPC model is present until real Crayon GLB assets are checked into the approved asset workflow.

## Verification and safety
- Run Godot headless import before scene/script tests.
- Add a regression test for each new validation rule or NPC behaviour.
- Godot may exit with code 0 despite runtime script errors; inspect logs for `SCRIPT ERROR` and `ERROR:`.
- Never claim a model was generated, a scene was visually inspected, a Windows build was packaged, or a ZIP was created unless that operation actually completed.
- Use Supervised permissions for agent-driven file or shell changes. Never commit tokens, passwords, API keys or personal data.
