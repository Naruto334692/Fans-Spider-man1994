extends Node3D
## Isolated greybox preview. The floor is intentionally navmesh-free to test waypoint fallback.

func _ready() -> void:
    var camera := get_node_or_null("Camera3D") as Camera3D
    if camera != null:
        camera.look_at(Vector3.ZERO, Vector3.UP)
