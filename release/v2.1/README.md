# Web City Chronicles v2.1 — Aerial Combo

Incremental patch for the v2.0 main branch. The archive is stored here as `WebCityChronicles_v2.1_aerial_combo.tar.xz`.

After extracting it into the repository root, run:

```bash
python Scripts/apply_v21_aerial_combo.py
python Scripts/validate_v21_aerial_combo.py
cmake -S PrototypeModules/AerialComboPolicy -B build-aerial -DCMAKE_BUILD_TYPE=Release
cmake --build build-aerial --parallel
ctest --test-dir build-aerial --output-on-failure
```

It is an incremental source overlay, not a standalone Unreal project. Unreal 5.3 UHT/UBT, Editor/PIE, Blueprint graph compilation, Montage playback, multiplayer replication and Windows packaging are not verified.
