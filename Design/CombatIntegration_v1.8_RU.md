# Web City Chronicles v1.8 — одноразовые контратаки, добивания и no-exceptions

## Новые правила
- Окно контратаки после успешного уклонения расходуется атомарно: только один вызов consume_counter/TryBeginCounterAttack может его использовать.
- TryBeginCounterAttack(Target) требует действительную цель, расходует окно и отправляет OnCounterAttackStarted(Target, 0.65).
- TryBeginWebTakedown(Target) проверяет минимальный остаток оглушения, блокирует повторный запуск на 1,2 секунды и отправляет OnWebTakedownStarted(Target, 1.2).
- Один добивающий приём разрешён за один цикл оглушения. Новое оглушение после завершения старого открывает новый цикл.
- IsWebTakedownActive(Target) доступен Enemy AI/HUD для синхронизации анимационной фазы.
- Конфигурация политики проверяется без исключений. При некорректных настройках is_valid() возвращает false, а действия безопасно отклоняются.

## Подключение в Blueprint
1. В событии успешного уклонения вызывайте RegisterSuccessfulDodge.
2. Подключите OnCounterWindowOpened к кратковременному индикатору контратаки в HUD.
3. При ответном ударе вызывайте TryBeginCounterAttack(Target). Если вернулось true, запускайте counter Montage и рассчитывайте урон в Blueprint.
4. После попадания паутиной вызывайте ApplyWebSnare(Target) или ApplyStun(Target, DurationSeconds).
5. При попытке добивания вызывайте TryBeginWebTakedown(Target). При true запускайте Montage добивания; IsWebTakedownActive(Target) помогает Enemy AI не прерывать анимационную фазу.
6. По окончании анимации Blueprint отдельно применяет урон, поражение или освобождение. Компонент не наносит урон и не уничтожает актора автоматически.

## Blueprint события
- OnComboChanged — обновление счётчика комбо.
- OnCounterWindowOpened — показать окно контратаки.
- OnCounterAttackStarted — визуально начать контратаку.
- OnWebTakedownStarted — синхронизировать Montage добивания.
- OnWebSnareApplied и OnStunApplied — показать контроль противника.

## Совместимость и ограничения
Portable C++17 policy собирается с -fno-exceptions; в core нет throw/std::exception. Это снижает риск несовместимости в типичной конфигурации Unreal, но не заменяет реальную сборку UHT/UBT. Анимации, ввод, фактический урон и реакции Enemy AI подключаются в Blueprint.
