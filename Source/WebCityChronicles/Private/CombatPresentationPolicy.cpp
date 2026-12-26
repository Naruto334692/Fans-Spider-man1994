#include "webcity/CombatPresentationPolicy.h"

namespace webcity {

bool CombatPresentationPolicy::make_plan(PresentationEvent event,
                                         std::uint8_t combo_count,
                                         PresentationPlan& out) noexcept {
    out = {};
    switch (event) {
    case PresentationEvent::ComboStep:
        if (combo_count < 1 || combo_count > 2) return false;
        out.hero_cue = MontageCue::ComboStep;
        out.priority = 1;
        out.emit_hud_cue = true;
        return true;
    case PresentationEvent::ComboFinisher:
        out.hero_cue = MontageCue::ComboFinisher;
        out.priority = 3;
        out.emit_hud_cue = true;
        return true;
    case PresentationEvent::CounterWindowOpened:
        out.hero_cue = MontageCue::CounterReady;
        out.priority = 2;
        out.emit_hud_cue = true;
        return true;
    case PresentationEvent::CounterAttackStarted:
        out.hero_cue = MontageCue::CounterAttack;
        out.target_cue = MontageCue::CounterReact;
        out.priority = 4;
        out.emit_hud_cue = true;
        return true;
    case PresentationEvent::HeroHitConnected:
        out.target_cue = MontageCue::HitReact;
        out.priority = 2;
        out.emit_hud_cue = true;
        return true;
    case PresentationEvent::WebSnareApplied:
        out.target_cue = MontageCue::WebSnareReact;
        out.priority = 4;
        out.emit_hud_cue = true;
        return true;
    case PresentationEvent::StunApplied:
        out.target_cue = MontageCue::StunReact;
        out.priority = 5;
        out.emit_hud_cue = true;
        return true;
    case PresentationEvent::WebTakedownStarted:
        out.hero_cue = MontageCue::WebTakedownHero;
        out.target_cue = MontageCue::WebTakedownVictim;
        out.priority = 6;
        out.emit_hud_cue = true;
        return true;
    }
    return false;
}
}
