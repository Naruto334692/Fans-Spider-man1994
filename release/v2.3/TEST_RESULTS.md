# v2.3 verification results

- GNU C++ 14.2, C++17 Release configure/build: PASS.
- -Wall -Wextra -Wpedantic -Werror: PASS.
- -fno-exceptions enabled and confirmed in generated compile flags: PASS.
- EnemyCombatAIPolicy CTest: 1/1 PASS.
- AddressSanitizer + UndefinedBehaviorSanitizer build and CTest: 1/1 PASS.
- v2.2 EnemyReactionPolicy Release build and CTest regression: 1/1 PASS.
- Python py_compile: PASS.
- v2.3 adapter static validator: PASS.
- v2.3 patcher fixture: PASS (install, idempotent second install, conflicting mirror refusal, missing-input refusal).
- Portable/runtime source mirror parity: PASS.
- Unreal 5.3 UHT/UBT, Blueprint compile, Behavior Tree/StateTree runtime, PIE, Montage playback, multiplayer RPC/replication and Windows packaging: NOT RUN.
