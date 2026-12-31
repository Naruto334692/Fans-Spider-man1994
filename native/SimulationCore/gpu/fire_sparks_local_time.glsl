#[compute]
#version 450
layout(local_size_x = 256, local_size_y = 1, local_size_z = 1) in;

struct FireSpark {
    vec4 position_age;       // xyz world position, w individual local age
    vec4 velocity_intensity; // xyz velocity, w emission intensity
};
layout(set = 0, binding = 0, std430) buffer FireSparks {
    FireSpark sparks[];
} fire_sparks;
layout(set = 0, binding = 1) uniform sampler3D incident_light;

layout(push_constant, std430) uniform SparkParams {
    uint spark_count;
    float world_delta_seconds;
    float minimum_time_scale;
    float maximum_time_scale;
    vec4 world_minimum;
    vec4 world_extent;
    vec4 buoyancy_drag;
    float light_response_power;
    float fade_rate;
} params;

void main() {
    uint id = gl_GlobalInvocationID.x;
    if (id >= params.spark_count) return;

    FireSpark spark = fire_sparks.sparks[id];
    vec3 uvw = (spark.position_age.xyz - params.world_minimum.xyz) /
        max(params.world_extent.xyz, vec3(0.0001));
    float light = textureLod(incident_light, clamp(uvw, vec3(0.0), vec3(1.0)), 0.0).r;
    float response = pow(clamp(light, 0.0, 1.0), max(params.light_response_power, 0.01));
    float local_scale = mix(params.minimum_time_scale, params.maximum_time_scale, response);
    float local_dt = params.world_delta_seconds * local_scale;

    vec3 velocity = spark.velocity_intensity.xyz + params.buoyancy_drag.xyz * local_dt;
    velocity *= exp(-max(params.buoyancy_drag.w, 0.0) * local_dt);
    vec3 position = spark.position_age.xyz + velocity * local_dt;
    float intensity = max(0.0, spark.velocity_intensity.w - params.fade_rate * local_dt);

    spark.position_age = vec4(position, spark.position_age.w + local_dt);
    spark.velocity_intensity = vec4(velocity, intensity);
    fire_sparks.sparks[id] = spark;
}
