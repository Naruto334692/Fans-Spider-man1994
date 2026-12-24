# v1.6 verification record

Environment: GNU C++ 14.2.0, CMake on Linux x86_64.

| Check | Result |
|---|---|
| CMake Release configure | PASS |
| C++17 Release build | PASS |
| Strict warnings -Wall -Wextra -Wpedantic -Werror | PASS |
| CTest | 1/1 PASS |
| AddressSanitizer + UndefinedBehaviorSanitizer build | PASS |
| CTest under ASan/UBSan | 1/1 PASS |
| Required source files + C++ delimiter check | PASS |

Coverage: inactive incidents; dispatch delay; police arrival and containment; multi-threat area containment; traffic rerouting, stop and emergency-yield decisions; civilian flee/shelter/cautious/resume decisions; mission score caps and all mission branches; invalid configuration rejection.

Not run: UnrealBuildTool/UnrealHeaderTool, UE 5.3 Editor, PIE, Blueprint compilation, Unreal Automation Tests or packaged Windows build. This is a portable decision core, not a visible Unreal actor integration.
