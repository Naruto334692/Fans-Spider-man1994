extends Node3D
## SubViewport-based planar reflection prototype for a horizontal or tilted water plane.
## Assign the surface, source camera, mirror anchor and ShaderMaterial in the Inspector.

@export var source_camera: Camera3D
@export var reflection_surface: MeshInstance3D
@export var mirror_anchor: Node3D
@export var reflection_material: ShaderMaterial
@export var viewport_resolution: Vector2i = Vector2i(800, 450)
@export_range(1, 8, 1) var update_every_n_frames: int = 2
@export_range(1, 20, 1) var excluded_surface_layer: int = 20

var _reflection_viewport: SubViewport
var _reflection_camera: Camera3D
var _frame_counter: int = 0

func _ready() -> void:
    if source_camera == null or reflection_surface == null or reflection_material == null:
        push_warning("PlanarReflectionRig: assign source_camera, reflection_surface and reflection_material.")
        set_process(false)
        return

    reflection_material = reflection_material.duplicate() as ShaderMaterial
    _reflection_viewport = SubViewport.new()
    _reflection_viewport.name = "PlanarReflectionViewport"
    _reflection_viewport.size = Vector2i(
        maxi(viewport_resolution.x, 64),
        maxi(viewport_resolution.y, 64)
    )
    _reflection_viewport.render_target_update_mode = SubViewport.UPDATE_DISABLED
    _reflection_viewport.world_3d = source_camera.get_viewport().find_world_3d()
    add_child(_reflection_viewport)

    _reflection_camera = Camera3D.new()
    _reflection_camera.name = "PlanarReflectionCamera"
    _reflection_viewport.add_child(_reflection_camera)
    _reflection_camera.current = true

    var layer_bit := 1 << (clampi(excluded_surface_layer, 1, 20) - 1)
    reflection_surface.layers = reflection_surface.layers | layer_bit
    _reflection_camera.cull_mask = source_camera.cull_mask & ~layer_bit
    reflection_surface.material_override = reflection_material
    reflection_material.set_shader_parameter(
        "planar_reflection_texture",
        _reflection_viewport.get_texture()
    )
    _copy_camera_projection()
    _update_reflection_camera()
    _reflection_viewport.render_target_update_mode = SubViewport.UPDATE_ONCE

func _process(_delta: float) -> void:
    if not is_instance_valid(_reflection_camera) or not is_instance_valid(source_camera):
        return
    _frame_counter += 1
    if _frame_counter % maxi(update_every_n_frames, 1) == 0:
        _copy_camera_projection()
        _update_reflection_camera()
        _reflection_viewport.render_target_update_mode = SubViewport.UPDATE_ONCE

func _copy_camera_projection() -> void:
    _reflection_camera.projection = source_camera.projection
    _reflection_camera.fov = source_camera.fov
    _reflection_camera.size = source_camera.size
    _reflection_camera.near = source_camera.near
    _reflection_camera.far = source_camera.far
    _reflection_camera.keep_aspect = source_camera.keep_aspect
    _reflection_camera.h_offset = source_camera.h_offset
    _reflection_camera.v_offset = source_camera.v_offset
    _reflection_camera.cull_mask = source_camera.cull_mask & ~(1 << (clampi(excluded_surface_layer, 1, 20) - 1))

func _update_reflection_camera() -> void:
    var anchor := mirror_anchor if mirror_anchor != null else reflection_surface
    var normal := anchor.global_basis.y.normalized()
    var plane_point := anchor.global_position
    var source_position := source_camera.global_position
    var signed_distance := (source_position - plane_point).dot(normal)
    var reflected_position := source_position - 2.0 * signed_distance * normal

    var source_forward := -source_camera.global_basis.z
    var source_up := source_camera.global_basis.y
    var reflected_forward := _reflect_vector(source_forward, normal).normalized()
    var reflected_up := _reflect_vector(source_up, normal).normalized()
    if absf(reflected_forward.dot(reflected_up)) > 0.98:
        reflected_up = Vector3.UP if absf(reflected_forward.dot(Vector3.UP)) < 0.98 else Vector3.RIGHT

    var reflected_basis := Basis.looking_at(reflected_forward, reflected_up).orthonormalized()
    _reflection_camera.global_transform = Transform3D(reflected_basis, reflected_position)

static func _reflect_vector(value: Vector3, normal: Vector3) -> Vector3:
    return value - 2.0 * value.dot(normal) * normal
