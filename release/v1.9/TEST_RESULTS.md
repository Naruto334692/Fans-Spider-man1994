# Web City Chronicles v1.9 — test results

## Passed in preparation environment
- CombatPresentationPolicy CMake Release configure/build, C++17: PASS.
- Strict warnings -Wall -Wextra -Wpedantic -Werror: PASS.
- GNU/Clang -fno-exceptions build: PASS.
- CTest: 1/1 PASS; covers event mapping, hero/target routing, HUD cue flag, priority and invalid combo-step rejection/output reset.
- AddressSanitizer + UndefinedBehaviorSanitizer build and CTest: PASS.
- Static checks: portable/runtime policy byte parity; Hero target-hit delegate; Blueprint cue enum; handler binding/unbinding; montage routing symbols; generated-header order and brace sanity: PASS.

## Not run
- UnrealHeaderTool / UnrealBuildTool compilation.
- UE 5.3 Editor/PIE and Blueprint compilation.
- Actual Animation Montage playback, Skeleton compatibility, slot/group/root-motion validation.
- Packaged Windows executable.

Reason: this repository snapshot lacks the complete .uproject, Target.cs and Build.cs scaffolding, and no animation assets are available. Static checks and portable tests do not prove UE runtime playback.
