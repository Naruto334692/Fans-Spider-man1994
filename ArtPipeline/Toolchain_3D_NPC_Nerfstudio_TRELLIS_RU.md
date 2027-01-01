# WCC NPC, Nerfstudio and TRELLIS integration

## Purpose

This is a toolchain integration plan for WEB CITY CHRONICLES on Godot 4.8. The tools have distinct responsibilities:

- Blender: NPC mesh cleanup, humanoid armature, skin weights, facial shape keys, cloth, animation and final GLB export.
- Nerfstudio: reconstruct captured streets/buildings from multi-view photos or video; use NeRF / Gaussian Splatting as visual reference and scene backdrop, not as the primary collision-ready game mesh.
- Microsoft TRELLIS: image/text-to-3D generation for props, vehicles, architectural modules and source meshes. Use the classic TRELLIS repository for SLAT outputs and TRELLIS.2 when PBR textured mesh generation is required. TRELLIS.3 is experimental until approved pretrained weights are available.

## Repository sources

- Nerfstudio: https://github.com/nerfstudio-project/nerfstudio (Apache-2.0)
- TRELLIS: https://github.com/microsoft/TRELLIS (MIT)
- TRELLIS.2: https://github.com/microsoft/TRELLIS.2 (MIT)
- TRELLIS.3: https://github.com/microsoft/TRELLIS.3 (MIT; inference repository currently notes pretrained weights are subject to approval)
- Blender: https://www.blender.org/

The external repositories are upstream dependencies, not copied into this game repository. Pin exact commits/tags in a separate machine-specific environment lock before a reproducible installation. Do not vendor model weights into Git.

## 1. NPC production path

1. Create a fictional NPC body and clothing mesh. For crowd variation, use procedural/randomized facial features and outfits; never reconstruct a real person's identity from reference video.
2. Generate or refine the high-poly body and clothing in TRELLIS/TRELLIS.2 or another approved generator.
3. Import into Blender. Check scale (meters), forward axis, origin, manifoldness, UVs and material slots.
4. Retopologize to animation-friendly edge loops around shoulders, elbows, hips, knees, mouth and eyes. Bake normal/AO from high-poly to low-poly.
5. Run `ArtPipeline/Blender/wcc_npc_rig.py` on a selected humanoid mesh to create a basic armature and automatic weights.
6. Review weights in pose mode. Add finger bones, facial shape keys, eye controls, corrective shapes, foot IK and animation retargeting before production approval.
7. Export GLB with mesh, armature, materials and animation. In Godot, import as a Skeleton3D scene, create AnimationLibrary resources and verify root motion, retargeting and collision capsule separately.

The included armature helper creates a basic humanoid hierarchy only. It does not create realistic facial rig controls, clothing simulation, high-quality skin weights or finished animation.

## 2. Nerfstudio capture path

Nerfstudio supports a capture-to-training workflow and methods such as Nerfacto and Splatfacto. For a city district:
1. Capture overlapping video/photo views with steady movement and adequate texture; avoid moving traffic/crowds in the reconstruction set where possible.
2. Run `ns-process-data video --data <capture.mp4> --output-dir <dataset>` or the appropriate image/phone capture processor documented by Nerfstudio.
3. Train a reconstruction, e.g. `ns-train splatfacto --data <processed_dataset>` for Gaussian Splatting, or `ns-train nerfacto --data <processed_dataset>` for NeRF.
4. Inspect the result in the Nerfstudio viewer. Use it as a reference for proportions, facade detail, camera matching and lighting.
5. Export supported point-cloud/mesh outputs with the matching `ns-export` command documented for the selected method. Clean and rebuild game-ready geometry in Blender; do not assume Gaussian splats automatically become clean watertight meshes.
6. Import cleaned GLB geometry into Godot and create simplified collision meshes separately.

Nerfstudio reconstructions may contain floaters, holes, view-dependent appearance and moving-object ghosts. These are acceptable for reference/backdrop use after review, but not automatically suitable for close-up collision surfaces.

## 3. TRELLIS / TRELLIS.2 / TRELLIS.3

### Recommended use
- TRELLIS classic: flexible outputs including meshes, 3D Gaussians and radiance-field representations.
- TRELLIS.2: image-to-3D, high-detail PBR materials, including Base Color, Roughness, Metallic and opacity; use for static props/vehicles/building modules after topology validation.
- TRELLIS.3: research/experimental branch for iterative shape generation/refinement. Its repository currently says pretrained weights are subject to approval; do not make it a required production dependency until weights and license terms are confirmed.

### Hardware
- TRELLIS classic repository documents Linux and NVIDIA GPU with at least 16 GB VRAM, with CUDA/PyTorch dependencies.
- TRELLIS.3 documents Linux, Python 3.12 and a BF16-capable NVIDIA GPU.
- These are minimum project requirements from upstream docs, not guarantees that every model/config fits or performs well.

Use a separate Linux/CUDA environment. Do not install TRELLIS packages into Blender's bundled Python or the Godot editor environment.

## 4. Asset interchange contract

Preferred handoff:
- GLB/glTF 2.0 for meshes, skeletons, animations and PBR materials.
- PNG/EXR texture maps alongside source .blend files.
- PLY/point cloud and Gaussian Splat formats remain intermediate reconstruction data; they are not treated as game-ready skeletal meshes.
- Every asset gets a manifest: source tool/version, license, reference provenance, scale, forward axis, pivot, texture resolution, triangle count, LODs, skeleton profile and validation status.

Suggested directories:
```
ArtPipeline/
  Blender/
    process_tencent_asset.py
    wcc_npc_rig.py
  Nerfstudio/
    README_RU.md
  TRELLIS/
    README_RU.md
  source/
  processed/
```

## 5. Acceptance checklist

- [ ] NPC has a clean deformation topology and reviewed skin weights.
- [ ] NPC has a compatible humanoid skeleton and test walk/run/turn animations.
- [ ] Face is fictional/procedural or appropriately licensed; no identity copying from footage.
- [ ] Clothing does not intersect body badly in key poses.
- [ ] Nerfstudio capture has no major reconstruction ghosts in the chosen region.
- [ ] Reconstructed scene is separated into reference backdrop and rebuilt collision-ready meshes.
- [ ] TRELLIS outputs pass manifoldness, UV, PBR and scale checks in Blender.
- [ ] Final GLB imports into Godot 4.8 and plays a test animation.
- [ ] LODs and collision proxies are validated independently.

## Current implementation boundary

This commit adds documentation and the Blender NPC rig helper. It does not clone upstream repositories, download checkpoints, train NeRF/TRELLIS models, generate NPC assets, or verify Godot import. These tasks require a Linux/NVIDIA CUDA machine, model weights, source captures and a real Blender/Godot runtime. External repositories remain separate projects to avoid copying large model code and weights into the game repo.
