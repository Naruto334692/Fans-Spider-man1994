# Web City Chronicles v2.3 — Enemy Combat AI

Cumulative incremental overlay containing the v2.2 enemy reaction patch and the v2.3 enemy AI policy/component.

First reconstruct the archive from the Base64 parts in this folder:

```bash
python Scripts/reassemble_v23_patch.py
```

The script verifies the expected SHA-256, XZ stream and safe TAR paths. It writes `release/v2.3/WebCityChronicles_v2.3_enemy_combat_ai.tar.xz`.

Extract the archive at the compatible repository/project source root. Then run:

```bash
python Scripts/apply_v23_enemy_ai.py
python Scripts/validate_v23_enemy_ai.py
python Scripts/test_v23_patcher.py
cmake -S PrototypeModules/EnemyCombatAIPolicy -B build-enemy-ai -DCMAKE_BUILD_TYPE=Release
cmake --build build-enemy-ai --parallel
ctest --test-dir build-enemy-ai --output-on-failure
```

UEnemyCombatAIComponent is polled by a Behavior Tree Service or StateTree task. Blueprint/AI Controller owns movement, montage playback, stamina and attack execution. This is not a standalone Unreal project or packaged game. UHT/UBT, Blueprint compile, BT/StateTree runtime, Editor/PIE and EXE build are not verified.
