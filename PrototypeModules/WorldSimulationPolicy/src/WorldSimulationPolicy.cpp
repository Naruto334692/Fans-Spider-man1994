#include "webcity/WorldSimulationPolicy.h"

#include <algorithm>
#include <array>
#include <limits>
#include <utility>

namespace webcity {
namespace {
constexpr std::size_t kFeatureCount = static_cast<std::size_t>(WorldFeature::Count);
constexpr std::array<std::uint8_t, kFeatureCount> kBaseCosts{{
    3, 8, 7, 5, 9, 4, 6, 4, 3, 7, 8, 8, 5, 7, 8, 12,
    13, 14, 9, 10, 5, 6, 11, 5, 8, 7, 18, 8, 6, 12, 2, 12, 6, 8, 5, 12, 14, 9, 7, 3, 6, 10, 9, 8, 6, 5, 8, 14, 16, 7, 6, 9, 8, 10, 5
}};
constexpr std::array<std::uint8_t, 5> kQualityMultipliers{{0, 1, 2, 3, 5}};

bool valid_quality(WorldQuality value) noexcept {
    return static_cast<std::uint8_t>(value) <= static_cast<std::uint8_t>(WorldQuality::Ultra);
}
bool valid_actor_class(WorldActorClass value) noexcept {
    return static_cast<std::uint8_t>(value) <= static_cast<std::uint8_t>(WorldActorClass::Prop);
}
bool valid_feature(WorldFeature value) noexcept {
    return static_cast<std::uint8_t>(value) < static_cast<std::uint8_t>(WorldFeature::Count);
}
std::uint32_t cost_for(WorldFeature feature, WorldQuality quality) noexcept {
    return static_cast<std::uint32_t>(kBaseCosts[static_cast<std::size_t>(feature)]) *
        kQualityMultipliers[static_cast<std::size_t>(quality)];
}
std::uint32_t actor_weight(WorldActorClass value) noexcept {
    switch (value) {
        case WorldActorClass::Player: return 1000;
        case WorldActorClass::Enemy: return 850;
        case WorldActorClass::Ball: return 750;
        case WorldActorClass::Vehicle: return 650;
        case WorldActorClass::Weather: return 350;
        case WorldActorClass::Foliage: return 250;
        case WorldActorClass::StaticWorld: return 150;
        case WorldActorClass::Prop: return 100;
    }
    return 0;
}
std::uint64_t priority_score(const WorldFeatureRequest& r) noexcept {
    std::uint64_t score = static_cast<std::uint64_t>(r.importance) * 1000u;
    score += static_cast<std::uint64_t>(r.projected_size_permille) * 5u + actor_weight(r.actor_class);
    if (r.visible) score += 5000u;
    if (r.on_screen) score += 7000u;
    if (r.gameplay_critical) score += 50000u;
    const auto penalty = std::min<std::uint64_t>(r.distance_cm / 10u, 30000u);
    return score > penalty ? score - penalty : 0u;
}
WorldQuality desired_quality(const WorldFeatureRequest& r, WorldQuality cap) noexcept {
    WorldQuality target = WorldQuality::Low;
    if (r.gameplay_critical) target = WorldQuality::High;
    else if (r.projected_size_permille >= 850u && r.distance_cm <= 2500u) target = WorldQuality::Ultra;
    else if (r.projected_size_permille >= 600u && r.distance_cm <= 6000u) target = WorldQuality::High;
    else if (r.projected_size_permille >= 250u && r.distance_cm <= 14000u) target = WorldQuality::Medium;
    if (!r.visible && !r.gameplay_critical && target > WorldQuality::Low) target = WorldQuality::Low;
    if (!r.on_screen && !r.gameplay_critical && target > WorldQuality::Medium) target = WorldQuality::Medium;
    if (r.distance_cm > 24000u && !r.gameplay_critical) target = WorldQuality::Low;
    return target > cap ? cap : target;
}
std::uint16_t update_interval(const WorldFeatureRequest& r, WorldFeature f) noexcept {
    if (f == WorldFeature::InteriorMapping || f == WorldFeature::Skin ||
        f == WorldFeature::Asphalt || f == WorldFeature::ScreenSpaceReflections ||
        f == WorldFeature::CubeShadowMaps || f == WorldFeature::DepthOfField ||
        f == WorldFeature::PoissonDiskSampling || f == WorldFeature::HydraulicErosion ||
        f == WorldFeature::ShellFur || f == WorldFeature::SoftParticles ||
        f == WorldFeature::VoronoiDestruction || f == WorldFeature::ProceduralTerrain ||
        f == WorldFeature::Heightmap || f == WorldFeature::TextureSplatting ||
        f == WorldFeature::Impostors || f == WorldFeature::PBRTextures ||
        f == WorldFeature::ColorGrading) return 0;
    if (f == WorldFeature::BehaviorTree) {
        if (r.distance_cm <= 1500u) return 33u;
        if (r.distance_cm <= 6000u) return 66u;
        return 100u;
    }
    if (r.gameplay_critical) return r.distance_cm <= 1800u ? 16u : 33u;
    if (!r.moving) return 250u;
    if (r.distance_cm <= 1500u) return 16u;
    if (r.distance_cm <= 6000u) return 33u;
    if (r.distance_cm <= 15000u) return 66u;
    return 100u;
}
void append_disabled(WorldSimulationResult& out, const WorldFeatureRequest& r) {
    WorldFeatureDecision d;
    d.actor_id = r.actor_id; d.actor_class = r.actor_class; d.feature = r.feature;
    out.decisions.push_back(d);
    if (out.skipped_features < std::numeric_limits<std::uint16_t>::max()) ++out.skipped_features;
}
} // namespace

WorldSimulationResult WorldSimulationPolicy::evaluate(
    const std::vector<WorldFeatureRequest>& requests,
    const WorldSimulationBudget& budget) const noexcept {
    WorldSimulationResult out;
    out.decisions.reserve(requests.size());
    if (!valid_quality(budget.quality_cap)) out.configuration_valid = false;
    for (const auto& r : requests) {
        if (r.actor_id == 0u || !valid_feature(r.feature) || !valid_actor_class(r.actor_class) ||
            r.importance > 100u || r.projected_size_permille > 1000u) out.configuration_valid = false;
    }
    std::vector<std::pair<std::uint64_t, std::uint8_t>> keys;
    keys.reserve(requests.size());
    for (const auto& r : requests) keys.emplace_back(r.actor_id, static_cast<std::uint8_t>(r.feature));
    std::sort(keys.begin(), keys.end());
    for (std::size_t i = 1; i < keys.size(); ++i) {
        if (keys[i] == keys[i - 1]) { out.configuration_valid = false; break; }
    }
    if (!out.configuration_valid) {
        for (const auto& r : requests) append_disabled(out, r);
        return out;
    }

    std::vector<std::size_t> order(requests.size());
    for (std::size_t i = 0; i < order.size(); ++i) order[i] = i;
    std::sort(order.begin(), order.end(), [&requests](std::size_t a, std::size_t b) {
        const auto sa = priority_score(requests[a]), sb = priority_score(requests[b]);
        if (sa != sb) return sa > sb;
        if (requests[a].actor_id != requests[b].actor_id) return requests[a].actor_id < requests[b].actor_id;
        return static_cast<std::uint8_t>(requests[a].feature) <
               static_cast<std::uint8_t>(requests[b].feature);
    });
    out.decisions.resize(requests.size());
    for (std::size_t i = 0; i < requests.size(); ++i) {
        out.decisions[i].actor_id = requests[i].actor_id;
        out.decisions[i].actor_class = requests[i].actor_class;
        out.decisions[i].feature = requests[i].feature;
    }
    for (const auto index : order) {
        const auto& r = requests[index];
        auto& d = out.decisions[index];
        if (!r.visible && !r.gameplay_critical) {
            if (out.skipped_features < std::numeric_limits<std::uint16_t>::max()) ++out.skipped_features;
            continue;
        }
        if (out.active_features >= budget.max_active_features) {
            if (out.skipped_features < std::numeric_limits<std::uint16_t>::max()) ++out.skipped_features;
            continue;
        }
        WorldQuality q = desired_quality(r, budget.quality_cap);
        while (q >= WorldQuality::Low) {
            const auto cost = cost_for(r.feature, q);
            if (cost <= budget.max_cost_units - std::min(budget.max_cost_units, out.estimated_cost_units)) {
                d.quality = q; d.estimated_cost_units = static_cast<std::uint16_t>(cost);
                d.update_interval_ms = update_interval(r, r.feature); d.enabled = true;
                out.estimated_cost_units += cost; ++out.active_features;
                break;
            }
            if (q == WorldQuality::Low) break;
            q = static_cast<WorldQuality>(static_cast<std::uint8_t>(q) - 1u);
        }
        if (!d.enabled && out.skipped_features < std::numeric_limits<std::uint16_t>::max())
            ++out.skipped_features;
    }
    return out;
}
} // namespace webcity
