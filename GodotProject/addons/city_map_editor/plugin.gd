@tool
extends EditorPlugin

const CityMapDocument = preload("res://scripts/city_map_document.gd")
const CityMapBuilder = preload("res://scripts/city_map_builder.gd")

var _dock: VBoxContainer
var _file_dialog: FileDialog
var _status: Label


func _enter_tree() -> void:
	_dock = VBoxContainer.new()
	_dock.name = "CityMapTools"

	var title := Label.new()
	title.text = "Web City Chronicles"
	title.add_theme_font_size_override("font_size", 16)
	_dock.add_child(title)

	var description := Label.new()
	description.text = "Импорт тестовой карты в открытую 3D-сцену. Действие поддерживает Undo/Redo."
	description.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
	_dock.add_child(description)

	var import_button := Button.new()
	import_button.text = "Импортировать JSON-карту…"
	import_button.pressed.connect(_on_import_pressed)
	_dock.add_child(import_button)

	_status = Label.new()
	_status.text = "Карта не импортирована."
	_status.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
	_dock.add_child(_status)

	_file_dialog = FileDialog.new()
	_file_dialog.title = "Выбрать документ городской карты"
	_file_dialog.file_mode = FileDialog.FILE_MODE_OPEN_FILE
	_file_dialog.access = FileDialog.ACCESS_FILESYSTEM
	_file_dialog.filters = PackedStringArray(["*.json ; City map JSON"])
	_file_dialog.file_selected.connect(_on_file_selected)
	add_child(_file_dialog)

	add_control_to_dock(DOCK_SLOT_RIGHT_UL, _dock)


func _exit_tree() -> void:
	if _dock != null:
		remove_control_from_docks(_dock)
		_dock.queue_free()
	if _file_dialog != null:
		_file_dialog.queue_free()


func _on_import_pressed() -> void:
	_file_dialog.popup_centered_ratio(0.65)


func _on_file_selected(path: String) -> void:
	var result: Dictionary = CityMapDocument.load_json(path)
	if not result.get("ok", false):
		_status.text = "ОШИБКИ:\\n%s" % "\\n".join(result.get("errors", []))
		return

	var scene_root := get_editor_interface().get_edited_scene_root()
	if scene_root == null or not scene_root is Node3D:
		_status.text = "Откройте 3D-сцену с корневым узлом Node3D."
		return

	var city_data: Dictionary = result["data"]
	var map_id := str(city_data.get("map", {}).get("id", "Imported"))
	var builder := CityMapBuilder.new()
	builder.name = "CityBlockout_%s" % map_id
	builder.build_from_document(city_data)

	var undo_redo := get_undo_redo()
	undo_redo.create_action("Import city map blockout")
	undo_redo.add_do_method(scene_root, "add_child", builder)
	undo_redo.add_do_method(self, "_assign_owner_recursive", builder, scene_root)
	undo_redo.add_undo_method(scene_root, "remove_child", builder)
	undo_redo.add_undo_reference(builder)
	undo_redo.commit_action()

	_status.text = "Импортировано: %s. Доступно Undo/Redo." % map_id


func _assign_owner_recursive(node: Node, scene_root: Node) -> void:
	node.owner = scene_root
	for child in node.get_children():
		_assign_owner_recursive(child, scene_root)
