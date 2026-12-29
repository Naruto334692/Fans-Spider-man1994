# Web City Chronicles v2.4 — incremental source overlay

Target: current `main` branch after v2.3. Adds the Enemy Squad Policy and Blueprint-facing `UEnemySquadTacticsSubsystem`.

This is an incremental source overlay, not a standalone Unreal project. Apply it over the current repository checkout. It does not reconstruct or replace the historical v2.3 patch archive.

Build the portable code from `PrototypeModules/EnemySquadPolicy` and run the test suite as described in its README. See `Design/EnemySquadTactics_v2.4_RU.md` for Blueprint/BT/StateTree integration guidance.
