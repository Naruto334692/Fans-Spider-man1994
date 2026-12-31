class_name CityBuildingMeshGenerator
extends RefCounted
## Creates a subdivided building shell for greybox/high-detail material tests.
## This is a procedural base mesh, not a replacement for artist-authored hero assets.

static func build_shell(data: CityBuildingData, subdivisions_per_floor: int = 4) -> ArrayMesh:
    if data == null or not data.validate_data().is_empty():
        return ArrayMesh.new()

    var width := data.footprint_m.x
    var depth := data.footprint_m.y
    var height := data.total_height_m()
    var across := clampi(subdivisions_per_floor, 1, 24)
    var vertical := clampi(data.floor_count * subdivisions_per_floor, 2, 128)
    var st := SurfaceTool.new()
    st.begin(Mesh.PRIMITIVE_TRIANGLES)

    # Split each wall into cells for denser material detail and later facade modules.
    _append_grid_face(st, Vector3(-width * 0.5, 0.0, -depth * 0.5),
        Vector3(width, 0.0, 0.0), Vector3(0.0, height, 0.0), across, vertical, true)
    _append_grid_face(st, Vector3(width * 0.5, 0.0, depth * 0.5),
        Vector3(-width, 0.0, 0.0), Vector3(0.0, height, 0.0), across, vertical, true)
    _append_grid_face(st, Vector3(width * 0.5, 0.0, -depth * 0.5),
        Vector3(0.0, 0.0, depth), Vector3(0.0, height, 0.0), across, vertical, true)
    _append_grid_face(st, Vector3(-width * 0.5, 0.0, depth * 0.5),
        Vector3(0.0, 0.0, -depth), Vector3(0.0, height, 0.0), across, vertical, true)

    if data.create_roof:
        _append_grid_face(st, Vector3(-width * 0.5, height, -depth * 0.5),
            Vector3(width, 0.0, 0.0), Vector3(0.0, 0.0, depth), across, across, true)

    st.generate_normals()
    return st.commit()

static func _append_grid_face(
    st: SurfaceTool,
    origin: Vector3,
    axis_u: Vector3,
    axis_v: Vector3,
    segments_u: int,
    segments_v: int,
    flip_winding: bool
) -> void:
    for y in range(segments_v):
        var v0 := float(y) / float(segments_v)
        var v1 := float(y + 1) / float(segments_v)
        for x in range(segments_u):
            var u0 := float(x) / float(segments_u)
            var u1 := float(x + 1) / float(segments_u)
            var p00 := origin + axis_u * u0 + axis_v * v0
            var p10 := origin + axis_u * u1 + axis_v * v0
            var p01 := origin + axis_u * u0 + axis_v * v1
            var p11 := origin + axis_u * u1 + axis_v * v1
            if flip_winding:
                _add_vertex(st, p00, Vector2(u0, v0))
                _add_vertex(st, p01, Vector2(u0, v1))
                _add_vertex(st, p10, Vector2(u1, v0))
                _add_vertex(st, p10, Vector2(u1, v0))
                _add_vertex(st, p01, Vector2(u0, v1))
                _add_vertex(st, p11, Vector2(u1, v1))
            else:
                _add_vertex(st, p00, Vector2(u0, v0))
                _add_vertex(st, p10, Vector2(u1, v0))
                _add_vertex(st, p01, Vector2(u0, v1))
                _add_vertex(st, p10, Vector2(u1, v0))
                _add_vertex(st, p11, Vector2(u1, v1))
                _add_vertex(st, p01, Vector2(u0, v1))

static func _add_vertex(st: SurfaceTool, position: Vector3, uv: Vector2) -> void:
    st.set_uv(uv)
    st.add_vertex(position)
