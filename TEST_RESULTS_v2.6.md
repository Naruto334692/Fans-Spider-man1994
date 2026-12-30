# v2.6 verification record

## GNU C++ 14.2
- WorldSimulationPolicy Release, strict warnings, `-fno-exceptions`: PASS.
- WorldSimulationPolicy CTest: 1/1 PASS (7 test groups).
- TerrainAlgorithms Release, strict warnings, `-fno-exceptions`: PASS.
- TerrainAlgorithms CTest: 1/1 PASS (6 test groups).

## Clang 17
- WorldSimulationPolicy Release, strict warnings, `-fno-exceptions`: PASS; CTest 1/1 PASS.
- TerrainAlgorithms Release, strict warnings, `-fno-exceptions`: PASS; CTest 1/1 PASS.

## AddressSanitizer + UndefinedBehaviorSanitizer
- WorldSimulationPolicy Debug, ASan/UBSan + leak detection: PASS; CTest 1/1 PASS.
- TerrainAlgorithms Debug, ASan/UBSan + leak detection: PASS; CTest 1/1 PASS.

## Static integration checks
- Portable core source mirrors equal Unreal Private copies byte-for-byte: PASS.
- 25 feature names/mappings and new Blueprint APIs found: PASS.
- Generated-header order, braces and strict CMake flags: PASS.
- Python validator `py_compile`: PASS.

## Covered algorithm scenarios
- Poisson Disk: fixed-seed determinism, boundary containment, minimum separation, invalid values and sample cap.
- Hydraulic erosion: fixed-seed determinism, heightmap modification, finite/non-negative results, erosion/deposition and invalid map/config rejection.
- 2D MLS-MPM: gravity response, deterministic update, finite deformation and invalid bounds/parameter rejection.
- World scheduler: all 25 feature profiles, renderer/job cadence, quality/cost/active caps, critical priority, visibility/distance degradation, simulation cadence, duplicates and invalid budget fail-closed.

## GitHub Actions
- Push run #12 (run ID 52817382142), Ubuntu 26.04 / GNU C++ 15.2.0: PASS.
- Pull request run #13 (run ID 52817386554), Ubuntu 26.04 / GNU C++ 15.2.0: PASS.
- Both portable CMake builds: PASS.
- WorldSimulationPolicy CTest: 1/1 PASS.
- TerrainAlgorithms CTest: 1/1 PASS.
- Static Unreal source/adapter validation: PASS.

## Not run
UnrealHeaderTool/UnrealBuildTool, Editor/PIE, Blueprint compilation, rendering validation, SSR/cube-shadow/DOF material passes, Chaos Cloth/rigid-body runtime, Groom, Niagara soft-particle runtime, Animation Blueprint gait blending, Behavior Tree runtime, GPU profiling or packaged Windows build. The current repository snapshot lacks root `.uproject`, Target.cs, Build.cs and corresponding authored UE content assets. The MLS-MPM implementation is a CPU 2D reference step, not a finished 3D production solver.
