extends Node
## Applies a CityVisualProfile and configures selected lights for volumetric scattering.

@export var world_environment: WorldEnvironment
@export var visual_profile: CityVisualProfile
@export var allow_forward_plus: bool = false
@export var volumetric_light_energy: float = 1.0
@export var affected_lights: Array[Light3D] = []

func _ready() -> void:
    apply_profile()

func apply_profile() -> void:
    if world_environment == null or world_environment.environment == null:
        push_warning("CityLightingDirector: assign a WorldEnvironment with an Environment resource.")
        return
    if visual_profile == null:
        push_warning("CityLightingDirector: assign a CityVisualProfile resource.")
        return

    visual_profile.apply_to_environment(world_environment.environment, allow_forward_plus)
    for light in affected_lights:
        if is_instance_valid(light):
            light.light_volumetric_fog_energy = volumetric_light_energy if allow_forward_plus else 0.0
