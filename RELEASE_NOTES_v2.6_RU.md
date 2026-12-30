# Web City Chronicles v2.6 — релизные заметки

- Добавлены новые профили: кубические карты теней, MPM, глубина резкости, гидравлическая эрозия, Poisson Disk, смешивание походки, мех оболочками, мягкие частицы и Behavior Tree.
- Всего поддерживается 25 групп, повторный MPM учтён один раз.
- Реализован детерминированный Bridson Poisson-disk sampler.
- Реализована droplet-based hydraulic erosion heightmap с градиентом, переносом осадка, эрозией и отложением.
- Реализован 2D MLS-MPM reference step: quadratic B-spline P2G/G2P, elastic stress, APIC affine velocity, gravity и boundary collisions.
- Добавлена Blueprint-подсистема UTerrainGenerationSubsystem.
- Расширен UWorldSimulationQualitySubsystem; визуальные проходы отделены от физического шага.
- GCC 14 Release и Clang 17 Release с -Wall/-Wextra/-Wpedantic/-Werror/-fno-exceptions: PASS.
- CTest: 2/2; 13 тестовых групп суммарно: PASS.
- ASan/UBSan: 2/2: PASS. Статические source-parity/API проверки: PASS.
- UE UHT/UBT/PIE, GPU, Chaos/Groom/Niagara/SSR runtime и EXE не проверены из-за отсутствия project scaffolding и контентных ассетов.
