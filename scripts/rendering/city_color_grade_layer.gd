class_name CityColorGradeLayer
extends CanvasLayer
## Lightweight post-grade overlay that also works with the Compatibility renderer.

@export_range(0.0, 1.0, 0.01) var grade_strength: float = 0.28
@export var warm_highlight_tint: Color = Color(1.0, 0.82, 0.64)
@export var cool_shadow_tint: Color = Color(0.68, 0.80, 1.0)
@export_range(0.5, 1.8, 0.01) var contrast: float = 1.08
@export_range(0.0, 2.0, 0.01) var saturation: float = 1.02

var _grade_material: ShaderMaterial

func _ready() -> void:
    layer = -1
    var overlay := ColorRect.new()
    overlay.name = "WarmHighlightsCoolShadows"
    overlay.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
    overlay.mouse_filter = Control.MOUSE_FILTER_IGNORE
    _grade_material = ShaderMaterial.new()
    _grade_material.shader = load("res://shaders/post/warm_highlights_cool_shadows.gdshader")
    _grade_material.set_shader_parameter("grade_strength", grade_strength)
    _grade_material.set_shader_parameter("warm_highlight_tint", Vector3(warm_highlight_tint.r, warm_highlight_tint.g, warm_highlight_tint.b))
    _grade_material.set_shader_parameter("cool_shadow_tint", Vector3(cool_shadow_tint.r, cool_shadow_tint.g, cool_shadow_tint.b))
    _grade_material.set_shader_parameter("contrast", contrast)
    _grade_material.set_shader_parameter("saturation", saturation)
    overlay.material = _grade_material
    add_child(overlay)

func set_grade_strength(value: float) -> void:
    grade_strength = clampf(value, 0.0, 1.0)
    if is_instance_valid(_grade_material):
        _grade_material.set_shader_parameter("grade_strength", grade_strength)
