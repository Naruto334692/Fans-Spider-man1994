# Web City Chronicles v2.3 — боевой AI противников

## Состав

EnemyCombatAIPolicy — переносимая C++17 политика без Unreal-зависимостей. UEnemyCombatAIComponent — Blueprint-facing адаптер с ручным вызовом EvaluateCombatDecision. Компонент не запускает Tick, не двигает актёра и не начинает Montage автоматически.

## Архетипы

- Grunt: атакует на ближней дистанции, блокирует лёгкие удары, уклоняется от тяжёлых, воздушных и паутинных угроз.
- Ranged: старается держать дистанцию 620–1650 cm; отступает, когда герой подходит слишком близко, и меняет позицию, когда цель слишком далеко.
- Bruiser: имеет более длинный телеграф тяжёлой атаки и может контратаковать атаку героя, если тот находится близко, противник смотрит на него и имеет достаточный запас stamina.
- Boss: три фазы здоровья: выше 66%, от 33% до 66%, и ниже/равно 33%. С каждой фазой сокращаются телеграфы и интервалы атак; начиная со второй фазы босс может контратаковать завершённую атаку героя.

## Выбор решения

Вход: дистанция в сантиметрах, доля HP и stamina в диапазоне 0..1, line of sight, состояние телеграфа/активной атаки героя, тип угрозы, оглушение и его остаток, airborne-флаги и направление взгляда.

Результат: Wait, Recover, Block, Dodge, Counter, Attack, Reposition или Retreat, а также телеграф, cooldown, окно контратаки, расход/восстановление stamina, масштаб движения и признак прерываемости атаки.

При повторном запросе во время defensive cooldown политика возвращает Wait, а не выдаёт блок/уклонение на каждом запросе. Временные отметки должны быть монотонными. Некорректные числа, неизвестные enum и откат времени отклоняются; результат очищается. Вычисление deadline насыщается на максимальном uint64, чтобы не переполняться.

## Подключение в Behavior Tree / StateTree

1. Добавить UEnemyCombatAIComponent на Blueprint-класс противника.
2. В поле Archetype выбрать Grunt, Ranged, Bruiser или Boss.
3. Из BT Service/StateTree evaluator передавать актуальные данные: distance, HP ratio, stamina ratio, LOS, угрозу и stun state.
4. Вызывать EvaluateCombatDecision с разумным интервалом сервиса (например, 0.1–0.2 секунды, не каждый кадр).
5. По результату переключать ветку/StateTree state: блок, dodge, counter, attack, reposition, retreat или recovery.
6. Применять StaminaCost/StaminaRecovery с ограничением ресурса в диапазоне 0..1. Использовать TelegraphSeconds перед атакой, CooldownSeconds для ожидания и CounterWindowSeconds для окна контратаки.
7. Играть соответствующие Montage и запускать реальные действия через AI Controller/Blueprint. Политика сама не вызывает MoveTo, LaunchCharacter, PlayMontage или ApplyDamage.

## Параметры и ограничения

В C++ профили являются базовыми балансными значениями, их можно менять в EnemyCombatAIPolicy.cpp. MovementScale и stamina-поля — подсказки для AI Controller, а не автоматическое изменение CharacterMovement. На Boss phase определяется по переданному HP ratio; передавайте актуальное значение после применения урона.

## Проверки

Переносимая политика проходит CMake Release, -Wall -Wextra -Wpedantic -Werror, -fno-exceptions, CTest и ASan/UBSan. Скрипты проверяют зеркальную копию исходников, наличие API, безопасную повторную установку и отказ от перезаписи отличающихся файлов.

Не выполнены: Unreal 5.3 UHT/UBT, Blueprint compile, BT/StateTree runtime, реальные навигация/анимации/оружие, сеть и Windows package. В репозитории отсутствует полный корневой .uproject, Target.cs и Build.cs scaffold.
