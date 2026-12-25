# Verification — Web City Chronicles v1.7

## Portable C++17 runtime

| Check | Result |
|---|---|
| CMake Release configure/build | PASS |
| `-Wall -Wextra -Wpedantic -Werror` | PASS |
| `-fno-exceptions` Release build and tests | PASS (2/2) |
| CTest policy + runtime | 2/2 PASS |
| AddressSanitizer + UndefinedBehaviorSanitizer build | PASS |
| CTest under ASan/UBSan | 2/2 PASS |
| Static portable/Unreal source byte parity | PASS |
| Blueprint API, generated-header order, source delimiter checks | PASS |
| Python validator syntax | PASS |

## Test coverage

- No event re-emission for identical incident snapshots.
- Police phase and complete police response (unit count/containment flag) are detected separately.
- All state-change outputs fire when their states change.
- A new mission resets the state cache and re-emits initial state.
- Rescue and collateral events are deduplicated by stable IDs; zero IDs are rejected.
- Mission completion freezes score/branch; late events are rejected.
- Repeated completion returns the same result.
- Existing v1.6 police, traffic, civilian and mission-score tests remain passing.

## Not run

UnrealBuildTool, UnrealHeaderTool, Editor/PIE, Blueprint compilation, Unreal Automation Tests and packaged Windows build. The current repository snapshot lacks `.uproject`, Target.cs and Build.cs. Static validation does not prove Unreal compilation or runtime behavior.
