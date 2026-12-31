#[compute]
#version 450
layout(local_size_x = 256, local_size_y = 1, local_size_z = 1) in;

struct SandGrain {
    vec4 position_age;
    vec4 velocity_mass;
};
layout(set = 0, binding = 0, std430) buffer SandGrains {
    SandGrain grains[];
} sand;
layout(set = 0, binding = 1) uniform sampler3D light_field;
layout(set = 0, binding = 2) uniform sampler2D sand_surface_height;

layout(push_constant, std430) uniform SandParams {
    uint grain_count;
    float world_delta_seconds;
    float minimum_time_scale;
    float maximum_time_scale;
    vec4 world_minimum;
    vec4 world_extent;
    vec4 gravity_friction;
    float light_response_power;
} params;

void main() {
    uint id = gl_GlobalInvocationID.x;
    if (id >= params.grain_count) return;
    SandGrain grain = sand.grains[id];
    vec3 uvw = (grain.position_age.xyz - params.world_minimum.xyz) /
        max(params.world_extent.xyz, vec3(0.0001));
    float light = textureLod(light_field, clamp(uvw, vec3(0.0), vec3(1.0)), 0.0).r;
    float response = pow(clamp(light, 0.0, 1.0), max(params.light_response_power, 0.01));
    float local_scale = mix(params.minimum_time_scale, params.maximum_time_scale, response);
    float local_dt = params.world_delta_seconds * local_scale;

    vec3 velocity = grain.velocity_mass.xyz + params.gravity_friction.xyz * local_dt;
    velocity.xz *= exp(-max(params.gravity_friction.w, 0.0) * local_dt);
    vec3 position = grain.position_age.xyz + velocity * local_dt;
    float floor_height = textureLod(sand_surface_height, clamp(uvw.xz, vec2(0.0), vec2(1.0)), 0.0).r;
    if (position.y < floor_height) {
        position.y = floor_height;
        velocity.y = 0.0;
        velocity.xz *= 0.72;
    }
    grain.position_age = vec4(position, grain.position_age.w + local_dt);
    grain.velocity_mass.xyz = velocity;
    sand.grains[id] = grain;
}
