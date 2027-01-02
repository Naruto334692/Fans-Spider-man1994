#[compute]
#version 450
layout(local_size_x = 16, local_size_y = 16, local_size_z = 1) in;
layout(set = 0, binding = 0, r32f) uniform readonly image2D height_in;
layout(set = 0, binding = 1, r32f) uniform writeonly image2D height_out;
layout(set = 0, binding = 2, std430) buffer SandLocalTime {
    float local_seconds[];
} sand_clock;
layout(set = 0, binding = 3) uniform sampler3D light_field;

layout(push_constant, std430) uniform SandParams {
    uvec2 dimensions;
    float world_delta_seconds;
    float minimum_time_scale;
    float maximum_time_scale;
    float relaxation_rate;
    float light_response_power;
} params;

void main() {
    uvec2 cell = gl_GlobalInvocationID.xy;
    if (any(greaterThanEqual(cell, params.dimensions))) return;
    ivec2 p = ivec2(cell);
    ivec2 size = ivec2(params.dimensions);
    float center = imageLoad(height_in, p).r;
    float sum = center * 4.0;
    if (p.x > 0) sum += imageLoad(height_in, p + ivec2(-1,0)).r;
    if (p.x + 1 < size.x) sum += imageLoad(height_in, p + ivec2(1,0)).r;
    if (p.y > 0) sum += imageLoad(height_in, p + ivec2(0,-1)).r;
    if (p.y + 1 < size.y) sum += imageLoad(height_in, p + ivec2(0,1)).r;

    vec3 uvw = vec3((vec2(cell) + vec2(0.5)) / vec2(params.dimensions), 0.5);
    float received_light = textureLod(light_field, uvw, 0.0).r;
    float light_factor = pow(clamp(received_light, 0.0, 1.0), max(params.light_response_power, 0.01));
    float local_time_scale = mix(params.minimum_time_scale, params.maximum_time_scale, light_factor);
    float local_dt = params.world_delta_seconds * local_time_scale;
    uint index = cell.y * params.dimensions.x + cell.x;
    sand_clock.local_seconds[index] += local_dt;

    float average = sum / 8.0;
    float amount = clamp(local_dt * params.relaxation_rate, 0.0, 0.2);
    imageStore(height_out, p, vec4(center + (average - center) * amount, 0.0, 0.0, 1.0));
}
