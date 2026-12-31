shader_type spatial;

uniform sampler2D planar_reflection_texture : filter_linear;
uniform vec4 water_tint : source_color = vec4(0.035, 0.12, 0.18, 1.0);
uniform float reflection_strength : hint_range(0.0, 1.0) = 0.72;
uniform float water_roughness : hint_range(0.0, 1.0) = 0.18;
uniform float distortion_strength : hint_range(0.0, 0.03) = 0.002;
uniform sampler2D ripple_noise : repeat_enable;

void fragment() {
    vec2 ripple = texture(ripple_noise, UV * 5.0 + vec2(TIME * 0.025, -TIME * 0.018)).rg * 2.0 - 1.0;
    vec2 reflection_uv = clamp(SCREEN_UV + ripple * distortion_strength, vec2(0.001), vec2(0.999));
    vec3 reflected = texture(planar_reflection_texture, reflection_uv).rgb;
    ALBEDO = mix(water_tint.rgb, reflected, reflection_strength);
    ROUGHNESS = water_roughness;
    METALLIC = 0.08;
}
