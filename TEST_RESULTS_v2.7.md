# v2.7 test record

## Intended automated checks
- WorldSimulationPolicy: 8 CTest groups, including the 55-feature catalog, budget caps, priority, distance/visibility, cadence and invalid input.
- WorldEffectsAlgorithms: Gerstner wave displacement, Voronoi nearest-site assignment, deterministic empty-site behavior and wind-field base velocity.
- Static validator: 55 core enum values, 55 cost entries, 55 Blueprint enum entries, 55 actor input mappings, generated header ordering and source mirror byte parity.

## Not yet claimed
No UnrealHeaderTool/UnrealBuildTool, Editor/PIE, Chaos, Niagara, Animation Blueprint, material/shader, GPU profiling or packaged Windows build has been executed. CI status is recorded separately after the workflow completes.
