# Web City Chronicles v2.0 — регистрация попаданий и окна урона

## Добавлено
- Переносимый C++17 CombatHitPolicy: окна попаданий, типы атак, коэффициенты урона, ограничение целей и дедупликация попаданий по ID актора.
- UHeroCombatHitWindowNotifyState: открытие/закрытие hit window через AnimNotifyState.
- UHeroCombatComponent: BeginAttackHitWindow, EndAttackHitWindow, TryApplyHitInWindow и TryApplyHitInActiveWindow.
- Применение урона через UGameplayStatics::ApplyDamage только на Authority; успешное попадание запускает существующие события комбо/анимации.
- Ограничения входных значений, максимум 32 цели на окно и один активный window на героя; новое окно закрывает старое.

## Балансные множители
Light 1.00x; Heavy 1.60x; Aerial 1.25x; Web 0.65x. Базовые значения предназначены для дальнейшего тестирования и балансировки.

## Не входит в подтверждённую реализацию
Самостоятельный trace/sweep не выполняется компонентом: его нужно вызывать из Blueprint/AnimBP через TryApplyHitInActiveWindow. Система здоровья противника должна принимать стандартный ApplyDamage. Мультиплеерная репликация и клиентско-серверные RPC не добавлены.

UnrealBuildTool/UnrealHeaderTool, Editor/PIE, Blueprint-компиляция и Windows package не запускались: репозиторий не содержит полного .uproject/Target.cs/Build.cs.
