shader_type spatial;

uniform sampler2D splat_map : repeat_enable;
uniform sampler2D grass_albedo : source_color, repeat_enable;
uniform sampler2D dirt_albedo : source_color, repeat_enable;
uniform sampler2D rock_albedo : source_color, repeat_enable;
uniform sampler2D concrete_albedo : source_color, repeat_enable;
uniform float uv_scale : hint_range(0.01, 64.0) = 4.0;
uniform float grass_roughness : hint_range(0.0, 1.0) = 0.9;
uniform float dirt_roughness : hint_range(0.0, 1.0) = 1.0;
uniform float rock_roughness : hint_range(0.0, 1.0) = 0.78;
uniform float concrete_roughness : hint_range(0.0, 1.0) = 0.82;

void fragment() {
    vec2 tiled_uv = UV * uv_scale;
    vec4 weights = max(texture(splat_map, UV), vec4(0.0));
    float total = dot(weights, vec4(1.0));
    weights = total > 0.0001 ? weights / total : vec4(1.0, 0.0, 0.0, 0.0);

    vec3 grass = texture(grass_albedo, tiled_uv).rgb;
    vec3 dirt = texture(dirt_albedo, tiled_uv).rgb;
    vec3 rock = texture(rock_albedo, tiled_uv).rgb;
    vec3 concrete = texture(concrete_albedo, tiled_uv).rgb;

    ALBEDO = grass * weights.r + dirt * weights.g + rock * weights.b + concrete * weights.a;
    ROUGHNESS = grass_roughness * weights.r + dirt_roughness * weights.g
        + rock_roughness * weights.b + concrete_roughness * weights.a;
}
