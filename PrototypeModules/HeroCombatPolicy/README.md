# Hero Combat Policy (v1.4)

Portable C++17 rules for combo progression, dodge-counter timing, web snare, stun and web-takedown eligibility.

## Build and test

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
ctest --test-dir build --output-on-failure
```

All durations are milliseconds on a monotonic gameplay clock supplied by the caller. The module deliberately contains no Unreal types, so it can be tested independently. It is an incremental policy module; it is **not yet wired into the Unreal character/controller runtime**.
