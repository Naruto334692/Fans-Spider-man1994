class_name CityMapValidator
extends RefCounted
## Deterministic validation for authored city resources.

static func validate_map(map: CityMap) -> PackedStringArray:
    var issues := PackedStringArray()
    if map == null:
        issues.append("Map resource is null")
        return issues
    if map.map_id.strip_edges().is_empty():
        issues.append("map_id is empty")
    if map.district_size_m.x <= 0.0 or map.district_size_m.y <= 0.0:
        issues.append("district dimensions must be positive")

    var seen_ids := {}
    for index in range(map.objects.size()):
        var item := map.objects[index]
        if item == null:
            issues.append("objects[%d] is null" % index)
            continue
        if item.object_id.strip_edges().is_empty():
            issues.append("objects[%d] has empty object_id" % index)
        elif seen_ids.has(item.object_id):
            issues.append("duplicate object_id: %s" % item.object_id)
        else:
            seen_ids[item.object_id] = true
        if item.asset_path != "" and not ResourceLoader.exists(item.asset_path):
            issues.append("missing asset: %s" % item.asset_path)
    return issues
