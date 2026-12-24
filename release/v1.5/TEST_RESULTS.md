# Web City Chronicles v1.5 — verification

## Passed in this environment
- CMake configure/build for portable HeroCombatPolicy: PASS.
- CTest: 1/1 PASS.
- Strict C++17 compile with `-Wall -Wextra -Wpedantic -Werror`: PASS.
- Regression checks: combo start/continue/finisher; next hit after finisher starts a fresh chain; expired combo reset; counter boundary; snare expiry/attack lockout; stun/takedown threshold; invalid configuration rejection.
- AddressSanitizer + UndefinedBehaviorSanitizer: CTest 1/1 PASS.
- Static adapter validator: PASS (portable/runtime source parity, Blueprint API presence, delegate wiring, generated-header include order, delimiter sanity).

## Not run / not verified
- UnrealBuildTool / UnrealHeaderTool build.
- Unreal Engine 5.3 Editor, Blueprint compile, PIE and animation/damage integration.
- Unreal Automation Tests or packaged Windows executable.

The Unreal adapter source is added, but real UE compilation and editor wiring must still be validated in an installed UE 5.3 environment. The standalone CTest result is not an Unreal build result.
