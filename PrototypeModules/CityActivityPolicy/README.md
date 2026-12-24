# City Activity Policy — v1.6

Portable C++17 decision layer for city incident response. It converts a compact incident snapshot into four deterministic outputs:

- police phase: monitoring, en route, containment or investigation;
- traffic response: resume, slow down, yield to emergency vehicles, reroute or stop-and-hold;
- civilian response: resume, cautious movement, shelter or flee;
- mission branch: active, commended, standard, compromised or escalated.

This module computes decisions only. It does not spawn police cars, move traffic actors, animate civilians, create NavMesh paths or trigger Unreal missions. Those effects are an integration responsibility for a future Unreal/Blueprint adapter.

## Build and test

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

Input pressure is normalized to 0–100. The policy is deterministic and has no engine, networking or wall-clock dependency; the caller owns incident age and gameplay time.
