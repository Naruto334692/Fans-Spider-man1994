#pragma once
#include <cstdint>
#include <vector>

namespace webcity {

enum class AttackType : std::uint8_t { Light, Heavy, Aerial, Web };
enum class HitRegistration : std::uint8_t { Registered, InvalidWindow, InvalidTarget, DuplicateTarget, TargetLimitReached };

struct AttackWindow {
    std::uint64_t id{0};
    AttackType type{AttackType::Light};
    float base_damage{0.0f};
    float damage_multiplier{1.0f};
    std::uint32_t max_targets{1};
    std::vector<std::uint64_t> registered_targets;
    bool active{false};
};

class CombatHitPolicy {
public:
    static bool begin_window(AttackWindow& window, std::uint64_t id, AttackType type,
                             float base_damage, float damage_multiplier,
                             std::uint32_t max_targets) noexcept;
    static HitRegistration register_target(AttackWindow& window, std::uint64_t target_id) noexcept;
    static void end_window(AttackWindow& window) noexcept;
    static float damage_for_window(const AttackWindow& window) noexcept;
};
}
