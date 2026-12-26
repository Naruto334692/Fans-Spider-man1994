#pragma once
#include <cstdint>

namespace webcity {

enum class PresentationEvent : std::uint8_t {
    ComboStep, ComboFinisher, CounterWindowOpened, CounterAttackStarted,
    HeroHitConnected, WebSnareApplied, StunApplied, WebTakedownStarted
};

enum class MontageCue : std::uint8_t {
    None, ComboStep, ComboFinisher, CounterReady, CounterAttack,
    HitReact, CounterReact, WebSnareReact, StunReact,
    WebTakedownHero, WebTakedownVictim
};

struct PresentationPlan {
    MontageCue hero_cue{MontageCue::None};
    MontageCue target_cue{MontageCue::None};
    std::uint8_t priority{0};
    bool emit_hud_cue{false};
};

class CombatPresentationPolicy {
public:
    // ComboStep supports only the non-finisher steps (1 and 2).
    static bool make_plan(PresentationEvent event, std::uint8_t combo_count,
                          PresentationPlan& out) noexcept;
};
}
