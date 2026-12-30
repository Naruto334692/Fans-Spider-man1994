# v2.5 verification record

Environment: GNU C++ 14.2.0, Clang 17, CMake, Linux.

- GCC Release, C++17, -Wall -Wextra -Wpedantic -Werror -fno-exceptions: PASS.
- Clang 17 Release with strict warnings/no-exceptions: PASS.
- CTest WorldSimulationPolicyTests: PASS (1/1; 7 test groups).
- ASan/UBSan Debug with leak detection: PASS (CTest 1/1).
- run_tests.sh clean Release build: PASS.
- Python validator py_compile and static adapter/parity checks: PASS.
- Covered all 16 features, renderer cadence, budget/cost and active-count caps, critical-priority, distance/visibility degradation, moving/stationary cadence, duplicate/invalid input and invalid quality fail-closed.

Not run: UnrealHeaderTool, UnrealBuildTool, Editor/PIE, Chaos/Groom/Niagara/SSR integration, GPU profiling, Windows package. Repository snapshot lacks root .uproject, Target.cs and Build.cs.
