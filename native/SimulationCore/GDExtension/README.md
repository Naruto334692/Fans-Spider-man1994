# WCC Simulation GDExtension bridge — v2.9.9

This directory contains the first Godot-facing C++ wrapper for the existing portable
WCC Simulation Core. It targets Godot 4.8 and the official godot-cpp 10.0.1-stable
bindings using the 4.8 GDExtension API.

## Exposed class

The extension registers WCCSimulationBridge : RefCounted with these methods:

- advance_world(elapsed_seconds): advances the bounded 120 Hz fixed-step clock.
- set_light_response(minimum_scale, maximum_scale, response_power): configures
  the stylized light-driven local-time mapping.
- advance_local_clock(world_delta_seconds, received_light): advances one local
  clock from an illumination sample supplied by the caller.
- calculate_capacity(memory_budget_bytes, max_storage_buffer_bytes, water_particle_count,
  fire_cell_count): returns the memory/chunk plan from the portable core.
- get_contract(): returns a capability/status dictionary. GPU dispatch and
  hardware ray-traced output are explicitly reported as not connected.
- reset_local_clock(): resets the bridge's demonstration clock.

The bridge owns one aggregate local clock for API verification. It does not yet
own or update the ten million water particles, one million fire cells, sand grains,
light probes, or GPU storage buffers. It does not call RenderingDevice.

## Build

Requires CMake 3.24+, a C++17 compiler and network access to fetch the pinned
godotengine/godot-cpp source.

Linux:
```sh
cmake -S native/SimulationCore/GDExtension -B build/wcc-gdextension \
  -DCMAKE_BUILD_TYPE=Debug -DGODOTCPP_API_VERSION=4.8 \
  -DGODOTCPP_TARGET=template_debug
cmake --build build/wcc-gdextension --parallel 2
```

Windows (Visual Studio):
```powershell
cmake -S native/SimulationCore/GDExtension -B build/wcc-gdextension `
  -DGODOTCPP_API_VERSION=4.8 -DGODOTCPP_TARGET=template_debug
cmake --build build/wcc-gdextension --config Debug --parallel 2
```

The compiled shared library is written to build/wcc-gdextension/out/.
A .gdextension manifest is deliberately not included yet: the Linux and Windows
artifacts must first build successfully, after which the manifest can safely point
to verified library filenames.

## Verification boundaries

A successful native-core CTest run does not prove this wrapper loads in Godot.
The next validation stage must build for Windows and Linux, add a manifest and
copy each platform artifact to res://bin/, open Godot 4.8 headlessly, instantiate
WCCSimulationBridge and assert its clock and memory-plan methods. Only then should
RenderingDevice compute dispatch and target-GPU profiling be connected.

No GPU simulation performance, SPH solver, full fire CFD, DEM sand contact solver,
hardware ray-traced reflection/refraction, or packaged Windows game is claimed here.
