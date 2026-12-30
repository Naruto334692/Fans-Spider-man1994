#pragma once
#include <cstddef>
#include <cstdint>
#include <vector>
namespace webcity {
struct Vec2 { float x=0.0F,y=0.0F; };
struct GerstnerWave { Vec2 direction{1.0F,0.0F}; float amplitude=10.0F,wavelength=500.0F,speed=100.0F,steepness=0.5F; };
struct WaveSample { float x=0.0F,y=0.0F,z=0.0F; };
WaveSample evaluate_gerstner(Vec2 position,float time_seconds,const std::vector<GerstnerWave>& waves) noexcept;
struct VoronoiSite { Vec2 position; std::uint32_t id=0; };
std::vector<std::uint32_t> assign_voronoi_cells(const std::vector<Vec2>& points,const std::vector<VoronoiSite>& sites) noexcept;
struct WindSample { Vec2 velocity; };
WindSample sample_wind_field(Vec2 position,float time_seconds,Vec2 base_velocity,float gust_amplitude,float spatial_frequency) noexcept;
} // namespace webcity
