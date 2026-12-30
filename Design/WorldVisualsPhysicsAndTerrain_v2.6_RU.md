# Web City Chronicles v2.6 — визуальные технологии, частицы и процедурный ландшафт

## Расширенный каталог (25 профилей)

| Технология | Назначение и точка интеграции |
|---|---|
| Interior Mapping | Параллакс-интерьеры через Material Function, depth/UV и оконные маски. |
| Cloth Simulation | Chaos Cloth, skeletal mesh, физические тела/коллизии, LOD. |
| Aerodynamics | Сопротивление и подъёмная сила от относительной скорости воздуха. |
| Ball Physics | Chaos rigid body, масса, трение, restitution, CCD для быстрых мячей. |
| Action Physics | Physical Animation, ragdoll, удары и реакции. |
| Environment Physics | Реакции предметов, debris, разрушения и физические взаимодействия окружения. |
| Screen Space Reflections | Post Process SSR, trace/resolution и GPU quality tier. |
| Cube Shadow Maps | Кубические карты теней точечных источников света, разрешение и лимит источников. |
| Material Point Method (MPM) | Гибридный particle-grid метод для деформируемых/сыпучих материалов; есть 2D MLS-MPM CPU reference step. |
| Depth of Field | Cinematic Camera/Post Process DOF; focal distance, aperture и focus принадлежат камере. |
| Hydraulic Erosion | Droplet-based erosion heightmap с градиентом, скоростью, водой, переносом осадка и deposition. |
| Poisson Disk Sampling | Расстановка точек с минимальной дистанцией для растительности, камней, декалей и спавна. |
| Gait Blending | Смешивание походок Idle/Walk/Jog/Run по скорости, ускорению и повороту через Animation Blueprint Blend Space. |
| Shell Fur | Многослойный shell/fins fur shader, ограничение числа оболочек и LOD. |
| Soft Particles | Depth fade пересечений для дыма/пыли, Niagara bounds и translucency budget. |
| Behavior Tree | BT Services/Decorators/Tasks с адаптивной частотой и event-driven blackboard. |

Предыдущие 16 профилей сохранены. Повторный запрос «Метод материальных точек» объединён — в каталоге он один.

## Реальные алгоритмы в `TerrainAlgorithms`

### Poisson Disk
Bridson-style active-list sampler, ускоряющая сетка с ячейкой `r / sqrt(2)`, проверка соседних 5×5 ячеек, детерминированный PRNG и жёсткие лимиты размеров сетки/числа точек. Вход: ширина, высота, минимальное расстояние, число попыток, лимит образцов, seed. Выход — массив точек внутри прямоугольника. Подходит для процедурного распределения объектов без плотных кластеров.

### Hydraulic Erosion
Детерминированная droplet simulation: билинейная высота/градиент, инерционное направление потока, sediment capacity, эрозия по радиальной кисти, осаждение, ускорение от перепада высоты и испарение. Возвращает новый heightmap и агрегаты eroded/deposited. Генерацию запускать офлайн или в ограниченной асинхронной задаче, не в каждом кадре.

### Material Point Method 2D
Одношаговая reference-реализация MLS-MPM: quadratic B-spline P2G, упругий stress с polar rotation, grid update/gravity/boundary collision, G2P, APIC affine velocity и обновление deformation gradient. Пространство нормализовано в grid-cell; проект должен согласовать массу/объём, масштаб и timestep с реальной сценой. Это стартовый CPU reference для проверки пайплайна, не production GPU solver и не 3D Chaos-замена.

## Производительность и безопасность

- Качество распределяется пакетно по gameplay-critical, видимости/положению на экране, projected size, importance, actor class, distance и стабильному ID.
- SSR, cube shadow maps, DOF, shell fur, soft particles, interior mapping, Poisson sampling и hydraulic erosion имеют `UpdateIntervalMs=0`: это cadence рендерера или фонового procedural job, а не Actor Tick.
- MPM, аэродинамика, мяч и физика действий должны идти в фиксированном физическом шаге; критические столкновения нельзя отключать budget manager.
- Hydraulic erosion и Poisson sampling предназначены для фоновой/предварительной генерации. Для runtime использовать подготовленные тайлы, async tasks и отменяемые задания.
- Behavior Tree обновляется сервисами/событиями: 33/66/100 мс по дистанции, а не каждый кадр для каждого AI.
- Входы и объёмы ограничены. Повторный actor-feature key или невалидный enum переводит scheduler в fail-closed состояние.

## Проверки и ограничения

C++17 Release/strict warnings/no-exceptions, CTest, Clang, ASan/UBSan и статические source-parity/API проверки проходят для переносимых модулей. На текущем снимке нет корневого `.uproject`, Target.cs, Build.cs, авторских Material/Niagara/Chaos/Groom assets и игровых карт. UHT/UBT, Editor/PIE, GPU-профилирование, визуальный вид материалов, Chaos runtime, AnimBP, BT runtime и Windows EXE здесь не заявляются как проверенные.
