# Web City Chronicles v2.1 — воздушные комбо

- Добавлена переносимая C++17 политика серии воздушных ударов.
- Счётчик растёт только после положительного ApplyDamage из hit window типа Aerial, когда владелец ACharacter находится в Falling.
- Добавлены BeginAerialCombo, EndAerialCombo, GetAerialComboStep, IsAerialComboActive и OnAerialComboChanged.
- Значения по умолчанию: 4 попадания, 1400 мс тайм-аут, 100 мс минимальный интервал.
- Portable Release, строгие предупреждения, -fno-exceptions, CTest и ASan/UBSan: PASS.
- Unreal 5.3 UHT/UBT, Blueprint compile, PIE, мультиплеер и Windows package: NOT RUN.
