# Web City Chronicles v2.0 — incremental combat hit-window patch

This patch is based on the repository's current main source state, including v1.10 City Agent Routing. It updates the existing `UHeroCombatComponent` and adds `UHeroCombatHitWindowNotifyState` plus the portable `CombatHitPolicy` module.

The ZIP and TAR.XZ are incremental source overlays, not standalone Unreal project archives. Apply them over a checkout of the current main branch.

The TAR.XZ is mirrored in this folder as numbered Base64 chunks. From repository root, run `python Scripts/reassemble_v20_patch.py` to reconstruct it and verify SHA-256, archive integrity and required files.

See `RELEASE_NOTES_v2.0_RU.md`, `TEST_RESULTS.md`, and `Design/CombatHitWindows_v2.0_RU.md`.

UnrealBuildTool, UnrealHeaderTool, Editor/PIE, Blueprint compilation and packaged Windows output have not been verified. The current repository snapshot lacks `.uproject`, Target.cs and Build.cs scaffolding.
