class_name CityObjectData
extends Resource
## Serializable authoring data for one placed city object.

@export var object_id: String = ""
@export var object_type: StringName = &"prop"
@export var asset_path: String = ""
@export var transform_m: Transform3D = Transform3D.IDENTITY
@export var sector_id: String = "district_00"
@export var collision_category: StringName = &"static"
@export var lod_distances_m: Vector3 = Vector3(25.0, 80.0, 180.0)
