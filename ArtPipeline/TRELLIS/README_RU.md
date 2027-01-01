# Microsoft TRELLIS family for WEB CITY CHRONICLES

Upstream repositories:
- TRELLIS: https://github.com/microsoft/TRELLIS
- TRELLIS.2: https://github.com/microsoft/TRELLIS.2
- TRELLIS.3: https://github.com/microsoft/TRELLIS.3

## Role in this project

Use TRELLIS-family models to generate static asset source geometry: street props, building details, furniture, vehicles and selected NPC source meshes. Final game assets pass through Blender for topology, UV, PBR, rigging (for NPCs), LOD and GLB export.

## Which version

- Classic TRELLIS: text/image input and multiple 3D output representations.
- TRELLIS.2: preferred experimental PBR asset path where its available weights and dependency stack are compatible.
- TRELLIS.3: experimental geometry refinement path. Its current repository states that pretrained model weights are subject to approval, so it is not a mandatory pipeline dependency yet.

## Hardware and installation separation

The classic TRELLIS README documents Linux, NVIDIA GPU with at least 16 GB VRAM, CUDA, and Python 3.8+ (exact tested stack is upstream-defined). TRELLIS.3 documents Linux, Python 3.12, BF16-capable NVIDIA GPU and CUDA-enabled PyTorch. TRELLIS.2 has its own separate dependency and GPU requirements.

Maintain isolated conda/venv environments per upstream project. Pin CUDA, PyTorch, submodule and model-checkpoint versions only after validating the actual target machine. Never store multi-gigabyte weights in the game repository.

## Output validation

- Prefer mesh + PBR maps for game-ready static objects.
- If the model emits Gaussian/radiance-field output, treat it as a view-synthesis intermediate rather than a skeletal/collision mesh.
- Inspect topology, non-manifold edges, UVs, texel density, material channels and scale in Blender.
- For NPCs, add retopology and a dedicated skeleton/skin-weight review; a generated static mesh is not a rigged character.
- Export GLB and verify in Godot 4.8.

## Current limitation

The repository contains integration instructions only. No upstream source repositories or pretrained weights have been downloaded into this game repository, and no TRELLIS generation job has run.
