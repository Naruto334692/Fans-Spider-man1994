shader_type spatial;

uniform sampler2D base_albedo : source_color, repeat_enable;
uniform sampler2D overlay_albedo : source_color, repeat_enable;
uniform sampler2D wear_mask : hint_default_white, repeat_enable;
uniform sampler2D base_normal : hint_normal, repeat_enable;
uniform sampler2D overlay_normal : hint_normal, repeat_enable;
uniform float layer_blend : hint_range(0.0, 1.0) = 0.35;
uniform float wear_strength : hint_range(0.0, 1.0) = 0.65;
uniform float base_roughness : hint_range(0.0, 1.0) = 0.82;
uniform float overlay_roughness : hint_range(0.0, 1.0) = 0.95;
uniform float metallic_value : hint_range(0.0, 1.0) = 0.0;
uniform float uv_scale : hint_range(0.01, 64.0) = 1.0;

void fragment() {
    vec2 tiled_uv = UV * uv_scale;
    vec3 base_color = texture(base_albedo, tiled_uv).rgb;
    vec3 overlay_color = texture(overlay_albedo, tiled_uv * 1.73).rgb;
    float wear = texture(wear_mask, tiled_uv).r * wear_strength;
    float blend_amount = clamp(layer_blend + wear * (1.0 - layer_blend), 0.0, 1.0);

    ALBEDO = mix(base_color, overlay_color, blend_amount);
    ROUGHNESS = mix(base_roughness, overlay_roughness, blend_amount);
    METALLIC = metallic_value;
    NORMAL_MAP = mix(
        texture(base_normal, tiled_uv).rgb,
        texture(overlay_normal, tiled_uv * 1.73).rgb,
        blend_amount
    );
}
