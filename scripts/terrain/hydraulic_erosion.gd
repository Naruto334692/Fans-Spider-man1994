class_name HydraulicErosion
extends RefCounted
## Deterministic lightweight hydraulic-erosion reference pass over a float height grid.
## The source PackedFloat32Array is never modified; a new array is returned.

static func erode(
    source: PackedFloat32Array,
    width: int,
    height: int,
    droplet_count: int = 4000,
    random_seed: int = 1337,
    max_lifetime: int = 32
) -> PackedFloat32Array:
    var expected_size := width * height
    if width < 3 or height < 3 or source.size() != expected_size:
        return source.duplicate()

    var terrain := source.duplicate()
    var rng := RandomNumberGenerator.new()
    rng.seed = random_seed
    var steps := clampi(max_lifetime, 1, 128)
    var drops := clampi(droplet_count, 0, 200000)

    for _drop in range(drops):
        var position := Vector2(
            float(rng.randi_range(1, width - 2)),
            float(rng.randi_range(1, height - 2))
        )
        var direction := Vector2.ZERO
        var speed := 1.0
        var water := 1.0
        var sediment := 0.0

        for _life in range(steps):
            var x := int(position.x)
            var y := int(position.y)
            var index := y * width + x
            var current_height: float = terrain[index]
            var gradient := Vector2(
                (terrain[index + 1] - terrain[index - 1]) * 0.5,
                (terrain[index + width] - terrain[index - width]) * 0.5
            )
            direction = direction * 0.25 - gradient * 0.75
            if direction.length_squared() < 0.000001:
                direction = Vector2.RIGHT.rotated(rng.randf_range(0.0, TAU))
            else:
                direction = direction.normalized()

            var next_position := position + direction
            var next_x := int(next_position.x)
            var next_y := int(next_position.y)
            if next_x < 1 or next_x >= width - 1 or next_y < 1 or next_y >= height - 1:
                break

            var next_index := next_y * width + next_x
            var height_delta: float = terrain[next_index] - current_height
            var capacity := max(-height_delta, 0.01) * speed * water * 3.0

            if height_delta > 0.0 or sediment > capacity:
                var deposit_limit := max(0.0, height_delta) if height_delta > 0.0 else (sediment - capacity) * 0.25
                var deposit := min(sediment, deposit_limit)
                terrain[index] += deposit
                sediment -= deposit
            else:
                var erosion := min((capacity - sediment) * 0.25, 0.05)
                terrain[index] -= erosion
                sediment += erosion

            speed = sqrt(max(0.0, speed * speed - height_delta * 4.0))
            water *= 0.98
            position = next_position
            if water < 0.05:
                break

    return terrain
