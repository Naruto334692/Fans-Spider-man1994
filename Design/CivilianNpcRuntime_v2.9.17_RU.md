# Первый городской NPC — v2.9.17

## Цель этапа

Добавлен базовый runtime-проходчик для Godot 4.8: профиль, патрульные точки, плавный разгон/торможение, разворот, idle/walk/run/HitReact, поддержка импортированной Crayon-сцены и переключение между четырьмя отдельными LOD-сценами.

## Файлы этапа

- `resources/npc/civilian_npc_profile.gd` — валидируемый профиль персонажа.
- `resources/npc/civilian_basic.tres` — начальный профиль прохожего.
- `scripts/npc/civilian_npc_controller.gd` — CharacterBody3D, маршрут, NavigationAgent3D и fallback для открытой тестовой сцены без navmesh.
- `scenes/npc/civilian_npc.tscn` — тестовый NPC с геометрическим placeholder и процедурной походкой.
- `scenes/npc/civilian_npc_preview.tscn` — отдельная сцена-площадка, не меняющая основную сцену игры.
- `tests/godot/civilian_npc_profile_test.gd` — проверки профиля.
- `.github/workflows/godot-npc-validation.yml` — импорт проекта и headless-проверки на Godot 4.8.

## Подключение Crayon Humans

Crayon экспортирует четыре отдельных GLB. В Godot их нужно импортировать как сцены, затем назначить соответствующие PackedScene в массив `model_lod_scenes` профиля в порядке LOD0, LOD1, LOD2, LOD3. Одна сцена может быть назначена в `model_scene`, если пока проверяется только один уровень. Варианты `model_scene` и `model_lod_scenes` взаимоисключающие.

Анимации должны содержать имена, соответствующие профилю: `Idle`, `Walk`, `Run`, `HitReact`. Имена можно поменять в ресурсном профиле под реальные названия в импортированной AnimationPlayer. Для патруля через игровую навигацию NPC должен находиться в области готовой NavigationRegion3D. Пока навигационная карта не готова, контроллер использует прямой переход между waypoint — это только для тестовой открытой площадки, не для обхода препятствий города.

Crayon-персонажей экспортировать с `In place`, чтобы перемещение выполнялось контроллером Godot. Профиль не подменяет Blender review: веса, вспомогательные кости, face morphs, cloth и скольжение стоп проверяются отдельно.

## Запуск preview

Откройте `scenes/npc/civilian_npc_preview.tscn` в Godot 4.8 и нажмите F6. Это greybox-предпросмотр, не финальная модель прохожего и не production crowd simulation.

## Проверки и ограничения

CI должен выполнить headless import проекта и 6 проверок профиля. До завершения GitHub Actions этап не считается проверенным. Пока не добавлена настоящая Crayon-модель, не подтверждены реальные анимации/LOD, импорт аддона Crayon Rig в Godot 4.8, толповые оптимизации, avoidance с несколькими NPC, полноценный navmesh pathfinding и физика одежды.


## 10. Фактический результат GitHub Actions

Для обновлённого commit с тестовым runner выполнен workflow `Godot NPC validation`:
- Установка Godot 4.8.0 — PASS.
- `godot --headless --path . --editor --quit` — PASS: проект импортирован, сцены и скрипты разобраны.
- `tests/godot/civilian_npc_profile_test.gd` — PASS: 6 из 6 проверок профиля.
- Run ID: `53308451115`.
- Логи: https://github.com/Naruto334692/Fans-Spider-man1994/actions/runs/53308451115

Этот результат подтверждает импорт проекта и тесты данных профиля. Он не подтверждает просмотр preview-сцены человеком, анимацию реального Crayon-рига, работу с navmesh в готовом городе или производительность десятков/сотен NPC.
