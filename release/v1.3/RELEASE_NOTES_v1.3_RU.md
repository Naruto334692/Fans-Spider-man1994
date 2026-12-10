# Web City Chronicles v1.3 — telegraphed boss attacks

## Added
- Boss attacks now have a visible warning window before impact, followed by one impact check.
- Phase 1 uses a heavy strike; phase 2 alternates sweep and heavy strike.
- Phase 3 cycles ground slam, sweep and heavy strike. Ground slam has larger reach and higher damage, but misses a hero who is airborne at impact.
- Impact rechecks horizontal radius and line of sight; leaving the attack area or taking cover avoids damage.
- Web snare cancels the pending attack; HUD shows the attack cue and countdown.
- Portable C++17 `BossCombatPolicy` is shared between the standalone tested module and Unreal runtime.

## Preserved
All prior cumulative gameplay features: traversal, web swing, Wall Run/Wall Jump, save/load, missions, civilians, city incidents, wave director, enemy archetypes, patrol/search, flanking, ranged cover, group attack slots, enemy telegraphs, combo, Spider-Sense and the three-phase boss.

## Verification limits
Portable CMake/CTest and static checks passed. Unreal Engine 5.3 build, Editor/PIE and Unreal Automation Tests were not run because UE 5.3 is not installed in the preparation environment. This is source code, not a packaged executable.
