shader_type sky;

uniform vec3 rayleigh_tint : source_color = vec3(0.22, 0.42, 0.9);
uniform vec3 mie_tint : source_color = vec3(1.0, 0.58, 0.32);
uniform float rayleigh_strength : hint_range(0.0, 4.0) = 1.0;
uniform float mie_strength : hint_range(0.0, 4.0) = 0.45;
uniform float mie_g : hint_range(0.0, 0.95) = 0.76;
uniform float atmosphere_exposure : hint_range(0.1, 8.0) = 1.2;
uniform vec3 zenith_color : source_color = vec3(0.10, 0.25, 0.52);
uniform vec3 horizon_color : source_color = vec3(0.78, 0.58, 0.43);

void sky() {
    vec3 view_dir = normalize(EYEDIR);
    float elevation = clamp(view_dir.y, -0.15, 1.0);
    float horizon = 1.0 - smoothstep(-0.08, 0.55, elevation);
    vec3 base_sky = mix(zenith_color, horizon_color, horizon);

    float sun_amount = 0.0;
    if (LIGHT0_ENABLED) {
        vec3 sun_dir = normalize(-LIGHT0_DIRECTION);
        float mu = clamp(dot(view_dir, sun_dir), 0.0, 1.0);
        float rayleigh_phase = 0.75 * (1.0 + mu * mu);
        float g = mie_g;
        float mie_phase = (1.0 - g * g) / pow(max(1.0 + g * g - 2.0 * g * mu, 0.001), 1.5);
        vec3 rayleigh = rayleigh_tint * rayleigh_phase * rayleigh_strength * (0.25 + 0.75 * horizon);
        vec3 mie = mie_tint * mie_phase * mie_strength * 0.035;
        base_sky += (rayleigh + mie) * LIGHT0_COLOR * LIGHT0_ENERGY;
        sun_amount = pow(mu, 700.0) * LIGHT0_ENERGY;
    }

    float below_horizon = 1.0 - smoothstep(-0.2, 0.0, elevation);
    vec3 night_color = vec3(0.012, 0.018, 0.04);
    vec3 result = mix(base_sky, night_color, below_horizon * 0.92);
    result += vec3(1.0, 0.72, 0.42) * sun_amount;
    COLOR = result * atmosphere_exposure;
}
