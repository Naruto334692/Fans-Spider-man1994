#include "webcity/HeroCombatPolicy.h"
#include <algorithm>
#include <stdexcept>

namespace webcity {
HeroCombatPolicy::HeroCombatPolicy(CombatConfig config) : config_(config) {
    if (config_.combo_window_ms == 0 || config_.counter_window_ms == 0 ||
        config_.web_snare_ms == 0 || config_.takedown_min_stun_ms == 0 ||
        config_.max_combo < 2) throw std::invalid_argument("invalid combat policy configuration");
}
HitResult HeroCombatPolicy::register_hit(CombatState& s, std::uint64_t now) const {
    if (s.stunned_until_ms > now || s.snared_until_ms > now) return HitResult::Ignored;
    const bool chain = s.combo > 0 && now >= s.last_hit_ms && now - s.last_hit_ms <= config_.combo_window_ms;
    // A finisher closes the current chain. The next connected hit starts a fresh chain.
    if (!chain || s.combo >= config_.max_combo) {
        s.combo = 1;
        s.last_hit_ms = now;
        return HitResult::Started;
    }
    ++s.combo;
    s.last_hit_ms = now;
    return s.combo == config_.max_combo ? HitResult::Finisher : HitResult::Continued;
}
void HeroCombatPolicy::register_dodge(CombatState& s, std::uint64_t now) const { s.counter_until_ms = now + config_.counter_window_ms; }
void HeroCombatPolicy::apply_web_snare(CombatState& s, std::uint64_t now) const { s.snared_until_ms = std::max(s.snared_until_ms, now + config_.web_snare_ms); }
void HeroCombatPolicy::apply_stun(CombatState& s, std::uint64_t now, std::uint32_t duration) const { s.stunned_until_ms = std::max(s.stunned_until_ms, now + duration); }
bool HeroCombatPolicy::can_counter(const CombatState& s, std::uint64_t now) const { return now <= s.counter_until_ms && s.counter_until_ms != 0; }
bool HeroCombatPolicy::can_web_takedown(const CombatState& s, std::uint64_t now) const { return s.stunned_until_ms > now && s.stunned_until_ms - now >= config_.takedown_min_stun_ms; }
bool HeroCombatPolicy::is_snared(const CombatState& s, std::uint64_t now) const { return s.snared_until_ms > now; }
bool HeroCombatPolicy::is_stunned(const CombatState& s, std::uint64_t now) const { return s.stunned_until_ms > now; }
}
