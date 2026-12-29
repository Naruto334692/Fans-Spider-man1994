# Web City Chronicles v2.4

- Добавлена переносимая C++17 политика координации группы противников `EnemySquadPolicy`.
- Добавлен лимит новых одновременных атак, очередь атакующих и bounded retry delay.
- Уже начатые атаки сохраняются и не запускаются повторно; оглушение/смерть прерывают участие.
- Добавлены роли Flank и RangedSupport, восстановление, отступление и перестроение.
- Новые атаки приоритизируются по фазовому телеграфу босса, угрозе, дистанции и стабильному ID.
- Добавлен Blueprint-facing `UEnemySquadTacticsSubsystem`.
- Добавлены CMake/CTest, строгие предупреждения, `-fno-exceptions` и статическая проверка source parity.
- Release и ASan/UBSan CTest: 1/1 PASS.

Unreal UHT/UBT/PIE, Blueprint compilation и Windows packaging не запускались: доступный снимок репозитория не содержит `.uproject`, Target.cs и Build.cs.
