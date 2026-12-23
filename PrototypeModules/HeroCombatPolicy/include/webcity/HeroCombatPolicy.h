#pragma once
#include <cstdint>

namespace webcity {
struct CombatConfig {
    std::uint32_t combo_window_ms{900};
    std::uint32_t counter_window_ms{650};
    std::uint32_t web_snare_ms{1800};
    std::uint32_t takedown_min_stun_ms{700};
    std::uint8_t max_combo{3};
};
struct CombatState {
    std::uint8_t combo{0};
    std::uint64_t last_hit_ms{0};
    std::uint64_t counter_until_ms{0};
    std::uint64_t snared_until_ms{0};
    std::uint64_t stunned_until_ms{0};
};
enum class HitResult : std::uint8_t { Ignored, Started, Continued, Finisher };
class HeroCombatPolicy {
public:
    explicit HeroCombatPolicy(CombatConfig config = {});
    HitResult register_hit(CombatState& state, std::uint64_t now_ms) const;
    void register_dodge(CombatState& state, std::uint64_t now_ms) const;
    void apply_web_snare(CombatState& state, std::uint64_t now_ms) const;
    void apply_stun(CombatState& state, std::uint64_t now_ms, std::uint32_t duration_ms) const;
    bool can_counter(const CombatState& state, std::uint64_t now_ms) const;
    bool can_web_takedown(const CombatState& state, std::uint64_t now_ms) const;
    bool is_snared(const CombatState& state, std::uint64_t now_ms) const;
    bool is_stunned(const CombatState& state, std::uint64_t now_ms) const;
private:
    CombatConfig config_;
};
}
