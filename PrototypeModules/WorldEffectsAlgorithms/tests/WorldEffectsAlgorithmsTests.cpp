#include "webcity/WorldEffectsAlgorithms.h"
#include <cmath>
#include <cstdlib>
#include <iostream>
using namespace webcity;
namespace { void check(bool v,const char*m){if(!v){std::cerr<<"FAIL: "<<m<<"\n";std::exit(1);}} }
int main(){
 const auto flat=evaluate_gerstner({0,0},0,{});
 check(flat.x==0&&flat.y==0&&flat.z==0,"empty wave set preserves position");
 GerstnerWave w;w.direction={1,0};w.amplitude=4;w.wavelength=20;w.speed=0;w.steepness=0;
 const auto vertical=evaluate_gerstner({0,0},0,{w});
 check(std::fabs(vertical.y)<1e-5F,"zero phase wave has zero height");
 w.steepness=0.5F;const auto displaced=evaluate_gerstner({0,0},0,{w});
 check(displaced.x>0&&std::fabs(displaced.y)<1e-5F,"Gerstner horizontal displacement");
 const std::vector<Vec2> points{{0,0},{9,0},{10,0}};
 const std::vector<VoronoiSite> sites{{{0,0},7},{{10,0},3}};
 const auto cells=assign_voronoi_cells(points,sites);
 check(cells.size()==3&&cells[0]==7&&cells[2]==3,"Voronoi nearest-site assignment");
 const auto empty=assign_voronoi_cells(points,{});
 check(empty.size()==points.size(),"empty sites returns stable zero labels");
 const auto wind=sample_wind_field({0,0},0,{3,4},0,1);
 check(std::fabs(wind.velocity.x-3)<1e-5F&&std::fabs(wind.velocity.y-4)<1e-5F,"zero gust preserves base wind");
 std::cout<<"PASS: Gerstner waves, Voronoi cell assignment, wind field\n";
}
