#!/usr/bin/env python3
"""Static source parity and Blueprint-adapter validation for v2.5."""
from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[1]
MODULE = ROOT / "PrototypeModules/WorldSimulationPolicy"
PRIVATE = ROOT / "Source/WebCityChronicles/Private"
PUBLIC = ROOT / "Source/WebCityChronicles/Public"
pairs = (
    (MODULE / "include/webcity/WorldSimulationPolicy.h", PRIVATE / "webcity/WorldSimulationPolicy.h"),
    (MODULE / "src/WorldSimulationPolicy.cpp", PRIVATE / "webcity/WorldSimulationPolicy.cpp"),
)
for portable, unreal in pairs:
    if not portable.is_file() or not unreal.is_file():
        raise SystemExit(f"FAIL: missing source pair {portable} / {unreal}")
    if portable.read_bytes() != unreal.read_bytes():
        raise SystemExit(f"FAIL: portable/Unreal source mismatch: {portable.name}")
header = PUBLIC / "WorldSimulationQualitySubsystem.h"
source = PRIVATE / "WorldSimulationQualitySubsystem.cpp"
for path in (header, source):
    if not path.is_file():
        raise SystemExit(f"FAIL: missing Blueprint adapter source: {path}")
h, cpp = header.read_text(encoding="utf-8"), source.read_text(encoding="utf-8")
includes = re.findall(r"^#include .+$", h, re.M)
if not includes or includes[-1] != '#include "WorldSimulationQualitySubsystem.generated.h"':
    raise SystemExit("FAIL: generated header must be the final include")
for symbol in ("EvaluateWorldSimulation", "Initialize", "Deinitialize"):
    if symbol not in h or symbol not in cpp:
        raise SystemExit(f"FAIL: missing subsystem implementation: {symbol}")
for feature in ("InteriorMapping","Cloth","Skin","Grass","Hair","Asphalt","Clouds","Leaves",
                "Flowers","Scales","EnemyQuality","Aerodynamics","BallPhysics","ActionPhysics",
                "EnvironmentPhysics","ScreenSpaceReflections"):
    if feature not in h or feature not in cpp:
        raise SystemExit(f"FAIL: missing feature mapping: {feature}")
if "WorldSimulationPolicy" not in cpp or "max_cost_units" not in cpp:
    raise SystemExit("FAIL: adapter does not invoke portable policy/budget")
cmake = (MODULE / "CMakeLists.txt").read_text(encoding="utf-8")
for token in ("WorldSimulationPolicyTests","-Wall -Wextra -Wpedantic -Werror","/W4 /WX"):
    if token not in cmake:
        raise SystemExit(f"FAIL: CMake missing build/test configuration: {token}")
for path in (header,source,PRIVATE/"webcity/WorldSimulationPolicy.h",PRIVATE/"webcity/WorldSimulationPolicy.cpp"):
    data = path.read_text(encoding="utf-8")
    if data.count("{") != data.count("}"):
        raise SystemExit(f"FAIL: brace imbalance in {path.relative_to(ROOT)}")
print("PASS: portable policy mirrors Unreal source byte-for-byte")
print("PASS: Blueprint subsystem API and all 16 feature mappings")
print("PASS: generated-header order and C++ delimiters")
print("PASS: CMake test target, GCC/Clang and MSVC warning flags")
print("NOTE: static checks do not replace UHT/UBT/PIE or Unreal Automation")
