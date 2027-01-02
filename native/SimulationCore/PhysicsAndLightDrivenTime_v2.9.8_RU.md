# v2.9.8 — C++ физическое ядро, GPU-поля и локальное время

## Архитектура
- Игровая оболочка и редактор остаются на Godot.
- Вычислительное ядро вынесено в переносимую библиотеку C++17; следующий этап — Godot 4.8 GDExtension adapter и платформенные бинарники.
- Массовая симуляция размещается в GPU storage buffers и compute shaders через RenderingDevice.
- Основной PC renderer: Forward+. Hardware RT — только дополнительный Vulkan путь с проверкой feature flags.

## Цели симуляции
- Вода: до 10,000,000 GPU частиц.
- Объёмный огонь: поле 100×100×100 = 1,000,000 ячеек с плотностью, температурой, топливом и собственным локальным временем.
- Песок: индивидуальные GPU grain states плюс отдельная heightfield-деформация.
- Искры/отблески огня: FireSpark с собственным local age и временем жизни.
- Листва: C++ wind-driven kinematic reference.
- Твёрдые тела: C++ reference integrator; полный solver контактов/ограничений ещё не реализован.

## Память
WaterParticle = 32 bytes. 10M = 320,000,000 bytes (305.2 MiB), один in-place state buffer.
FireCell = 16 bytes. Ping-pong для 1M = 32,000,000 bytes (30.5 MiB).
Минимум для двух указанных state-систем — 352,000,000 bytes (335.7 MiB). Сюда не входят light-field, видимость/тени, рендер-буферы, allocator overhead и соседские сетки для полноценного fluid solver.

Water storage разбивается на части до min(64 MiB, реальный лимит storage buffer устройства). Планировщик вычисляет число чанков; нельзя предполагать, что GPU разрешит один SSBO на 320 MB.

## Локальное течение времени от освещённости
Мировой физический шаг: 1/120 секунды. Light-field compute kernel обновляет компактную 3D-сетку освещённости (рабочая настройка 64×32×64 probes). Каждая частица воды, каждая ячейка огня и каждая песчинка отдельно семплирует значение поля в своей позиции.

Формула:
light_factor = pow(clamp(received_light, 0, 1), response_power)
local_scale = mix(min_time_scale, max_time_scale, light_factor)
local_dt = world_dt × local_scale

Стартовые пределы: 0.25×–2.0×. Объект хранит собственное local age. Это художественная механика игры, а не физический закон. Поле освещённости использует пространственное приближение света/видимости; движок не бросает отдельный точный shadow ray на каждый элемент 120 раз в секунду.

## Состояние вычислительных проходов
- Искры огня: отдельный GPU compute pass, индивидуальное локальное время, подъём/затухание.
- Вода: GPU advection, gravity, drag и отскок от нижней границы. Это ещё не несжимаемый SPH solver: pressure, surface tension и neighbor search остаются следующими задачами.
- Огонь: GPU перенос плотности/температуры/топлива с диффузией и выгоранием. Это coarse volume model, не CFD и не химическая модель горения.
- Песок: GPU движение индивидуальных зерён и отдельное сглаживание/деформация heightfield. Контакты grain-to-grain и полноценный discrete element solver ещё не реализованы.
- Освещение: отдельное поле проб; точность теней зависит от поданного visibility volume и частоты его обновления.

## Hardware ray tracing и HDR
Godot 4.8 RenderingDevice содержит низкоуровневые BLAS/TLAS, ray-tracing pipeline и dispatch API, но эти методы помечены Experimental. Доступность ray query / ray tracing pipeline нужно проверять на фактическом GPU и драйвере. Документация указывает Vulkan; не считать это универсальным для D3D12/Metal и особенно Apple/MoltenVK.
Добавлен capability report для compute, ray query, ray-tracing pipeline и HDR output. Добавлен opt-in HDR output controller, по умолчанию запрос HDR дисплея выключен. Для воды добавлен обычный screen-space refraction fallback; это не аппаратный RT. Этот этап проверяет возможность устройства, а не создаёт готовый ray-traced reflection/refraction pass. Полноценные RT отражения/преломления требуют отдельной интеграции BLAS/TLAS, raygen/miss/hit shaders, материалов и композитинга.
HDR rendering, tone mapping и HDR monitor output — разные вещи. SUPPORTS_HDR_OUTPUT только сообщает capability; вывод в HDR требует также настройки окна/монитора и проверки export/runtime.

## Проверка C++
Локальная проверка для переносимого ядра:
- GCC 14.2.0
- CMake 3.31.6
- C++17, -Wall -Wextra -Wpedantic -Werror
- CTest: 1/1 SimulationCoreTests passed.

Не выполнено: Godot import, GDScript parse, GLSL/SPIR-V compile, GDExtension build, GPU dispatch, 10M/1M performance benchmark, hardware RT frame output. В рабочей среде нет Godot executable и glslangValidator. Не заявлять готовый игровой билд или гарантированную частоту 120 Hz до тестирования на целевой видеокарте.
