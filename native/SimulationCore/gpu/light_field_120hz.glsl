#[compute]
#version 450

// Compact 64x32x64 incident-light probe field. One pass refreshes sampled
// illumination; particles/cells then read their own interpolated local value.
layout(local_size_x = 4, local_size_y = 4, local_size_z = 4) in;

struct LocalLight {
    vec4 position_radius;
    vec4 color_energy;
};
layout(set = 0, binding = 0, std430) readonly buffer LightBuffer {
    LocalLight lights[];
} light_buffer;
layout(set = 0, binding = 1, r16f) uniform writeonly image3D incident_light_out;
layout(set = 0, binding = 2) uniform sampler3D visibility_field;

layout(push_constant, std430) uniform LightFieldParams {
    uvec4 dimensions;
    vec4 world_minimum;
    vec4 world_extent;
    uint light_count;
    float ambient_light;
    float max_normalized_light;
    float visibility_bias;
} params;

void main() {
    uvec3 cell = gl_GlobalInvocationID.xyz;
    uvec3 dims = params.dimensions.xyz;
    if (any(greaterThanEqual(cell, dims))) return;

    vec3 uvw = (vec3(cell) + vec3(0.5)) / vec3(dims);
    vec3 world_position = params.world_minimum.xyz + uvw * params.world_extent.xyz;
    float visibility = clamp(textureLod(visibility_field, uvw, 0.0).r + params.visibility_bias, 0.0, 1.0);
    float illumination = max(params.ambient_light, 0.0);
    uint safe_count = min(params.light_count, uint(light_buffer.lights.length()));

    for (uint i = 0u; i < safe_count; ++i) {
        LocalLight light = light_buffer.lights[i];
        vec3 delta = light.position_radius.xyz - world_position;
        float distance_to_light = length(delta);
        float radius = max(light.position_radius.w, 0.001);
        float attenuation = clamp(1.0 - distance_to_light / radius, 0.0, 1.0);
        attenuation *= attenuation;
        float luminance = dot(light.color_energy.rgb, vec3(0.2126, 0.7152, 0.0722));
        illumination += luminance * max(light.color_energy.a, 0.0) * attenuation * visibility;
    }
    imageStore(incident_light_out, ivec3(cell),
        vec4(clamp(illumination, 0.0, params.max_normalized_light), 0.0, 0.0, 1.0));
}
