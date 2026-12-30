# WEB CITY CHRONICLES — v2.9: полный переход на Godot

## Решение по движку

Начиная с v2.9 единственный целевой движок игры и встроенного редактора — Godot 4.8 Stable. Unreal Engine 5.3 больше не является целевой платформой для новых игровых функций. Unreal-специфичные исходники, адаптеры и заметки сохраняются в репозитории как исторический материал до отдельной проверки переноса; они не считаются готовой реализацией в Godot.

Основной язык игровой логики и инструментов — GDScript. Переносимые алгоритмы C++17 сохраняются отдельно и могут подключаться через GDExtension только после тестов ABI/версии и реальной сборки. Не требуется компилировать собственный движок для первого этапа.

## Архитектура проекта

- `GodotProject/project.godot` — единственная точка входа Godot.
- `GodotProject/scenes/` — игровые сцены и тестовые карты.
- `GodotProject/scripts/` — модели данных, импортёр, генератор и игровые системы.
- `GodotProject/data/` — JSON-документы тестовых городов.
- `GodotProject/addons/city_map_editor/` — встроенный редактор карты (следующий инкремент).
- `PrototypeModules/` — переносимые C++ reference algorithms, не Unreal runtime.
- `Design/` — спецификации, ограничения и критерии приёмки.

## Координаты и единицы

Карта хранит размеры и координаты в метрах. План города — XZ, вертикальная ось Godot — Y. Север задаётся отрицательным Z. Одна единица Godot соответствует одному метру; конвертацию в сантиметры выполнять не нужно. Передавать данные через новый формат UE/glTF bridge не требуется.

## Первый тестовый уровень

- Размер зоны: 135 × 135 м.
- Одна улица, тротуары и тестовые кварталы.
- Модульные здания: 2, 3, 5 и 11 этажей.
- Дерево с заданными LOD-порогами: 10 001 / 1 914 / 452 треугольника.
- Лимит теста: не более 12 локальных источников света.
- Закат, снег, ветер и метель задаются параметрами документа; полноценные шейдеры/симуляции вводятся последовательно.
- Объединение дальних фасадов в один draw call — целевой профиль для измерения, не гарантированное свойство текущего blockout.

## Текущая реализация v2.9

Создан стартовый Godot-проект с основной сценой, загрузчиком/валидатором данных города и генератором геометрического blockout для дорог, зданий, деревьев, объектов и локальных источников света. Образец карты содержит четыре заданных типа этажности и параметры профиля тестовой зоны.

Генератор пока использует простые примитивы и прямоугольные габариты зданий. Он не реализует фасадные меши, настоящие интерьерные материалы, LOD-меши, процедурные разрушения, физические решатели или шейдеры.

## Очерёдность миграции

1. Godot project skeleton, map document contract, blockout and data validation.
2. Dock/editor tools: create streets, draw footprints, edit floors, place props, undo/redo, save JSON.
3. Terrain heightmap, slope masks, road elevation and suspension test track.
4. Mesh generation, modular facade kits, materials, texture maps, instancing and LOD.
5. Vehicle/collision physics, pedestrian navigation, traffic and behavior trees.
6. Weather: wind, cloth, snow accumulation/deformation, blizzard, water and clouds.
7. Rendering: PBR, shadow tuning, IBL, reflections, fog, volumetrics, raymarching and post-process.
8. RPG progression, skills, stats, XP, damage and wanted system.
9. Profiling on target PC, regression tests and packaged build.

## Проверки и честный статус

Проверка Python-валидатором тестовой JSON-карты не заменяет запуск Godot Editor. Перед заявлением о готовом Godot build необходимо выполнить:
- `godot --headless --path GodotProject --editor --quit`
- `godot --headless --path GodotProject --quit-after 3`
- открыть сцену в Editor, устранить parse/import errors;
- экспортировать Windows build с установленными Godot export templates.

В текущем окружении наличие бинарника Godot и запуск Editor/экспорта не подтверждены. До запуска этих команд статус — source scaffold, не собранная игра.
