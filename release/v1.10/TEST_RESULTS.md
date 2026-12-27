# Verification — Web City Chronicles v1.10

Environment: GNU C++ 14.2.0, CMake 3.31, Linux x86_64.

| Check | Result |
|---|---|
| CMake Release configure/build | PASS |
| `-Wall -Wextra -Wpedantic -Werror` | PASS |
| C++17 with `-fno-exceptions` | PASS |
| Existing CityActivityPolicy regression tests | PASS |
| Existing CityActivityRuntime regression tests | PASS |
| New CityAgentPolicy tests | PASS |
| Release CTest | 3/3 PASS |
| ASan + UBSan build | PASS |
| ASan/UBSan CTest | 3/3 PASS |
| Portable/Unreal policy byte parity | PASS |
| Blueprint adapter structure/static checks | PASS |
| Python validator syntax | PASS |

New test coverage: police dispatch, containment, investigation, return and patrol modes; safe-route selection and deterministic tie-breaking; no-safe-route fail-closed behavior; traffic slowdown, emergency yielding, reroute and stop; civilian normal/cautious/shelter/evacuation/shelter-in-place behavior; route safety and capacity filtering; large route-time scoring values; invalid config fail-closed behavior.

Not run: UnrealBuildTool, UnrealHeaderTool, UE Editor/PIE, Blueprint compilation, Unreal Automation Tests or packaged Windows executable. Current repository snapshot does not include `.uproject`, Target.cs or Build.cs. MSVC flags are configured in CMake but no MSVC compiler was available here.
