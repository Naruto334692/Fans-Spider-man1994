@tool
extends Resource
class_name UltraArchitectureAsset
## Metadata wrapper for imported architectural GLB assets.

@export var asset_id: StringName
@export var display_name: String
@export_enum("building", "facade", "roof", "courtyard", "prop") var category: String = "building"
@export var high_poly_scene: PackedScene
@export var lod1_scene: PackedScene
@export var lod2_scene: PackedScene
@export var collision_scene: PackedScene
@export var source_prompt_id: String
@export var source_model: String = "Tencent Hunyuan3D 2.1"
@export var scale_in_meters: float = 1.0

func instantiate_lod(parent: Node3D, quality: int = 0) -> Node3D:
	var selected_scene: PackedScene = high_poly_scene
	if quality >= 2 and lod2_scene != null:
		selected_scene = lod2_scene
	elif quality == 1 and lod1_scene != null:
		selected_scene = lod1_scene
	if selected_scene == null:
		push_error("UltraArchitectureAsset: no scene assigned for %s" % asset_id)
		return null
	var instance := selected_scene.instantiate() as Node3D
	if instance == null:
		push_error("UltraArchitectureAsset: scene root must be Node3D")
		return null
	parent.add_child(instance)
	instance.scale *= scale_in_meters
	return instance

func instantiate_collision(parent: Node3D) -> Node3D:
	if collision_scene == null:
		push_warning("UltraArchitectureAsset: collision scene is not assigned for %s" % asset_id)
		return null
	var instance := collision_scene.instantiate() as Node3D
	if instance == null:
		return null
	parent.add_child(instance)
	return instance
