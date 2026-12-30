extends Node3D

const CityMapDocument = preload("res://scripts/city_map_document.gd")
const CityMapBuilder = preload("res://scripts/city_map_builder.gd")
const SAMPLE_MAP_PATH := "res://data/CityMap_135x135_v1.json"


func _ready() -> void:
	_create_world_environment()
	_create_sun()

	var camera := Camera3D.new()
	camera.name = "PreviewCamera"
	camera.position = Vector3(155.0, 105.0, -185.0)
	add_child(camera)
	camera.look_at(Vector3(67.5, 0.0, -67.5), Vector3.UP)
	camera.current = true

	var result: Dictionary = CityMapDocument.load_json(SAMPLE_MAP_PATH)
	if not result.get("ok", false):
		push_error("City map could not be loaded: %s" % "; ".join(result.get("errors", [])))
		return

	var city := CityMapBuilder.new()
	city.name = "GeneratedCity"
	add_child(city)
	city.build_from_document(result["data"])


func _create_world_environment() -> void:
	var world := WorldEnvironment.new()
	var environment := Environment.new()
	var sky := Sky.new()
	var sky_material := ProceduralSkyMaterial.new()
	sky_material.sky_top_color = Color(0.16, 0.25, 0.42)
	sky_material.sky_horizon_color = Color(0.78, 0.52, 0.32)
	sky.sky_material = sky_material
	environment.background_mode = Environment.BG_SKY
	environment.sky = sky
	environment.tonemap_mode = Environment.TONE_MAPPER_FILMIC
	environment.volumetric_fog_enabled = true
	environment.volumetric_fog_density = 0.012
	world.environment = environment
	add_child(world)


func _create_sun() -> void:
	var sun := DirectionalLight3D.new()
	sun.name = "Sun"
	sun.rotation_degrees = Vector3(-35.0, -25.0, 0.0)
	sun.light_energy = 1.15
	sun.shadow_enabled = true
	add_child(sun)
