#include "wcc/simulation_core.hpp"

#include <cassert>
#include <cmath>
#include <iostream>

using namespace wcc::sim;

int main() {
    const LightResponseConfig response{};
    LocalTimeClock shaded{};
    LocalTimeClock lit{};
    shaded.tick(1.0F / 120.0F, 0.0F, response);
    lit.tick(1.0F / 120.0F, 1.0F, response);
    assert(lit.local_seconds > shaded.local_seconds);
    assert(std::abs(shaded.time_scale - 0.25F) < 0.0001F);
    assert(std::abs(lit.time_scale - 2.0F) < 0.0001F);

    FixedStepClock clock(120.0, 4U);
    assert(clock.advance(1.0 / 60.0) == 2U);
    assert(clock.total_steps() == 2U);

    RigidBodyState body;
    body.apply_force({10.0F, 0.0F, 0.0F});
    body.step(1.0F / 120.0F);
    assert(body.velocity.x > 0.0F && body.position.y < 0.0F);

    LeafState leaf;
    leaf.step(1.0F / 60.0F, {4.0F, 0.0F, 0.0F});
    assert(leaf.position.x > 0.0F);

    SandHeightField sand(33U, 33U, 0.25F, 0.0F);
    assert(sand.valid());
    sand.apply_impact(0.0F, 0.0F, 1.0F, 0.2F);
    const auto center = static_cast<std::size_t>(16U) * 33U + 16U;
    assert(sand.samples()[center] < 0.0F);
    sand.relax(1.0F / 120.0F);

    static_assert(sizeof(SandGrain) == 32U);
    static_assert(sizeof(FireSpark) == 32U);
    const auto plan = plan_capacity(512ULL * 1024ULL * 1024ULL, 64ULL * 1024ULL * 1024ULL);
    assert(plan.water_bytes == 320'000'000ULL);
    assert(plan.fire_ping_pong_bytes == 32'000'000ULL);
    assert(plan.minimum_total_bytes == 352'000'000ULL);
    assert(plan.water_chunk_count > 1ULL);
    assert(plan.fits_declared_budget);

    std::cout << "SimulationCoreTests: PASS\n";
    return 0;
}
