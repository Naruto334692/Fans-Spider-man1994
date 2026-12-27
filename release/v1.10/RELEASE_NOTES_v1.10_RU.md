# Web City Chronicles v1.10 — City Agent Routing

- Added portable C++17 `CityAgentPolicy` for police, traffic and civilian agent decisions.
- Added deterministic police response/containment/investigation/return-to-patrol movement modes.
- Added risk-aware route selection with safety and blocked-route filters and deterministic tie-breaking.
- Added traffic slow-down, yield-to-emergency, reroute and stop-and-hold profiles with target speed in permille.
- Added civilian cautious, shelter-seeking, evacuation and shelter-in-place behavior.
- Civilian routes require safe status, no blockage and remaining capacity.
- Added Blueprint-facing `UCityAgentSubsystem` for police, traffic and civilian decisions.
- Preserved existing CityActivityPolicy/Runtime v1.6/v1.7 and combat updates v1.8/v1.9; no existing combat sources are replaced.
- CMake warning flags now support MSVC (`/W4 /WX`) and GCC/Clang (`-Wall -Wextra -Wpedantic -Werror`).
- C++17 Release, strict warning, `-fno-exceptions` and ASan/UBSan checks: 3/3 PASS.

Unreal UHT/UBT/PIE, Blueprint compilation and Windows packaging remain unverified because the accessible repository snapshot lacks `.uproject`, Target.cs and Build.cs. Actual actors, vehicle movement, NavMesh paths, shelters and animations still require project-side wiring.
