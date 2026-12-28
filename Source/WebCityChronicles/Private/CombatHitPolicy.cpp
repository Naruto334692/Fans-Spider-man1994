#include "webcity/CombatHitPolicy.h"
#include <algorithm>
#include <cmath>

namespace webcity {
namespace {
float attack_scale(AttackType type) noexcept {
    switch (type) {
    case AttackType::Light: return 1.0f;
    case AttackType::Heavy: return 1.6f;
    case AttackType::Aerial: return 1.25f;
    case AttackType::Web: return 0.65f;
    }
    return 0.0f;
}
}

bool CombatHitPolicy::begin_window(AttackWindow& window, std::uint64_t id, AttackType type,
                                   float base_damage, float damage_multiplier,
                                   std::uint32_t max_targets) noexcept {
    const float scale = attack_scale(type);
    if (id == 0 || !std::isfinite(base_damage) || !std::isfinite(damage_multiplier) ||
        base_damage <= 0.0f || damage_multiplier <= 0.0f || max_targets == 0 || scale <= 0.0f) {
        end_window(window);
        return false;
    }
    window.id = id;
    window.type = type;
    window.base_damage = base_damage;
    window.damage_multiplier = damage_multiplier;
    window.max_targets = max_targets;
    window.registered_targets.clear();
    window.active = true;
    return true;
}

HitRegistration CombatHitPolicy::register_target(AttackWindow& window, std::uint64_t target_id) noexcept {
    if (!window.active || window.id == 0) return HitRegistration::InvalidWindow;
    if (target_id == 0) return HitRegistration::InvalidTarget;
    if (std::find(window.registered_targets.begin(), window.registered_targets.end(), target_id) !=
        window.registered_targets.end()) return HitRegistration::DuplicateTarget;
    if (window.registered_targets.size() >= window.max_targets) return HitRegistration::TargetLimitReached;
    window.registered_targets.push_back(target_id);
    return HitRegistration::Registered;
}

void CombatHitPolicy::end_window(AttackWindow& window) noexcept {
    window.active = false;
    window.registered_targets.clear();
}

float CombatHitPolicy::damage_for_window(const AttackWindow& window) noexcept {
    if (!window.active || window.id == 0 || !std::isfinite(window.base_damage) ||
        !std::isfinite(window.damage_multiplier)) return 0.0f;
    const float scale = attack_scale(window.type);
    if (scale <= 0.0f) return 0.0f;
    const float damage = window.base_damage * window.damage_multiplier * scale;
    return std::isfinite(damage) ? damage : 0.0f;
}
}
