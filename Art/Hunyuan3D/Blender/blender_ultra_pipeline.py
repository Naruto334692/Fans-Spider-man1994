"""
WEB CITY CHRONICLES — Blender Ultra asset processing pipeline.
Run:
blender --background --python Art/Hunyuan3D/Blender/blender_ultra_pipeline.py -- --input /path/source.glb --output /path/export
This script processes imported geometry and exports GLB. It does NOT generate models or textures.
"""
import bpy, os, sys, argparse

def parse_args():
    argv = sys.argv
    argv = argv[argv.index("--") + 1:] if "--" in argv else []
    p = argparse.ArgumentParser()
    p.add_argument("--input", required=True)
    p.add_argument("--output", required=True)
    p.add_argument("--name", default="WCC_Ultra_Asset")
    p.add_argument("--lod-ratios", default="1.0,0.5,0.2")
    p.add_argument("--bevel", type=float, default=0.002)
    return p.parse_args(argv)

def import_asset(path):
    ext = os.path.splitext(path)[1].lower()
    if ext in (".glb", ".gltf"):
        bpy.ops.import_scene.gltf(filepath=path)
    elif ext == ".fbx":
        bpy.ops.import_scene.fbx(filepath=path)
    elif ext == ".obj":
        bpy.ops.wm.obj_import(filepath=path)
    else:
        raise RuntimeError("Unsupported input format: " + ext)

def clean_mesh(obj, bevel_width):
    bpy.context.view_layer.objects.active = obj
    obj.select_set(True)
    bpy.ops.object.transform_apply(location=False, rotation=True, scale=True)
    bpy.ops.object.mode_set(mode="EDIT")
    bpy.ops.mesh.select_all(action="SELECT")
    bpy.ops.mesh.normals_make_consistent(inside=False)
    bpy.ops.mesh.select_all(action="DESELECT")
    bpy.ops.object.mode_set(mode="OBJECT")
    if bevel_width > 0 and len(obj.data.polygons) < 250000:
        mod = obj.modifiers.new("WCC_Edge_Bevel", "BEVEL")
        mod.width, mod.segments, mod.limit_method = bevel_width, 2, "ANGLE"
        mod.angle_limit = 0.523599
    weighted = obj.modifiers.new("WCC_Weighted_Normals", "WEIGHTED_NORMAL")
    weighted.keep_sharp = True
    obj.select_set(False)

def duplicate_lod(source, ratio, label):
    lod = source.copy()
    lod.data = source.data.copy()
    lod.name = source.name + "_" + label
    bpy.context.collection.objects.link(lod)
    if ratio < 0.999:
        dec = lod.modifiers.new("WCC_LOD_Decimate", "DECIMATE")
        dec.ratio = ratio
        bpy.context.view_layer.objects.active = lod
        bpy.ops.object.select_all(action="DESELECT")
        lod.select_set(True)
        bpy.ops.object.modifier_apply(modifier=dec.name)
        lod.select_set(False)
    return lod

def export_selected(path, objects):
    bpy.ops.object.select_all(action="DESELECT")
    for obj in objects:
        obj.select_set(True)
    bpy.context.view_layer.objects.active = objects[0]
    bpy.ops.export_scene.gltf(filepath=path, export_format="GLB",
        use_selection=True, export_apply=True, export_yup=True,
        export_materials="EXPORT", export_texcoords=True,
        export_normals=True, export_tangents=True,
        export_cameras=False, export_lights=False)

def main():
    args = parse_args()
    if not os.path.isfile(args.input):
        raise FileNotFoundError(args.input)
    os.makedirs(args.output, exist_ok=True)
    bpy.ops.wm.read_factory_settings(use_empty=True)
    import_asset(args.input)
    sources = [o for o in bpy.context.scene.objects if o.type == "MESH"]
    if not sources:
        raise RuntimeError("No mesh objects found")
    for obj in sources:
        clean_mesh(obj, args.bevel)
        obj.name = args.name + "_" + obj.name[:48]
    ratios = [float(x.strip()) for x in args.lod_ratios.split(",") if x.strip()]
    if not ratios or ratios[0] != 1.0:
        ratios.insert(0, 1.0)
    for i, ratio in enumerate(ratios):
        tier = []
        for source in sources:
            tier.append(source if i == 0 else duplicate_lod(source, ratio, "LOD" + str(i)))
        export_selected(os.path.join(args.output, args.name + "_LOD" + str(i) + ".glb"), tier)
    bpy.ops.wm.save_as_mainfile(filepath=os.path.join(args.output, args.name + "_SOURCE.blend"))
    print("WCC_PIPELINE_SUCCESS", len(sources), "meshes", len(ratios), "LOD tiers")

if __name__ == "__main__":
    main()
