# WorldEffectsAlgorithms — v2.7
Portable C++17 reference algorithms:
- Gerstner wave surface displacement from a sum of directional waves.
- Deterministic nearest-site Voronoi cell assignment, a geometry primitive for fracture planning (not a Chaos fracture/destruction solver).
- Analytic time-varying wind-field sample for lightweight procedural gusts.

Build:
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```
