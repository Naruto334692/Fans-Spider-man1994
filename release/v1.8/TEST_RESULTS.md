# Web City Chronicles v1.8 — test results

## Passed
- CMake Release configure/build with C++17.
- Strict compiler flags -Wall -Wextra -Wpedantic -Werror.
- Exception-free Release build and tests with -fno-exceptions.
- CTest: 1/1 PASS.
- AddressSanitizer + UndefinedBehaviorSanitizer build and CTest: 1/1 PASS.
- Regression coverage: combo start/continue/finisher/restart, expired combo, one-use counter window and expiry, snare expiry/attack lockout, minimum stun threshold, duplicate takedown rejection, lock expiry, one takedown per stun episode, re-arming after fresh stun, invalid configuration fail-closed behavior.
- Static validation: portable/runtime source parity, Blueprint API/delegate presence, generated-header include order and source delimiter sanity.

## Not run
- UnrealBuildTool / UnrealHeaderTool compilation.
- Unreal Engine 5.3 Editor/PIE and Blueprint compile.
- Animation Montage, damage, input or Enemy AI integration tests.
- Packaged Windows executable.

The current repository snapshot has no root .uproject, Target.cs or Build.cs, so a complete UE project build is not possible from this branch snapshot.
