shader_type fog;

uniform sampler3D cloud_noise;
uniform vec3 cloud_albedo : source_color = vec3(0.78, 0.82, 0.9);
uniform vec3 cloud_emission : source_color = vec3(0.015, 0.02, 0.035);
uniform vec3 wind_direction = vec3(0.015, 0.0, 0.006);
uniform float cloud_density : hint_range(0.0, 2.0) = 0.16;
uniform float cloud_threshold : hint_range(0.0, 1.0) = 0.48;
uniform float cloud_softness : hint_range(0.01, 0.5) = 0.16;
uniform float noise_scale : hint_range(0.1, 16.0) = 2.0;

void fog() {
    vec3 noise_uv = UVW * noise_scale + wind_direction * TIME;
    float noise_value = texture(cloud_noise, noise_uv).r;
    float cloud_shape = smoothstep(cloud_threshold, cloud_threshold + cloud_softness, noise_value);
    float vertical_fade = smoothstep(0.0, 0.18, UVW.y) * (1.0 - smoothstep(0.72, 1.0, UVW.y));
    DENSITY = cloud_density * cloud_shape * vertical_fade;
    ALBEDO = cloud_albedo;
    EMISSION = cloud_emission;
}
