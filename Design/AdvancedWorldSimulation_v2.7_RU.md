# v2.7 — расширенная симуляция мира и рендеринг

## Каталог систем

### Физика и разрушение
Твёрдые тела, мягкие тела, MPM, Verlet, ragdoll, подвеска, аэродинамика, физика мяча/действий/окружения, замедление времени и разрушение по Voronoi. Профиль scheduler управляет только бюджетом вторичных эффектов. Основные коллизии и физика персонажа не выключаются. Для production нужны Chaos Rigid Body, Chaos Flesh/Cloth или собственный решатель, Geometry Collection/Chaos Destruction и физические материалы.

### Вода, ветер и атмосфера
Волны Герстнера, поле ветра, атмосферное рассеяние, объёмный свет, полярное сияние, накопление и деформация снега. Добавлены CPU-эталоны Gerstner displacement и analytic wind field. Это входные данные/контракт для материалов и Niagara, а не готовые GPU-шейдеры.

### Рельеф и окружение
Процедурный рельеф, карта высот, текстурный сплаттинг, трипланарные текстуры, процедурный инстансинг, импосторы, гидравлическая эрозия и диск Пуассона. Эрозия/Poisson sampler реализованы в v2.6. Генерацию рельефа следует выполнять как фоновые задачи и сохранять seed для воспроизводимости.

### Материалы и освещение
PBR-текстуры, отражения Френеля, планарные отражения, экранные отражения, глобальное освещение, raymarching, микроблики, emissive bloom, цветокоррекция, кубические карты теней, глубина резкости, объёмный свет, атмосферное рассеяние. В v2.7 это профили качества/интеграции; реальные материалы и рендер-проходы ещё требуется создать и проверить на GPU.

### Персонажи и эффекты
Инверсная кинематика, смешивание походки, мех оболочками, GPU-частицы, мягкие частицы, качественные враги, дерево поведения. Для анимаций требуются Animation Blueprint/Control Rig; для частиц — Niagara GPU emitters; для AI — Behavior Tree/StateTree assets.

## Реализовано в portable C++17
- WorldSimulationPolicy: 55 профилей качества Off/Low/Medium/High/Ultra, оценка стоимости, лимит активных функций, приоритет по gameplay-critical/visibility/screen size/importance/distance и адаптивная cadence.
- WorldEffectsAlgorithms: Gerstner wave displacement, nearest-site Voronoi cell assignment for fracture planning, analytic wind field.
- TerrainAlgorithms из v2.6: Poisson disk, hydraulic erosion, 2D MLS-MPM.
- Blueprint-facing quality inputs расширены и отображают 55 feature profiles.

## Важные ограничения
Voronoi cell assignment не создаёт Geometry Collection и не исполняет физику разрушения. Gerstner/Wind функции — CPU reference math, не GPU material functions. Ragdoll, soft bodies, IK, GI, raymarching, PBR, reflections, bloom, aurora, snow rendering and GPU particles требуют отдельных Unreal assets, материалов и runtime integration. Не выполнять expensive procedural generation каждый Actor Tick.

## Проверки
Portable C++17 Release/strict warnings, CTest, ASan/UBSan и GitHub Actions — результат будет указан по фактическому CI. Нет подтверждённого UHT/UBT/PIE, GPU profiling, Chaos/Niagara runtime или packaged Windows build; текущий repository snapshot не содержит root .uproject/Target.cs/Build.cs.
