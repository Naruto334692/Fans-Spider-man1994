#include "webcity/TerrainAlgorithms.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <utility>
#include <vector>

namespace webcity {
namespace {
class DeterministicRng {
public:
    explicit DeterministicRng(std::uint64_t seed) noexcept
        : state_(seed == 0u ? 0x9E3779B97F4A7C15ULL : seed) {}
    std::uint64_t next() noexcept {
        state_ ^= state_ >> 12u; state_ ^= state_ << 25u; state_ ^= state_ >> 27u;
        return state_ * 2685821657736338717ULL;
    }
    float unit() noexcept {
        constexpr double scale = 1.0 / 9007199254740992.0;
        return static_cast<float>(static_cast<double>(next() >> 11u) * scale);
    }
    std::uint32_t bounded(std::uint32_t limit) noexcept {
        return limit == 0u ? 0u : static_cast<std::uint32_t>(next() % limit);
    }
private:
    std::uint64_t state_;
};
bool finite_positive(float v) noexcept { return std::isfinite(v) && v > 0.0F; }
std::size_t grid_index(std::uint32_t x, std::uint32_t y, std::uint32_t width) noexcept {
    return static_cast<std::size_t>(y) * width + x;
}
struct HeightSample { float height=0.0F, gradient_x=0.0F, gradient_y=0.0F; };
HeightSample sample_height(const std::vector<float>& map,std::uint32_t width,float x,float y) noexcept {
    const auto cx=static_cast<std::uint32_t>(x), cy=static_cast<std::uint32_t>(y);
    const float tx=x-static_cast<float>(cx),ty=y-static_cast<float>(cy);
    const float h00=map[grid_index(cx,cy,width)],h10=map[grid_index(cx+1u,cy,width)];
    const float h01=map[grid_index(cx,cy+1u,width)],h11=map[grid_index(cx+1u,cy+1u,width)];
    return {h00*(1-tx)*(1-ty)+h10*tx*(1-ty)+h01*(1-tx)*ty+h11*tx*ty,
            (h10-h00)*(1-ty)+(h11-h01)*ty,(h01-h00)*(1-tx)+(h11-h10)*tx};
}
void distribute_to_cell(std::vector<float>& map,std::uint32_t width,float x,float y,
                        float amount,bool deposit) noexcept {
    const auto cx=static_cast<std::uint32_t>(x),cy=static_cast<std::uint32_t>(y);
    const float tx=x-static_cast<float>(cx),ty=y-static_cast<float>(cy);
    const std::array<float,4> weights{{(1-tx)*(1-ty),tx*(1-ty),(1-tx)*ty,tx*ty}};
    const std::array<std::size_t,4> ids{{grid_index(cx,cy,width),grid_index(cx+1u,cy,width),
                                         grid_index(cx,cy+1u,width),grid_index(cx+1u,cy+1u,width)}};
    for(std::size_t i=0;i<ids.size();++i) {
        const float delta=amount*weights[i];
        if(deposit) map[ids[i]]+=delta;
        else map[ids[i]]=std::max(0.0F,map[ids[i]]-delta);
    }
}
float erode_brush(std::vector<float>& map,std::uint32_t width,std::uint32_t height,
                  float x,float y,float requested,std::uint32_t radius) noexcept {
    const int cx=static_cast<int>(x),cy=static_cast<int>(y),r=static_cast<int>(radius);
    double sum=0.0;
    for(int oy=-r;oy<=r;++oy) for(int ox=-r;ox<=r;++ox) {
        const int px=cx+ox,py=cy+oy;const float d=std::sqrt(static_cast<float>(ox*ox+oy*oy));
        if(d>static_cast<float>(radius)||px<1||py<1||px>=static_cast<int>(width)-1||py>=static_cast<int>(height)-1)continue;
        sum+=std::max(0.0F,1.0F-d/(static_cast<float>(radius)+1.0F));
    }
    if(sum<=0.0)return 0.0F;
    double removed=0.0;
    for(int oy=-r;oy<=r;++oy) for(int ox=-r;ox<=r;++ox) {
        const int px=cx+ox,py=cy+oy;const float d=std::sqrt(static_cast<float>(ox*ox+oy*oy));
        if(d>static_cast<float>(radius)||px<1||py<1||px>=static_cast<int>(width)-1||py>=static_cast<int>(height)-1)continue;
        const double w=std::max(0.0F,1.0F-d/(static_cast<float>(radius)+1.0F));
        const auto id=grid_index(static_cast<std::uint32_t>(px),static_cast<std::uint32_t>(py),width);
        const float share=static_cast<float>(static_cast<double>(requested)*w/sum);
        const float actual=std::min(map[id],share);map[id]-=actual;removed+=actual;
    }
    return static_cast<float>(removed);
}
bool valid_erosion_config(const HydraulicErosionConfig& c) noexcept {
    const auto unit=[](float v){return std::isfinite(v)&&v>=0.0F&&v<=1.0F;};
    return c.droplet_count<=2000000u&&c.maximum_lifetime>0u&&c.maximum_lifetime<=1000u&&
        c.erosion_radius<=32u&&unit(c.inertia)&&finite_positive(c.sediment_capacity_factor)&&
        finite_positive(c.minimum_slope)&&unit(c.deposit_rate)&&unit(c.erode_rate)&&
        c.evaporation_rate>=0.0F&&c.evaporation_rate<1.0F&&finite_positive(c.gravity)&&
        finite_positive(c.initial_speed)&&finite_positive(c.initial_water);
}
struct MpmGridNode { float mass=0.0F,momentum_x=0.0F,momentum_y=0.0F; };
struct QuadraticWeights {
    std::array<float,3> x{},y{};float fraction_x=0.0F,fraction_y=0.0F;int base_x=0,base_y=0;
};
QuadraticWeights particle_weights(const MpmParticle2D& p) noexcept {
    QuadraticWeights w;w.base_x=static_cast<int>(std::floor(p.x-0.5F));
    w.base_y=static_cast<int>(std::floor(p.y-0.5F));
    w.fraction_x=p.x-static_cast<float>(w.base_x);w.fraction_y=p.y-static_cast<float>(w.base_y);
    const auto fill=[](float f,std::array<float,3>& o){
        o[0]=0.5F*(1.5F-f)*(1.5F-f);o[1]=0.75F-(f-1.0F)*(f-1.0F);
        o[2]=0.5F*(f-0.5F)*(f-0.5F);
    };fill(w.fraction_x,w.x);fill(w.fraction_y,w.y);return w;
}
bool finite_particle(const MpmParticle2D& p) noexcept {
    const float v[]={p.x,p.y,p.velocity_x,p.velocity_y,p.deformation_00,p.deformation_01,
        p.deformation_10,p.deformation_11,p.affine_00,p.affine_01,p.affine_10,p.affine_11,p.mass,p.volume};
    for(float x:v)if(!std::isfinite(x))return false;
    return p.mass>0.0F&&p.volume>0.0F;
}
} // namespace

PoissonDiskResult PoissonDiskSampler::generate(const PoissonDiskConfig& c) const {
    PoissonDiskResult out;
    if(!finite_positive(c.width)||!finite_positive(c.height)||!finite_positive(c.minimum_distance)||
       c.attempts_per_active_point==0u||c.attempts_per_active_point>256u||
       c.maximum_samples==0u||c.maximum_samples>500000u){out.configuration_valid=false;return out;}
    const double cell=static_cast<double>(c.minimum_distance)/std::sqrt(2.0);
    const double cols_d=std::ceil(static_cast<double>(c.width)/cell);
    const double rows_d=std::ceil(static_cast<double>(c.height)/cell);
    if(!std::isfinite(cols_d)||!std::isfinite(rows_d)||cols_d<1.0||rows_d<1.0||cols_d*rows_d>4000000.0){
        out.configuration_valid=false;return out;}
    const auto cols=static_cast<std::uint32_t>(cols_d),rows=static_cast<std::uint32_t>(rows_d);
    std::vector<std::int32_t> grid(static_cast<std::size_t>(cols)*rows,-1);
    std::vector<std::size_t> active;out.points.reserve(std::min(c.maximum_samples,4096u));
    active.reserve(std::min(c.maximum_samples,4096u));DeterministicRng rng(c.seed);
    const float min_sq=c.minimum_distance*c.minimum_distance;
    const auto cell_for=[cell,cols](const Point2& p){
        return std::pair<std::uint32_t,std::uint32_t>{
            std::min(cols-1u,static_cast<std::uint32_t>(p.x/cell)),static_cast<std::uint32_t>(p.y/cell)};};
    const Point2 first{rng.unit()*c.width,rng.unit()*c.height};out.points.push_back(first);active.push_back(0u);
    const auto initial=cell_for(first);grid[grid_index(initial.first,initial.second,cols)]=0;
    while(!active.empty()&&out.points.size()<c.maximum_samples){
        const auto slot=rng.bounded(static_cast<std::uint32_t>(active.size()));
        const Point2 origin=out.points[active[slot]];bool found=false;
        for(std::uint32_t attempt=0;attempt<c.attempts_per_active_point;++attempt){
            const float angle=rng.unit()*6.2831853071795864769F;
            const float radius=c.minimum_distance*(1.0F+rng.unit());
            const Point2 candidate{origin.x+std::cos(angle)*radius,origin.y+std::sin(angle)*radius};
            if(candidate.x<0||candidate.y<0||candidate.x>=c.width||candidate.y>=c.height)continue;
            const auto cellpos=cell_for(candidate);
            const int minx=std::max(0,static_cast<int>(cellpos.first)-2);
            const int maxx=std::min(static_cast<int>(cols)-1,static_cast<int>(cellpos.first)+2);
            const int miny=std::max(0,static_cast<int>(cellpos.second)-2);
            const int maxy=std::min(static_cast<int>(rows)-1,static_cast<int>(cellpos.second)+2);
            bool valid=true;
            for(int gy=miny;gy<=maxy&&valid;++gy)for(int gx=minx;gx<=maxx;++gx){
                const auto existing=grid[grid_index(static_cast<std::uint32_t>(gx),static_cast<std::uint32_t>(gy),cols)];
                if (existing < 0) {
                    continue;
                }
                const auto& p = out.points[static_cast<std::size_t>(existing)];
                const float dx=candidate.x-p.x,dy=candidate.y-p.y;
                if(dx*dx+dy*dy<min_sq){valid=false;break;}}
            if(!valid)continue;
            const auto id=out.points.size();out.points.push_back(candidate);active.push_back(id);
            grid[grid_index(cellpos.first,cellpos.second,cols)]=static_cast<std::int32_t>(id);
            found=true;break;
        }
        if(!found){active[slot]=active.back();active.pop_back();}
    }
    return out;
}

HydraulicErosionResult HydraulicErosion::apply(const std::vector<float>& source,std::uint32_t width,
                                                std::uint32_t height,const HydraulicErosionConfig& c) const {
    HydraulicErosionResult out;
    if(width<3u||height<3u||width>4096u||height>4096u||
       static_cast<std::uint64_t>(width)*height>16000000ULL||
       source.size()!=static_cast<std::size_t>(width)*height||!valid_erosion_config(c)||
       !std::all_of(source.begin(),source.end(),[](float v){return std::isfinite(v)&&v>=0.0F;})){
        out.configuration_valid=false;return out;}
    out.heights=source;if(c.droplet_count==0u)return out;
    DeterministicRng rng(c.seed);const float maxx=static_cast<float>(width-2u),maxy=static_cast<float>(height-2u);
    for(std::uint32_t drop=0;drop<c.droplet_count;++drop){
        float x=1.0F+rng.unit()*std::max(0.001F,maxx-1.0F);
        float y=1.0F+rng.unit()*std::max(0.001F,maxy-1.0F);
        float dx=0,dy=0,speed=c.initial_speed,water=c.initial_water,sediment=0;
        for(std::uint32_t life=0;life<c.maximum_lifetime;++life){
            const auto old=sample_height(out.heights,width,x,y);
            dx=dx*c.inertia-old.gradient_x*(1-c.inertia);dy=dy*c.inertia-old.gradient_y*(1-c.inertia);
            const float len2=dx*dx+dy*dy;
            if(len2<=1.0e-12F){const float a=rng.unit()*6.2831853071795864769F;dx=std::cos(a);dy=std::sin(a);}
            else{const float inv=1.0F/std::sqrt(len2);dx*=inv;dy*=inv;}
            const float nx=x+dx,ny=y+dy;
            if(nx<1.0F||ny<1.0F||nx>=static_cast<float>(width-2u)||ny>=static_cast<float>(height-2u))break;
            const auto next=sample_height(out.heights,width,nx,ny);const float dh=next.height-old.height;
            const float capacity=std::max(-dh,c.minimum_slope)*speed*water*c.sediment_capacity_factor;
            if(sediment>capacity||dh>0.0F){
                const float wanted=dh>0.0F?std::min(dh,sediment):(sediment-capacity)*c.deposit_rate;
                const float amount=std::max(0.0F,wanted);
                if(amount>0){distribute_to_cell(out.heights,width,x,y,amount,true);sediment-=amount;out.total_deposited+=amount;}
            }else{
                const float available=std::max(0.0F,capacity-sediment);
                const float amount=std::max(0.0F,std::min(available*c.erode_rate,std::max(-dh,c.minimum_slope)));
                if(amount>0){const float actual=erode_brush(out.heights,width,height,x,y,amount,c.erosion_radius);
                    sediment+=actual;out.total_eroded+=actual;}
            }
            speed=std::sqrt(std::max(0.0F,speed*speed-dh*c.gravity));water*=1.0F-c.evaporation_rate;
            x=nx;y=ny;if(water<=0.01F||speed<=0.01F)break;
        }
        if(sediment>0.0F&&x>=0.0F&&y>=0.0F&&x<static_cast<float>(width-1u)&&y<static_cast<float>(height-1u)){
            distribute_to_cell(out.heights,width,x,y,sediment,true);out.total_deposited+=sediment;}
        ++out.droplets_processed;
    }
    return out;
}

Mpm2DResult MaterialPointMethod2D::step(const std::vector<MpmParticle2D>& source,
                                         const Mpm2DConfig& c) const {
    Mpm2DResult out;
    const bool valid=c.grid_resolution>=8u&&c.grid_resolution<=256u&&finite_positive(c.time_step)&&
        c.time_step<=0.01F&&std::isfinite(c.gravity_x)&&std::isfinite(c.gravity_y)&&
        std::isfinite(c.lame_lambda)&&c.lame_lambda>=0&&c.lame_lambda<=10000&&
        std::isfinite(c.lame_mu)&&c.lame_mu>=0&&c.lame_mu<=10000&&
        c.maximum_particles>0u&&c.maximum_particles<=200000u&&source.size()<=c.maximum_particles;
    if(!valid){out.configuration_valid=false;return out;}
    const auto n=c.grid_resolution;const float upper=static_cast<float>(n-3u);
    for(const auto& p:source)if(!finite_particle(p)||p.x<2||p.y<2||p.x>=upper||p.y>=upper){
        out.configuration_valid=false;return out;}
    std::vector<MpmGridNode> grid(static_cast<std::size_t>(n)*n);
    const float dt=c.time_step,lambda=c.lame_lambda,mu=c.lame_mu;
    // P2G transfer: quadratic B-spline weights, MLS affine momentum and corotated elastic stress.
    for(const auto& p:source){
        const auto w=particle_weights(p);
        const float det=p.deformation_00*p.deformation_11-p.deformation_01*p.deformation_10;
        const float angle=std::atan2(p.deformation_10-p.deformation_01,p.deformation_00+p.deformation_11);
        const float co=std::cos(angle),si=std::sin(angle),r00=co,r01=-si,r10=si,r11=co;
        const float t00=p.deformation_00*p.deformation_00+p.deformation_01*p.deformation_01;
        const float t01=p.deformation_00*p.deformation_10+p.deformation_01*p.deformation_11;
        const float t11=p.deformation_10*p.deformation_10+p.deformation_11*p.deformation_11;
        const float pressure=lambda*(det-1.0F)*det;
        const float s00=2*mu*((p.deformation_00-r00)*t00+(p.deformation_01-r01)*t01)+pressure;
        const float s01=2*mu*((p.deformation_00-r00)*t01+(p.deformation_01-r01)*t11);
        const float s10=2*mu*((p.deformation_10-r10)*t00+(p.deformation_11-r11)*t01);
        const float s11=2*mu*((p.deformation_10-r10)*t01+(p.deformation_11-r11)*t11)+pressure;
        const float a00=p.mass*p.affine_00-dt*4*p.volume*s00,a01=p.mass*p.affine_01-dt*4*p.volume*s01;
        const float a10=p.mass*p.affine_10-dt*4*p.volume*s10,a11=p.mass*p.affine_11-dt*4*p.volume*s11;
        for(int gy=0;gy<3;++gy)for(int gx=0;gx<3;++gx){
            const int ix=w.base_x+gx,iy=w.base_y+gy;
            const float weight=w.x[static_cast<std::size_t>(gx)]*w.y[static_cast<std::size_t>(gy)];
            const float px=static_cast<float>(gx)-w.fraction_x,py=static_cast<float>(gy)-w.fraction_y;
            auto& node=grid[grid_index(static_cast<std::uint32_t>(ix),static_cast<std::uint32_t>(iy),n)];
            node.mass+=weight*p.mass;
            node.momentum_x+=weight*(p.mass*p.velocity_x+a00*px+a01*py);
            node.momentum_y+=weight*(p.mass*p.velocity_y+a10*px+a11*py);
        }
    }
    // Grid update: gravity and non-sticky wall constraints.
    for(std::uint32_t y=0;y<n;++y)for(std::uint32_t x=0;x<n;++x){
        auto& node=grid[grid_index(x,y,n)];if(node.mass<=1.0e-12F)continue;
        node.momentum_x=node.momentum_x/node.mass+dt*c.gravity_x;
        node.momentum_y=node.momentum_y/node.mass+dt*c.gravity_y;
        if(x<2u&&node.momentum_x<0)node.momentum_x=0;
        if(x>=n-2u&&node.momentum_x>0)node.momentum_x=0;
        if(y<2u&&node.momentum_y<0)node.momentum_y=0;
        if(y>=n-2u&&node.momentum_y>0)node.momentum_y=0;
    }
    // G2P transfer: APIC affine velocity and deformation-gradient update.
    out.particles=source;
    for(std::size_t i=0;i<source.size();++i){
        const auto& p=source[i];const auto w=particle_weights(p);
        float vx=0,vy=0,c00=0,c01=0,c10=0,c11=0;
        for(int gy=0;gy<3;++gy)for(int gx=0;gx<3;++gx){
            const int ix=w.base_x+gx,iy=w.base_y+gy;
            const float weight=w.x[static_cast<std::size_t>(gx)]*w.y[static_cast<std::size_t>(gy)];
            const float px=static_cast<float>(gx)-w.fraction_x,py=static_cast<float>(gy)-w.fraction_y;
            const auto& node=grid[grid_index(static_cast<std::uint32_t>(ix),static_cast<std::uint32_t>(iy),n)];
            vx+=weight*node.momentum_x;vy+=weight*node.momentum_y;
            c00+=4*weight*node.momentum_x*px;c01+=4*weight*node.momentum_x*py;
            c10+=4*weight*node.momentum_y*px;c11+=4*weight*node.momentum_y*py;
        }
        auto& next=out.particles[i];next.velocity_x=vx;next.velocity_y=vy;
        next.affine_00=c00;next.affine_01=c01;next.affine_10=c10;next.affine_11=c11;
        const float a00=1+dt*c00,a01=dt*c01,a10=dt*c10,a11=1+dt*c11;
        next.deformation_00=a00*p.deformation_00+a01*p.deformation_10;
        next.deformation_01=a00*p.deformation_01+a01*p.deformation_11;
        next.deformation_10=a10*p.deformation_00+a11*p.deformation_10;
        next.deformation_11=a10*p.deformation_01+a11*p.deformation_11;
        next.x+=dt*vx;next.y+=dt*vy;
        if(!finite_particle(next)){out.particles.clear();out.configuration_valid=false;return out;}
    }
    return out;
}
} // namespace webcity
