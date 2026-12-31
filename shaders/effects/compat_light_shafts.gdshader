shader_type spatial;
render_mode unshaded, blend_add, depth_draw_never, cull_disabled;

uniform vec4 shaft_color : source_color = vec4(1.0, 0.82, 0.58, 1.0);
uniform float shaft_intensity : hint_range(0.0, 4.0) = 0.65;
uniform float edge_softness : hint_range(0.01, 1.0) = 0.35;
uniform float vertical_fade : hint_range(0.0, 1.0) = 0.22;
uniform float pulse_speed : hint_range(0.0, 3.0) = 0.18;

void fragment() {
    float horizontal = abs(UV.x - 0.5) * 2.0;
    float beam = 1.0 - smoothstep(1.0 - edge_softness, 1.0, horizontal);
    float fade_in = smoothstep(0.0, max(vertical_fade, 0.001), UV.y);
    float fade_out = 1.0 - smoothstep(0.72, 1.0, UV.y);
    float pulse = 0.92 + 0.08 * sin(TIME * pulse_speed + UV.y * 8.0);
    ALBEDO = shaft_color.rgb;
    ALPHA = beam * fade_in * fade_out * shaft_color.a * shaft_intensity * pulse;
}
