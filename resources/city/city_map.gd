class_name CityMap
extends Resource
## Versioned native map resource. Distances and transforms are expressed in metres.

@export var schema_version: int = 1
@export var map_id: String = ""
@export var map_name: String = "Prototype District"
@export var district_size_m: Vector2 = Vector2(135.0, 135.0)
@export var objects: Array[CityObjectData] = []
@export var buildings: Array[CityBuildingData] = []
@export var vehicles: Array[CityVehicleData] = []
@export var render_profile: CityRenderProfile
