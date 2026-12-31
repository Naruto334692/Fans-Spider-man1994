@tool
extends EditorPlugin
## Initial editor dock. Viewport drawing tools and map validation are later milestones.

var _dock: VBoxContainer

func _enter_tree() -> void:
    _dock = VBoxContainer.new()
    _dock.name = "City Map"
    var heading := Label.new()
    heading.text = "WEB CITY CHRONICLES"
    _dock.add_child(heading)

    var info := Label.new()
    info.text = "Map editor scaffold — 135 × 135 m"
    _dock.add_child(info)

    var create_button := Button.new()
    create_button.text = "Create prototype map resource"
    create_button.pressed.connect(_create_prototype_map)
    _dock.add_child(create_button)

    add_control_to_dock(DOCK_SLOT_RIGHT_UL, _dock)

func _exit_tree() -> void:
    if is_instance_valid(_dock):
        remove_control_from_docks(_dock)
        _dock.queue_free()

func _create_prototype_map() -> void:
    var map_script := load("res://resources/city/city_map.gd")
    var map := map_script.new()
    map.map_id = "prototype_district_135"
    map.map_name = "Prototype District 135x135"
    map.district_size_m = Vector2(135.0, 135.0)

    var error := ResourceSaver.save(map, "res://resources/city/prototype_district.tres")
    if error == OK:
        print("Created res://resources/city/prototype_district.tres")
    else:
        push_error("Could not save prototype map resource. Error code: %s" % error)
