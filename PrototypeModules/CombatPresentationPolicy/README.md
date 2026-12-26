# Combat Presentation Policy (v1.9)

Portable C++17 mapping from confirmed gameplay events to animation cues for the hero, affected target and HUD. It contains no Unreal or animation-asset dependencies.

Build and test from this directory:
    cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
    cmake --build build --parallel
    ctest --test-dir build --output-on-failure

GNU/Clang builds use strict warnings and -fno-exceptions. Montage assets and playback are configured in Unreal Blueprints/components.
