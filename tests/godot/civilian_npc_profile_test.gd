extends SceneTree

const PROFILE_SCRIPT = preload("res://resources/npc/civilian_npc_profile.gd")
const PROFILE_RESOURCE = preload("res://resources/npc/civilian_basic.tres")


func _initialize() -> void:
    _run_tests()


func _run_tests() -> void:
    var profile = PROFILE_SCRIPT.new()
    var default_issues: PackedStringArray = profile.validate()
    _expect(default_issues.is_empty(), "default NPC profile should be valid")

    profile.walk_speed_mps = 0.0
    _expect(_has_issue(profile.validate(), "walk_speed_mps"), "zero walk speed should be rejected")

    profile.walk_speed_mps = 1.35
    profile.run_speed_mps = 1.0
    _expect(_has_issue(profile.validate(), "run_speed_mps"), "run speed below walk speed should be rejected")

    profile.run_speed_mps = 3.8
    profile.lod_distances_m = Vector3(40.0, 20.0, 70.0)
    _expect(_has_issue(profile.validate(), "lod_distances_m"), "non-monotonic LOD distances should be rejected")

    profile.lod_distances_m = Vector3(18.0, 40.0, 70.0)
    profile.model_lod_scenes.clear()
    profile.model_lod_scenes.append(PackedScene.new())
    _expect(_has_issue(profile.validate(), "exactly four"), "partial LOD scene set should be rejected")

    var loaded_profile := PROFILE_RESOURCE as Resource
    _expect(loaded_profile != null, "default .tres profile should load")

    var npc_scene := load("res://scenes/npc/civilian_npc.tscn") as PackedScene
    _expect(npc_scene != null, "civilian NPC scene should load")

    var preview_scene := load("res://scenes/npc/civilian_npc_preview.tscn") as PackedScene
    _expect(preview_scene != null, "civilian NPC preview scene should load")

    var yarn_project: Resource = load("res://dialogue/Civilians/CivilianFirstMeeting.yarnproject")
    _expect(yarn_project != null, "Yarn civilian conversation project should import")
    if yarn_project != null:
        var compiled_program: PackedByteArray = yarn_project.get("compiled_program")
        _expect(not compiled_program.is_empty(), "Yarn dialogue should have compiled program bytes")
        var has_start_node := bool(yarn_project.call("has_node", "Start"))
        _expect(has_start_node, "compiled Yarn dialogue should contain Start node")

    var dialogue_scene := load("res://scenes/dialogue/civilian_dialogue_preview.tscn") as PackedScene
    _expect(dialogue_scene != null, "Yarn civilian dialogue preview scene should load")

    if _failed:
        push_error("NPC profile tests failed: %d" % _failed)
        quit(1)
    else:
        print("NPC, scene and compiled Yarn dialogue tests: PASS (12 checks)")
        quit(0)


var _failed: int = 0


func _has_issue(issues: PackedStringArray, token: String) -> bool:
    for issue in issues:
        if issue.contains(token):
            return true
    return false


func _expect(condition: bool, message: String) -> void:
    if condition:
        print("PASS: ", message)
    else:
        _failed += 1
        push_error("FAIL: " + message)
