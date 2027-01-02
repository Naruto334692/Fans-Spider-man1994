#[compute]
#version 450
layout(local_size_x = 256, local_size_y = 1, local_size_z = 1) in;

struct WaterParticle {
    vec4 position_age;  // xyz world position, w per-particle local age
    vec4 velocity_mass; // xyz velocity, w mass
};
layout(set = 0, binding = 0, std430) buffer WaterParticles {
    WaterParticle particles[];
} water;
layout(set = 0, binding = 1) uniform sampler3D light_field;

layout(push_constant, std430) uniform SimParams {
    uint particle_count;
    float world_delta_seconds;
    float minimum_time_scale;
    float maximum_time_scale;
    vec4 world_minimum;
    vec4 world_extent;
    vec4 gravity_and_drag; // xyz gravity, w drag
    float light_response_power;
} params;

void main() {
    uint id = gl_GlobalInvocationID.x;
    if (id >= params.particle_count) return;

    WaterParticle particle = water.particles[id];
    vec3 uvw = (particle.position_age.xyz - params.world_minimum.xyz) /
               max(params.world_extent.xyz, vec3(0.0001));
    float received_light = textureLod(light_field, clamp(uvw, vec3(0.0), vec3(1.0)), 0.0).r;
    float light_factor = pow(clamp(received_light, 0.0, 1.0), max(params.light_response_power, 0.01));
    float local_time_scale = mix(params.minimum_time_scale, params.maximum_time_scale, light_factor);
    float local_dt = params.world_delta_seconds * local_time_scale;

    vec3 velocity = particle.velocity_mass.xyz + params.gravity_and_drag.xyz * local_dt;
    velocity *= exp(-max(params.gravity_and_drag.w, 0.0) * local_dt);
    vec3 position = particle.position_age.xyz + velocity * local_dt;
    if (position.y < params.world_minimum.y) {
        position.y = params.world_minimum.y;
        velocity.y = abs(velocity.y) * 0.22;
        velocity.xz *= 0.78;
    }
    particle.position_age = vec4(position, particle.position_age.w + local_dt);
    particle.velocity_mass.xyz = velocity;
    water.particles[id] = particle;
}
