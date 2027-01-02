#!/usr/bin/env python3
"""Prepare a Tencent Hunyuan3D asset in Blender and export GLB/LOD packages.

Run:
  blender --background --python process_tencent_asset.py -- \
    --input source.glb --output-dir out --asset-name city_building_01 --make-lods --gpu
"""
import argparse
import json
import math
import os
import re
import sys
from pathlib import Path

import bpy
import bmesh


def parse_args():
    argv = sys.argv[sys.argv.index("--") + 1:] if "--" in sys.argv else []
    parser = argparse.ArgumentParser(description="WCC Tencent Hunyuan3D -> Blender -> Godot asset pipeline")
    parser.add_argument("--input", required=True, help="Input GLB, glTF, FBX or OBJ")
    parser.add_argument("--output-dir", required=True)
    parser.add_argument("--asset-name", default="wcc_asset")
    parser.add_argument("--texture-dir", default="")
    parser.add_argument("--merge-distance", type=float, default=0.00001)
    parser.add_argument("--make-lods", action="store_true")
    parser.add_argument("--bevel", action="store_true", help="Add a small non-destructive bevel to static hard-surface meshes")
    parser.add_argument("--gpu", action="store_true", help="Try an available Cycles GPU backend; falls back to CPU")
    parser.add_argument("--samples", type=int, default=128)
    parser.add_argument("--no-motion-blur", action="store_true")
    return parser.parse_args(argv)


def safe_name(value):
    return re.sub(r"[^A-Za-z0-9_-]+", "_", value).strip("_") or "wcc_asset"


def import_asset(filepath):
    ext = Path(filepath).suffix.lower()
    before = set(bpy.data.objects)
    if ext in (".glb", ".gltf"):
        bpy.ops.import_scene.gltf(filepath=filepath)
    elif ext == ".fbx":
        bpy.ops.import_scene.fbx(filepath=filepath, use_anim=True)
    elif ext == ".obj":
        if hasattr(bpy.ops.wm, "obj_import"):
            bpy.ops.wm.obj_import(filepath=filepath)
        else:
            bpy.ops.import_scene.obj(filepath=filepath)
    else:
        raise RuntimeError("Supported inputs: .glb, .gltf, .fbx, .obj")
    return [obj for obj in bpy.data.objects if obj not in before]


def create_collection(name):
    collection = bpy.data.collections.get(name)
    if collection is None:
        collection = bpy.data.collections.new(name)
        bpy.context.scene.collection.children.link(collection)
    return collection


def move_to_collection(obj, collection):
    for old in list(obj.users_collection):
        old.objects.unlink(obj)
    if obj.name not in collection.objects:
        collection.objects.link(obj)


def is_rigged(obj):
    return obj.type == "MESH" and any(mod.type == "ARMATURE" for mod in obj.modifiers)


def cleanup_mesh(obj, merge_distance):
    if obj.type != "MESH":
        return
    mesh = obj.data
    bm = bmesh.new()
    bm.from_mesh(mesh)
    if merge_distance > 0.0:
        bmesh.ops.remove_doubles(bm, verts=bm.verts, dist=merge_distance)
    if bm.faces:
        bmesh.ops.recalc_face_normals(bm, faces=bm.faces)
    bm.to_mesh(mesh)
    bm.free()
    mesh.update()

    if not is_rigged(obj) and not any(mod.type == "WEIGHTED_NORMAL" for mod in obj.modifiers):
        normal = obj.modifiers.new("WCC_WeightedNormals", "WEIGHTED_NORMAL")
        normal.keep_sharp = True
        normal.weight = 50


def find_map(texture_dir, material_name, aliases):
    if not texture_dir:
        return None
    root = Path(texture_dir)
    if not root.exists():
        return None
    extensions = (".png", ".tif", ".tiff", ".jpg", ".jpeg", ".exr")
    keys = [safe_name(material_name).lower()] + [""]
    for key in keys:
        for alias in aliases:
            for ext in extensions:
                candidate = root / (key + "_" + alias + ext if key else alias + ext)
                if candidate.exists():
                    return str(candidate)
    return None


def load_image(path, non_color=False):
    image = bpy.data.images.load(path, check_existing=True)
    if non_color:
        image.colorspace_settings.name = "Non-Color"
    return image


def configure_material_pbr(material, texture_dir):
    material.use_nodes = True
    nodes = material.node_tree.nodes
    links = material.node_tree.links
    principled = next((n for n in nodes if n.type == "BSDF_PRINCIPLED"), None)
    if principled is None:
        principled = nodes.new("ShaderNodeBsdfPrincipled")
    output = next((n for n in nodes if n.type == "OUTPUT_MATERIAL"), None)
    if output is None:
        output = nodes.new("ShaderNodeOutputMaterial")
    if not any(link.from_node == principled and link.to_node == output for link in links):
        links.new(principled.outputs["BSDF"], output.inputs["Surface"])

    base_path = find_map(texture_dir, material.name, ("basecolor", "base_color", "albedo", "diffuse"))
    rough_path = find_map(texture_dir, material.name, ("roughness",))
    metal_path = find_map(texture_dir, material.name, ("metallic", "metalness"))
    normal_path = find_map(texture_dir, material.name, ("normal", "normal_gl"))
    height_path = find_map(texture_dir, material.name, ("height", "displacement"))

    if base_path:
        tex = nodes.new("ShaderNodeTexImage")
        tex.name = "WCC_BaseColor"
        tex.image = load_image(base_path, False)
        links.new(tex.outputs["Color"], principled.inputs["Base Color"])

    if rough_path:
        tex = nodes.new("ShaderNodeTexImage")
        tex.name = "WCC_Roughness"
        tex.image = load_image(rough_path, True)
        links.new(tex.outputs["Color"], principled.inputs["Roughness"])

    if metal_path:
        tex = nodes.new("ShaderNodeTexImage")
        tex.name = "WCC_Metallic"
        tex.image = load_image(metal_path, True)
        links.new(tex.outputs["Color"], principled.inputs["Metallic"])

    normal_output = None
    if normal_path:
        tex = nodes.new("ShaderNodeTexImage")
        tex.name = "WCC_Normal"
        tex.image = load_image(normal_path, True)
        normal = nodes.new("ShaderNodeNormalMap")
        links.new(tex.outputs["Color"], normal.inputs["Color"])
        normal_output = normal.outputs["Normal"]

    if height_path:
        tex = nodes.new("ShaderNodeTexImage")
        tex.name = "WCC_Height"
        tex.image = load_image(height_path, True)
        bump = nodes.new("ShaderNodeBump")
        bump.inputs["Strength"].default_value = 0.18
        bump.inputs["Distance"].default_value = 0.015
        if normal_output is not None:
            links.new(normal_output, bump.inputs["Normal"])
        links.new(tex.outputs["Color"], bump.inputs["Height"])
        links.new(bump.outputs["Normal"], principled.inputs["Normal"])
    elif normal_output is not None:
        links.new(normal_output, principled.inputs["Normal"])


def apply_small_bevel(obj):
    if obj.type != "MESH" or is_rigged(obj):
        return
    dimensions = obj.dimensions
    max_dimension = max(float(dimensions.x), float(dimensions.y), float(dimensions.z), 0.01)
    bevel = obj.modifiers.new("WCC_MicroEdgeBevel", "BEVEL")
    bevel.width = max_dimension * 0.0005
    bevel.segments = 2
    bevel.limit_method = "ANGLE"
    bevel.angle_limit = math.radians(35.0)
    bevel.show_render = True
    bevel.show_viewport = True


def duplicate_lod_objects(source_objects, collection, ratio, suffix):
    result = []
    for original in source_objects:
        if original.type != "MESH" or is_rigged(original):
            continue
        lod = original.copy()
        lod.data = original.data.copy()
        lod.name = original.name + suffix
        collection.objects.link(lod)
        decimate = lod.modifiers.new("WCC_" + suffix + "_Decimate", "DECIMATE")
        decimate.ratio = ratio
        bpy.context.view_layer.objects.active = lod
        lod.select_set(True)
        try:
            bpy.ops.object.modifier_apply(modifier=decimate.name)
        finally:
            lod.select_set(False)
        lod["wcc_lod"] = suffix
        result.append(lod)
    return result


def export_glb(filepath, objects):
    bpy.ops.object.select_all(action="DESELECT")
    for obj in objects:
        obj.select_set(True)
    if not objects:
        return False
    bpy.context.view_layer.objects.active = objects[0]
    bpy.ops.export_scene.gltf(
        filepath=filepath,
        export_format="GLB",
        use_selection=True,
        export_apply=True,
        export_skins=True,
        export_animations=True,
        export_materials="EXPORT",
    )
    bpy.ops.object.select_all(action="DESELECT")
    return True


def configure_cycles(args):
    scene = bpy.context.scene
    scene.render.engine = "CYCLES"
    scene.cycles.samples = max(16, min(args.samples, 4096))
    scene.cycles.use_denoising = True
    scene.render.resolution_x = 1920
    scene.render.resolution_y = 1080
    scene.render.resolution_percentage = 100
    scene.render.use_motion_blur = not args.no_motion_blur
    if hasattr(scene.render, "motion_blur_shutter"):
        scene.render.motion_blur_shutter = 0.5

    if args.gpu:
        preferences = bpy.context.preferences.addons.get("cycles")
        selected = False
        if preferences:
            prefs = preferences.preferences
            for backend in ("OPTIX", "CUDA", "HIP", "ONEAPI", "METAL"):
                try:
                    prefs.compute_device_type = backend
                    prefs.get_devices()
                    devices = list(prefs.devices)
                    gpu_devices = [device for device in devices if device.type != "CPU"]
                    if gpu_devices:
                        for device in devices:
                            device.use = device.type != "CPU"
                        scene.cycles.device = "GPU"
                        selected = True
                        print("WCC: Cycles GPU backend:", backend)
                        break
                except Exception as exc:
                    print("WCC: backend unavailable:", backend, str(exc))
        if not selected:
            scene.cycles.device = "CPU"
            print("WCC: no compatible Cycles GPU found; using CPU fallback.")
    else:
        scene.cycles.device = "CPU"

    for obj in bpy.context.scene.objects:
        if obj.type == "MESH" and hasattr(obj, "cycles"):
            obj.cycles.use_motion_blur = not args.no_motion_blur


def main():
    args = parse_args()
    source = Path(args.input).resolve()
    output = Path(args.output_dir).resolve()
    output.mkdir(parents=True, exist_ok=True)
    if not source.is_file():
        raise FileNotFoundError("Input model not found: " + str(source))

    asset = safe_name(args.asset_name)
    imported = import_asset(str(source))
    if not imported:
        raise RuntimeError("Importer created no objects.")

    collection = create_collection("WCC_Asset_" + asset)
    mesh_objects = []
    for obj in imported:
        move_to_collection(obj, collection)
        obj.name = asset + "_" + safe_name(obj.name)
        if obj.type == "MESH":
            cleanup_mesh(obj, max(0.0, args.merge_distance))
            if args.texture_dir:
                for material in obj.data.materials:
                    if material:
                        configure_material_pbr(material, args.texture_dir)
            if args.bevel:
                apply_small_bevel(obj)
            mesh_objects.append(obj)

    configure_cycles(args)
    exported = []
    main_glb = output / (asset + ".glb")
    if export_glb(str(main_glb), imported):
        exported.append(str(main_glb))

    lod_counts = {}
    if args.make_lods:
        for level, ratio in ((1, 0.50), (2, 0.20)):
            lod_collection = create_collection("WCC_Asset_" + asset + "_LOD" + str(level))
            lod_objects = duplicate_lod_objects(mesh_objects, lod_collection, ratio, "_LOD" + str(level))
            lod_counts["LOD" + str(level)] = len(lod_objects)
            lod_path = output / (asset + "_LOD" + str(level) + ".glb")
            if export_glb(str(lod_path), lod_objects):
                exported.append(str(lod_path))

    bpy.ops.wm.save_as_mainfile(filepath=str(output / (asset + ".blend")))

    report = {
        "asset": asset,
        "source": str(source),
        "blender_version": bpy.app.version_string,
        "engine": "CYCLES",
        "ray_tracing": "Cycles path tracing; OptiX hardware acceleration selected only if available and --gpu is set",
        "motion_blur_enabled": not args.no_motion_blur,
        "source_objects": len(imported),
        "mesh_objects": len(mesh_objects),
        "vertices": sum(len(obj.data.vertices) for obj in mesh_objects),
        "polygons": sum(len(obj.data.polygons) for obj in mesh_objects),
        "materials": sorted({mat.name for obj in mesh_objects for mat in obj.data.materials if mat}),
        "lod_objects": lod_counts,
        "exports": exported,
        "limitations": [
            "LOD exports are separate GLBs and still need Godot visibility-range setup.",
            "Decimation is skipped for armature-deformed meshes.",
            "Normal baking from a dedicated high-poly sculpt to a retopologized low-poly mesh remains an artist-reviewed step.",
            "Ray tracing and motion blur are Blender render settings; they are not embedded as runtime effects in the exported GLB."
        ]
    }
    with open(output / (asset + "_asset_report.json"), "w", encoding="utf-8") as report_file:
        json.dump(report, report_file, ensure_ascii=False, indent=2)
    print(json.dumps(report, ensure_ascii=False, indent=2))


if __name__ == "__main__":
    main()
