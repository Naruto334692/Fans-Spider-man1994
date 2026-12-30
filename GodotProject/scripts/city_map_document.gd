@tool
class_name CityMapDocument
extends RefCounted

const SUPPORTED_SCHEMA := "1.0"
const ALLOWED_FLOORS := [2, 3, 5, 11]
const EXPECTED_TREE_LODS := {"near": 10001, "middle": 1914, "far": 452}
const MAX_LIGHT_SOURCES := 12


static func load_json(path: String) -> Dictionary:
	if not FileAccess.file_exists(path):
		return {"ok": false, "data": {}, "errors": ["File does not exist: %s" % path]}

	var file := FileAccess.open(path, FileAccess.READ)
	if file == null:
		return {"ok": false, "data": {}, "errors": ["Unable to open file: %s" % path]}

	var parsed: Variant = JSON.parse_string(file.get_as_text())
	if typeof(parsed) != TYPE_DICTIONARY:
		return {"ok": false, "data": {}, "errors": ["Root JSON value must be an object."]}

	var data: Dictionary = parsed
	var errors := validate(data)
	return {"ok": errors.is_empty(), "data": data, "errors": errors}


static func validate(data: Dictionary) -> Array[String]:
	var errors: Array[String] = []
	if str(data.get("schemaVersion", "")) != SUPPORTED_SCHEMA:
		errors.append("schemaVersion must be %s." % SUPPORTED_SCHEMA)

	var map: Dictionary = data.get("map", {})
	var size: Array = map.get("sizeMeters", [])
	if size.size() != 2 or float(size[0]) <= 0.0 or float(size[1]) <= 0.0:
		errors.append("map.sizeMeters must contain two positive dimensions.")

	var coordinates: Dictionary = data.get("coordinateSystem", {})
	if coordinates.get("units", "") != "meters":
		errors.append("coordinateSystem.units must be meters.")
	if coordinates.get("upAxis", "") != "Y" or coordinates.get("plane", "") != "XZ":
		errors.append("Godot map coordinates must use Y-up with the city plan on XZ.")

	var environment: Dictionary = data.get("environment", {})
	if not ["day", "sunset", "night"].has(environment.get("timeOfDay", "")):
		errors.append("environment.timeOfDay must be day, sunset or night.")

	var roads: Array = data.get("roads", [])
	for road in roads:
		if not road is Dictionary or road.get("polyline", []).size() < 2:
			errors.append("Every road must be an object with at least two polyline points.")
			continue
		if float(road.get("widthMeters", 0.0)) <= 0.0:
			errors.append("Road width must be positive: %s." % road.get("id", "unknown"))

	var seen_building_ids: Dictionary = {}
	for building in data.get("buildings", []):
		if not building is Dictionary:
			errors.append("Building entries must be objects.")
			continue
		var building_id := str(building.get("id", ""))
		if building_id.is_empty() or seen_building_ids.has(building_id):
			errors.append("Building IDs must be non-empty and unique: %s." % building_id)
		seen_building_ids[building_id] = true
		if not ALLOWED_FLOORS.has(int(building.get("floors", 0))):
			errors.append("Unsupported floor count on building %s." % building_id)
		if building.get("footprint", []).size() < 3:
			errors.append("Building %s needs a footprint with at least three points." % building_id)

	for tree in data.get("foliage", []):
		if not tree is Dictionary:
			errors.append("Foliage entries must be objects.")
			continue
		if tree.get("lodTriangles", {}) != EXPECTED_TREE_LODS:
			errors.append("Tree %s has unexpected LOD triangle targets." % tree.get("id", "unknown"))

	var lighting: Dictionary = data.get("lighting", {})
	var sources: Array = lighting.get("sources", [])
	if int(lighting.get("testSourceBudget", 0)) != MAX_LIGHT_SOURCES:
		errors.append("lighting.testSourceBudget must equal 12.")
	if sources.size() > MAX_LIGHT_SOURCES:
		errors.append("Lighting test scene cannot exceed 12 sources.")

	var physics: Dictionary = data.get("physics", {})
	if physics.get("simulationZoneMeters", []) != [135, 135]:
		errors.append("physics.simulationZoneMeters must be [135, 135].")

	return errors
