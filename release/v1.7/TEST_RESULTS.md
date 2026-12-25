# Verification — v1.7

| Check | Result |
|---|---|
| CMake Release + strict warning build | PASS |
| C++17 build with -fno-exceptions | PASS |
| CTest policy + runtime | 2/2 PASS |
| ASan/UBSan | 2/2 PASS |
| Source mirror parity and Blueprint adapter static checks | PASS |

Covered: change-only notifications, police response deltas, mission reset, event-ID deduplication, one-time mission finalization, late-event rejection, and legacy v1.6 policy behavior.

Not run: UnrealBuildTool/UnrealHeaderTool, UE Editor, PIE, Blueprint compilation, Unreal Automation Tests or packaged Windows build. The repo snapshot does not contain .uproject, Target.cs or Build.cs.
