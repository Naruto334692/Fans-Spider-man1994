shader_type canvas_item;

uniform sampler2D screen_texture : hint_screen_texture, filter_linear;
uniform vec3 warm_highlight_tint : source_color = vec3(1.0, 0.82, 0.64);
uniform vec3 cool_shadow_tint : source_color = vec3(0.68, 0.80, 1.0);
uniform float grade_strength : hint_range(0.0, 1.0) = 0.28;
uniform float shadow_start : hint_range(0.0, 1.0) = 0.08;
uniform float shadow_end : hint_range(0.0, 1.0) = 0.48;
uniform float highlight_start : hint_range(0.0, 1.0) = 0.52;
uniform float highlight_end : hint_range(0.0, 1.0) = 0.92;
uniform float contrast : hint_range(0.5, 1.8) = 1.08;
uniform float saturation : hint_range(0.0, 2.0) = 1.02;

void fragment() {
    vec3 source = texture(screen_texture, SCREEN_UV).rgb;
    float luminance = dot(source, vec3(0.2126, 0.7152, 0.0722));
    float shadow_mask = 1.0 - smoothstep(shadow_start, shadow_end, luminance);
    float highlight_mask = smoothstep(highlight_start, highlight_end, luminance);

    vec3 graded = mix(source, source * cool_shadow_tint, shadow_mask * grade_strength);
    graded = mix(graded, graded * warm_highlight_tint, highlight_mask * grade_strength);
    graded = (graded - vec3(0.5)) * contrast + vec3(0.5);

    float graded_luminance = dot(graded, vec3(0.2126, 0.7152, 0.0722));
    graded = mix(vec3(graded_luminance), graded, saturation);
    COLOR = vec4(max(graded, vec3(0.0)), 1.0);
}
