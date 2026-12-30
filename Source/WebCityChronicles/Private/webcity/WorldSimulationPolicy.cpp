#include "webcity/WorldSimulationPolicy.h"
#include <algorithm>
#include <array>
#include <limits>
#include <utility>
namespace webcity { namespace {
constexpr std::size_t N = static_cast<std::size_t>(WorldFeature::Count);
constexpr std::array<std::uint8_t,N> Base{{3,8,7,5,9,4,6,4,3,7,8,8,5,7,8,12}};
constexpr std::array<std::uint8_t,5> Mult{{0,1,2,3,5}};
bool valid(WorldQuality q) noexcept { return static_cast<std::uint8_t>(q)<=4; }
bool valid(WorldActorClass c) noexcept { return static_cast<std::uint8_t>(c)<=7; }
bool valid(WorldFeature f) noexcept { return static_cast<std::uint8_t>(f)<16; }
std::uint32_t cost(WorldFeature f,WorldQuality q) noexcept {
 return static_cast<std::uint32_t>(Base[static_cast<std::size_t>(f)])*Mult[static_cast<std::size_t>(q)];
}
std::uint32_t weight(WorldActorClass c) noexcept {
 switch(c) { case WorldActorClass::Player:return 1000; case WorldActorClass::Enemy:return 850;
 case WorldActorClass::Ball:return 750; case WorldActorClass::Vehicle:return 650;
 case WorldActorClass::Weather:return 350; case WorldActorClass::Foliage:return 250;
 case WorldActorClass::StaticWorld:return 150; case WorldActorClass::Prop:return 100; }
 return 0;
}
std::uint64_t score(const WorldFeatureRequest&r) noexcept {
 std::uint64_t s=static_cast<std::uint64_t>(r.importance)*1000u+
 static_cast<std::uint64_t>(r.projected_size_permille)*5u+weight(r.actor_class);
 if(r.visible)s+=5000u; if(r.on_screen)s+=7000u; if(r.gameplay_critical)s+=50000u;
 const auto p=std::min<std::uint64_t>(r.distance_cm/10u,30000u); return s>p?s-p:0u;
}
WorldQuality target(const WorldFeatureRequest&r,WorldQuality cap) noexcept {
 WorldQuality q=WorldQuality::Low;
 if(r.gameplay_critical)q=WorldQuality::High;
 else if(r.projected_size_permille>=850u&&r.distance_cm<=2500u)q=WorldQuality::Ultra;
 else if(r.projected_size_permille>=600u&&r.distance_cm<=6000u)q=WorldQuality::High;
 else if(r.projected_size_permille>=250u&&r.distance_cm<=14000u)q=WorldQuality::Medium;
 if(!r.visible&&!r.gameplay_critical&&q>WorldQuality::Low)q=WorldQuality::Low;
 if(!r.on_screen&&!r.gameplay_critical&&q>WorldQuality::Medium)q=WorldQuality::Medium;
 if(r.distance_cm>24000u&&!r.gameplay_critical)q=WorldQuality::Low;
 return q>cap?cap:q;
}
std::uint16_t interval(const WorldFeatureRequest&r,WorldFeature f) noexcept {
 if(f==WorldFeature::InteriorMapping||f==WorldFeature::Skin||f==WorldFeature::Asphalt||
    f==WorldFeature::ScreenSpaceReflections)return 0;
 if(r.gameplay_critical)return r.distance_cm<=1800u?16u:33u;
 if(!r.moving)return 250u; if(r.distance_cm<=1500u)return 16u;
 if(r.distance_cm<=6000u)return 33u; if(r.distance_cm<=15000u)return 66u; return 100u;
}
void skip(WorldSimulationResult&o,const WorldFeatureRequest&r){
 WorldFeatureDecision d;d.actor_id=r.actor_id;d.actor_class=r.actor_class;d.feature=r.feature;
 o.decisions.push_back(d);if(o.skipped_features<65535u)++o.skipped_features;
}
}}
WorldSimulationResult webcity::WorldSimulationPolicy::evaluate(
 const std::vector<WorldFeatureRequest>& req,const WorldSimulationBudget& b) const noexcept {
 WorldSimulationResult o;o.decisions.reserve(req.size());if(!valid(b.quality_cap))o.configuration_valid=false;
 for(const auto&r:req)if(r.actor_id==0u||!valid(r.feature)||!valid(r.actor_class)||
    r.importance>100u||r.projected_size_permille>1000u)o.configuration_valid=false;
 std::vector<std::pair<std::uint64_t,std::uint8_t>> keys;keys.reserve(req.size());
 for(const auto&r:req)keys.emplace_back(r.actor_id,static_cast<std::uint8_t>(r.feature));
 std::sort(keys.begin(),keys.end());for(std::size_t i=1;i<keys.size();++i)
  if(keys[i]==keys[i-1]){o.configuration_valid=false;break;}
 if(!o.configuration_valid){for(const auto&r:req)skip(o,r);return o;}
 std::vector<std::size_t> order(req.size());for(std::size_t i=0;i<order.size();++i)order[i]=i;
 std::sort(order.begin(),order.end(),[&req](std::size_t a,std::size_t z){
  const auto x=score(req[a]),y=score(req[z]);if(x!=y)return x>y;
  if(req[a].actor_id!=req[z].actor_id)return req[a].actor_id<req[z].actor_id;
  return static_cast<std::uint8_t>(req[a].feature)<static_cast<std::uint8_t>(req[z].feature);
 });
 o.decisions.resize(req.size());for(std::size_t i=0;i<req.size();++i){
  o.decisions[i].actor_id=req[i].actor_id;o.decisions[i].actor_class=req[i].actor_class;o.decisions[i].feature=req[i].feature;
 }
 for(const auto i:order){const auto&r=req[i];auto&d=o.decisions[i];
  if(!r.visible&&!r.gameplay_critical){if(o.skipped_features<65535u)++o.skipped_features;continue;}
  if(o.active_features>=b.max_active_features){if(o.skipped_features<65535u)++o.skipped_features;continue;}
  WorldQuality q=target(r,b.quality_cap);while(q>=WorldQuality::Low){
   const auto c=cost(r.feature,q);
   if(c<=b.max_cost_units-std::min(b.max_cost_units,o.estimated_cost_units)){
    d.quality=q;d.estimated_cost_units=static_cast<std::uint16_t>(c);d.update_interval_ms=interval(r,r.feature);
    d.enabled=true;o.estimated_cost_units+=c;++o.active_features;break;
   }
   if(q==WorldQuality::Low)break;q=static_cast<WorldQuality>(static_cast<std::uint8_t>(q)-1u);
  }
  if(!d.enabled&&o.skipped_features<65535u)++o.skipped_features;
 }
 return o;
}
