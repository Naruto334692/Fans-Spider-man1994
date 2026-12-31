shader_type spatial;
render_mode unshaded, blend_mix, depth_draw_never, cull_disabled;

uniform sampler2D screen_texture : hint_screen_texture, repeat_disable, filter_linear;
uniform sampler2D distortion_noise : repeat_enable, filter_linear;
uniform float distortion_strength : hint_range(0.0, 0.08) = 0.012;
uniform float noise_scale : hint_range(0.1, 32.0) = 4.0;
uniform float animation_speed : hint_range(0.0, 4.0) = 0.7;
uniform float opacity : hint_range(0.0, 1.0) = 0.92;

void fragment() {
    vec2 noise_uv = UV * noise_scale + vec2(TIME * animation_speed, -TIME * animation_speed * 0.63);
    vec2 flow = texture(distortion_noise, noise_uv).rg * 2.0 - 1.0;
    vec2 warped_uv = clamp(SCREEN_UV + flow * distortion_strength, vec2(0.001), vec2(0.999));
    ALBEDO = texture(screen_texture, warped_uv).rgb;
    ALPHA = opacity;
}
