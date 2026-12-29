# Enemy Squad Policy — v2.4

Portable C++17 batch policy for coordinating a small group of enemies. The module returns decisions; it does not move Actors, play Montages, apply damage or spawn enemies.

## Decisions

- `Attack`: one of the currently available simultaneous attack slots is granted now.
- `QueuedAttack`: the member is eligible but must wait; `retry_after_ms` is a bounded scheduling hint. Re-evaluate the squad when the delay expires rather than starting an attack from a stale result.
- `Flank`: move to a prevalidated flank point; no attack starts in the same decision.
- `RangedSupport`: hold/reposition within the configured support envelope; this action does not itself fire a projectile.
- `Guard`, `Recover`, `Retreat`, `Reposition` and `Inactive` cover defensive, recovery and invalid/unavailable states.

## Coordination rules

1. An existing committed attack is preserved and counted first, unless that member is dead or stunned. The policy never re-triggers its attack montage.
2. New attack slots are prioritized by boss phase telegraph, threat priority, distance, then stable member ID.
3. New attacks never exceed `max_simultaneous_attackers`; remaining eligible members are queued with a bounded delay.
4. A non-ranged member with a prevalidated flank path can receive one of the configured flank slots.
5. Non-boss members at or below the retreat-health threshold retreat before starting a new attack.
6. Ranged members reposition outside their configured range envelope and only become attack candidates with a clear shot and sufficient stamina.
7. Duplicate/zero member IDs, dead actors, invalid archetypes and out-of-range health/stamina values cannot consume attack slots.

Committed attacks already in progress are not forcibly cancelled to meet the configured limit. If the game enters the subsystem with more committed attacks than the limit, all such attacks are preserved and no additional attack starts until capacity becomes available.

## Build and test

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

GCC/Clang use `-Wall -Wextra -Wpedantic -Werror -fno-exceptions`; MSVC uses `/W4 /WX`.

## Unreal adapter

`UEnemySquadTacticsSubsystem` exposes one batch decision function to Blueprints/Behavior Trees/StateTree. Call it from a squad manager or BT Service on a controlled update cadence, not once per Actor Tick. The BT/StateTree/AI Controller must execute movement, schedule queued attacks, play animations, consume stamina and apply damage. The current repository snapshot does not contain project scaffolding, so UHT/UBT compilation remains unverified.
