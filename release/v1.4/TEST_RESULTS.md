# Verification — Web City Chronicles v1.4

## Passed
- CMake configure/build with C++17: PASS.
- Strict warnings `-Wall -Wextra -Wpedantic -Werror`: PASS.
- CTest: 1/1 PASS.
- AddressSanitizer + UndefinedBehaviorSanitizer: 1/1 PASS.
- Covered: combo start/continue/finisher, timeout reset, counter boundary, web-snare expiry and attack lockout, stun/takedown threshold, invalid configuration rejection.

## Not run / not claimed
- UnrealBuildTool / UnrealHeaderTool build.
- Unreal Editor / PIE integration.
- Unreal Automation Tests.
- Packaged Windows executable.

The new policy remains standalone until an Unreal runtime adapter and gameplay wiring are implemented and tested.
