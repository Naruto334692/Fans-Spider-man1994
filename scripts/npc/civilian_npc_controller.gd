extends CharacterBody3D
## Civilian pedestrian controller. Uses direct waypoint fallback until a navmesh is ready.
## Imported Crayon models should be exported with In place locomotion.

@export var profile: CivilianNpcProfile
@export var patrol_points: PackedVector3Array = PackedVector3Array()
@export_range(0.0, 8.0, 0.1) var waypoint_pause_seconds: float = 1.1
@export var run_between_points: bool = false

@onready var _navigation_agent: NavigationAgent3D = get_node_or_null("NavigationAgent3D") as NavigationAgent3D
@onready var _visual_root: Node3D = get_node_or_null("VisualRoot") as Node3D
@onready var _debug_placeholder: Node3D = get_node_or_null("VisualRoot/DebugPlaceholder") as Node3D
@onready var _left_arm: Node3D = get_node_or_null("VisualRoot/DebugPlaceholder/ArmLeftPivot") as Node3D
@onready var _right_arm: Node3D = get_node_or_null("VisualRoot/DebugPlaceholder/ArmRightPivot") as Node3D
@onready var _left_leg: Node3D = get_node_or_null("VisualRoot/DebugPlaceholder/LegLeftPivot") as Node3D
@onready var _right_leg: Node3D = get_node_or_null("VisualRoot/DebugPlaceholder/LegRightPivot") as Node3D
@onready var _torso: Node3D = get_node_or_null("VisualRoot/DebugPlaceholder/TorsoPivot") as Node3D
@onready var _head: Node3D = get_node_or_null("VisualRoot/DebugPlaceholder/HeadPivot") as Node3D

var last_dialogue_gesture: StringName = &""
var _active_model: Node3D
var _active_animation_player: AnimationPlayer
var _active_lod: int = -1
var _gravity: float = 9.8
var _patrol_index: int = 0
var _pause_remaining: float = 0.0
var _reaction_remaining: float = 0.0
var _dialogue_gesture_remaining: float = 0.0
var _lod_refresh_remaining: float = 0.0
var _gait_phase: float = 0.0
var _last_horizontal_speed: float = 0.0
var _was_side_colliding: bool = false


func _ready() -> void:
    if profile == null:
        profile = load("res://resources/npc/civilian_basic.tres") as CivilianNpcProfile
    if profile == null:
        push_error("CivilianNpcProfile is missing; NPC physics has been disabled.")
        set_physics_process(false)
        return

    var issues := profile.validate()
    if not issues.is_empty():
        for issue in issues:
            push_warning("NPC profile %s: %s" % [profile.npc_id, issue])

    _gravity = float(ProjectSettings.get_setting("physics/3d/default_gravity", 9.8))
    if _navigation_agent != null:
        _navigation_agent.path_desired_distance = profile.arrival_radius_m * 0.65
        _navigation_agent.target_desired_distance = profile.arrival_radius_m

    _configure_model()
    if not patrol_points.is_empty():
        _set_navigation_target()


func _physics_process(delta: float) -> void:
    if profile == null:
        return

    _update_lod(delta)
    if _pause_remaining > 0.0:
        _pause_remaining = maxf(0.0, _pause_remaining - delta)
        if _pause_remaining == 0.0:
            _advance_waypoint()

    var desired_direction := Vector3.ZERO
    if _pause_remaining <= 0.0 and not patrol_points.is_empty():
        var waypoint := patrol_points[_patrol_index]
        var offset := waypoint - global_position
        offset.y = 0.0
        if offset.length() <= profile.arrival_radius_m:
            _pause_at_waypoint()
        else:
            desired_direction = _get_route_direction(offset)

    var target_speed := profile.walk_speed_mps
    if run_between_points:
        target_speed = profile.run_speed_mps
    var desired_velocity := desired_direction * target_speed
    velocity.x = move_toward(velocity.x, desired_velocity.x, profile.acceleration_mps2 * delta)
    velocity.z = move_toward(velocity.z, desired_velocity.z, profile.acceleration_mps2 * delta)

    if is_on_floor():
        velocity.y = 0.0
    else:
        velocity.y -= _gravity * delta

    if desired_direction.length_squared() > 0.0001:
        var target_yaw := atan2(desired_direction.x, desired_direction.z)
        rotation.y = rotate_toward(rotation.y, target_yaw, deg_to_rad(profile.turn_speed_deg_s) * delta)

    move_and_slide()
    _handle_side_collisions()
    _reaction_remaining = maxf(0.0, _reaction_remaining - delta)
    _dialogue_gesture_remaining = maxf(0.0, _dialogue_gesture_remaining - delta)

    _last_horizontal_speed = Vector2(velocity.x, velocity.z).length()
    _update_locomotion_animation()
    _update_placeholder_gait(delta, _last_horizontal_speed)


func _get_route_direction(offset: Vector3) -> Vector3:
    if _navigation_agent != null:
        var navigation_map := _navigation_agent.get_navigation_map()
        if navigation_map.is_valid() and NavigationServer3D.map_get_iteration_id(navigation_map) > 0:
            if _navigation_agent.is_navigation_finished():
                return Vector3.ZERO
            var next_position := _navigation_agent.get_next_path_position()
            var direction := next_position - global_position
            direction.y = 0.0
            if direction.length_squared() > 0.0001:
                return direction.normalized()
            return Vector3.ZERO
    # Direct waypoint fallback is allowed only when no navigation map is ready.
    return offset.normalized()


func _set_navigation_target() -> void:
    if _navigation_agent != null and not patrol_points.is_empty():
        _navigation_agent.target_position = patrol_points[_patrol_index]


func _pause_at_waypoint() -> void:
    _pause_remaining = waypoint_pause_seconds
    if _pause_remaining <= 0.0:
        _advance_waypoint()


func _advance_waypoint() -> void:
    if patrol_points.is_empty():
        return
    _patrol_index = (_patrol_index + 1) % patrol_points.size()
    _set_navigation_target()


func _configure_model() -> void:
    if _visual_root == null or profile == null:
        return
    if profile.model_lod_scenes.size() == 4:
        _set_model_lod(0)
    elif profile.model_scene != null:
        _attach_model(profile.model_scene, -1)
    elif _debug_placeholder != null:
        _debug_placeholder.visible = true


func _update_lod(delta: float) -> void:
    if profile == null or profile.model_lod_scenes.size() != 4:
        return
    _lod_refresh_remaining -= delta
    if _lod_refresh_remaining > 0.0:
        return
    _lod_refresh_remaining = 0.25

    var camera := get_viewport().get_camera_3d()
    if camera == null:
        return
    var distance := global_position.distance_to(camera.global_position)
    var desired_lod := 0
    if distance > profile.lod_distances_m.z:
        desired_lod = 3
    elif distance > profile.lod_distances_m.y:
        desired_lod = 2
    elif distance > profile.lod_distances_m.x:
        desired_lod = 1

    if desired_lod != _active_lod:
        _set_model_lod(desired_lod)


func _set_model_lod(lod_index: int) -> void:
    if profile == null or profile.model_lod_scenes.size() != 4:
        return
    _attach_model(profile.model_lod_scenes[lod_index], lod_index)


func _attach_model(scene: PackedScene, lod_index: int) -> void:
    if scene == null or _visual_root == null:
        return
    if is_instance_valid(_active_model):
        _active_model.queue_free()
        _active_model = null

    var instance := scene.instantiate()
    var model_root := instance as Node3D
    if model_root == null:
        instance.queue_free()
        push_error("Civilian model scene root must inherit Node3D.")
        return

    _visual_root.add_child(model_root)
    _active_model = model_root
    _active_lod = lod_index
    if _debug_placeholder != null:
        _debug_placeholder.visible = false
    _active_animation_player = _find_animation_player(_active_model)
    _update_locomotion_animation()


func _find_animation_player(root: Node) -> AnimationPlayer:
    if root is AnimationPlayer:
        return root as AnimationPlayer
    var players := root.find_children("*", "AnimationPlayer", true, false)
    if players.is_empty():
        return null
    return players[0] as AnimationPlayer


func _update_locomotion_animation() -> void:
    if _active_animation_player == null or profile == null or _dialogue_gesture_remaining > 0.0:
        return
    var requested_animation: StringName = profile.animation_idle
    if _reaction_remaining > 0.0:
        requested_animation = profile.animation_reaction
    elif _last_horizontal_speed > 0.08:
        requested_animation = profile.animation_walk
        if run_between_points and _last_horizontal_speed > profile.walk_speed_mps * 1.35:
            requested_animation = profile.animation_run

    if _active_animation_player.has_animation(requested_animation):
        if _active_animation_player.current_animation != requested_animation:
            _active_animation_player.play(requested_animation)


func _handle_side_collisions() -> void:
    var side_colliding := false
    for index in range(get_slide_collision_count()):
        var collision := get_slide_collision(index)
        if absf(collision.get_normal().y) < 0.65:
            side_colliding = true
            break
    if side_colliding and not _was_side_colliding and profile != null:
        _reaction_remaining = profile.collision_reaction_seconds
    _was_side_colliding = side_colliding


func _update_placeholder_gait(delta: float, horizontal_speed: float) -> void:
    if _debug_placeholder == null or not _debug_placeholder.visible:
        return
    var moving := horizontal_speed > 0.08
    if moving:
        _gait_phase += delta * (3.8 + horizontal_speed * 1.6)
    else:
        _gait_phase += delta * 1.4

    var swing := sin(_gait_phase) if moving else 0.0
    if _left_leg != null:
        _left_leg.rotation.x = swing * 0.42
    if _right_leg != null:
        _right_leg.rotation.x = -swing * 0.42
    if _left_arm != null:
        _left_arm.rotation.x = -swing * 0.28
    if _right_arm != null:
        _right_arm.rotation.x = swing * 0.28
    if _torso != null:
        _torso.position.y = 1.02 + (absf(sin(_gait_phase * 2.0)) * 0.025 if moving else sin(_gait_phase) * 0.008)
    if _head != null:
        _head.rotation.x = 0.025 * sin(_gait_phase * 0.5)


## Yarn Spinner auto-discovered command.
## In Yarn: <<gesture CivilianNPC wave>>
func play_dialogue_gesture(gesture: String) -> void:
    if gesture != "wave":
        push_warning("Unsupported civilian dialogue gesture: %s" % gesture)
        return

    last_dialogue_gesture = StringName(gesture)

    if _active_animation_player != null and profile != null:
        if _active_animation_player.has_animation(profile.animation_wave):
            var wave_clip: Animation = _active_animation_player.get_animation(profile.animation_wave)
            _dialogue_gesture_remaining = maxf(0.1, wave_clip.length)
            _active_animation_player.play(profile.animation_wave)
            return

    # The greybox preview has no imported rig; animate the arm pivot instead.
    if _right_arm == null or _debug_placeholder == null or not _debug_placeholder.visible:
        push_warning("Civilian NPC has no Wave clip and no visible placeholder rig.")
        return

    var rest_z: float = _right_arm.rotation.z
    _dialogue_gesture_remaining = 1.1
    var tween: Tween = create_tween()
    tween.set_loops(2)
    tween.tween_property(_right_arm, "rotation:z", rest_z - deg_to_rad(55.0), 0.18)
    tween.tween_property(_right_arm, "rotation:z", rest_z + deg_to_rad(12.0), 0.18)
    tween.tween_property(_right_arm, "rotation:z", rest_z, 0.18)
