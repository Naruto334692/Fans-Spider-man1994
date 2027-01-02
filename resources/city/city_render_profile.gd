class_name CityRenderProfile
extends Resource
## Weather and post-processing profile. Effects are enabled selectively per quality tier.

@export var profile_id: StringName = &"rain_evening"
@export_range(0.0, 1.0, 0.01) var rain_intensity: float = 0.0
@export_range(0.0, 1.0, 0.01) var fog_density: float = 0.02
@export_range(0.0, 2.0, 0.01) var puddle_wetness: float = 0.0
@export_range(0.0, 2.0, 0.01) var bloom_intensity: float = 0.15
@export_range(0.0, 2.0, 0.01) var volumetric_fog_energy: float = 0.5
@export_range(0.0, 2.0, 0.01) var reflection_strength: float = 0.7
@export_range(0.0, 2.0, 0.01) var exposure: float = 1.0
@export var color_correction: Color = Color.WHITE
@export var enable_screen_space_reflections: bool = true
@export var enable_volumetric_fog: bool = true
@export var enable_bloom: bool = true
