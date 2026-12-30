# Fans-Spider-man1994 — Web City Chronicles

Unofficial fan-made Unreal Engine 5.3 source prototype for PC. Not an official Marvel product; protected character models, voices and music are not included.

## Latest incremental update: v2.5 world visuals and physics budget

The v2.5 patch adds portable C++17 `WorldSimulationPolicy` plus Blueprint-facing `UWorldSimulationQualitySubsystem`. It schedules quality and update cadence for interior mapping, cloth, skin shading, grass, hair, asphalt, clouds, leaves, flowers, scales, enemy presentation quality, aerodynamic effects, ball/action/environment secondary physics and screen-space reflections. It uses distance, projected size, visibility, importance and gameplay-critical priority, degrading quality before skipping optional effects. This is a quality/budget scheduler, not a replacement for Unreal shaders, SSR, Chaos, Groom, Niagara or authoritative collision simulation. See `Design/WorldVisualsAndPhysics_v2.5_RU.md` and `release/v2.5/`.

Build the portable module from `PrototypeModules/WorldSimulationPolicy`:

```bash
cmake -S PrototypeModules/WorldSimulationPolicy -B build-world-sim -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build-world-sim --parallel
ctest --test-dir build-world-sim --output-on-failure
```

## v2.4 enemy squad tactics

The v2.4 patch adds portable C++17 `EnemySquadPolicy` and the Blueprint-facing `UEnemySquadTacticsSubsystem`. It coordinates attack slots for Grunt, Ranged, Bruiser and Boss members, queues excess attackers, selects flank/support roles and preserves attacks already in progress. It does not execute movement, Montages, stamina consumption or damage; Behavior Tree/StateTree/AI Controller logic must execute those decisions.

Build the portable module from `PrototypeModules/EnemySquadPolicy`:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

See `Design/EnemySquadTactics_v2.4_RU.md` for the Blueprint and Behavior Tree/StateTree handoff. The local delivery includes ZIP/TAR.XZ incremental overlays with SHA-256 checksums; binary assets are not committed in the GitHub release folder.

## v2.3 enemy combat AI and boss phases

The v2.3 source overlay defines portable C++17 EnemyCombatAIPolicy and the Blueprint-facing UEnemyCombatAIComponent. Four archetypes are supported: Grunt, Ranged, Bruiser and Boss. The policy chooses Wait, Recover, Block, Dodge, Counter, Attack, Reposition or Retreat using distance, line of sight, hero attack telegraph/active state, threat type, stun, airborne state, health and stamina. Bosses use three health phases (66% and 33% thresholds) with phase-specific attack telegraphs and cooldowns. See Design/EnemyCombatAI_v2.3_RU.md and release/v2.3/.

The historical v2.3 archive mirror was removed from the current branch after a reconstruction failed XZ/SHA-256 verification. Do not treat the old parts as a validated executable source archive. The v2.4 patch is an additive change over the current repository state and does not replace v2.3 code.

## v2.2 enemy reactions

The v2.2 patch adds portable C++17 EnemyReactionPolicy for Flinch, HeavyStagger, AirLaunch, WebBind and Knockdown. Reaction selection runs after positive server-authoritative ApplyDamage and considers attack type, airborne targets and the Boss actor tag. See Design/EnemyReactions_v2.2_RU.md and release/v2.2/.

## v2.1 aerial combos

The v2.1 patch adds portable C++17 AerialComboPolicy and Blueprint-facing aerial-combo control in UHeroCombatComponent. A chain advances only after positive ApplyDamage from an Aerial hit window while the owning ACharacter is falling. See release/v2.1/.

## v2.0 combat hit windows

The v2.0 patch adds portable C++17 CombatHitPolicy, UHeroCombatHitWindowNotifyState and Blueprint-callable damage-window APIs in UHeroCombatComponent. See Design/CombatHitWindows_v2.0_RU.md and release/v2.0/.

## Verification limits

Portable CMake/CTest, strict-warning, no-exceptions and ASan/UBSan checks have been run for the incremental modules. Actual UHT/UBT compilation, Blueprint compilation, Editor/PIE, montage playback, enemy health integration, multiplayer RPC/replication and packaged Windows build have not been performed. The repository snapshot lacks root .uproject, Target.cs and Build.cs scaffolding; this repository is source code, not a verified executable.

For public/commercial release involving protected Marvel IP, obtain the appropriate licence or replace those elements with original IP.
