@tool
class_name ProceduralInstanceBatch
extends MultiMeshInstance3D
## Builds one deterministic MultiMesh batch. Use separate nodes per city sector
## so distant sectors can be culled instead of keeping the entire district visible.

@export var source_mesh: Mesh
@export_range(0, 100000, 1) var instance_count: int = 500
@export var area_size_m: Vector2 = Vector2(135.0, 135.0)
@export var random_seed: int = 1337
@export_range(0.1, 4.0, 0.01) var minimum_scale: float = 0.85
@export_range(0.1, 4.0, 0.01) var maximum_scale: float = 1.15
@export var random_yaw: bool = true
@export var use_per_instance_colors: bool = false

func _ready() -> void:
    if source_mesh != null and multimesh == null:
        rebuild_batch()

func rebuild_batch() -> void:
    if source_mesh == null:
        multimesh = null
        push_warning("ProceduralInstanceBatch: source_mesh is not assigned.")
        return

    var batch := MultiMesh.new()
    batch.transform_format = MultiMesh.TRANSFORM_3D
    batch.use_colors = use_per_instance_colors
    batch.mesh = source_mesh
    batch.instance_count = clampi(instance_count, 0, 100000)

    var rng := RandomNumberGenerator.new()
    rng.seed = random_seed
    var safe_area := Vector2(maxf(area_size_m.x, 0.0), maxf(area_size_m.y, 0.0))
    var scale_min := minf(minimum_scale, maximum_scale)
    var scale_max := maxf(minimum_scale, maximum_scale)

    for index in range(batch.instance_count):
        var position := Vector3(
            rng.randf_range(-safe_area.x * 0.5, safe_area.x * 0.5),
            0.0,
            rng.randf_range(-safe_area.y * 0.5, safe_area.y * 0.5)
        )
        var yaw := rng.randf_range(0.0, TAU) if random_yaw else 0.0
        var uniform_scale := rng.randf_range(scale_min, scale_max)
        var basis := Basis(Vector3.UP, yaw).scaled(Vector3.ONE * uniform_scale)
        batch.set_instance_transform(index, Transform3D(basis, position))
        if use_per_instance_colors:
            var shade := rng.randf_range(0.88, 1.0)
            batch.set_instance_color(index, Color(shade, shade, shade, 1.0))

    multimesh = batch
    custom_aabb = AABB(
        Vector3(-safe_area.x * 0.5 - 8.0, -8.0, -safe_area.y * 0.5 - 8.0),
        Vector3(safe_area.x + 16.0, 32.0, safe_area.y + 16.0)
    )
