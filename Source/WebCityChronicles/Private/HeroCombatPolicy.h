#pragma once
#include <cstdint>
namespace webcity {
struct CombatConfig {
 std::uint32_t combo_window_ms{900};
 std::uint32_t counter_window_ms{650};
 std::uint32_t web_snare_ms{1800};
 std::uint32_t takedown_min_stun_ms{700};
 std::uint32_t takedown_lock_ms{1200};
 std::uint8_t max_combo{3};
};
struct CombatState {
 std::uint8_t combo{0};
 std::uint64_t last_hit_ms{0};
 std::uint64_t counter_until_ms{0};
 std::uint64_t snared_until_ms{0};
 std::uint64_t stunned_until_ms{0};
 std::uint64_t takedown_until_ms{0};
 bool takedown_consumed{false};
};
enum class HitResult : std::uint8_t { Ignored, Started, Continued, Finisher };
class HeroCombatPolicy {
public:
 explicit HeroCombatPolicy(CombatConfig config = {}) noexcept;
 bool is_valid() const noexcept;
 HitResult register_hit(CombatState&, std::uint64_t) const noexcept;
 void register_dodge(CombatState&, std::uint64_t) const noexcept;
 bool consume_counter(CombatState&, std::uint64_t) const noexcept;
 void apply_web_snare(CombatState&, std::uint64_t) const noexcept;
 void apply_stun(CombatState&, std::uint64_t, std::uint32_t) const noexcept;
 bool can_counter(const CombatState&, std::uint64_t) const noexcept;
 bool can_web_takedown(const CombatState&, std::uint64_t) const noexcept;
 bool begin_web_takedown(CombatState&, std::uint64_t) const noexcept;
 bool is_takedown_active(const CombatState&, std::uint64_t) const noexcept;
 bool is_snared(const CombatState&, std::uint64_t) const noexcept;
 bool is_stunned(const CombatState&, std::uint64_t) const noexcept;
private:
 CombatConfig config_;
 bool valid_config_{false};
};
}
