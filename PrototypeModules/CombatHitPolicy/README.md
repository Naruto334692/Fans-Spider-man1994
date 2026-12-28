# Combat Hit Policy (v2.0)

Portable C++17 rules for animation-driven melee/web hit windows. Each window has an ID, attack type, damage inputs and a bounded target cap. A target can be registered only once per window; closed/invalid windows reject hits.

Damage scales used by this prototype:

| Attack type | Scale |
|---|---:|
| Light | 1.00x |
| Heavy | 1.60x |
| Aerial | 1.25x |
| Web | 0.65x |

These are starting balance values, not final tuning. The Unreal adapter clamps a single hit-window configuration to base damage 1..10000, multiplier (0..10], and 1..32 targets.

## Build and test

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

GNU/Clang builds enable strict warnings and `-fno-exceptions`. The portable policy does not depend on Unreal types. In Unreal, the component applies damage only on authority and only once per target in the current window.
