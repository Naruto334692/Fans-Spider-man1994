# Web City Chronicles v2.0 — verification results

## Passed
- CMake Release configure/build, GNU C++ 14.2, C++17.
- Strict warnings: -Wall -Wextra -Wpedantic -Werror.
- No-exceptions build: -fno-exceptions.
- CTest: 1/1 PASS.
- AddressSanitizer + UndefinedBehaviorSanitizer build and CTest: 1/1 PASS.
- Static validator: portable/runtime byte parity; hit window API; authority gate; ApplyDamage wiring; AnimNotifyState begin/end lifecycle; generated include order and source delimiter checks.

## Portable tests cover
- Light/heavy/aerial/web damage multipliers.
- Only one registration of a target per hit window.
- Max-target cap enforcement.
- Invalid target/window rejection and closed-window rejection.
- Reinitialization clears prior target registrations.
- Invalid IDs, zero/negative/infinite damage inputs, invalid multipliers and zero target cap.

## Not run / not claimed
- UnrealHeaderTool / UnrealBuildTool.
- Unreal Engine 5.3 Editor, Blueprint compile, PIE or real AnimNotifyState playback.
- Actual enemy health component / TakeDamage integration in the game.
- Montage interruption behavior of NotifyEnd.
- Multiplayer server RPC/replication.
- Packaged Windows executable.

Static checks and portable tests do not establish that the Unreal source compiles or that animation windows play correctly in the editor.
