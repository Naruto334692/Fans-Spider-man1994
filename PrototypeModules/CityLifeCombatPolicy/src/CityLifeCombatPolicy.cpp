#include "webcity/CityLifeCombatPolicy.h"
#include <algorithm>
#include <cmath>
namespace webcity::v28 {
namespace { bool finite(double v) noexcept { return std::isfinite(v); } double clamp01(double v) noexcept { return std::max(0.0,std::min(1.0,v)); } }
WantedDecision evaluateWanted(const WantedInput& in) noexcept {
 WantedDecision out{}; if(in.currentLevel>5) return out;
 const std::uint32_t decay=in.playerHidden?in.elapsedSeconds*3U:in.elapsedSeconds;
 const std::uint32_t remaining=in.heat>decay?in.heat-decay:0U;
 const std::uint32_t heat=std::min<std::uint32_t>(1000U,remaining+in.addedHeat+(in.policeWitnessed?120U:0U));
 out.heat=static_cast<std::uint16_t>(heat); out.level=static_cast<std::uint8_t>(heat==0?0:std::min<std::uint32_t>(5U,(heat+199U)/200U));
 out.dispatchPolice=in.policeWitnessed&&out.level>0; out.searchActive=out.level>0&&!(in.playerHidden&&out.heat<80);
 out.decayApplied=static_cast<std::uint16_t>(std::min<std::uint32_t>(decay,in.heat)); return out;
}
ImpactResult evaluateImpact(const ImpactInput& in) noexcept {
 ImpactResult out{}; if(!finite(in.massKg)||!finite(in.speedMps)||!finite(in.scale)||in.massKg<=0||in.speedMps<0||in.scale<0) return out;
 const double n=std::sqrt(in.directionX*in.directionX+in.directionY*in.directionY+in.directionZ*in.directionZ);
 if(!finite(n)||n<1e-9) return out;
 out.magnitudeNs=in.massKg*in.speedMps*in.scale;
 out.impulseNs={in.directionX/n*out.magnitudeNs,in.directionY/n*out.magnitudeNs,in.directionZ/n*out.magnitudeNs}; out.valid=finite(out.magnitudeNs); return out;
}
ImpactResult evaluateExplosion(const ExplosionInput& in,const Vec3& dir) noexcept {
 if(!finite(in.baseImpulseNs)||!finite(in.distanceM)||!finite(in.radiusM)||!finite(in.falloffExponent)||in.baseImpulseNs<0||in.distanceM<0||in.radiusM<=0||in.falloffExponent<=0||in.distanceM>=in.radiusM) return {};
 const double falloff=std::pow(clamp01(1.0-in.distanceM/in.radiusM),in.falloffExponent);
 return evaluateImpact({1.0,in.baseImpulseNs*falloff,dir.x,dir.y,dir.z,1.0});
}
GoldenHourResult evaluateGoldenHour(double hour) noexcept {
 GoldenHourResult out{}; if(!finite(hour)||hour<0||hour>=24) return out;
 const double morning=clamp01(1.0-std::abs(hour-6.5)/1.5), evening=clamp01(1.0-std::abs(hour-18.5)/1.5);
 out.warmLight=std::max(morning,evening); out.active=out.warmLight>0;
 out.sunElevationDegrees=out.active?2.0+18.0*(1.0-out.warmLight):(hour>6.5&&hour<18.5?35.0:-8.0);
 out.shadowLengthFactor=out.active?2.5-1.5*out.warmLight:1.0; return out;
}
SkeletonDecision evaluateSkeleton(const SkeletonInput& in) noexcept {
 SkeletonDecision out{}; if(!finite(in.speedMps)||!finite(in.maxSpeedMps)||in.speedMps<0||in.maxSpeedMps<=0) return out;
 out.locomotionBlend=clamp01(in.speedMps/in.maxSpeedMps); out.useAirPose=!in.grounded;
 out.playHitMontage=in.hitReact; out.useFullBodyMontage=in.hitReact&&in.heavyHit; return out;
}
ProjectileResult evaluateProjectile(const ProjectileInput& in) noexcept {
 ProjectileResult out{}; const double t=in.elapsedSeconds;
 if(!finite(t)||t<0||!finite(in.origin.x)||!finite(in.origin.y)||!finite(in.origin.z)||!finite(in.velocityMps.x)||!finite(in.velocityMps.y)||!finite(in.velocityMps.z)||!finite(in.gravityMps2.x)||!finite(in.gravityMps2.y)||!finite(in.gravityMps2.z)) return out;
 out.position={in.origin.x+in.velocityMps.x*t+0.5*in.gravityMps2.x*t*t,in.origin.y+in.velocityMps.y*t+0.5*in.gravityMps2.y*t*t,in.origin.z+in.velocityMps.z*t+0.5*in.gravityMps2.z*t*t};
 out.velocityMps={in.velocityMps.x+in.gravityMps2.x*t,in.velocityMps.y+in.gravityMps2.y*t,in.velocityMps.z+in.gravityMps2.z*t};
 out.valid=finite(out.position.x)&&finite(out.position.y)&&finite(out.position.z)&&finite(out.velocityMps.x)&&finite(out.velocityMps.y)&&finite(out.velocityMps.z); return out;
}
CrowdDecision evaluateCrowd(const CrowdInput& in) noexcept {
 if(!finite(in.distanceM)||in.distanceM<0) return {};
 if(in.inCombat) return {16,true,true};
 if(in.distanceM<15.0&&in.visible) return {33,true,true};
 if(in.distanceM<60.0) return {100,true,false};
 if(in.distanceM<150.0) return {250,true,false};
 return {1000,false,false};
}
FacadeVariant selectFacadeVariant(std::uint32_t id,std::uint8_t materials,std::uint8_t damage) noexcept {
 if(!materials||!damage) return {};
 std::uint32_t x=id; x^=x>>16U; x*=0x7feb352dU; x^=x>>15U; x*=0x846ca68bU; x^=x>>16U;
 return {static_cast<std::uint8_t>(x%materials),static_cast<std::uint8_t>((x>>8U)%damage)};
}
}
