#include "webcity/HeroCombatPolicy.h"
#include <cstdlib>
#include <iostream>
using namespace webcity;
#define CHECK(condition,message) do { if (!(condition)) { std::cerr<<"FAIL: "<<message<<'\n'; return EXIT_FAILURE; } } while(false)
int main() {
 HeroCombatPolicy policy;
 CHECK(policy.is_valid(),"default configuration valid");
 CombatState hero;
 CHECK(policy.register_hit(hero,100)==HitResult::Started,"first hit starts combo");
 CHECK(policy.register_hit(hero,500)==HitResult::Continued,"combo chains in window");
 CHECK(policy.register_hit(hero,800)==HitResult::Finisher,"third hit is finisher");
 CHECK(policy.register_hit(hero,850)==HitResult::Started,"hit after finisher starts fresh chain");
 CHECK(policy.register_hit(hero,1801)==HitResult::Started,"expired combo resets");
 policy.register_dodge(hero,2000);
 CHECK(policy.can_counter(hero,2650),"counter window inclusive");
 CHECK(policy.consume_counter(hero,2650),"counter consumed once");
 CHECK(!policy.consume_counter(hero,2650),"counter cannot be consumed twice");
 policy.register_dodge(hero,3000);
 CHECK(!policy.consume_counter(hero,3651),"expired counter rejected");
 CombatState target;
 policy.apply_web_snare(target,4000);
 CHECK(policy.is_snared(target,4001),"snare active");
 CHECK(policy.register_hit(target,4001)==HitResult::Ignored,"snared target cannot attack");
 CHECK(!policy.is_snared(target,5800),"snare expires");
 policy.apply_stun(target,6000,2500);
 CHECK(policy.can_web_takedown(target,6000),"sufficient stun allows takedown");
 CHECK(policy.begin_web_takedown(target,6000),"takedown starts");
 CHECK(policy.is_takedown_active(target,6001),"takedown lock active");
 CHECK(!policy.can_web_takedown(target,6001),"duplicate takedown blocked during lock");
 CHECK(!policy.begin_web_takedown(target,6001),"takedown cannot restart during lock");
 CHECK(!policy.is_takedown_active(target,7200),"takedown lock expires at boundary");
 CHECK(!policy.can_web_takedown(target,7200),"same stun episode cannot be used twice");
 policy.apply_stun(target,9000,650);
 CHECK(!policy.can_web_takedown(target,9000),"short stun blocks takedown");
 CHECK(policy.register_hit(target,9001)==HitResult::Ignored,"stunned target cannot attack");
 policy.apply_stun(target,9700,1500);
 CHECK(policy.can_web_takedown(target,9700),"fresh stun episode resets takedown consumption");
 CombatConfig invalidConfig;
 invalidConfig.takedown_lock_ms=0;
 HeroCombatPolicy invalidPolicy(invalidConfig);
 CHECK(!invalidPolicy.is_valid(),"invalid config reported without exceptions");
 CHECK(invalidPolicy.register_hit(hero,10000)==HitResult::Ignored,"invalid policy fails closed");
 CHECK(!invalidPolicy.begin_web_takedown(target,10000),"invalid policy rejects takedown");
 std::cout<<"HeroCombatPolicyTests: all checks passed\n";
 return EXIT_SUCCESS;
}
