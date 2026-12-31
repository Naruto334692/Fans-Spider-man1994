#[compute]
#version 450
layout(local_size_x = 4, local_size_y = 4, local_size_z = 4) in;

layout(set = 0, binding = 0, std430) readonly buffer FireInput {
    vec4 cells_in[]; // density, temperature, fuel, local_time
} fire_in;
layout(set = 0, binding = 1, std430) writeonly buffer FireOutput {
    vec4 cells_out[];
} fire_out;
layout(set = 0, binding = 2) uniform sampler3D light_field;

layout(push_constant, std430) uniform FireParams {
    uvec4 dimensions;
    float world_delta_seconds;
    float minimum_time_scale;
    float maximum_time_scale;
    float heat_diffusion;
    float fuel_burn_rate;
    float cooling_rate;
    float buoyancy_bias;
    float light_response_power;
    vec4 world_minimum;
    vec4 world_extent;
} params;

uint flatten_cell(uvec3 p) {
    return p.x + params.dimensions.x * (p.y + params.dimensions.y * p.z);
}

float read_temperature(ivec3 p, ivec3 size, float fallback_value) {
    if (any(lessThan(p, ivec3(0))) || any(greaterThanEqual(p, size))) return fallback_value;
    return fire_in.cells_in[flatten_cell(uvec3(p))].y;
}

void main() {
    uvec3 cell = gl_GlobalInvocationID.xyz;
    uvec3 size_u = params.dimensions.xyz;
    if (any(greaterThanEqual(cell, size_u))) return;
    uint index = flatten_cell(cell);
    vec4 state = fire_in.cells_in[index];

    vec3 uvw = (vec3(cell) + vec3(0.5)) / vec3(size_u);
    float received_light = textureLod(light_field, uvw, 0.0).r;
    float light_factor = pow(clamp(received_light, 0.0, 1.0), max(params.light_response_power, 0.01));
    float local_scale = mix(params.minimum_time_scale, params.maximum_time_scale, light_factor);
    float local_dt = params.world_delta_seconds * local_scale;

    ivec3 p = ivec3(cell);
    ivec3 grid = ivec3(size_u);
    float sum = 0.0;
    sum += read_temperature(p + ivec3(1,0,0), grid, state.y);
    sum += read_temperature(p + ivec3(-1,0,0), grid, state.y);
    sum += read_temperature(p + ivec3(0,1,0), grid, state.y);
    sum += read_temperature(p + ivec3(0,-1,0), grid, state.y);
    sum += read_temperature(p + ivec3(0,0,1), grid, state.y);
    sum += read_temperature(p + ivec3(0,0,-1), grid, state.y);
    float neighbor_average = sum / 6.0;

    float burn = min(state.z, max(state.y, 0.0) * params.fuel_burn_rate * local_dt);
    float temperature = state.y + (neighbor_average - state.y) * params.heat_diffusion * local_dt;
    temperature = max(0.0, temperature + burn * (1.0 + params.buoyancy_bias) - params.cooling_rate * local_dt);
    float density = max(0.0, state.x * exp(-0.08 * local_dt) + burn * 0.65);
    fire_out.cells_out[index] = vec4(density, temperature, max(0.0, state.z - burn), state.w + local_dt);
}
