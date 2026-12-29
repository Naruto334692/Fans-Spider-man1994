# Fans-Spider-man1994 — Web City Chronicles

Unofficial fan-made Unreal Engine 5.3 source prototype for PC. Not an official Marvel product; protected character models, voices and music are not included.

## Latest incremental update: v2.3 enemy combat AI

The v2.3 patch adds portable C++17 EnemyCombatAIPolicy and the Blueprint-facing UEnemyCombatAIComponent. Four archetypes are supported: Grunt, Ranged, Bruiser and Boss. The policy chooses Wait, Recover, Block, Dodge, Counter, Attack, Reposition or Retreat using distance, line of sight, hero attack telegraph/active state, threat type, stun, airborne state, health and stamina. Bosses use three health phases (66% and 33% thresholds) with phase-specific attack telegraphs and cooldowns. The component has no per-frame Tick; call EvaluateCombatDecision from a Behavior Tree Service or StateTree task and execute the returned decision in your AI Controller/Blueprint. See Design/EnemyCombatAI_v2.3_RU.md and release/v2.3/.

To reconstruct the cumulative v2.2+v2.3 archive, run `python Scripts/reassemble_v23_patch.py`. The script verifies SHA-256, XZ integrity and TAR paths, then writes `release/v2.3/WebCityChronicles_v2.3_enemy_combat_ai.tar.xz`. Extract that overlay at the compatible repository root; run Scripts/apply_v23_enemy_ai.py, Scripts/validate_v23_enemy_ai.py and Scripts/test_v23_patcher.py. Build/test PrototypeModules/EnemyCombatAIPolicy with CMake. This is not a standalone Unreal project or executable. Movement, stamina, montage playback and attacks are executed by Blueprint/AI Controller; UHT/UBT, BT/StateTree runtime and Windows packaging are not verified.

## Latest incremental update: v2.2 enemy reactions

The v2.2 patch adds portable C++17 EnemyReactionPolicy for Flinch, HeavyStagger, AirLaunch, WebBind and Knockdown. Reaction selection runs after positive server-authoritative ApplyDamage and considers attack type, airborne targets and the Boss actor tag. The Blueprint event OnHeroEnemyReactionRequested carries bounded stun/knockback values and an animation-interruption flag; UHeroCombatAnimationComponent selects configurable enemy reaction Montages. Blueprint owns actual LaunchCharacter movement so AI/root motion/arena limits can be respected. See Design/EnemyReactions_v2.2_RU.md and release/v2.2/.

## v2.1 aerial combos

The v2.1 patch adds portable C++17 AerialComboPolicy and Blueprint-facing aerial-combo control in UHeroCombatComponent. A chain advances only after positive ApplyDamage from an Aerial hit window while the owning ACharacter is falling. See release/v2.1/.

## v2.0 combat hit windows

The v2.0 patch adds portable C++17 CombatHitPolicy, UHeroCombatHitWindowNotifyState and Blueprint-callable damage-window APIs in UHeroCombatComponent. See Design/CombatHitWindows_v2.0_RU.md and release/v2.0/.

## Verification limits

Portable CMake/CTest, strict-warning, no-exceptions and ASan/UBSan checks have been run for the incremental modules. Actual UHT/UBT compilation, Blueprint compilation, Editor/PIE, montage playback, enemy health integration, multiplayer RPC/replication and packaged Windows build have not been performed. The repository snapshot lacks root .uproject, Target.cs and Build.cs scaffolding; this repository is source code, not a verified executable.

For public/commercial release involving protected Marvel IP, obtain the appropriate licence or replace those elements with original IP.
