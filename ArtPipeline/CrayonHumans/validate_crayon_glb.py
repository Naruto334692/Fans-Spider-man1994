#!/usr/bin/env python3
"""Read-only structural checks for Crayon Humans GLB exports. Python stdlib only."""
from __future__ import annotations

import argparse
import json
import re
import struct
import sys
from dataclasses import asdict, dataclass, field
from pathlib import Path
from typing import Any

JSON_CHUNK = 0x4E4F534A
BIN_CHUNK = 0x004E4942
LOD_RE = re.compile(r"(?:^|[_ .-])lod[_ .-]?([0-3])(?:$|[_ .-])", re.I)


@dataclass
class Report:
    path: str
    bytes: int = 0
    meshes: int = 0
    primitives: int = 0
    triangles_approx: int = 0
    skins: int = 0
    skinned_mesh_nodes: int = 0
    animations: int = 0
    morph_targets: int = 0
    lod: int | None = None
    errors: list[str] = field(default_factory=list)

    @property
    def ok(self) -> bool:
        return not self.errors


def index_ref(value: Any, items: list[Any], label: str, errors: list[str]) -> Any | None:
    if isinstance(value, bool) or not isinstance(value, int) or not 0 <= value < len(items):
        errors.append(f"{label}: invalid index {value!r} (array length {len(items)})")
        return None
    return items[value]


def read_glb(path: Path) -> tuple[dict[str, Any] | None, bytes | None, list[str]]:
    try:
        raw = path.read_bytes()
    except OSError as exc:
        return None, None, [f"cannot read file: {exc}"]
    if len(raw) < 20:
        return None, None, ["file is too small to be a GLB v2 file"]

    magic, version, declared_size = struct.unpack_from("<4sII", raw, 0)
    errors: list[str] = []
    if magic != b"glTF":
        errors.append("invalid GLB magic; expected glTF")
    if version != 2:
        errors.append(f"GLB container version is {version}; expected 2")
    if declared_size != len(raw):
        errors.append(f"header length {declared_size} does not match file length {len(raw)}")
    if errors:
        return None, None, errors

    chunks: list[tuple[int, bytes]] = []
    offset = 12
    while offset < len(raw):
        if offset + 8 > len(raw):
            errors.append("truncated GLB chunk header")
            break
        size, kind = struct.unpack_from("<II", raw, offset)
        offset += 8
        end = offset + size
        if size % 4:
            errors.append(f"chunk size {size} is not 4-byte aligned")
        if end > len(raw):
            errors.append("GLB chunk extends beyond end of file")
            break
        chunks.append((kind, raw[offset:end]))
        offset = end

    if not chunks or chunks[0][0] != JSON_CHUNK:
        return None, None, errors + ["first GLB chunk must be JSON"]
    try:
        doc = json.loads(chunks[0][1].rstrip(b" \t\r\n\x00").decode("utf-8"))
    except (UnicodeDecodeError, json.JSONDecodeError) as exc:
        return None, None, errors + [f"invalid glTF JSON: {exc}"]
    if not isinstance(doc, dict):
        return None, None, errors + ["glTF JSON root must be an object"]

    bins = [payload for kind, payload in chunks if kind == BIN_CHUNK]
    if len(bins) > 1:
        errors.append("GLB contains multiple BIN chunks")
    return doc, bins[0] if bins else None, errors


def validate_file(path: Path, require_skin: bool, require_animations: bool,
                  require_face_shapes: bool) -> Report:
    report = Report(path=str(path), bytes=path.stat().st_size if path.exists() else 0)
    match = LOD_RE.search(path.stem)
    report.lod = int(match.group(1)) if match else None
    doc, binary, parse_errors = read_glb(path)
    report.errors.extend(parse_errors)
    if doc is None:
        return report

    asset = doc.get("asset")
    if not isinstance(asset, dict) or asset.get("version") != "2.0":
        report.errors.append("glTF asset.version must be 2.0")

    buffers = doc.get("buffers", [])
    if not isinstance(buffers, list):
        report.errors.append("buffers must be an array")
        buffers = []
    if binary is not None and not buffers:
        report.errors.append("BIN chunk exists but buffers is empty")
    for i, buf in enumerate(buffers):
        if not isinstance(buf, dict) or not isinstance(buf.get("byteLength"), int) or buf["byteLength"] < 0:
            report.errors.append(f"buffers[{i}] must have a non-negative byteLength")
        elif "uri" not in buf:
            if binary is None:
                report.errors.append(f"buffers[{i}] has no URI and no BIN chunk exists")
            elif i == 0 and buf["byteLength"] > len(binary):
                report.errors.append(f"buffers[0] needs {buf['byteLength']} bytes; BIN has {len(binary)}")

    views = doc.get("bufferViews", [])
    if not isinstance(views, list):
        report.errors.append("bufferViews must be an array")
        views = []
    for i, view in enumerate(views):
        if not isinstance(view, dict):
            report.errors.append(f"bufferViews[{i}] must be an object")
            continue
        buf = index_ref(view.get("buffer"), buffers, f"bufferViews[{i}].buffer", report.errors)
        start, length = view.get("byteOffset", 0), view.get("byteLength")
        if isinstance(start, bool) or not isinstance(start, int) or start < 0:
            report.errors.append(f"bufferViews[{i}].byteOffset must be non-negative")
        if isinstance(length, bool) or not isinstance(length, int) or length < 0:
            report.errors.append(f"bufferViews[{i}].byteLength must be non-negative")
        elif isinstance(buf, dict) and isinstance(start, int) and start >= 0:
            if start + length > buf.get("byteLength", -1):
                report.errors.append(f"bufferViews[{i}] exceeds its buffer")

    accessors = doc.get("accessors", [])
    if not isinstance(accessors, list):
        report.errors.append("accessors must be an array")
        accessors = []
    for i, accessor in enumerate(accessors):
        if not isinstance(accessor, dict):
            report.errors.append(f"accessors[{i}] must be an object")
            continue
        if "bufferView" in accessor:
            index_ref(accessor["bufferView"], views, f"accessors[{i}].bufferView", report.errors)
        count = accessor.get("count")
        if isinstance(count, bool) or not isinstance(count, int) or count < 0:
            report.errors.append(f"accessors[{i}].count must be a non-negative integer")

    meshes = doc.get("meshes", [])
    if not isinstance(meshes, list):
        report.errors.append("meshes must be an array")
        meshes = []
    report.meshes = len(meshes)
    for mi, mesh in enumerate(meshes):
        primitives = mesh.get("primitives") if isinstance(mesh, dict) else None
        if not isinstance(primitives, list) or not primitives:
            report.errors.append(f"meshes[{mi}] has no primitives")
            continue
        extras = mesh.get("extras", {})
        named_targets = extras.get("targetNames", []) if isinstance(extras, dict) else []
        for pi, primitive in enumerate(primitives):
            report.primitives += 1
            if not isinstance(primitive, dict):
                report.errors.append(f"meshes[{mi}].primitives[{pi}] must be an object")
                continue
            attrs = primitive.get("attributes", {})
            if not isinstance(attrs, dict) or "POSITION" not in attrs:
                report.errors.append(f"meshes[{mi}].primitives[{pi}] has no POSITION attribute")
                continue
            pos = index_ref(attrs["POSITION"], accessors, f"meshes[{mi}].POSITION", report.errors)
            vertex_count = pos.get("count", 0) if isinstance(pos, dict) else 0
            index_count = vertex_count
            if "indices" in primitive:
                idx = index_ref(primitive["indices"], accessors, f"meshes[{mi}].indices", report.errors)
                if isinstance(idx, dict):
                    index_count = idx.get("count", 0)
            mode = primitive.get("mode", 4)
            if mode == 4:
                report.triangles_approx += index_count // 3
            elif mode in (5, 6):
                report.triangles_approx += max(0, index_count - 2)
            elif mode not in (0, 1, 2, 3):
                report.errors.append(f"meshes[{mi}].primitives[{pi}] has invalid mode {mode!r}")
            targets = primitive.get("targets", [])
            if not isinstance(targets, list):
                report.errors.append(f"meshes[{mi}].primitives[{pi}].targets must be an array")
            else:
                report.morph_targets = max(report.morph_targets, len(targets),
                                           len(named_targets) if isinstance(named_targets, list) else 0)

    nodes = doc.get("nodes", [])
    if not isinstance(nodes, list):
        report.errors.append("nodes must be an array")
        nodes = []
    for ni, node in enumerate(nodes):
        if not isinstance(node, dict):
            report.errors.append(f"nodes[{ni}] must be an object")
            continue
        if "mesh" in node:
            index_ref(node["mesh"], meshes, f"nodes[{ni}].mesh", report.errors)
        if "skin" in node:
            index_ref(node["skin"], doc.get("skins", []) if isinstance(doc.get("skins", []), list) else [],
                      f"nodes[{ni}].skin", report.errors)
            if "mesh" in node:
                report.skinned_mesh_nodes += 1
        children = node.get("children", [])
        if not isinstance(children, list):
            report.errors.append(f"nodes[{ni}].children must be an array")
        else:
            for child in children:
                index_ref(child, nodes, f"nodes[{ni}].children", report.errors)

    skins = doc.get("skins", [])
    if not isinstance(skins, list):
        report.errors.append("skins must be an array")
        skins = []
    report.skins = len(skins)
    for si, skin in enumerate(skins):
        joints = skin.get("joints") if isinstance(skin, dict) else None
        if not isinstance(joints, list) or not joints:
            report.errors.append(f"skins[{si}] must contain joints")
        else:
            for joint in joints:
                index_ref(joint, nodes, f"skins[{si}].joints", report.errors)
        if isinstance(skin, dict) and "skeleton" in skin:
            index_ref(skin["skeleton"], nodes, f"skins[{si}].skeleton", report.errors)

    animations = doc.get("animations", [])
    if not isinstance(animations, list):
        report.errors.append("animations must be an array")
        animations = []
    report.animations = len(animations)
    for ai, animation in enumerate(animations):
        if not isinstance(animation, dict):
            report.errors.append(f"animations[{ai}] must be an object")
            continue
        samplers, channels = animation.get("samplers", []), animation.get("channels", [])
        if not isinstance(samplers, list) or not isinstance(channels, list):
            report.errors.append(f"animations[{ai}] samplers/channels must be arrays")
            continue
        for si, sampler in enumerate(samplers):
            if isinstance(sampler, dict):
                index_ref(sampler.get("input"), accessors, f"animations[{ai}].samplers[{si}].input", report.errors)
                index_ref(sampler.get("output"), accessors, f"animations[{ai}].samplers[{si}].output", report.errors)
            else:
                report.errors.append(f"animations[{ai}].samplers[{si}] must be an object")
        for ci, channel in enumerate(channels):
            if not isinstance(channel, dict):
                report.errors.append(f"animations[{ai}].channels[{ci}] must be an object")
                continue
            index_ref(channel.get("sampler"), samplers, f"animations[{ai}].channels[{ci}].sampler", report.errors)
            target = channel.get("target", {})
            if isinstance(target, dict) and "node" in target:
                index_ref(target["node"], nodes, f"animations[{ai}].channels[{ci}].target.node", report.errors)

    if not meshes:
        report.errors.append("no character geometry (meshes) found")
    if require_skin and (not skins or report.skinned_mesh_nodes == 0):
        report.errors.append("no skinned mesh node found; export the character with its skeleton")
    if require_animations and not animations:
        report.errors.append("no animations found; include an animation pack in export")
    if require_face_shapes and report.morph_targets < 52:
        report.errors.append(f"expected 52 face morph targets; found at most {report.morph_targets}")
    return report


def collect_files(inputs: list[Path]) -> list[Path]:
    result: list[Path] = []
    for item in inputs:
        if item.is_file() and item.suffix.lower() == ".glb":
            result.append(item)
        elif item.is_dir():
            result.extend(sorted(p for p in item.rglob("*") if p.is_file() and p.suffix.lower() == ".glb"))
        else:
            print(f"ERROR: not a GLB file or directory: {item}", file=sys.stderr)
    return list(dict.fromkeys(result))


def check_lods(reports: list[Report], required: bool) -> list[str]:
    by_lod: dict[int, Report] = {}
    errors: list[str] = []
    for report in reports:
        if report.ok and report.lod is not None:
            if report.lod in by_lod:
                errors.append(f"multiple files identified as LOD{report.lod}")
            by_lod[report.lod] = report
    if required:
        missing = [n for n in range(4) if n not in by_lod]
        if missing:
            errors.append("missing LOD" + ", LOD".join(map(str, missing)) + "; use filenames containing LOD0..LOD3")
    ordered = [by_lod[n] for n in range(4) if n in by_lod]
    for near, far in zip(ordered, ordered[1:]):
        if far.triangles_approx > near.triangles_approx:
            errors.append(f"LOD{far.lod} has more triangles ({far.triangles_approx}) than LOD{near.lod} ({near.triangles_approx})")
    return errors


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description="Read-only Crayon Humans GLB preflight.")
    parser.add_argument("paths", nargs="+", type=Path, help="GLB file(s) or an extracted export folder")
    parser.add_argument("--require-skin", action="store_true", help="require a skinned character mesh")
    parser.add_argument("--require-animations", action="store_true", help="require embedded animations")
    parser.add_argument("--require-face-shapes", action="store_true", help="require 52 morph targets")
    parser.add_argument("--require-lods", action="store_true", help="require LOD0, LOD1, LOD2 and LOD3 files")
    parser.add_argument("--json", action="store_true", help="print JSON instead of a text report")
    args = parser.parse_args(argv)
    files = collect_files(args.paths)
    if not files:
        print("ERROR: no .glb files found", file=sys.stderr)
        return 2
    reports = [validate_file(p, args.require_skin, args.require_animations, args.require_face_shapes) for p in files]
    set_errors = check_lods(reports, args.require_lods)
    if args.json:
        print(json.dumps({"files": [asdict(r) | {"ok": r.ok} for r in reports],
                          "set_errors": set_errors}, indent=2, ensure_ascii=False))
    else:
        for r in reports:
            print(f"[{'PASS' if r.ok else 'FAIL'}] {r.path} | LOD={r.lod} | "
                  f"meshes={r.meshes} primitives={r.primitives} triangles≈{r.triangles_approx} "
                  f"skins={r.skins} skinned_nodes={r.skinned_mesh_nodes} "
                  f"animations={r.animations} morph_targets={r.morph_targets}")
            for error in r.errors:
                print(f"  ERROR: {error}")
        for error in set_errors:
            print(f"ERROR: {error}")
    return 1 if any(not r.ok for r in reports) or set_errors else 0


if __name__ == "__main__":
    raise SystemExit(main())
