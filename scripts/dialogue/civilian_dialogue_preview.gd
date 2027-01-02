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
    # Let YarnDialogueRunner finish its deferred command-discovery pass first.
    call_deferred("_start_dialogue")


func _start_dialogue() -> void:
    if is_instance_valid(_dialogue_runner):
        _dialogue_runner.start_dialogue("Start")
