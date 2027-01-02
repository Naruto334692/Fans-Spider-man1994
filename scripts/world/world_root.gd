extends Node3D
## Runtime entry point. Configures the PC-first Forward+ visual and compute baseline.

const CITY_PROFILE_SCRIPT = preload("res://resources/rendering/city_visual_profile.gd")
const LIGHTING_DIRECTOR_SCRIPT = preload("res://scripts/rendering/city_lighting_director.gd")
const COLOR_GRADE_LAYER_SCRIPT = preload("res://scripts/rendering/city_color_grade_layer.gd")
const DEVICE_REPORT_SCRIPT = preload("res://scripts/rendering/rendering_device_capability_report.gd")
const HDR_OUTPUT_CONTROLLER_SCRIPT = preload("res://scripts/rendering/hdr_output_controller.gd")

@export var district_size_m: Vector2 = Vector2(135.0, 135.0)
@export var enable_cinematic_color_grade: bool = true
@export_range(0.0, 1.0, 0.01) var cinematic_grade_strength: float = 0.28

func _ready() -> void:
    if district_size_m.x <= 0.0 or district_size_m.y <= 0.0:
        push_warning("District size must be positive; restoring the 135 x 135 m prototype size.")
        district_size_m = Vector2(135.0, 135.0)

    var world_environment := get_node_or_null("WorldEnvironment") as WorldEnvironment
    if world_environment == null:
        world_environment = WorldEnvironment.new()
        world_environment.name = "WorldEnvironment"
        add_child(world_environment)

    if world_environment.environment == null:
        var environment := Environment.new()
        environment.background_mode = Environment.BG_COLOR
        environment.background_color = Color(0.075, 0.095, 0.13, 1.0)
        world_environment.environment = environment

    var visual_profile = CITY_PROFILE_SCRIPT.new()
    visual_profile.apply_to_environment(world_environment.environment, true)

    var lighting_director = LIGHTING_DIRECTOR_SCRIPT.new()
    lighting_director.name = "CityLightingDirector"
    lighting_director.world_environment = world_environment
    lighting_director.visual_profile = visual_profile
    lighting_director.allow_forward_plus = true
    add_child(lighting_director)

    print("WCC RenderingDevice capabilities: ", DEVICE_REPORT_SCRIPT.collect())

    if get_node_or_null("HDROutputController") == null:
        var hdr_controller = HDR_OUTPUT_CONTROLLER_SCRIPT.new()
        hdr_controller.name = "HDROutputController"
        hdr_controller.request_hdr_output = false
        add_child(hdr_controller)

    if enable_cinematic_color_grade and get_node_or_null("CityColorGradeLayer") == null:
        var grade_layer = COLOR_GRADE_LAYER_SCRIPT.new()
        grade_layer.name = "CityColorGradeLayer"
        grade_layer.grade_strength = cinematic_grade_strength
        add_child(grade_layer)
