class_name CivilianNpcProfile
extends Resource
## Data-only archetype for a civilian pedestrian. Model scenes are imported GLB scenes.

@export var npc_id: StringName = &"civilian_basic"
@export var display_name: String = "Горожанин"
@export var role: StringName = &"pedestrian"

## One scene for all distances, or four Crayon exports ordered LOD0..LOD3.
@export var model_scene: PackedScene
@export var model_lod_scenes: Array[PackedScene] = []
@export var lod_distances_m: Vector3 = Vector3(18.0, 40.0, 70.0)

@export_group("Movement")
@export_range(0.1, 4.0, 0.05) var walk_speed_mps: float = 1.35
@export_range(0.2, 8.0, 0.05) var run_speed_mps: float = 3.8
@export_range(0.1, 20.0, 0.1) var acceleration_mps2: float = 5.0
@export_range(30.0, 1080.0, 5.0) var turn_speed_deg_s: float = 540.0
@export_range(0.1, 2.0, 0.05) var arrival_radius_m: float = 0.55

@export_group("Animation")
@export var animation_idle: StringName = &"Idle"
@export var animation_walk: StringName = &"Walk"
@export var animation_run: StringName = &"Run"
@export var animation_reaction: StringName = &"HitReact"
@export var animation_wave: StringName = &"Wave"
@export var animation_face_smile_left: StringName = &"mouthSmileLeft"
@export var animation_face_smile_right: StringName = &"mouthSmileRight"
@export_range(0.0, 1.0, 0.05) var idle_smile_weight: float = 0.0
@export_range(0.05, 2.0, 0.05) var collision_reaction_seconds: float = 0.45


func validate() -> PackedStringArray:
    var issues := PackedStringArray()
    if String(npc_id).strip_edges().is_empty():
        issues.append("npc_id is empty")
    if display_name.strip_edges().is_empty():
        issues.append("display_name is empty")
    if walk_speed_mps <= 0.0:
        issues.append("walk_speed_mps must be positive")
    if run_speed_mps < walk_speed_mps:
        issues.append("run_speed_mps must be greater than or equal to walk_speed_mps")
    if acceleration_mps2 <= 0.0:
        issues.append("acceleration_mps2 must be positive")
    if turn_speed_deg_s <= 0.0:
        issues.append("turn_speed_deg_s must be positive")
    if arrival_radius_m <= 0.0:
        issues.append("arrival_radius_m must be positive")
    if lod_distances_m.x <= 0.0 or lod_distances_m.y <= lod_distances_m.x or lod_distances_m.z <= lod_distances_m.y:
        issues.append("lod_distances_m must be positive and strictly increasing")
    if animation_idle == &"" or animation_walk == &"" or animation_run == &"":
        issues.append("idle, walk and run animation names are required")
    if not model_lod_scenes.is_empty() and model_lod_scenes.size() != 4:
        issues.append("model_lod_scenes must be empty or contain exactly four scenes (LOD0..LOD3)")
    if model_scene != null and model_lod_scenes.size() == 4:
        issues.append("use either model_scene or four model_lod_scenes, not both")
    for index in range(model_lod_scenes.size()):
        if model_lod_scenes[index] == null:
            issues.append("model_lod_scenes[%d] is null" % index)
    return issues
