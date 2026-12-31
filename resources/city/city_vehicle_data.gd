class_name CityVehicleData
extends Resource
## Vehicle source/reference metadata. A reference image is authoring guidance, not a bundled asset.

@export var vehicle_id: String = ""
@export var reference_image_path: String = ""
@export var mesh_path: String = ""
@export var length_m: float = 4.5
@export var width_m: float = 1.8
@export var height_m: float = 1.5
@export var wheelbase_m: float = 2.7
@export var body_material: Material
@export var glass_material: Material
@export var wheel_material: Material
@export var lod_mesh_paths: PackedStringArray = []

func validate_data() -> PackedStringArray:
    var issues := PackedStringArray()
    if vehicle_id.strip_edges().is_empty():
        issues.append("vehicle_id is empty")
    if length_m <= 0.0 or width_m <= 0.0 or height_m <= 0.0:
        issues.append("vehicle dimensions must be positive")
    if wheelbase_m <= 0.0 or wheelbase_m >= length_m:
        issues.append("wheelbase must be positive and shorter than vehicle")
    return issues
