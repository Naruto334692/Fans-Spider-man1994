# Hero Combat Policy (v1.5)

Portable C++17 combat rules shared byte-for-byte with the Unreal runtime adapter: combo progression, dodge-counter timing, web snare, stun and web-takedown eligibility.

## Build and test

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
ctest --test-dir build --output-on-failure
```

All durations are milliseconds on a monotonic gameplay clock supplied by the caller. The Unreal adapter is exposed as `UHeroCombatComponent`; add it to the hero Blueprint, then call its Blueprint functions from confirmed hit/dodge/web-snare/stun events. Animation montages, actual damage, input mapping and enemy AI reaction still belong to the character/enemy Blueprints and are not automatically inferred by this component.
