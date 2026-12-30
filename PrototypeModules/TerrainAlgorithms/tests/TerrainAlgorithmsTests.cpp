#include "webcity/TerrainAlgorithms.h"
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <vector>
namespace {
int failures=0;
#define CHECK(condition) do { if(!(condition)){std::cerr<<"FAIL line "<<__LINE__<<": " #condition "\n";++failures;} }while(false)
void test_poisson() {
    webcity::PoissonDiskConfig c;c.width=30;c.height=24;c.minimum_distance=3;c.maximum_samples=600;c.seed=987654321u;
    const auto a=webcity::PoissonDiskSampler{}.generate(c),b=webcity::PoissonDiskSampler{}.generate(c);
    CHECK(a.configuration_valid&&b.configuration_valid);CHECK(a.points.size()>25u);CHECK(a.points.size()==b.points.size());
    for(std::size_t i=0;i<a.points.size();++i){
        CHECK(a.points[i].x==b.points[i].x);CHECK(a.points[i].y==b.points[i].y);
        CHECK(a.points[i].x>=0&&a.points[i].x<c.width);CHECK(a.points[i].y>=0&&a.points[i].y<c.height);
        for(std::size_t j=i+1;j<a.points.size();++j){const float x=a.points[i].x-a.points[j].x,y=a.points[i].y-a.points[j].y;
            CHECK(x*x+y*y>=c.minimum_distance*c.minimum_distance-1.0e-4F);}
    }
}
void test_poisson_invalid_and_cap() {
    webcity::PoissonDiskConfig bad;bad.minimum_distance=std::numeric_limits<float>::quiet_NaN();
    const auto invalid=webcity::PoissonDiskSampler{}.generate(bad);CHECK(!invalid.configuration_valid&&invalid.points.empty());
    webcity::PoissonDiskConfig c;c.width=100;c.height=100;c.minimum_distance=1;c.maximum_samples=37;c.seed=2;
    const auto capped=webcity::PoissonDiskSampler{}.generate(c);CHECK(capped.configuration_valid);CHECK(capped.points.size()<=37u);
}
std::vector<float> heightmap(std::uint32_t w,std::uint32_t h){
    std::vector<float> v(static_cast<std::size_t>(w)*h);
    for(std::uint32_t y=0;y<h;++y)for(std::uint32_t x=0;x<w;++x){
        const float dx=static_cast<float>(x)-static_cast<float>(w)*.5F,dy=static_cast<float>(y)-static_cast<float>(h)*.5F;
        v[static_cast<std::size_t>(y)*w+x]=8+.08F*x+.03F*y+5*std::exp(-(dx*dx+dy*dy)/80);}
    return v;
}
void test_erosion_deterministic_finite() {
    const auto src=heightmap(32,32);webcity::HydraulicErosionConfig c;c.droplet_count=800;c.maximum_lifetime=35;c.erosion_radius=2;c.seed=1234567;
    const auto a=webcity::HydraulicErosion{}.apply(src,32,32,c),b=webcity::HydraulicErosion{}.apply(src,32,32,c);
    CHECK(a.configuration_valid&&b.configuration_valid);CHECK(a.heights.size()==src.size());CHECK(a.heights==b.heights);
    CHECK(a.droplets_processed==c.droplet_count);CHECK(a.total_eroded>0);CHECK(a.total_deposited>0);
    bool changed=false;for(std::size_t i=0;i<a.heights.size();++i){CHECK(std::isfinite(a.heights[i]));CHECK(a.heights[i]>=0);
        if(std::fabs(a.heights[i]-src[i])>1.0e-6F)changed=true;}CHECK(changed);
}
void test_erosion_rejects_bad_inputs() {
    webcity::HydraulicErosionConfig c;auto src=heightmap(8,8);c.evaporation_rate=1;
    auto bad=webcity::HydraulicErosion{}.apply(src,8,8,c);CHECK(!bad.configuration_valid&&bad.heights.empty());
    c.evaporation_rate=.01F;src[5]=std::numeric_limits<float>::quiet_NaN();
    bad=webcity::HydraulicErosion{}.apply(src,8,8,c);CHECK(!bad.configuration_valid&&bad.heights.empty());
}
void test_mpm_gravity_determinism() {
    webcity::MpmParticle2D p;p.x=16;p.y=16;webcity::Mpm2DConfig c;c.grid_resolution=32;c.time_step=.0005F;
    const std::vector<webcity::MpmParticle2D> in{p};
    const auto a=webcity::MaterialPointMethod2D{}.step(in,c),b=webcity::MaterialPointMethod2D{}.step(in,c);
    CHECK(a.configuration_valid&&b.configuration_valid);CHECK(a.particles.size()==1&&b.particles.size()==1);
    CHECK(a.particles[0].velocity_y<0);CHECK(a.particles[0].y<p.y);
    CHECK(a.particles[0].x==b.particles[0].x);CHECK(a.particles[0].y==b.particles[0].y);
    CHECK(std::isfinite(a.particles[0].deformation_00));
}
void test_mpm_invalid() {
    webcity::MpmParticle2D p;p.x=1;p.y=16;
    auto a=webcity::MaterialPointMethod2D{}.step({p},webcity::Mpm2DConfig{});CHECK(!a.configuration_valid&&a.particles.empty());
    p.x=16;webcity::Mpm2DConfig c;c.time_step=.1F;
    a=webcity::MaterialPointMethod2D{}.step({p},c);CHECK(!a.configuration_valid&&a.particles.empty());
}
}
int main(){
    test_poisson();test_poisson_invalid_and_cap();test_erosion_deterministic_finite();
    test_erosion_rejects_bad_inputs();test_mpm_gravity_determinism();test_mpm_invalid();
    if(failures){std::cerr<<failures<<" test assertion(s) failed\n";return EXIT_FAILURE;}
    std::cout<<"PASS: 6 terrain/particle algorithms test groups\n";return EXIT_SUCCESS;
}
