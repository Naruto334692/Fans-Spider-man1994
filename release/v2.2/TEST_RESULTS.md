# v2.2 verification results

- GNU C++ 14.2 C++17 Release configure/build: PASS.
- `-Wall -Wextra -Wpedantic -Werror`: PASS.
- `-fno-exceptions` enabled and confirmed in both compile flag files.
- CTest: 1/1 PASS.
- ASan + UBSan build and CTest: 1/1 PASS.
- Python `py_compile`: PASS.
- Patcher fixture and static adapter validator: PASS; duplicate application refused.
- Unreal 5.3 UHT/UBT, Blueprint compilation, PIE, Montage playback, enemy movement, replication/RPC and Windows packaging: NOT RUN.
