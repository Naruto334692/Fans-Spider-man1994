@tool
class_name CityMapBuilder
extends Node3D


func build_from_document(data: Dictionary) -> void:
	_build_roads(data.get("roads", []))
	_build_sidewalks(data.get("roads", []))
	_build_buildings(data.get("buildings", []))
	_build_trees(data.get("foliage", []))
	_build_props(data.get("props", []))
	_build_lights(data.get("lighting", {}).get("sources", []))


func _map_position(point: Array, elevation: float = 0.0) -> Vector3:
	return Vector3(float(point[0]), elevation, -float(point[1]))


func _build_roads(roads: Array) -> void:
	for road in roads:
		var points: Array = road.get("polyline", [])
		for index in range(points.size() - 1):
			var start: Vector3 = _map_position(points[index], 0.02)
			var finish: Vector3 = _map_position(points[index + 1], 0.02)
			var delta := finish - start
			var segment_length := Vector2(delta.x, delta.z).length()
			if segment_length <= 0.01:
				continue

			var mesh_instance := MeshInstance3D.new()
			mesh_instance.name = "Road_%s_%d" % [road.get("id", "unnamed"), index]
			var mesh := BoxMesh.new()
			mesh.size = Vector3(segment_length, 0.12, float(road.get("widthMeters", 8.0)))
			mesh_instance.mesh = mesh
			mesh_instance.position = (start + finish) * 0.5
			mesh_instance.rotation.y = -atan2(delta.z, delta.x)
			mesh_instance.material_override = _make_material(Color(0.12, 0.14, 0.16), 0.92)
			add_child(mesh_instance)


func _build_sidewalks(roads: Array) -> void:
	for road in roads:
		var points: Array = road.get("polyline", [])
		var sidewalk_width := float(road.get("sidewalkWidthMeters", 0.0))
		if sidewalk_width <= 0.0:
			continue
		for index in range(points.size() - 1):
			var start: Vector3 = _map_position(points[index], 0.09)
			var finish: Vector3 = _map_position(points[index + 1], 0.09)
			var delta := finish - start
			var segment_length := Vector2(delta.x, delta.z).length()
			if segment_length <= 0.01:
				continue

			var lateral := Vector3(-delta.z, 0.0, delta.x).normalized()
			for side in [-1.0, 1.0]:
				var sidewalk := MeshInstance3D.new()
				sidewalk.name = "Sidewalk_%s_%d_%s" % [road.get("id", "unnamed"), index, str(side)]
				var mesh := BoxMesh.new()
				mesh.size = Vector3(segment_length, 0.16, sidewalk_width)
				sidewalk.mesh = mesh
				var offset := lateral * (float(road.get("widthMeters", 8.0)) * 0.5 + sidewalk_width * 0.5) * side
				sidewalk.position = (start + finish) * 0.5 + offset
				sidewalk.rotation.y = -atan2(delta.z, delta.x)
				sidewalk.material_override = _make_material(Color(0.34, 0.36, 0.38), 0.88)
				add_child(sidewalk)


func _build_buildings(buildings: Array) -> void:
	for building in buildings:
		var footprint: Array = building.get("footprint", [])
		if footprint.size() < 3:
			continue

		var min_x := INF
		var max_x := -INF
		var min_north := INF
		var max_north := -INF
		for point in footprint:
			min_x = minf(min_x, float(point[0]))
			max_x = maxf(max_x, float(point[0]))
			min_north = minf(min_north, float(point[1]))
			max_north = maxf(max_north, float(point[1]))

		var floors := int(building.get("floors", 2))
		var building_height := float(floors) * 3.0
		var width := maxf(max_x - min_x, 1.0)
		var depth := maxf(max_north - min_north, 1.0)
		var mesh_instance := MeshInstance3D.new()
		mesh_instance.name = "Building_%s" % building.get("id", "unnamed")
		var mesh := BoxMesh.new()
		mesh.size = Vector3(width, building_height, depth)
		mesh_instance.mesh = mesh
		mesh_instance.position = Vector3((min_x + max_x) * 0.5, building_height * 0.5, -(min_north + max_north) * 0.5)
		mesh_instance.material_override = _facade_material(str(building.get("facadeMaterial", "default")))
		add_child(mesh_instance)


func _build_trees(trees: Array) -> void:
	for tree in trees:
		var position_data: Array = tree.get("position", [0.0, 0.0, 0.0])
		var tree_root := Node3D.new()
		tree_root.name = "Tree_%s" % tree.get("id", "unnamed")
		tree_root.position = Vector3(float(position_data[0]), float(position_data[2]), -float(position_data[1]))
		add_child(tree_root)

		var trunk := MeshInstance3D.new()
		var trunk_mesh := CylinderMesh.new()
		trunk_mesh.top_radius = 0.18
		trunk_mesh.bottom_radius = 0.28
		trunk_mesh.height = 3.0
		trunk.mesh = trunk_mesh
		trunk.position.y = 1.5
		trunk.material_override = _make_material(Color(0.23, 0.15, 0.09), 0.9)
		tree_root.add_child(trunk)

		var crown := MeshInstance3D.new()
		var crown_mesh := SphereMesh.new()
		crown_mesh.radius = 1.7
		crown_mesh.height = 3.4
		crown.mesh = crown_mesh
		crown.position.y = 3.9
		crown.material_override = _make_material(Color(0.12, 0.23, 0.16), 0.88)
		tree_root.add_child(crown)


func _build_props(props: Array) -> void:
	for prop in props:
		var coords: Array = prop.get("position", [0.0, 0.0, 0.0])
		var marker := MeshInstance3D.new()
		marker.name = "Prop_%s" % prop.get("id", "unnamed")
		var mesh := BoxMesh.new()
		mesh.size = Vector3(0.35, 2.2, 0.35)
		marker.mesh = mesh
		marker.position = Vector3(float(coords[0]), 1.1 + float(coords[2]), -float(coords[1]))
		marker.material_override = _make_material(Color(0.28, 0.31, 0.34), 0.7)
		add_child(marker)


func _build_lights(sources: Array) -> void:
	for source in sources:
		var coords: Array = source.get("position", [0.0, 0.0, 0.0])
		var light := OmniLight3D.new()
		light.name = "PointLight_%s" % source.get("id", "unnamed")
		light.position = Vector3(float(coords[0]), float(coords[2]), -float(coords[1]))
		light.light_energy = float(source.get("intensity", 1.0))
		light.omni_range = 10.0
		light.shadow_enabled = false
		add_child(light)


func _facade_material(material_key: String) -> StandardMaterial3D:
	var hue := float(abs(material_key.hash()) % 1000) / 1000.0
	return _make_material(Color.from_hsv(hue, 0.16, 0.72), 0.82)


func _make_material(color: Color, roughness: float) -> StandardMaterial3D:
	var material := StandardMaterial3D.new()
	material.albedo_color = color
	material.roughness = roughness
	return material
