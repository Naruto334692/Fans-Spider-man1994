#include "webcity/CombatHitPolicy.h"
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <limits>
using namespace webcity;
#define CHECK(condition, message) do { if (!(condition)) { std::cerr << "FAIL: " << message << '\n'; return EXIT_FAILURE; } } while (false)
int main() {
    AttackWindow window;
    CHECK(CombatHitPolicy::begin_window(window, 1, AttackType::Light, 10.0f, 1.0f, 1), "open light window");
    CHECK(std::fabs(CombatHitPolicy::damage_for_window(window) - 10.0f) < 0.001f, "light damage scale");
    CHECK(CombatHitPolicy::register_target(window, 101) == HitRegistration::Registered, "first target accepted");
    CHECK(CombatHitPolicy::register_target(window, 101) == HitRegistration::DuplicateTarget, "same target cannot be damaged twice per window");
    CHECK(CombatHitPolicy::register_target(window, 102) == HitRegistration::TargetLimitReached, "target cap enforced");
    CHECK(CombatHitPolicy::register_target(window, 0) == HitRegistration::InvalidTarget, "zero target id rejected");
    CombatHitPolicy::end_window(window);
    CHECK(CombatHitPolicy::damage_for_window(window) == 0.0f, "closed window has no damage");
    CHECK(CombatHitPolicy::register_target(window, 103) == HitRegistration::InvalidWindow, "closed window rejects hits");

    CHECK(CombatHitPolicy::begin_window(window, 2, AttackType::Heavy, 10.0f, 1.0f, 2), "open heavy window");
    CHECK(std::fabs(CombatHitPolicy::damage_for_window(window) - 16.0f) < 0.001f, "heavy attack scale");
    CHECK(CombatHitPolicy::register_target(window, 101) == HitRegistration::Registered, "heavy target one");
    CHECK(CombatHitPolicy::register_target(window, 102) == HitRegistration::Registered, "heavy target two");
    CHECK(CombatHitPolicy::register_target(window, 103) == HitRegistration::TargetLimitReached, "heavy target cap");

    CHECK(CombatHitPolicy::begin_window(window, 3, AttackType::Aerial, 20.0f, 1.2f, 3), "open aerial window");
    CHECK(std::fabs(CombatHitPolicy::damage_for_window(window) - 30.0f) < 0.001f, "aerial scale and multiplier");
    CHECK(CombatHitPolicy::register_target(window, 777) == HitRegistration::Registered, "register target in aerial window");
    CHECK(CombatHitPolicy::begin_window(window, 4, AttackType::Web, 10.0f, 2.0f, 1), "open web window");
    CHECK(CombatHitPolicy::register_target(window, 777) == HitRegistration::Registered, "new window resets duplicate target history");
    CHECK(std::fabs(CombatHitPolicy::damage_for_window(window) - 13.0f) < 0.001f, "web attack scale");

    CHECK(CombatHitPolicy::begin_window(window, 5, AttackType::Light, std::numeric_limits<float>::max(),
                                        std::numeric_limits<float>::max(), 1), "finite large inputs may open");
    CHECK(CombatHitPolicy::damage_for_window(window) == 0.0f, "overflowing product fails closed");

    CHECK(!CombatHitPolicy::begin_window(window, 6, static_cast<AttackType>(255), 10.0f, 1.0f, 1),
          "unknown attack type rejected");

    CHECK(!CombatHitPolicy::begin_window(window, 0, AttackType::Light, 10.0f, 1.0f, 1), "zero window id invalid");
    CHECK(!window.active, "invalid open closes window fail-safe");
    CHECK(!CombatHitPolicy::begin_window(window, 5, AttackType::Light, -1.0f, 1.0f, 1), "negative damage rejected");
    CHECK(!CombatHitPolicy::begin_window(window, 5, AttackType::Light, 10.0f, 0.0f, 1), "zero multiplier rejected");
    CHECK(!CombatHitPolicy::begin_window(window, 5, AttackType::Light, 10.0f, 1.0f, 0), "zero target cap rejected");
    CHECK(!CombatHitPolicy::begin_window(window, 5, AttackType::Light, INFINITY, 1.0f, 1), "infinite damage rejected");

    std::cout << "CombatHitPolicyTests: all checks passed\n";
    return EXIT_SUCCESS;
}
