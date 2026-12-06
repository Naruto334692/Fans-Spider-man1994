#pragma once

#include <cstddef>
#include <cstdint>
#include <functional>
#include <string>
#include <vector>

namespace webcity {

enum class EncounterState {
    Ready,
    Running,
    Intermission,
    Complete
};

struct EncounterWave {
    std::vector<std::string> enemyArchetypes;
    std::size_t maxSimultaneousEnemies{2};
    float spawnIntervalSeconds{0.75F};
    float intermissionSeconds{3.0F};
};

struct EncounterConfig {
    std::vector<EncounterWave> waves;
    float spawnRetryDelaySeconds{0.25F};
};

struct EnemySpawnRequest {
    std::string archetypeId;
    std::size_t waveNumber{0}; // One-based for UI/logging.
    std::uint32_t spawnOrdinal{0};
};

class EncounterDirector final {
public:
    using SpawnFunction = std::function<bool(const EnemySpawnRequest&)>;

    explicit EncounterDirector(EncounterConfig config);

    // Returns false and optionally describes the problem when config is invalid.
    bool Start(std::string* error = nullptr);
    void Reset();

    // Call once per world tick. livingEnemyCount must include enemies already
    // spawned by this encounter and not yet defeated/destroyed.
    void Tick(float deltaSeconds,
              std::size_t livingEnemyCount,
              const SpawnFunction& spawnEnemy);

    EncounterState GetState() const noexcept;
    std::size_t GetCurrentWaveNumber() const noexcept;
    std::size_t GetPendingSpawnCount() const noexcept;
    std::size_t GetTotalWaveCount() const noexcept;

private:
    bool ValidateConfig(std::string* error) const;
    void BeginCurrentWave();
    void AdvanceAfterIntermission();

    EncounterConfig config_;
    EncounterState state_{EncounterState::Ready};
    std::size_t currentWaveIndex_{0};
    std::size_t nextSpawnIndex_{0};
    std::uint32_t nextSpawnOrdinal_{1};
    float spawnTimerSeconds_{0.0F};
    float intermissionTimerSeconds_{0.0F};
};

} // namespace webcity
