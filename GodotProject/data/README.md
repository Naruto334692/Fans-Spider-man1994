# City map documents

The starter importer reads UTF-8 JSON files with schema version `1.0`.

## Coordinate convention

- All distances are meters; one Godot world unit equals one meter.
- The city plan is XZ and Y is vertical.
- Document points are stored as `[east, north]`; the importer maps north to negative Godot Z.
- Tree and prop positions are `[east, north, elevation]`.

## Main sections

- `map`: stable ID, display name and map dimensions.
- `environment`: time of day and weather parameters.
- `roads`: road width, sidewalk width and polyline control points.
- `buildings`: stable ID, supported floor count (2, 3, 5 or 11), footprint and facade material key.
- `foliage`: tree placements and the reference LOD triangle targets (10,001 / 1,914 / 452).
- `props`: lamps, poles, signs, bus stops and other street furniture.
- `lighting`: test budget of 12 local lights and light placement/intensity data.
- `rendering`: intended facade batching, reflection and post-processing feature flags. These are configuration targets, not proof that each effect is implemented.
- `physics`: 135 × 135 m simulation area and requested physics feature flags.
- `metrics`: building count, street count and road length in kilometers.

## Editing workflow

1. Duplicate `CityMap_135x135_v1.json` and assign new stable IDs.
2. Keep road polylines at two or more points and building footprints at three or more points.
3. Open a 3D scene with a `Node3D` root in the Godot editor.
4. Use the **Web City Chronicles** dock to import the JSON document.
5. The generated primitive blockout is added as a child node and can be reverted with Undo.

The current blockout generator uses axis-aligned bounding boxes for building footprints. It does not yet create arbitrary polygonal building meshes, road intersections, elevation-aware road profiles, authored facade modules or production LOD assets.
