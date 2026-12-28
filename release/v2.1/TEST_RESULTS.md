# v2.1 verification results

- CMake Release configure: PASS.
- GNU C++17 build with -Wall -Wextra -Wpedantic -Werror: PASS.
- -fno-exceptions compile flag: enabled.
- CTest: 1/1 PASS.
- AddressSanitizer + UndefinedBehaviorSanitizer build and CTest: 1/1 PASS.
- Python py_compile for apply/validator/reassembly scripts: PASS.
- Adapter patch applied successfully to a v2.0-compatible fixture with exact source anchors.
- Static adapter validator after patch application: PASS.
- Unreal UHT/UBT, UE Editor/PIE, Blueprint graph compilation, Montage playback, enemy health integration, multiplayer RPC/replication and Windows packaging: NOT RUN (Unreal 5.3 toolchain/project scaffolding unavailable).
