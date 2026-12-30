#pragma once
#include <cstdint>
namespace webcity::v28 {
struct WantedInput { std::uint8_t currentLevel{0}; std::uint16_t heat{0}; std::uint16_t addedHeat{0}; std::uint16_t elapsedSeconds{0}; bool policeWitnessed{false}; bool playerHidden{false}; };
struct WantedDecision { std::uint8_t level{0}; std::uint16_t heat{0}; bool dispatchPolice{false}; bool searchActive{false}; std::uint16_t decayApplied{0}; };
WantedDecision evaluateWanted(const WantedInput&) noexcept;
struct Vec3 { double x{0}, y{0}, z{0}; };
struct ImpactInput { double massKg{1}; double speedMps{0}; double directionX{1}, directionY{0}, directionZ{0}; double scale{1}; };
struct ImpactResult { Vec3 impulseNs{}; double magnitudeNs{0}; bool valid{false}; };
ImpactResult evaluateImpact(const ImpactInput&) noexcept;
struct ExplosionInput { double baseImpulseNs{0}; double distanceM{0}; double radiusM{1}; double falloffExponent{1.5}; };
ImpactResult evaluateExplosion(const ExplosionInput&, const Vec3&) noexcept;
struct GoldenHourResult { double warmLight{0}; double sunElevationDegrees{0}; double shadowLengthFactor{1}; bool active{false}; };
GoldenHourResult evaluateGoldenHour(double localHour) noexcept;
struct CrowdInput { std::uint32_t actorId{0}; double distanceM{0}; bool visible{true}; bool inCombat{false}; };
struct CrowdDecision { std::uint16_t updateIntervalMs{1000}; bool animate{false}; bool fullSkeleton{false}; };
CrowdDecision evaluateCrowd(const CrowdInput&) noexcept;
struct SkeletonInput { double speedMps{0}; double maxSpeedMps{1}; bool grounded{true}; bool hitReact{false}; bool heavyHit{false}; };
struct SkeletonDecision { double locomotionBlend{0}; bool useAirPose{false}; bool playHitMontage{false}; bool useFullBodyMontage{false}; };
SkeletonDecision evaluateSkeleton(const SkeletonInput&) noexcept;
struct ProjectileInput { Vec3 origin{}; Vec3 velocityMps{}; Vec3 gravityMps2{0,0,-9.81}; double elapsedSeconds{0}; };
struct ProjectileResult { Vec3 position{}; Vec3 velocityMps{}; bool valid{false}; };
ProjectileResult evaluateProjectile(const ProjectileInput&) noexcept;
struct FacadeVariant { std::uint8_t materialVariant{0}; std::uint8_t damageVariant{0}; };
FacadeVariant selectFacadeVariant(std::uint32_t stableBuildingId, std::uint8_t materialCount, std::uint8_t damageCount) noexcept;
}
