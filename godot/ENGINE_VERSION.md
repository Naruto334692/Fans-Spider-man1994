# Engine baseline

Target editor/runtime: **Godot 4.8-stable** (released 10 December 2026).

The project is PC-first and selects Forward+ as its desktop renderer because the planned GPU compute simulation, volumetric fog and optional Vulkan ray-tracing path depend on RenderingDevice-based rendering. The mobile renderer override remains Compatibility for devices that cannot provide the PC feature set.

C++ integration target: godot-cpp for the matching Godot 4.8 GDExtension API. The portable C++ simulation core can be built independently; the GDExtension wrapper and platform binaries remain a separate build step.
