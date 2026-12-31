# v2.9.7 — Инстансинг, отражения и кинематографическая цветокоррекция

## Procedural instancing
ProceduralInstanceBatch собирает одинаковые Mesh в MultiMeshInstance3D с детерминированным seed, случайным поворотом, масштабом и разбросом. Для города следует создавать отдельные батчи на сектора/ячейки, а не один MultiMesh на весь район: MultiMesh экономит draw calls, но не обеспечивает независимый culling каждой копии.

## Planar reflections
PlanarReflectionRig создаёт SubViewport с отражённой камерой и передаёт ViewportTexture в planar_reflection_surface.gdshader. Плоскость задаётся mirror_anchor (локальная ось Y — нормаль). Зеркальная поверхность исключается из камеры отражения отдельным render layer. Частота обновления регулируется update_every_n_frames; меньший viewport дешевле.

Это прототип отражения для воды/мокрых площадок, а не универсальная замена ReflectionProbe/SSR. На первом этапе ограничена поддержка горизонтальных/наклонённых плоскостей; корректное отсечение геометрии по стороне плоскости и артефакты на прозрачных объектах требуют отдельной проверки. На текущем Compatibility renderer встроенные ReflectionProbe/SSR недоступны; SubViewport-путь отделён от них.

## Bloom / emissive
CityVisualProfile включает Environment glow, задаёт bloom и HDR threshold. Свечение появляется только у достаточно ярких HDR-поверхностей; для ламп, витрин и вывесок использовать Emission в StandardMaterial3D/ShaderMaterial, а не повышать яркость всего материала без контроля экспозиции.

Compatibility поддерживает упрощённый glow, но часть расширенных настроек Godot скрыта/недоступна. Настройка профиля использует доступные общие параметры и должна быть визуально сверена.

## Volumetric light
В Forward+ включается Environment.volumetric_fog_enabled; видимые световые лучи формируются взаимодействием fog с DirectionalLight3D/OmniLight3D/SpotLight3D. Для каждого света контролируется light_volumetric_fog_energy.
Для Compatibility подготовлен лёгкий additive cone shader как художественная имитация луча; он не является настоящим объёмным рассеянием.

## Color grading — warm highlights / cool shadows
CityColorGradeLayer добавляет canvas post-process, пригодный для текущего Compatibility renderer. Тёплая составляющая применяется по маске ярких участков, холодная — к теням. Strength/contrast/saturation можно настраивать в Inspector.
Environment profile также задаёт Filmic tonemapper, exposure, contrast, saturation и glow. Сильная коррекция должна проверяться на коже, белых поверхностях, ночных источниках света и цветных неоновых вывесках.

## Проверка
- MultiMesh: одинаковый seed должен выдавать одинаковые transforms; число экземпляров совпадает с заданным.
- Reflection: проверить зеркальную камеру, слой исключения воды, perspective matching и стоимость viewport.
- Bloom: проверить порог HDR на emissive материалах.
- Volumetric: включать только после выбора Forward+ и проверки целевого GPU.
- Grade: проверить тёплые блики/холодные тени без клиппинга и чрезмерного синего оттенка.

Godot executable отсутствует в текущей среде, поэтому import, GDScript parser, shader compiler и визуальный runtime smoke test не заявляются как выполненные.
