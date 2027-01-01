# Nerfstudio for WEB CITY CHRONICLES

Upstream: https://github.com/nerfstudio-project/nerfstudio  
License: Apache-2.0

Nerfstudio is assigned to city capture reconstruction, camera matching and high-quality scene reference. It is not the NPC character rigging tool.

## Environment

Use a separate Linux environment with a compatible NVIDIA CUDA stack. Follow the upstream installation instructions for the chosen Nerfstudio release; do not assume the same CUDA/PyTorch versions as TRELLIS.

## Example workflow

```bash
# Video capture processing; see upstream CLI help for other capture sources.
ns-process-data video --data ./capture/city_block.mp4 --output-dir ./datasets/city_block

# Gaussian Splatting scene reconstruction.
ns-train splatfacto --data ./datasets/city_block

# Alternative neural radiance field reconstruction.
ns-train nerfacto --data ./datasets/city_block

# Inspect available exporters for the selected method before exporting.
ns-export --help
```

The exact export command depends on the trained method and desired representation. Gaussian splats are not equivalent to polygon meshes; convert/rebuild only through a supported export or reviewed reconstruction workflow.

## Game integration

- Use reconstruction as a visual reference, background plate or controlled cinematic scene where appropriate.
- Rebuild roads, sidewalks, building shells, doors, windows and collision surfaces as regular mesh geometry.
- Export cleaned geometry from Blender as GLB for Godot.
- Keep capture metadata, camera poses and source rights with the dataset.

## Quality risks

Dynamic objects, foliage motion, reflective glass, low-texture surfaces and poor camera overlap can cause floaters or reconstruction holes. Do not turn a raw reconstruction into a player collision mesh without cleanup.
