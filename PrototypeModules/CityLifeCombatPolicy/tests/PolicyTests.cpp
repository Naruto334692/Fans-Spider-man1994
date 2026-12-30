#include "webcity/CityLifeCombatPolicy.h"
#include <cmath>
#define CHECK(condition) do { if (!(condition)) return __LINE__; } while (false)
using namespace webcity::v28;
int main() {
 auto w=evaluateWanted({0,0,410,0,true,false}); CHECK(w.level==3&&w.dispatchPolice&&w.searchActive);
 auto hidden=evaluateWanted({2,300,0,20,false,true}); CHECK(hidden.heat==240&&hidden.decayApplied==60);
 auto bad=evaluateWanted({9,100,0,0,false,false}); CHECK(bad.level==0&&bad.heat==0);
 auto hit=evaluateImpact({80,4,0,3,0,1}); CHECK(hit.valid&&std::abs(hit.magnitudeNs-320)<1e-9&&std::abs(hit.impulseNs.y-320)<1e-9);
 CHECK(!evaluateImpact({0,4,1,0,0,1}).valid);
 auto blast=evaluateExplosion({1000,5,10,2},{1,0,0}); CHECK(blast.valid&&std::abs(blast.magnitudeNs-250)<1e-9);
 CHECK(!evaluateExplosion({1000,10,10,2},{1,0,0}).valid);
 auto gold=evaluateGoldenHour(18.5); CHECK(gold.active&&gold.warmLight==1&&gold.shadowLengthFactor==1); CHECK(!evaluateGoldenHour(12).active);
 auto skel=evaluateSkeleton({3,6,false,true,true}); CHECK(skel.locomotionBlend==0.5&&skel.useAirPose&&skel.useFullBodyMontage);
 auto projectile=evaluateProjectile({{0,0,10},{10,0,10},{0,0,-10},1}); CHECK(projectile.valid&&projectile.position.x==10&&projectile.position.z==15&&projectile.velocityMps.z==0);
 CHECK(!evaluateProjectile({{0,0,0},{1,0,0},{0,0,-9.81},-1}).valid);
 auto near=evaluateCrowd({1,10,true,false}); CHECK(near.fullSkeleton&&near.updateIntervalMs==33);
 auto fight=evaluateCrowd({2,500,false,true}); CHECK(fight.fullSkeleton&&fight.updateIntervalMs==16);
 auto far=evaluateCrowd({3,200,false,false}); CHECK(!far.animate);
 auto a=selectFacadeVariant(42,8,4),b=selectFacadeVariant(42,8,4); CHECK(a.materialVariant==b.materialVariant&&a.damageVariant==b.damageVariant);
 return 0;
}
