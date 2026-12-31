# v2.9.10 — Ultra архитектурные ассеты: Tencent Hunyuan3D → Blender → Godot

## Статус
В репозитории подготовлены задания генерации, Blender Python pipeline, Godot Resource для GLB-сцен и JSON-манифест.
Не выполнено: запуск Tencent, генерация геометрии и текстур, ручная художественная правка, экспорт реальных GLB/BLEND и запуск импорта в Godot. Бинарных 3D-ассетов в этом коммите нет.

## Генератор
Официальный проект Tencent Hunyuan3D 2.1:
https://github.com/Tencent-Hunyuan/Hunyuan3D-2.1

Shape-v2-1 отвечает за геометрию, Paint-v2-1 — за PBR-текстуры. Ориентиры VRAM в README: около 10 GB Shape, 21 GB Paint, около 29 GB совместно. Требования зависят от GPU, разрешения и режима. Сохранять исходную геометрию, текстурированный результат, входной референс, prompt, seed и параметры генерации.

## Blender
Рекомендуемая команда (Blender 4.1+):
blender --background --python Art/Hunyuan3D/Blender/blender_ultra_pipeline.py -- --input /absolute/path/generated.glb --output /absolute/path/processed --name WCC_Residential5F --lod-ratios 1.0,0.5,0.2

Pipeline импортирует GLB/GLTF/FBX/OBJ, применяет rotation/scale, пересчитывает нормали, добавляет неразрушающие bevel и Weighted Normal, сохраняет high-poly master и экспортирует отдельные GLB для LOD.
Decimate — только техническая заготовка: визуально проверять оконные рамы, ограждения, силуэт и UV. Ручная ретопология, UV cleanup, texture baking и collision mesh требуют отдельной проверки/работы. Скрипт не создаёт collision mesh.

## Godot
- Импортировать GLB в res://Art/Generated/Architecture/.
- Назначить импортированные PackedScene в UltraArchitectureAsset.
- Назначить high-poly, LOD1/LOD2 и отдельную collision-сцену.
- Не использовать high-poly mesh как динамическую collision shape.
- Проверить масштаб, ориентацию, origin, материалы и производительность в тестовой сцене.

## Ultra визуальная цель
High-poly master для крупных планов; PBR без запечённого направленного света; геометрические детали на силуэте, мелкие царапины в normal/roughness; реалистичная толщина стен, парапетов, балконов и рам.
Motion blur и ray tracing относятся к конечному рендер-проходу, а не к экспортируемой геометрии. Не считать Cycles render равным игровому рендеру Godot.

## Приёмка
- [ ] Генерация Hunyuan3D завершена, исходники сохранены.
- [ ] PBR карты проверены; Base Color sRGB, остальные data maps Non-Color.
- [ ] Нормали, manifold, UV и texel density проверены.
- [ ] High-poly BLEND сохранён.
- [ ] LOD0/1/2 визуально проверены.
- [ ] Collision mesh создана и проверена.
- [ ] GLB импортируется в Godot без ошибок.
- [ ] FPS и draw calls измерены на целевом ПК.

Источники:
https://github.com/Tencent-Hunyuan/Hunyuan3D-2.1
https://docs.godotengine.org/en/stable/tutorials/assets_pipeline/importing_3d_scenes/index.html
https://docs.blender.org/manual/en/latest/addons/import_export/scene_gltf2.html
