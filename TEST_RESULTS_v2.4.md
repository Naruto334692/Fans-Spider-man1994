# Verification — Web City Chronicles v2.4

Environment: GNU C++ 14.2.0, CMake, Linux x86_64.

| Check | Result |
|---|---|
| CMake Release configure/build | PASS |
| C++17, `-Wall -Wextra -Wpedantic -Werror` | PASS |
| `-fno-exceptions` | PASS |
| CTest | 1/1 PASS |
| AddressSanitizer + UndefinedBehaviorSanitizer build | PASS |
| ASan/UBSan CTest | 1/1 PASS |
| Portable/Unreal policy header/source byte parity | PASS |
| Static Blueprint API/generated-header/source checks | PASS |
| Python validator `py_compile` | PASS |

## Scenarios covered

- Two-slot attack budget and queued attackers.
- Boss phase telegraph priority and deterministic priority/distance/ID tie-breaking.
- Preservation of committed attacks without re-triggering; a committed attack survives temporary LOS/cooldown changes but is interrupted by stun.
- Flanker assignment with a prevalidated route.
- Ranged support range checks and clear-shot gating.
- Low-health retreat, stun/cooldown recovery, no-LOS repositioning, dead/zero/duplicate ID rejection.
- Invalid configuration fail-closed behavior.

## Not run

UnrealBuildTool, UnrealHeaderTool, Unreal Editor/PIE, Blueprint compile, BT/StateTree runtime, animation playback, damage execution or packaged Windows build. The current repository snapshot has no root `.uproject`, Target.cs or Build.cs. MSVC flags are configured in CMake but were not executed here.
