class_name CityMap
extends Resource
## Versioned native map resource. Distances and transforms are expressed in metres.

@export var schema_version: int = 1
@export var map_id: String = ""
@export var map_name: String = "Prototype District"
@export var district_size_m: Vector2 = Vector2(135.0, 135.0)
@export var objects: Array[CityObjectData] = []
