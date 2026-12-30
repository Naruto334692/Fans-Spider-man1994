#include "webcity/WorldEffectsAlgorithms.h"
#include <algorithm>
#include <cmath>
#include <limits>
namespace webcity {
namespace { constexpr float Pi=3.14159265358979323846F; }
WaveSample evaluate_gerstner(Vec2 p,float t,const std::vector<GerstnerWave>& waves) noexcept {
 WaveSample out{p.x,0.0F,p.y};
 for(const auto&w:waves){
  const float len=std::sqrt(w.direction.x*w.direction.x+w.direction.y*w.direction.y);
  if(!(len>1.0e-6F)||!(w.wavelength>1.0e-4F)||!std::isfinite(w.amplitude)||
     !std::isfinite(w.speed)||!std::isfinite(w.steepness)) continue;
  const float dx=w.direction.x/len, dz=w.direction.y/len;
  const float k=2.0F*Pi/w.wavelength, phase=k*(dx*p.x+dz*p.y)-w.speed*k*t;
  const float q=std::max(0.0F,std::min(1.0F,w.steepness));
  out.x+=q*w.amplitude*dx*std::cos(phase);
  out.z+=q*w.amplitude*dz*std::cos(phase);
  out.y+=w.amplitude*std::sin(phase);
 }
 return out;
}
std::vector<std::uint32_t> assign_voronoi_cells(const std::vector<Vec2>& points,
 const std::vector<VoronoiSite>& sites) noexcept {
 std::vector<std::uint32_t> out;out.reserve(points.size());
 if(sites.empty()){out.resize(points.size(),0u);return out;}
 for(const auto&p:points){
  float best=std::numeric_limits<float>::max();std::uint32_t id=sites.front().id;
  for(const auto&s:sites){const float x=p.x-s.position.x,y=p.y-s.position.y,d=x*x+y*y;
   if(d<best||(d==best&&s.id<id)){best=d;id=s.id;}}
  out.push_back(id);
 }
 return out;
}
WindSample sample_wind_field(Vec2 p,float t,Vec2 base,float gust,float freq) noexcept {
 const float phase=(p.x+p.y)*freq+t*1.7F;
 return {{base.x+gust*std::sin(phase),base.y+gust*0.5F*std::cos(phase*0.73F)}};
}
} // namespace webcity
