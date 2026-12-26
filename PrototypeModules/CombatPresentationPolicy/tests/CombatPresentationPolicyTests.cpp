#include "webcity/CombatPresentationPolicy.h"
#include <cstdlib>
#include <iostream>
using namespace webcity;
#define CHECK(c,m) do { if (!(c)) { std::cerr << "FAIL: " << m << '\n'; return EXIT_FAILURE; } } while (false)
int main() {
    PresentationPlan p;
    CHECK(CombatPresentationPolicy::make_plan(PresentationEvent::ComboStep, 1, p), "combo step 1 maps");
    CHECK(p.hero_cue == MontageCue::ComboStep && p.target_cue == MontageCue::None, "combo montage maps to hero only");
    CHECK(p.emit_hud_cue && p.priority == 1, "combo step carries HUD and priority");
    CHECK(CombatPresentationPolicy::make_plan(PresentationEvent::ComboStep, 2, p), "combo step 2 maps");
    CHECK(!CombatPresentationPolicy::make_plan(PresentationEvent::ComboStep, 3, p), "finisher cannot be misclassified as combo step");
    CHECK(p.hero_cue == MontageCue::None && !p.emit_hud_cue, "invalid mapping resets output plan");
    CHECK(CombatPresentationPolicy::make_plan(PresentationEvent::ComboFinisher, 3, p), "finisher maps");
    CHECK(p.hero_cue == MontageCue::ComboFinisher && p.priority == 3, "finisher cue and priority");
    CHECK(CombatPresentationPolicy::make_plan(PresentationEvent::CounterWindowOpened, 0, p), "counter-ready cue maps");
    CHECK(p.hero_cue == MontageCue::CounterReady, "counter-ready belongs to hero");
    CHECK(CombatPresentationPolicy::make_plan(PresentationEvent::CounterAttackStarted, 0, p), "counterattack maps");
    CHECK(p.hero_cue == MontageCue::CounterAttack && p.target_cue == MontageCue::CounterReact, "counter plays on both actors");
    CHECK(CombatPresentationPolicy::make_plan(PresentationEvent::HeroHitConnected, 0, p), "connected hit maps");
    CHECK(p.target_cue == MontageCue::HitReact && p.hero_cue == MontageCue::None, "hit reaction belongs to victim");
    CHECK(CombatPresentationPolicy::make_plan(PresentationEvent::WebSnareApplied, 0, p), "snare maps");
    CHECK(p.target_cue == MontageCue::WebSnareReact, "snare reaction targets victim");
    CHECK(CombatPresentationPolicy::make_plan(PresentationEvent::StunApplied, 0, p), "stun maps");
    CHECK(p.target_cue == MontageCue::StunReact && p.priority == 5, "stun reaction priority");
    CHECK(CombatPresentationPolicy::make_plan(PresentationEvent::WebTakedownStarted, 0, p), "takedown maps");
    CHECK(p.hero_cue == MontageCue::WebTakedownHero && p.target_cue == MontageCue::WebTakedownVictim, "takedown syncs two actors");
    CHECK(p.priority == 6 && p.emit_hud_cue, "takedown HUD cue and priority");
    std::cout << "CombatPresentationPolicyTests: all checks passed\n";
    return EXIT_SUCCESS;
}
