extends Node3D
## Preview runner for the first civilian conversation. Requires the Yarn Spinner Godot add-on.

@onready var _dialogue_runner: YarnDialogueRunner = $YarnDialogueRunner
@onready var _line_presenter: YarnLinePresenter = $CanvasLayer/LinePresenter
@onready var _options_presenter: YarnOptionsPresenter = $CanvasLayer/OptionsPresenter


func _ready() -> void:
    var presenters: Array[YarnDialoguePresenter] = [
        _line_presenter,
        _options_presenter
    ]
    _dialogue_runner.presenters = presenters
    var civilian := get_node_or_null("NPCWorld/CivilianNPC")
    if civilian != null:
        _dialogue_runner.add_command("gesture", Callable(civilian, "play_dialogue_gesture"))
    else:
        push_error("Dialogue preview has no NPC target at NPCWorld/CivilianNPC.")
    call_deferred("_start_dialogue")


func _start_dialogue() -> void:
    if is_instance_valid(_dialogue_runner):
        _dialogue_runner.start_dialogue("Start")
