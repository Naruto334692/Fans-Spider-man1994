# Релизные заметки v2.5

- Добавлен C++17 WorldSimulationPolicy для 16 групп визуальных и вторичных физических эффектов.
- Добавлена Blueprint-facing UWorldSimulationQualitySubsystem для пакетного планирования.
- Добавлены tiers Off/Low/Medium/High/Ultra, оценка стоимости, лимит активных функций и update cadence по дистанции/движению.
- Приоритеты: gameplay-critical, видимость, размер на экране, важность, класс актора, расстояние и стабильный ID.
- Добавлены fallback качества, fail-closed проверка некорректных входов и cadence render-pass для SSR/interior mapping/materials.
- Основная игровая коллизия/rigid-body физика отделена от бюджета дополнительных эффектов.
- GCC 14 Release, Clang 17 Release, CTest, ASan/UBSan, static parity/API tests: PASS.
- Unreal UHT/UBT/PIE, GPU и Windows packaging не запускались: нет .uproject/Target.cs/Build.cs и контентных ассетов.
