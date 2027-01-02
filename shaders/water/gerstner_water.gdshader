shader_type spatial;

uniform vec4 water_color : source_color = vec4(0.035, 0.20, 0.29, 1.0);
uniform float roughness_value : hint_range(0.0, 1.0) = 0.12;
uniform float metallic_value : hint_range(0.0, 1.0) = 0.18;
uniform float wave_amplitude : hint_range(0.0, 1.5) = 0.18;
uniform float wave_length : hint_range(0.5, 80.0) = 12.0;
uniform float wave_speed : hint_range(0.0, 8.0) = 1.2;
uniform float wave_steepness : hint_range(0.0, 1.0) = 0.55;

vec3 gerstner(vec2 position, vec2 direction, float amplitude, float wavelength, float speed, float steepness) {
    vec2 d = normalize(direction);
    float k = TAU / max(wavelength, 0.001);
    float phase = k * dot(d, position) - speed * TIME;
    float horizontal = steepness * amplitude * cos(phase);
    float vertical = amplitude * sin(phase);
    return vec3(d.x * horizontal, vertical, d.y * horizontal);
}

vec3 displaced_position(vec2 p) {
    vec3 result = vec3(p.x, 0.0, p.y);
    result += gerstner(p, vec2(1.0, 0.25), wave_amplitude, wave_length, wave_speed, wave_steepness);
    result += gerstner(p, vec2(-0.35, 1.0), wave_amplitude * 0.48, wave_length * 0.63, wave_speed * 1.21, wave_steepness * 0.7);
    result += gerstner(p, vec2(0.7, 0.8), wave_amplitude * 0.22, wave_length * 0.37, wave_speed * 1.67, wave_steepness * 0.45);
    return result;
}

void vertex() {
    const float epsilon = 0.08;
    vec2 p = VERTEX.xz;
    vec3 center = displaced_position(p);
    vec3 tangent_x = displaced_position(p + vec2(epsilon, 0.0)) - center;
    vec3 tangent_z = displaced_position(p + vec2(0.0, epsilon)) - center;
    VERTEX = center;
    NORMAL = normalize(cross(tangent_z, tangent_x));
}

void fragment() {
    ALBEDO = water_color.rgb;
    ROUGHNESS = roughness_value;
    METALLIC = metallic_value;
}
