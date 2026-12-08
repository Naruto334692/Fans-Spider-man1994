# WEB CITY CHRONICLES — Unreal Engine 5.3

Неофициальный фанатский прототип приключенческого экшена от третьего лица для ПК. Это не официальный продукт Marvel; защищённые модели, музыка и голоса не включены.

## Последняя полная версия: Prototype 1.0

Полный накопительный TAR.XZ: **49 912 байт**; SHA-256:

`553b0d947748e3c6ad66ac75fb1fef7821889e66e147483443e41d7271513d0a`

Архив содержит Unreal Engine проект и portable Encounter Director C++17 core. Он разбит на 13 бинарных частей в `release/v1.0/`. После клонирования репозитория выполните из корня:

```bash
python Scripts/reassemble_v10_archive.py
```

Скрипт проверяет размер, SHA-256, .uproject и ключевые файлы интеграции перед созданием архива.

## Что нового в v1.0

- Переносимый C++17 Encounter Director интегрирован в UE runtime через `UEncounterWorldSubsystem : UTickableWorldSubsystem`.
- Subsystem управляет очередями волн, таймерами спавна, лимитом активных врагов, повтором неудачного создания и межволновой паузой.
- Городские происшествия теперь передают двухволновые сценарии в subsystem; директор обновляет HUD и продвигает цель только после завершения финальной волны.
- Добавлена очистка делегатов и врагов при отмене встречи и выгрузке директора.
- Сохранены три вида происшествий, типы врагов, физические снаряды, сюжетный босс, комбо, захват паутиной, перемещение и локальные сохранения.

## Архитектура

- `UEncounterWorldSubsystem` владеет C++17 ядром через Pimpl, не раскрывая немаркированный C++ тип UnrealHeaderTool.
- `ACityIncidentDirector` строит волны из состава происшествия и подписывается на события прогресса/завершения.
- Portable core сохранён в `PrototypeModules/EncounterDirector/`; его исходники синхронизированы с UE runtime-копией в `Source/WebCityChronicles/Private/EncounterRuntime/`.
- Компиляция проекта переключена на C++17 в Build.cs.

## Проверки

- Статический валидатор проекта: PASSED.
- CMake Release build portable core: PASSED.
- CTest: 1/1 test target passed.
- Strict C++ warnings (-Wall -Wextra -Wpedantic -Werror): passed.
- AddressSanitizer / UndefinedBehaviorSanitizer: passed.
- ZIP/TAR.XZ integrity, .uproject and core presence: passed.
- JSON archetype parsing: passed.

**Важно:** Unreal Engine 5.3 не установлен в среде подготовки. UnrealBuildTool, UnrealHeaderTool, запуск Editor/PIE и Unreal Automation Tests не были выполнены. Исполняемый .exe не собран. UE integration is statically checked, not compiled or runtime-tested.

## История версий

0.1 — каркас героя и города; 0.2 — бой и спасение; 0.3 — Spider-Sense; 0.4 — HUD/пауза; 0.5 — сохранения; 0.6 — улучшенное раскачивание и Wall Run; 0.7 — босс/комбо/паутинный захват; 0.8 — portable wave core; 0.9 — городские происшествия; 1.0 — UTickableWorldSubsystem integration.

Для публичного или коммерческого релиза с защищёнными персонажами и брендингом Marvel нужна лицензия либо замена на оригинальные элементы.