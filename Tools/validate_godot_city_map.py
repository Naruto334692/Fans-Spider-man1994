#!/usr/bin/env python3
"""Dependency-free validator for the Godot city-map starter document."""

from __future__ import annotations

import json
import sys
from pathlib import Path
from typing import Any

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_MAP = ROOT / "GodotProject" / "data" / "CityMap_135x135_v1.json"
ALLOWED_FLOORS = {2, 3, 5, 11}
TREE_LODS = {"near": 10001, "middle": 1914, "far": 452}


def validate(data: dict[str, Any]) -> list[str]:
    errors: list[str] = []
    if data.get("schemaVersion") != "1.0":
        errors.append("schemaVersion must be 1.0")

    map_data = data.get("map", {})
    if map_data.get("sizeMeters") != [135, 135]:
        errors.append("sample map size must be exactly 135 x 135 meters")

    coordinates = data.get("coordinateSystem", {})
    if (
        coordinates.get("units") != "meters"
        or coordinates.get("upAxis") != "Y"
        or coordinates.get("plane") != "XZ"
    ):
        errors.append("coordinates must be meters, Y-up, city plan on XZ")

    ids: set[str] = set()
    for key in ("roads", "buildings", "foliage", "props"):
        entries = data.get(key, [])
        if not isinstance(entries, list):
            errors.append(f"{key} must be an array")
            continue
        for item in entries:
            if not isinstance(item, dict):
                errors.append(f"{key} entries must be objects")
                continue
            item_id = str(item.get("id", ""))
            if not item_id:
                errors.append(f"{key} contains an item without an id")
            elif item_id in ids:
                errors.append(f"duplicate object id: {item_id}")
            ids.add(item_id)

    for road in data.get("roads", []):
        if len(road.get("polyline", [])) < 2:
            errors.append(f"road {road.get('id')} needs at least two points")
        if float(road.get("widthMeters", 0)) <= 0:
            errors.append(f"road {road.get('id')} has non-positive width")

    seen_floors = {building.get("floors") for building in data.get("buildings", [])}
    if not ALLOWED_FLOORS.issubset(seen_floors):
        errors.append("sample must include 2-, 3-, 5- and 11-floor building variants")
    for building in data.get("buildings", []):
        if building.get("floors") not in ALLOWED_FLOORS:
            errors.append(f"building {building.get('id')} has unsupported floor count")
        if len(building.get("footprint", [])) < 3:
            errors.append(f"building {building.get('id')} has invalid footprint")

    for tree in data.get("foliage", []):
        if tree.get("lodTriangles") != TREE_LODS:
            errors.append(f"tree {tree.get('id')} does not match required LOD triangle targets")

    lighting = data.get("lighting", {})
    sources = lighting.get("sources", [])
    if lighting.get("testSourceBudget") != 12 or len(sources) != 12:
        errors.append("the reference scene must define exactly 12 local light sources")

    if data.get("physics", {}).get("simulationZoneMeters") != [135, 135]:
        errors.append("physics simulation zone must be 135 x 135 meters")

    metrics = data.get("metrics", {})
    if metrics.get("buildingCount") != len(data.get("buildings", [])):
        errors.append("buildingCount metric does not match the buildings array")
    if metrics.get("streetCount") != len({r.get("streetId") for r in data.get("roads", [])}):
        errors.append("streetCount metric does not match unique road streetId values")
    actual_road_length_km = 0.0
    for road in data.get("roads", []):
        points = road.get("polyline", [])
        for start, finish in zip(points, points[1:]):
            dx = float(finish[0]) - float(start[0])
            dn = float(finish[1]) - float(start[1])
            actual_road_length_km += (dx * dx + dn * dn) ** 0.5 / 1000.0
    if abs(float(metrics.get("roadLengthKm", -1.0)) - actual_road_length_km) > 0.001:
        errors.append("roadLengthKm metric does not match the road polylines")
    return errors


def main() -> int:
    path = Path(sys.argv[1]) if len(sys.argv) > 1 else DEFAULT_MAP
    try:
        data = json.loads(path.read_text(encoding="utf-8"))
    except (OSError, json.JSONDecodeError) as exc:
        print(f"ERROR: cannot read {path}: {exc}", file=sys.stderr)
        return 2
    if not isinstance(data, dict):
        print("ERROR: root JSON value must be an object", file=sys.stderr)
        return 2

    errors = validate(data)
    if errors:
        for error in errors:
            print(f"FAIL: {error}", file=sys.stderr)
        return 1
    print(f"PASS: {path} satisfies the v1.0 Godot city-map contract")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
