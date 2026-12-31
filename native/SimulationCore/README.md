# WCC Native Simulation Core

Portable C++17 core intended to be wrapped by a Godot 4.8-stable GDExtension. It is not yet a compiled Godot extension and contains no platform binaries.

## Included
- 120 Hz fixed-step clock with bounded catch-up.
- Per-element local clocks. Water particles, fire cells and sand cells independently derive local time from sampled incident light.
- Reference rigid-body integrator, wind-driven leaf kinematics and CPU sand heightfield impact/relaxation.
- Capacity planner for 10,000,000 water particles and 1,000,000 volumetric fire cells.
- GPU compute kernels for 10M water-particle advection, 1M-cell 3D fire transport/combustion, independently timed flame sparks, 120 Hz incident-light field generation, independent sand-grain motion and sand heightfield deformation.

## Memory estimate
WaterParticle uses 32 bytes (two vec4 groups). 10,000,000 particles need 320,000,000 bytes (~305.2 MiB) for one in-place state buffer.
FireCell uses 16 bytes. A ping-pong pair for 1,000,000 cells needs 32,000,000 bytes (~30.5 MiB). FireSpark uses 32 bytes per ember/glint and its own local clock; spark-buffer memory is additional and depends on the chosen spark count.
Bare minimum state memory: 352,000,000 bytes (~335.7 MiB). This excludes light-field textures, render targets, neighbor grids, allocator overhead, optional water ping-pong and other scene data.

Water buffers are planned in chunks of at most 64 MiB or the lower GPU storage-buffer limit. Ten million particles at 32 bytes each require at least five such chunks.

## Light-driven time
The simulation clock steps at 1/120 s world time. Each element samples a 3D incident-light field at its position, maps it to a bounded local time scale, and advances by world_dt multiplied by that scale. This is a game mechanic, not a real-world physical law. It avoids casting one shadow ray per particle; the light field is generated from scene light/occlusion data and sampled per element.

## Scope limits
- Water GPU pass currently provides advection, gravity, drag and floor response. It is not a coupled incompressible fluid solver; SPH/grid pressure, surface tension and neighbor search are follow-up work.
- Fire GPU pass is a coarse density/temperature/fuel model, not chemical combustion CFD.
- Sand GPU passes update per-grain motion/time and separately relax a heightfield; grain-grain contact and a full discrete-element solver remain follow-up work.
- C++ rigid-body and leaf classes are reference integrators, not a finished collision/broadphase/constraint engine.
- Hardware RT is a separate optional Vulkan pipeline. It must be capability-gated and tested on target GPU/driver.

## Build / tests
```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug -DBUILD_TESTING=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

The project baseline is Godot 4.8-stable with Forward+ on PC. GPU kernels require a RenderingDevice renderer; compute shaders are not available in Compatibility. Hardware ray tracing remains capability-gated and uses experimental RenderingDevice Vulkan APIs. The C++ core is not yet wrapped in a built GDExtension binary.
