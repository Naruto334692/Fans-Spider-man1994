class_name CityHighPolyProfile
extends Resource
## Source/bake settings for detailed authored meshes. Runtime should use optimized LODs.

@export var profile_id: String = "building_facade_high"
@export var high_poly_source_path: String = ""
@export var low_poly_target_path: String = ""
@export var normal_bake_path: String = ""
@export var ambient_occlusion_bake_path: String = ""
@export var curvature_bake_path: String = ""
@export_range(0, 4, 1) var subdivision_level: int = 2
@export_range(64, 4096, 64) var bake_resolution: int = 1024
@export var generate_normal_map: bool = true
@export var generate_ao_map: bool = true
@export var generate_curvature_map: bool = true
@export var keep_high_poly_editor_only: bool = true
