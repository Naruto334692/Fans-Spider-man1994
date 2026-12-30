@tool
extends EditorPlugin

const CityMapDocument = preload("res://scripts/city_map_document.gd")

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
	description.text = "Проверка карты перед импортом в тестовую сцену."
	description.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
	_dock.add_child(description)

	var validate_button := Button.new()
	validate_button.text = "Проверить JSON-карту…"
	validate_button.pressed.connect(_on_validate_pressed)
	_dock.add_child(validate_button)

	_status = Label.new()
	_status.text = "Файл карты не выбран."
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


func _on_validate_pressed() -> void:
	_file_dialog.popup_centered_ratio(0.65)


func _on_file_selected(path: String) -> void:
	var result: Dictionary = CityMapDocument.load_json(path)
	if result.get("ok", false):
		_status.text = "PASS: карта корректна. Файл: %s" % path
	else:
		_status.text = "ОШИБКИ:\n%s" % "\n".join(result.get("errors", []))
