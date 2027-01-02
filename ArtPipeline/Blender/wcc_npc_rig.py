"""WCC NPC rig helper for Blender 5.2 LTS.

Select one humanoid mesh and run this file with:
  blender --background npc.blend --python ArtPipeline/Blender/wcc_npc_rig.py

The script creates a basic humanoid armature and binds the selected mesh with
Blender automatic weights. It is a starter rig, not a finished production rig:
review weights, add facial controls, corrective shapes and animation retargeting.
"""
import bpy
from mathutils import Vector

ARMATURE_NAME = "WCC_NPC_Rig"
BONE_DEFS = [
    ("root", None, (0.0, 0.0, 0.0), (0.0, 0.0, 0.12)),
    ("pelvis", "root", (0.0, 0.0, 0.90), (0.0, 0.0, 1.08)),
    ("spine", "pelvis", (0.0, 0.0, 1.08), (0.0, 0.0, 1.34)),
    ("chest", "spine", (0.0, 0.0, 1.34), (0.0, 0.0, 1.53)),
    ("neck", "chest", (0.0, 0.0, 1.53), (0.0, 0.0, 1.68)),
    ("head", "neck", (0.0, 0.0, 1.68), (0.0, 0.0, 1.92)),
    ("upper_arm.L", "chest", (0.18, 0.0, 1.48), (0.48, 0.0, 1.43)),
    ("forearm.L", "upper_arm.L", (0.48, 0.0, 1.43), (0.73, 0.0, 1.20)),
    ("hand.L", "forearm.L", (0.73, 0.0, 1.20), (0.84, 0.0, 1.18)),
    ("upper_arm.R", "chest", (-0.18, 0.0, 1.48), (-0.48, 0.0, 1.43)),
    ("forearm.R", "upper_arm.R", (-0.48, 0.0, 1.43), (-0.73, 0.0, 1.20)),
    ("hand.R", "forearm.R", (-0.73, 0.0, 1.20), (-0.84, 0.0, 1.18)),
    ("thigh.L", "pelvis", (0.10, 0.0, 0.92), (0.12, 0.0, 0.52)),
    ("shin.L", "thigh.L", (0.12, 0.0, 0.52), (0.12, 0.0, 0.10)),
    ("foot.L", "shin.L", (0.12, 0.0, 0.10), (0.12, -0.16, 0.04)),
    ("thigh.R", "pelvis", (-0.10, 0.0, 0.92), (-0.12, 0.0, 0.52)),
    ("shin.R", "thigh.R", (-0.12, 0.0, 0.52), (-0.12, 0.0, 0.10)),
    ("foot.R", "shin.R", (-0.12, 0.0, 0.10), (-0.12, -0.16, 0.04)),
]


def build_rig():
    mesh = bpy.context.view_layer.objects.active
    if mesh is None or mesh.type != "MESH":
        raise RuntimeError("Select exactly one NPC body mesh as the active object.")

    old = bpy.data.objects.get(ARMATURE_NAME)
    if old:
        bpy.data.objects.remove(old, do_unlink=True)

    arm_data = bpy.data.armatures.new(ARMATURE_NAME)
    arm = bpy.data.objects.new(ARMATURE_NAME, arm_data)
    bpy.context.collection.objects.link(arm)
    bpy.context.view_layer.objects.active = arm
    arm.select_set(True)
    mesh.select_set(False)

    bpy.ops.object.mode_set(mode="EDIT")
    created = {}
    for name, parent_name, head, tail in BONE_DEFS:
        bone = arm_data.edit_bones.new(name)
        bone.head = Vector(head)
        bone.tail = Vector(tail)
        if parent_name and parent_name in created:
            bone.parent = created[parent_name]
            bone.use_connect = False
        created[name] = bone
    bpy.ops.object.mode_set(mode="OBJECT")

    arm.show_in_front = True
    arm.data.display_type = "OCTAHEDRAL"
    arm["wcc_rig_profile"] = "humanoid_v1"
    arm["wcc_note"] = "Review scale, rest pose, weights and bone roll before production use."

    bpy.ops.object.select_all(action="DESELECT")
    mesh.select_set(True)
    arm.select_set(True)
    bpy.context.view_layer.objects.active = arm
    try:
        bpy.ops.object.parent_set(type="ARMATURE_AUTO")
    except RuntimeError as exc:
        raise RuntimeError("Automatic weights failed; check mesh manifoldness and scale, then weight-paint manually.") from exc

    mesh["wcc_npc_rig"] = ARMATURE_NAME
    mesh["wcc_face_policy"] = "Use original or procedurally generated fictional faces; do not copy identities from capture footage."
    return arm


if __name__ == "__main__":
    build_rig()
    print("WCC NPC rig created. Inspect deformation in pose mode before export.")
