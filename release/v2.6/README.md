# Web City Chronicles v2.6 — advanced rendering, particles and terrain

Incremental patch over v2.5/main.

- 25 budget profiles in WorldSimulationPolicy.
- CPU reference algorithms: Bridson Poisson-disk sampling, droplet-based hydraulic erosion and 2D MLS-MPM.
- Blueprint-facing UWorldSimulationQualitySubsystem and UTerrainGenerationSubsystem.
- Russian technical contract: Design/WorldVisualsPhysicsAndTerrain_v2.6_RU.md.
- Run portable tests with ./run_tests_v2.6.sh.

Not a standalone Unreal project or EXE. The repository snapshot does not contain .uproject, Target.cs or Build.cs, and no final material/Chaos/Groom/Niagara assets are included.
