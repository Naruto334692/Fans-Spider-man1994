# TerrainAlgorithms — v2.6

Portable C++17 CPU reference algorithms:

- `PoissonDiskSampler`: deterministic Bridson-style 2D blue-noise point placement with minimum separation, bounded grid and sample count.
- `HydraulicErosion`: deterministic droplet erosion on a non-negative heightmap with bilinear gradient sampling, radial erosion brush, sediment transport/deposition and evaporation.
- `MaterialPointMethod2D`: one 2D MLS-MPM time step with quadratic B-spline P2G/G2P, corotated elastic stress, APIC affine velocity, gravity and boundary collisions.

Build:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

The MPM implementation is a CPU reference in normalized grid-cell units, not a production 3D solver. Erosion and Poisson generation should run as offline or bounded asynchronous jobs, not on the render thread.
