shader_type spatial;
render_mode blend_mix, depth_draw_opaque, cull_back;

uniform sampler2D screen_texture : hint_screen_texture, repeat_disable, filter_linear;
uniform sampler2D normal_texture : hint_normal, repeat_enable;
uniform vec4 shallow_tint : source_color = vec4(0.10, 0.36, 0.43, 1.0);
uniform float refraction_strength : hint_range(0.0, 0.08) = 0.018;
uniform float refraction_mix : hint_range(0.0, 1.0) = 0.82;
uniform float water_roughness : hint_range(0.0, 1.0) = 0.12;
uniform float normal_scale : hint_range(0.01, 16.0) = 1.0;

void fragment() {
    vec3 normal_sample = texture(normal_texture, UV * normal_scale).rgb * 2.0 - 1.0;
    vec2 refracted_uv = clamp(SCREEN_UV + normal_sample.xy * refraction_strength,
        vec2(0.001), vec2(0.999));
    vec3 transmitted = texture(screen_texture, refracted_uv).rgb;
    ALBEDO = mix(shallow_tint.rgb, transmitted, refraction_mix);
    ROUGHNESS = water_roughness;
    METALLIC = 0.02;
}
