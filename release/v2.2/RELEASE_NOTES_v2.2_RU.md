# Web City Chronicles v2.2 — реакции противников

- Добавлена переносимая C++17 политика Flinch, HeavyStagger, AirLaunch, WebBind и Knockdown.
- Реакция вычисляется после положительного ApplyDamage и учитывает тип удара, положение цели в воздухе и Actor Tag `Boss`.
- Добавлены ограниченные параметры оглушения/отбрасывания и Blueprint-событие `OnHeroEnemyReactionRequested`.
- `UHeroCombatAnimationComponent` получил отдельные слоты Montage и флаг прерывания текущей анимации.
- Сила отбрасывания передаётся Blueprint; универсальный физический импульс в C++ не применяется.
- Portable C++17 Release, strict warnings, `-fno-exceptions`, CTest, ASan/UBSan и patcher fixture/static validator: PASS. Unreal runtime: NOT RUN.
