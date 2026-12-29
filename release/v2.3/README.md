# Web City Chronicles v2.3 — Enemy Combat AI

Release metadata for the cumulative v2.2 + v2.3 source-overlay package.

The verified `WebCityChronicles_v2.3_enemy_combat_ai.zip` and `WebCityChronicles_v2.3_enemy_combat_ai.tar.xz` archives are provided with the v2.3 delivery. Verify them against `SHA256SUMS`.

After extracting the TAR.XZ at the compatible repository/project source root, run:

```bash
python Scripts/apply_v22_reactions.py
python Scripts/validate_v22_reactions.py
python Scripts/apply_v23_enemy_ai.py
python Scripts/validate_v23_enemy_ai.py
python Scripts/test_v23_patcher.py
cmake -S PrototypeModules/EnemyCombatAIPolicy -B build-enemy-ai -DCMAKE_BUILD_TYPE=Release
cmake --build build-enemy-ai --parallel
ctest --test-dir build-enemy-ai --output-on-failure
```

UEnemyCombatAIComponent is polled by a Behavior Tree Service or StateTree task. Blueprint/AI Controller owns movement, montage playback, stamina and attack execution. This is not a standalone Unreal project or packaged game. UHT/UBT, Blueprint compile, BT/StateTree runtime, Editor/PIE and EXE build are not verified.

This GitHub directory stores release metadata and test results, not a GitHub-hosted binary attachment.
