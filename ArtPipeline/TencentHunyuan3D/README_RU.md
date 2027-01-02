# Tencent Hunyuan3D -> Blender -> Godot 4.8 (WCC asset pipeline)

## Goal

Generate source geometry with Tencent Hunyuan3D, do quality control and non-destructive cleanup in Blender, then deliver GLB assets to WEB CITY CHRONICLES. The pipeline is intended for city architecture, vehicles, street props, foliage and generic human/NPC assets.

## Tencent generation stage

Use Tencent Hunyuan3D 3.1 (or the current Hunyuan 3D Pro model available in the account):

1. Start from a clean image reference. For complex objects, prepare front, back, left, right, top, bottom and two 45-degree views. The 3.1 API documentation lists multi-view input for texture generation and supports 3.1 as a model choice.
2. Generate the shape at the highest useful geometry setting. Keep the untextured high-detail source as the archival master.
3. Run smart topology on the high-poly master to produce a cleaner game mesh. Do not decimate rigged characters blindly.
4. Generate UVs and PBR textures. Request EnablePBR=true, EnableKeepUV=true when the UV layout must remain stable, and TextureSize=4096 where the service/account supports it.
5. Download the model and all texture maps. Keep the original Tencent export unchanged in source/.
6. Record model version, seed/job ID, source image rights, prompt, texture resolution and any topology/UV job IDs.

Tencent's current product guide lists Hunyuan3D 3.0/3.1, smart topology, texture generation, UV unwrap, component generation and motion generation. The Tencent Cloud guide also notes a staged migration of Hunyuan services to TokenHub; check the account's currently enabled service and billing before submitting jobs.

## Blender stage

Production target: Blender 5.2 LTS. Blender 5.3 is the latest stable release, but 5.2 LTS is the supported long-term branch. The processing script is written against Blender's Python API and glTF exporter.

The automation script:
- imports GLB, glTF, FBX or OBJ;
- isolates the newly imported objects in a WCC collection;
- recalculates normals and optionally merges near-duplicate vertices with a tiny threshold;
- preserves imported PBR materials and can attach external base-color, roughness, metallic, normal and height maps using predictable file names;
- adds Weighted Normal and an optional tiny non-destructive bevel for static hard-surface assets;
- optionally creates separate 50% and 20% Decimate LOD exports for non-rigged meshes;
- saves a .blend source, a main GLB, optional LOD GLBs and a JSON report;
- configures Cycles path tracing and enables motion blur for animation review. When --gpu is specified it tries OptiX/CUDA/HIP/oneAPI/Metal and falls back to CPU if no supported device is found.

Run from a terminal:

    blender --background --python ArtPipeline/Blender/process_tencent_asset.py -- --input ArtPipeline/source/car.glb --output-dir ArtPipeline/processed/car --asset-name car_city_01 --make-lods --bevel --gpu

Optional external texture layout:

    car_city_01_basecolor.png
    car_city_01_roughness.png
    car_city_01_metallic.png
    car_city_01_normal.png
    car_city_01_height.png

Alternatively use material-specific file prefixes, e.g. body_paint_basecolor.png. Imported PBR textures embedded in GLB are preserved. Hunyuan exports may package metallic/roughness channels together; inspect the imported node tree before replacing a packed map with separate channels.

## Geometry detail quality gate

Before marking an asset game-ready, review:
- silhouette and scale against reference;
- non-manifold/open borders and self-intersections;
- normal direction, smoothing and hard edges;
- UV stretching, overlaps and texel density;
- texture seams and PBR channel correctness;
- high-poly to low-poly normal/AO bake where extra detail is needed;
- separate LODs and triangle budgets;
- pivot/origin, forward axis, meters and collision proxy;
- object naming, material slots and texture resolution;
- rig/skin weights and animation retargeting for characters.

The script is a repeatable preparation pass, not an automatic replacement for visual topology review, sculpting, retopology, manual UV fixes, high-to-low baking or animation cleanup.

## Ray tracing and motion blur

For offline presentation renders, Cycles path tracing is the reference high-quality renderer. With an NVIDIA RTX GPU and compatible driver, Blender Cycles can use OptiX hardware ray-tracing acceleration; otherwise use an available CUDA/HIP/oneAPI/Metal backend or CPU. The script never assumes that a particular GPU exists.

Motion blur is enabled for Blender's animation review, with a 0.5-frame shutter. It only becomes visible when the model, camera or scene is actually animated. It does not create movement on a static asset.

These settings affect Blender renders. They do not travel inside GLB as realtime ray tracing or motion blur. Godot runtime reflections, ray tracing, temporal effects and motion blur need their own renderer implementation and hardware capability checks.

## Delivery layout

    ArtPipeline/
      source/<asset_name>/       original Tencent exports and references
      processed/<asset_name>/    .blend, main GLB, LOD GLBs and report
      Blender/process_tencent_asset.py
      TencentHunyuan3D/README_RU.md
      TencentHunyuan3D/prompts_city_assets_RU.md

Do not overwrite source exports. Only reviewed outputs move into the game content folder.

## Current limitation

This commit adds the processing pipeline and generation instructions. No Tencent job has been submitted and no actual 3D asset has been generated, because this workspace has no authenticated Tencent account/API credentials or provided source references. The Blender script is syntax-checked in CI; a real Blender import/render and GPU ray-tracing test require an installed Blender build and compatible target hardware.
