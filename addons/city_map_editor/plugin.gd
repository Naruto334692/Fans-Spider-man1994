@tool
extends EditorPlugin
## Authoring dock for the Godot city-map resource workflow.

var _dock: VBoxContainer

func _enter_tree() -> void:
    _dock = VBoxContainer.new()
    _dock.name = "City Map"
    var heading := Label.new()
    heading.text = "WEB CITY CHRONICLES"
    _dock.add_child(heading)

    var info := Label.new()
    info.text = "Greybox / procedural city data — 135 × 135 m"
    _dock.add_child(info)

    var create_button := Button.new()
    create_button.text = "Create prototype map resource"
    create_button.pressed.connect(_create_prototype_map)
    _dock.add_child(create_button)

    var validate_button := Button.new()
    validate_button.text = "Validate prototype map"
    validate_button.pressed.connect(_validate_prototype_map)
    _dock.add_child(validate_button)

    var building_button := Button.new()
    building_button.text = "Add 5-floor building recipe"
    building_button.pressed.connect(_add_building_recipe)
    _dock.add_child(building_button)

    add_control_to_dock(DOCK_SLOT_RIGHT_UL, _dock)

func _exit_tree() -> void:
    if is_instance_valid(_dock):
        remove_control_from_docks(_dock)
        _dock.queue_free()

func _load_or_create_map() -> CityMap:
    var path := "res://resources/city/prototype_district.tres"
    if ResourceLoader.exists(path):
        var loaded := load(path) as CityMap
        if loaded != null:
            return loaded
    var map := CityMap.new()
    map.map_id = "prototype_district_135"
    map.map_name = "Prototype District 135x135"
    map.district_size_m = Vector2(135.0, 135.0)
    return map

func _create_prototype_map() -> void:
    var map := _load_or_create_map()
    var error := ResourceSaver.save(map, "res://resources/city/prototype_district.tres")
    if error == OK:
        print("Created res://resources/city/prototype_district.tres")
    else:
        push_error("Could not save prototype map resource. Error code: %s" % error)

func _validate_prototype_map() -> void:
    var map := _load_or_create_map()
    var issues := CityMapValidator.validate_map(map)
    if issues.is_empty():
        print("City map validation: PASS")
    else:
        for issue in issues:
            push_warning(issue)

func _add_building_recipe() -> void:
    var map := _load_or_create_map()
    var building := CityBuildingData.new()
    building.building_id = "building_%03d" % map.buildings.size()
    building.footprint_m = Vector2(12.0, 18.0)
    building.floor_count = 5
    building.floor_height_m = 3.0
    map.buildings.append(building)
    var error := ResourceSaver.save(map, "res://resources/city/prototype_district.tres")
    if error == OK:
        print("Added building recipe: %s (%.1f m)" % [building.building_id, building.total_height_m()])
    else:
        push_error("Could not save building recipe. Error code: %s" % error)
