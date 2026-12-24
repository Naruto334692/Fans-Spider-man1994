#include "webcity/HeroCombatPolicy.h"
#include <cstdlib>
#include <iostream>
#include <stdexcept>
using namespace webcity;
static void check(bool v, const char* m) { if (!v) throw std::runtime_error(m); }
int main() {
 try {
  HeroCombatPolicy p; CombatState s;
  check(p.register_hit(s, 100) == HitResult::Started, "first hit starts combo");
  check(p.register_hit(s, 500) == HitResult::Continued, "combo chains in window");
  check(p.register_hit(s, 800) == HitResult::Finisher, "third hit is finisher");
  check(p.register_hit(s, 850) == HitResult::Started, "hit after finisher starts a fresh chain");
  check(p.register_hit(s, 1801) == HitResult::Started, "expired combo resets");
  p.register_dodge(s, 2000); check(p.can_counter(s, 2650), "counter window inclusive");
  check(!p.can_counter(s, 2651), "counter window expires");
  p.apply_web_snare(s, 3000); check(p.is_snared(s, 3001), "snare active");
  check(p.register_hit(s, 3001) == HitResult::Ignored, "snared actor cannot attack");
  check(!p.is_snared(s, 4800), "snare expires");
  p.apply_stun(s, 5000, 1200); check(p.can_web_takedown(s, 5000), "long stun allows takedown");
  check(!p.can_web_takedown(s, 5501), "short remaining stun blocks takedown");
  check(p.register_hit(s, 5001) == HitResult::Ignored, "stunned actor cannot attack");
  bool threw=false; try { CombatConfig bad; bad.max_combo=1; HeroCombatPolicy invalid(bad); } catch (const std::invalid_argument&) { threw=true; }
  check(threw, "invalid config rejected");
  std::cout << "HeroCombatPolicyTests: all checks passed\n"; return EXIT_SUCCESS;
 } catch (const std::exception& e) { std::cerr << "FAIL: " << e.what() << '\n'; return EXIT_FAILURE; }
}
