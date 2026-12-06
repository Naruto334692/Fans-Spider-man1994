#include "webcity/EncounterDirector.h"

#include <cmath>
#include <utility>

namespace webcity {

EncounterDirector::EncounterDirector(EncounterConfig config)
    : config_(std::move(config)) {}

bool EncounterDirector::ValidateConfig(std::string* error) const {
    const auto fail = [error](const char* message) {
        if (error != nullptr) {
            *error = message;
        }
        return false;
    };

    if (config_.waves.empty()) {
        return fail("Encounter must contain at least one wave.");
    }
    if (!std::isfinite(config_.spawnRetryDelaySeconds) ||
        config_.spawnRetryDelaySeconds <= 0.0F) {
        return fail("Spawn retry delay must be a finite value greater than zero.");
    }

    for (std::size_t waveIndex = 0; waveIndex < config_.waves.size(); ++waveIndex) {
        const EncounterWave& wave = config_.waves[waveIndex];
        if (wave.enemyArchetypes.empty()) {
            return fail("Every wave must contain at least one enemy.");
        }
        if (wave.maxSimultaneousEnemies == 0) {
            return fail("Max simultaneous enemies must be at least one.");
        }
        if (!std::isfinite(wave.spawnIntervalSeconds) || wave.spawnIntervalSeconds < 0.0F) {
            return fail("Spawn interval must be a finite non-negative value.");
        }
        if (!std::isfinite(wave.intermissionSeconds) || wave.intermissionSeconds < 0.0F) {
            return fail("Intermission duration must be a finite non-negative value.");
        }
        for (const std::string& archetypeId : wave.enemyArchetypes) {
            if (archetypeId.empty()) {
                return fail("Enemy archetype identifiers cannot be empty.");
            }
        }
    }

    if (error != nullptr) {
        error->clear();
    }
    return true;
}

bool EncounterDirector::Start(std::string* error) {
    if (!ValidateConfig(error)) {
        state_ = EncounterState::Ready;
        return false;
    }

    currentWaveIndex_ = 0;
    nextSpawnOrdinal_ = 1;
    state_ = EncounterState::Running;
    BeginCurrentWave();
    return true;
}

void EncounterDirector::Reset() {
    state_ = EncounterState::Ready;
    currentWaveIndex_ = 0;
    nextSpawnIndex_ = 0;
    nextSpawnOrdinal_ = 1;
    spawnTimerSeconds_ = 0.0F;
    intermissionTimerSeconds_ = 0.0F;
}

void EncounterDirector::BeginCurrentWave() {
    nextSpawnIndex_ = 0;
    spawnTimerSeconds_ = 0.0F;
    intermissionTimerSeconds_ = 0.0F;
    state_ = EncounterState::Running;
}

void EncounterDirector::AdvanceAfterIntermission() {
    ++currentWaveIndex_;
    if (currentWaveIndex_ >= config_.waves.size()) {
        state_ = EncounterState::Complete;
        return;
    }
    BeginCurrentWave();
}

void EncounterDirector::Tick(float deltaSeconds,
                             std::size_t livingEnemyCount,
                             const SpawnFunction& spawnEnemy) {
    if (!std::isfinite(deltaSeconds) || deltaSeconds < 0.0F) {
        return;
    }

    if (state_ == EncounterState::Intermission) {
        intermissionTimerSeconds_ -= deltaSeconds;
        if (intermissionTimerSeconds_ <= 0.0F) {
            AdvanceAfterIntermission();
        }
        return;
    }

    if (state_ != EncounterState::Running) {
        return;
    }

    const EncounterWave& wave = config_.waves[currentWaveIndex_];
    if (nextSpawnIndex_ >= wave.enemyArchetypes.size()) {
        if (livingEnemyCount == 0) {
            if (currentWaveIndex_ + 1 >= config_.waves.size()) {
                state_ = EncounterState::Complete;
            } else {
                state_ = EncounterState::Intermission;
                intermissionTimerSeconds_ = wave.intermissionSeconds;
                if (intermissionTimerSeconds_ <= 0.0F) {
                    AdvanceAfterIntermission();
                }
            }
        }
        return;
    }

    // Pause the spawn timer while the encounter has reached its active cap.
    if (livingEnemyCount >= wave.maxSimultaneousEnemies) {
        return;
    }

    spawnTimerSeconds_ -= deltaSeconds;
    if (spawnTimerSeconds_ > 0.0F) {
        return;
    }

    const EnemySpawnRequest request{
        wave.enemyArchetypes[nextSpawnIndex_],
        currentWaveIndex_ + 1,
        nextSpawnOrdinal_
    };

    // A failed spawn is retried later; the pending enemy is not discarded.
    if (spawnEnemy && spawnEnemy(request)) {
        ++nextSpawnIndex_;
        ++nextSpawnOrdinal_;
        spawnTimerSeconds_ = wave.spawnIntervalSeconds;
    } else {
        spawnTimerSeconds_ = config_.spawnRetryDelaySeconds;
    }
}

EncounterState EncounterDirector::GetState() const noexcept {
    return state_;
}

std::size_t EncounterDirector::GetCurrentWaveNumber() const noexcept {
    if (state_ == EncounterState::Ready || config_.waves.empty()) {
        return 0;
    }
    return currentWaveIndex_ < config_.waves.size() ? currentWaveIndex_ + 1 : config_.waves.size();
}

std::size_t EncounterDirector::GetPendingSpawnCount() const noexcept {
    if (state_ != EncounterState::Running || currentWaveIndex_ >= config_.waves.size()) {
        return 0;
    }
    const std::size_t total = config_.waves[currentWaveIndex_].enemyArchetypes.size();
    return nextSpawnIndex_ <= total ? total - nextSpawnIndex_ : 0;
}

std::size_t EncounterDirector::GetTotalWaveCount() const noexcept {
    return config_.waves.size();
}

} // namespace webcity
