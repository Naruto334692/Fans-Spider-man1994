# Web City Chronicles v2.2 — реакции противников

Политика EnemyReactionPolicy выбирает одну из реакций по подтверждённому урону, классу атаки, положению цели в воздухе и Actor Tag Boss. Неизвестный тип и недопустимый урон отклоняются. Knockdown не назначается боссам.

| Атака | Реакция | Stun | Knockback | Priority |
|---|---|---:|---:|---:|
| Light | Flinch | 0.06 s | 160 | 1 |
| Heavy | HeavyStagger | 0.32 s | 480 | 4 |
| Heavy vs boss | HeavyStagger | 0.18 s | 280 | 4 |
| Heavy vs airborne | AirLaunch | 0.30 s | 440 | 5 |
| Heavy >= 65 damage vs grounded non-boss | Knockdown | 0.82 s | 640 | 6 |
| Aerial | AirLaunch | 0.38 s | 560 | 5 |
| Aerial vs boss | AirLaunch | 0.18 s | 260 | 5 |
| Web | WebBind | 0.90 s | 0 | 5 |

Значения — прототипные параметры настройки. C++ адаптер передаёт KnockbackStrength в OnHeroEnemyReactionRequested, но не вызывает LaunchCharacter и не прикладывает общий импульс. Blueprint противника должен вычислить направление, проверить AI/root motion/arena bounds и затем решить, допустимо ли отбрасывание.

Назначить в UHeroCombatAnimationComponent: HitReact, HeavyStagger, AirLaunch, WebBind, Knockdown Montage. Параметр bInterruptAnimation принудительно останавливает предыдущий Montage для тяжёлых реакций; короткий Flinch не прерывает его. Для босса добавить Actor Tag Boss.

Установка и команды CMake приведены в release/v2.2/README.md. UE 5.3 UHT/UBT, Blueprint compile, PIE, Montage assets, AI movement, RPC/replication и Windows package здесь не запускались.