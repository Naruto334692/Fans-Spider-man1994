# WEB CITY CHRONICLES — Hunyuan3D Ultra: городская архитектура

Версия: v2.9.10. Назначение: квартал 135 × 135 м. Генератор: Tencent Hunyuan3D 2.1 Shape + Paint.
Статус: задания подготовлены; 3D-файлы ещё не получены.

## Общие ограничения
- Один самостоятельный объект на одно задание; без окружения, людей, автомобилей, текста, логотипов и водяных знаков.
- Реалистичная архитектура конца 1990-х — начала 2000-х, без копирования узнаваемого конкретного здания.
- PBR: Base Color, Metallic, Roughness, Normal; AO отдельно, если доступна.
- Реалистичные толщины, пропорции, отсутствие парящих деталей и пересечений.
- Отдельные ассеты для фасада, крыши и здания.
- После обработки: метры, вертикальная ось Godot Y, origin в основании объекта.
- Hunyuan3D создаёт начальную форму и текстуру, но не гарантирует CAD-точность, чистую топологию или корректные UV.

## A — жилой дом, 5 этажей
Prompt (EN):
Photorealistic standalone five-storey late-1990s Eastern European urban residential apartment building, realistic structural proportions, plaster and brick facade, recessed balconies, individual window openings, flat roof with parapet, subtle weathering, physically plausible construction details, isolated asset, neutral studio background, no surroundings, no people, no signage, no text, no watermark, high fidelity architectural visualization, clean readable silhouette.

Negative:
floating geometry, melted windows, duplicated balconies, impossible structure, excessive ornament, curved walls, text, labels, trees, street, cars, people.

## B — фасадный модуль
Photorealistic modular facade section for a five-storey residential building, Eastern European late-1990s architecture, repeated window bays, plaster, exposed brick accents, concrete lintels, realistic sill depth, drain pipe mounting points, physically plausible wall thickness, isolated straight-on architectural asset, no surroundings, no text.
Варианты отдельными генерациями: светлая штукатурка; выветренный кирпич; бетонные панели.

## C — крыша
Photorealistic flat residential rooftop module, late-1990s Eastern European apartment architecture, concrete roof slab, low parapet, ventilation shafts, access hatch, drain outlets, weathered bitumen roofing, realistic seams and edge flashing, isolated asset, no skyline, no text.

## D — внутренний двор — набор отдельных объектов
Photorealistic modular enclosed residential courtyard architecture kit, late-1990s Eastern European city. Generate separate assets, not a single diorama: courtyard archway, entrance canopy, concrete steps, low retaining wall, utility shed, fence segment, paved walkway slab. Realistic worn concrete, chipped plaster, damp stains, no people, no text.

## E — детали отдельными объектами
Balcony railing section; window frame with glazing; entrance door assembly; drainpipe segment; roof vent; concrete stair flight; decorative cornice; basement window well. Each item is one isolated object with realistic dimensions and clean silhouette.

## F — износ
Generate clean, lightly weathered and heavily weathered variations for the same facade material. Wear follows plausible water runoff, edge exposure, dirt accumulation and contact zones. No random grunge overlay and no baked directional lighting.

## Параметры запуска
Использовать Hunyuan3D-2.1 Shape-v2-1 для геометрии и Paint-v2-1 для PBR-текстур. Ориентиры VRAM в официальном README: около 10 GB Shape, 21 GB Paint и 29 GB совместно. При нехватке памяти запускать этапы раздельно. Не называть результат полностью текстурированным Ultra, если Paint не запускался.

## Приёмка
- Нет дыр, перевёрнутых нормалей, non-manifold участков и случайных внутренних поверхностей.
- UV без критических наложений; texel density согласована.
- Base Color — sRGB; Normal/Roughness/Metallic/AO — Non-Color.
- Масштаб и origin проверены в Blender.
- Для Godot подготовлены GLB и отдельная collision-геометрия.
- Сохранены входной референс, prompt, seed, параметры и исходные файлы.