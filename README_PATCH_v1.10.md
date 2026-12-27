# Web City Chronicles v1.10 — incremental city-agent overlay

This patch targets the current repository main after v1.9. It adds route-selection and behavior policy for city agents without replacing the existing v1.8 combat reliability update or v1.9 combat animation routing.

Copy the archive contents over a checkout of the current `main` branch. Existing v1.6/v1.7 city-activity and v1.8/v1.9 combat sources remain part of the target repository; this overlay only adds the agent-routing subsystem and extends the portable CityActivityPolicy CMake module.

- `PrototypeModules/CityActivityPolicy` contains the base city policy/runtime plus v1.10 agent policy and all three CTest suites.
- `Source/WebCityChronicles` contains only the new agent policy mirror and Blueprint-facing `UCityAgentSubsystem`.
- `Design/CityAgents_v1.10_RU.md` contains wiring instructions and limitations.

This is an incremental source overlay, not a standalone Unreal project. There is no verified Windows EXE in this package.
