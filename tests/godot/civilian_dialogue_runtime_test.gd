extends SceneTree
## Runs the Yarn dialogue scene and verifies the instance command reaches its NPC target.

const DIALOGUE_SCENE = preload("res://scenes/dialogue/civilian_dialogue_preview.tscn")

var _failed: int = 0


func _initialize() -> void:
    call_deferred("_run_test")


func _run_test() -> void:
    var dialogue_instance := DIALOGUE_SCENE.instantiate() as Node
    _expect(dialogue_instance != null, "dialogue preview scene should instantiate")
    if dialogue_instance == null:
        quit(1)
        return

    root.add_child(dialogue_instance)
    current_scene = dialogue_instance
    await process_frame
    await create_timer(0.35).timeout

    var npc := dialogue_instance.get_node_or_null("NPCWorld/CivilianNPC")
    _expect(npc != null, "civilian NPC target should exist in dialogue scene")
    if npc != null:
        _expect(npc.get("last_dialogue_gesture") == &"wave",
            "Yarn instance command should deliver wave gesture to civilian NPC")

    dialogue_instance.queue_free()
    await process_frame

    if _failed > 0:
        push_error("Yarn runtime integration tests failed: %d" % _failed)
        quit(1)
    else:
        print("Yarn runtime integration tests: PASS (3 checks)")
        quit(0)


func _expect(condition: bool, message: String) -> void:
    if condition:
        print("PASS: ", message)
    else:
        _failed += 1
        push_error("FAIL: " + message)
