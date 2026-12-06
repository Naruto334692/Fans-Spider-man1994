#include "webcity/EncounterDirector.h"

#include <cmath>
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

namespace {

int failures = 0;

void Check(bool condition, const char* message) {
    if (!condition) {
        ++failures;
        std::cerr << "FAIL: " << message << '\n';
    }
}

webcity::EncounterConfig MakeConfig() {
    webcity::EncounterWave first;
    first.enemyArchetypes = {"StreetRunner", "TechShooter", "ArmoredBruiser"};
    first.maxSimultaneousEnemies = 2;
    first.spawnIntervalSeconds = 0.5F;
    first.intermissionSeconds = 1.0F;

    webcity::EncounterWave second;
    second.enemyArchetypes = {"WebDisruptor"};
    second.maxSimultaneousEnemies = 1;
    second.spawnIntervalSeconds = 0.0F;
    second.intermissionSeconds = 0.0F;

    return {{first, second}, 0.25F};
}

void TestRejectsInvalidConfiguration() {
    webcity::EncounterDirector empty({});
    std::string error;
    Check(!empty.Start(&error), "empty encounter must be rejected");
    Check(!error.empty(), "invalid configuration should explain the problem");

    auto config = MakeConfig();
    config.waves.front().maxSimultaneousEnemies = 0;
    webcity::EncounterDirector zeroCap(config);
    Check(!zeroCap.Start(), "zero active-enemy cap must be rejected");
}

void TestSpawnCapAndPendingQueue() {
    webcity::EncounterDirector director(MakeConfig());
    Check(director.Start(), "valid encounter should start");

    std::vector<webcity::EnemySpawnRequest> spawned;
    const auto spawn = [&spawned](const webcity::EnemySpawnRequest& request) {
        spawned.push_back(request);
        return true;
    };

    director.Tick(0.0F, 0, spawn);
    Check(spawned.size() == 1, "first enemy should spawn immediately");
    Check(director.GetPendingSpawnCount() == 2, "two enemies should remain pending");

    director.Tick(1.0F, 2, spawn);
    Check(spawned.size() == 1, "director must pause at active-enemy cap");

    director.Tick(0.5F, 1, spawn);
    Check(spawned.size() == 2, "next enemy should spawn when a slot opens");
    Check(spawned.back().waveNumber == 1, "spawn request should carry one-based wave number");
    Check(spawned.back().spawnOrdinal == 2, "spawn ordinal should increase monotonically");
}

void TestFailedSpawnIsRetried() {
    webcity::EncounterDirector director(MakeConfig());
    Check(director.Start(), "encounter should start before retry test");
    int attempts = 0;
    const auto spawn = [&attempts](const webcity::EnemySpawnRequest&) {
        ++attempts;
        return attempts > 1;
    };

    director.Tick(0.0F, 0, spawn);
    Check(attempts == 1, "first spawn attempt should occur immediately");
    Check(director.GetPendingSpawnCount() == 3, "failed spawn must remain pending");

    director.Tick(0.1F, 0, spawn);
    Check(attempts == 1, "retry delay should prevent an immediate second attempt");
    director.Tick(0.15F, 0, spawn);
    Check(attempts == 2, "failed spawn should retry after configured delay");
    Check(director.GetPendingSpawnCount() == 2, "successful retry should remove one pending spawn");
}

void TestWaveTransitionAndCompletion() {
    webcity::EncounterDirector director(MakeConfig());
    Check(director.Start(), "encounter should start for wave transition test");
    std::vector<webcity::EnemySpawnRequest> spawned;
    const auto spawn = [&spawned](const webcity::EnemySpawnRequest& request) {
        spawned.push_back(request);
        return true;
    };

    director.Tick(0.0F, 0, spawn); // wave 1, enemy 1
    director.Tick(0.5F, 0, spawn); // wave 1, enemy 2
    director.Tick(0.5F, 0, spawn); // wave 1, enemy 3
    Check(director.GetPendingSpawnCount() == 0, "all wave-one enemies should be queued out");
    Check(director.GetState() == webcity::EncounterState::Running,
          "wave remains active while spawned enemies are alive");

    director.Tick(0.1F, 1, spawn);
    Check(director.GetState() == webcity::EncounterState::Running,
          "wave must not end while an enemy remains alive");
    director.Tick(0.1F, 0, spawn);
    Check(director.GetState() == webcity::EncounterState::Intermission,
          "wave should enter intermission when all enemies are defeated");

    director.Tick(0.99F, 0, spawn);
    Check(director.GetCurrentWaveNumber() == 1, "intermission should not end too early");
    director.Tick(0.01F, 0, spawn);
    Check(director.GetCurrentWaveNumber() == 2, "second wave should begin after intermission");

    director.Tick(0.0F, 0, spawn);
    Check(spawned.size() == 4, "second wave should spawn its configured enemy");
    Check(spawned.back().waveNumber == 2, "second-wave request should be correctly tagged");
    director.Tick(0.0F, 0, spawn);
    Check(director.GetState() == webcity::EncounterState::Complete,
          "encounter should complete after final enemy is defeated");
}

void TestInvalidDeltaIsIgnored() {
    webcity::EncounterDirector director(MakeConfig());
    Check(director.Start(), "encounter should start for delta validation test");
    int attempts = 0;
    const auto spawn = [&attempts](const webcity::EnemySpawnRequest&) {
        ++attempts;
        return true;
    };
    director.Tick(-1.0F, 0, spawn);
    director.Tick(std::nanf(""), 0, spawn);
    Check(attempts == 0, "negative and NaN delta values must be ignored");
}

} // namespace

int main() {
    TestRejectsInvalidConfiguration();
    TestSpawnCapAndPendingQueue();
    TestFailedSpawnIsRetried();
    TestWaveTransitionAndCompletion();
    TestInvalidDeltaIsIgnored();

    if (failures != 0) {
        std::cerr << failures << " test assertion(s) failed.\n";
        return EXIT_FAILURE;
    }
    std::cout << "All EncounterDirector tests passed.\n";
    return EXIT_SUCCESS;
}
