# Hero Combat Policy (v1.8)

Portable C++17 rules shared byte-for-byte with Unreal Private source: combo progression, dodge-counter timing, web snare, stun, one-shot counter consumption and one-takedown-per-stun-episode protection.

Build and test:

    cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
    cmake --build build --parallel
    ctest --test-dir build --output-on-failure

GNU/Clang builds enable strict warnings and -fno-exceptions. Invalid configuration is reported via is_valid() and all actions fail closed. Animations, damage, input and Enemy AI effects remain Blueprint responsibilities.
