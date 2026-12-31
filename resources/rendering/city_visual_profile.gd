class_name CityVisualProfile
extends Resource
## Shared rendering profile. Forward+-only volumetrics are opt-in and never enabled silently.

@export var profile_id: StringName = &"cinematic_warm_cool"
@export var enable_bloom: bool = true
@export_range(0.0, 2.0, 0.01) var bloom_intensity: float = 0.55
@export_range(0.0, 2.0, 0.01) var bloom_threshold: float = 1.0
@export var enable_volumetric_fog: bool = false
@export_range(0.0001, 0.2, 0.0001) var volumetric_density: float = 0.012
@export_range(0.0, 1.0, 0.01) var volumetric_anisotropy: float = 0.35
@export var volumetric_albedo: Color = Color(0.72, 0.78, 0.88)
@export_range(0.1, 2.0, 0.01) var exposure: float = 1.0
@export_range(0.5, 2.0, 0.01) var contrast: float = 1.08
@export_range(0.0, 2.0, 0.01) var saturation: float = 1.02
@export_range(0.0, 1.0, 0.01) var grade_strength: float = 0.28
@export var warm_highlight_tint: Color = Color(1.0, 0.82, 0.64)
@export var cool_shadow_tint: Color = Color(0.68, 0.80, 1.0)

func apply_to_environment(target: Environment, allow_forward_plus: bool = false) -> void:
    if target == null:
        push_warning("CityVisualProfile: target Environment is null.")
        return

    target.glow_enabled = enable_bloom
    target.glow_intensity = bloom_intensity
    target.glow_bloom = bloom_intensity * 0.35
    target.glow_hdr_threshold = bloom_threshold

    target.tonemap_mode = Environment.TONE_MAPPER_FILMIC
    target.tonemap_exposure = exposure
    target.adjustment_enabled = true
    target.adjustment_brightness = 1.0
    target.adjustment_contrast = contrast
    target.adjustment_saturation = saturation

    if allow_forward_plus and enable_volumetric_fog:
        target.volumetric_fog_enabled = true
        target.volumetric_fog_density = volumetric_density
        target.volumetric_fog_anisotropy = volumetric_anisotropy
        target.volumetric_fog_albedo = volumetric_albedo
    else:
        target.volumetric_fog_enabled = false
