extends Node3D
## Minimal runtime entry point for the Godot migration.
## City generation and gameplay systems are added in later milestones.

@export var district_size_m: Vector2 = Vector2(135.0, 135.0)

func _ready() -> void:
    if district_size_m.x <= 0.0 or district_size_m.y <= 0.0:
        push_warning("District size must be positive; restoring the 135 x 135 m prototype size.")
        district_size_m = Vector2(135.0, 135.0)
