#include "webcity/HeroCombatPolicy.h"
#include <algorithm>
namespace webcity {
HeroCombatPolicy::HeroCombatPolicy(CombatConfig config) noexcept
 : config_(config),
   valid_config_(config_.combo_window_ms>0 && config_.counter_window_ms>0 &&
                 config_.web_snare_ms>0 && config_.takedown_min_stun_ms>0 &&
                 config_.takedown_lock_ms>0 && config_.max_combo>=2) {}
bool HeroCombatPolicy::is_valid() const noexcept { return valid_config_; }
HitResult HeroCombatPolicy::register_hit(CombatState& s,std::uint64_t now) const noexcept {
 if (!valid_config_ || s.stunned_until_ms>now || s.snared_until_ms>now) return HitResult::Ignored;
 const bool chain=s.combo>0 && now>=s.last_hit_ms && now-s.last_hit_ms<=config_.combo_window_ms;
 if (!chain || s.combo>=config_.max_combo) { s.combo=1; s.last_hit_ms=now; return HitResult::Started; }
 ++s.combo; s.last_hit_ms=now;
 return s.combo==config_.max_combo ? HitResult::Finisher : HitResult::Continued;
}
void HeroCombatPolicy::register_dodge(CombatState& s,std::uint64_t now) const noexcept {
 if (valid_config_) s.counter_until_ms=now+config_.counter_window_ms;
}
bool HeroCombatPolicy::consume_counter(CombatState& s,std::uint64_t now) const noexcept {
 if (!can_counter(s,now)) return false;
 s.counter_until_ms=0; return true;
}
void HeroCombatPolicy::apply_web_snare(CombatState& s,std::uint64_t now) const noexcept {
 if (valid_config_) s.snared_until_ms=std::max(s.snared_until_ms,now+config_.web_snare_ms);
}
void HeroCombatPolicy::apply_stun(CombatState& s,std::uint64_t now,std::uint32_t duration) const noexcept {
 if (!valid_config_ || duration==0) return;
 if (s.stunned_until_ms<=now) s.takedown_consumed=false;
 s.stunned_until_ms=std::max(s.stunned_until_ms,now+duration);
}
bool HeroCombatPolicy::can_counter(const CombatState& s,std::uint64_t now) const noexcept {
 return valid_config_ && s.counter_until_ms!=0 && now<=s.counter_until_ms;
}
bool HeroCombatPolicy::can_web_takedown(const CombatState& s,std::uint64_t now) const noexcept {
 return valid_config_ && !s.takedown_consumed && s.takedown_until_ms<=now &&
        s.stunned_until_ms>now && s.stunned_until_ms-now>=config_.takedown_min_stun_ms;
}
bool HeroCombatPolicy::begin_web_takedown(CombatState& s,std::uint64_t now) const noexcept {
 if (!can_web_takedown(s,now)) return false;
 s.takedown_consumed=true; s.takedown_until_ms=now+config_.takedown_lock_ms;
 s.stunned_until_ms=std::max(s.stunned_until_ms,s.takedown_until_ms);
 return true;
}
bool HeroCombatPolicy::is_takedown_active(const CombatState& s,std::uint64_t now) const noexcept {
 return valid_config_ && s.takedown_until_ms>now;
}
bool HeroCombatPolicy::is_snared(const CombatState& s,std::uint64_t now) const noexcept {
 return valid_config_ && s.snared_until_ms>now;
}
bool HeroCombatPolicy::is_stunned(const CombatState& s,std::uint64_t now) const noexcept {
 return valid_config_ && s.stunned_until_ms>now;
}
}
