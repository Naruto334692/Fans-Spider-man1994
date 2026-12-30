#include "webcity/WorldSimulationPolicy.h"
#include <cstdlib>
#include <iostream>
#include <vector>

namespace {
int failures = 0;
#define CHECK(x) do { if (!(x)) { std::cerr << "FAIL line " << __LINE__ << ": " #x "\n"; ++failures; } } while (false)
using namespace webcity;
WorldFeatureRequest req(std::uint64_t id, WorldFeature f, bool critical = false) {
    WorldFeatureRequest r;
    r.actor_id = id; r.actor_class = critical ? WorldActorClass::Player : WorldActorClass::Prop;
    r.feature = f; r.importance = critical ? 100u : 50u; r.distance_cm = critical ? 200u : 900u;
    r.projected_size_permille = critical ? 950u : 700u; r.visible = true; r.on_screen = true;
    r.gameplay_critical = critical; r.moving = true; return r;
}
const WorldFeatureDecision* find(const WorldSimulationResult& r, std::uint64_t id, WorldFeature f) {
    for (const auto& d : r.decisions) if (d.actor_id == id && d.feature == f) return &d;
    return nullptr;
}
void catalog_and_renderer_cadence() {
    std::vector<WorldFeatureRequest> v;
    for (std::uint8_t i=0; i<static_cast<std::uint8_t>(WorldFeature::Count); ++i)
        v.push_back(req(100u+i,static_cast<WorldFeature>(i)));
    WorldSimulationBudget b; b.max_cost_units=5000; b.max_active_features=64; b.quality_cap=WorldQuality::Ultra;
    const auto r=WorldSimulationPolicy{}.evaluate(v,b);
    CHECK(r.configuration_valid); CHECK(r.active_features==static_cast<std::uint16_t>(WorldFeature::Count));
    CHECK(r.skipped_features==0);
    const auto* ssr=find(r,115,WorldFeature::ScreenSpaceReflections);
    const auto* cloth=find(r,101,WorldFeature::Cloth);
    const auto* asphalt=find(r,105,WorldFeature::Asphalt);
    const auto* shadows=find(r,116,WorldFeature::CubeShadowMaps);
    const auto* dof=find(r,118,WorldFeature::DepthOfField);
    const auto* erosion=find(r,119,WorldFeature::HydraulicErosion);
    const auto* poisson=find(r,120,WorldFeature::PoissonDiskSampling);
    const auto* shell=find(r,122,WorldFeature::ShellFur);
    const auto* bt=find(r,124,WorldFeature::BehaviorTree);
    CHECK(ssr && ssr->enabled && ssr->update_interval_ms==0);
    CHECK(asphalt && asphalt->enabled && asphalt->update_interval_ms==0);
    CHECK(cloth && cloth->enabled && cloth->update_interval_ms==16);
    CHECK(shadows && shadows->enabled && shadows->update_interval_ms==0);
    CHECK(dof && dof->enabled && dof->update_interval_ms==0);
    CHECK(erosion && erosion->enabled && erosion->update_interval_ms==0);
    CHECK(poisson && poisson->enabled && poisson->update_interval_ms==0);
    CHECK(shell && shell->enabled && shell->update_interval_ms==0);
    CHECK(bt && bt->enabled && bt->update_interval_ms==33);
}
void budget_caps() {
    std::vector<WorldFeatureRequest> v{req(1,WorldFeature::ScreenSpaceReflections),req(2,WorldFeature::Cloth),
        req(3,WorldFeature::Hair),req(4,WorldFeature::EnvironmentPhysics),req(5,WorldFeature::Grass)};
    WorldSimulationBudget b; b.max_cost_units=35; b.max_active_features=3; b.quality_cap=WorldQuality::Ultra;
    const auto r=WorldSimulationPolicy{}.evaluate(v,b);
    CHECK(r.configuration_valid); CHECK(r.estimated_cost_units<=b.max_cost_units);
    CHECK(r.active_features<=b.max_active_features); CHECK(r.skipped_features==3);
}
void critical_wins() {
    std::vector<WorldFeatureRequest> v{req(10,WorldFeature::Grass),req(11,WorldFeature::BallPhysics,true)};
    WorldSimulationBudget b; b.max_cost_units=5; b.max_active_features=1; b.quality_cap=WorldQuality::High;
    const auto r=WorldSimulationPolicy{}.evaluate(v,b);
    const auto* physics=find(r,11,WorldFeature::BallPhysics); const auto* grass=find(r,10,WorldFeature::Grass);
    CHECK(physics && physics->enabled); CHECK(grass && !grass->enabled);
    CHECK(physics && physics->quality==WorldQuality::Low);
}
void distance_visibility() {
    auto near=req(20,WorldFeature::Leaves); auto far=req(21,WorldFeature::Leaves);
    near.projected_size_permille=900; near.distance_cm=500;
    far.projected_size_permille=100; far.distance_cm=30000; far.on_screen=false; far.visible=false;
    WorldSimulationBudget b; b.max_cost_units=1000; b.max_active_features=10; b.quality_cap=WorldQuality::Ultra;
    const auto r=WorldSimulationPolicy{}.evaluate({near,far},b);
    const auto* a=find(r,20,WorldFeature::Leaves); const auto* z=find(r,21,WorldFeature::Leaves);
    CHECK(a && a->enabled && a->quality==WorldQuality::Ultra); CHECK(z && !z->enabled);
}
void update_intervals() {
    auto a=req(30,WorldFeature::Grass); auto b=req(31,WorldFeature::Grass);
    a.moving=false; b.distance_cm=500;
    WorldSimulationBudget budget; budget.max_cost_units=200; budget.max_active_features=10;
    budget.quality_cap=WorldQuality::Medium;
    const auto r=WorldSimulationPolicy{}.evaluate({a,b},budget);
    const auto* x=find(r,30,WorldFeature::Grass); const auto* y=find(r,31,WorldFeature::Grass);
    CHECK(x && x->enabled && x->update_interval_ms==250); CHECK(y && y->enabled && y->update_interval_ms==16);
}
void invalid_and_duplicates_fail_closed() {
    auto a=req(0,WorldFeature::Cloth); auto b=req(40,WorldFeature::Hair); auto c=req(40,WorldFeature::Hair);
    const auto r=WorldSimulationPolicy{}.evaluate({a,b,c},WorldSimulationBudget{});
    CHECK(!r.configuration_valid); CHECK(r.active_features==0); CHECK(r.estimated_cost_units==0);
    CHECK(r.skipped_features==3); for (const auto& d:r.decisions) CHECK(!d.enabled && d.quality==WorldQuality::Off);
}
void advanced_feature_profiles() {
    std::vector<WorldFeatureRequest> v{
        req(60,WorldFeature::VoronoiDestruction), req(61,WorldFeature::GerstnerWaves),
        req(62,WorldFeature::SnowAccumulation), req(63,WorldFeature::GlobalIllumination),
        req(64,WorldFeature::InverseKinematics), req(65,WorldFeature::Ragdoll),
        req(66,WorldFeature::TimeDilation), req(67,WorldFeature::GpuParticles)};
    WorldSimulationBudget b; b.max_cost_units=5000; b.max_active_features=32;
    b.quality_cap=WorldQuality::High;
    const auto r=WorldSimulationPolicy{}.evaluate(v,b);
    CHECK(r.configuration_valid); CHECK(r.active_features==8);
    const auto* fracture=find(r,60,WorldFeature::VoronoiDestruction);
    const auto* waves=find(r,61,WorldFeature::GerstnerWaves);
    const auto* snow=find(r,62,WorldFeature::SnowAccumulation);
    const auto* gi=find(r,63,WorldFeature::GlobalIllumination);
    const auto* ik=find(r,64,WorldFeature::InverseKinematics);
    const auto* ragdoll=find(r,65,WorldFeature::Ragdoll);
    const auto* dilation=find(r,66,WorldFeature::TimeDilation);
    const auto* gpu=find(r,67,WorldFeature::GpuParticles);
    CHECK(fracture && fracture->enabled && fracture->update_interval_ms==0);
    CHECK(waves && waves->enabled && waves->update_interval_ms==16);
    CHECK(snow && snow->enabled && snow->update_interval_ms==16);
    CHECK(gi && gi->enabled); CHECK(ik && ik->enabled); CHECK(ragdoll && ragdoll->enabled);
    CHECK(dilation && dilation->enabled); CHECK(gpu && gpu->enabled);
}
void invalid_quality_fails_closed() {
    auto a=req(50,WorldFeature::Skin); WorldSimulationBudget b;
    b.quality_cap=static_cast<WorldQuality>(255);
    const auto r=WorldSimulationPolicy{}.evaluate({a},b);
    CHECK(!r.configuration_valid); CHECK(r.active_features==0); CHECK(!r.decisions.front().enabled);
}
}
int main() {
    catalog_and_renderer_cadence(); budget_caps(); critical_wins(); distance_visibility();
    update_intervals(); advanced_feature_profiles(); invalid_and_duplicates_fail_closed(); invalid_quality_fails_closed();
    if (failures) { std::cerr << failures << " test assertion(s) failed\n"; return EXIT_FAILURE; }
    std::cout << "PASS: 8 world simulation policy test groups\n"; return EXIT_SUCCESS;
}
