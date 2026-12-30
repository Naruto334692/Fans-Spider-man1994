#!/usr/bin/env python3
"""Static source parity and Unreal-facing API checks for v2.6."""
from pathlib import Path
import re
ROOT=Path(__file__).resolve().parents[1]
PAIRS=(
(ROOT/"PrototypeModules/WorldSimulationPolicy/include/webcity/WorldSimulationPolicy.h",ROOT/"Source/WebCityChronicles/Private/webcity/WorldSimulationPolicy.h"),
(ROOT/"PrototypeModules/WorldSimulationPolicy/src/WorldSimulationPolicy.cpp",ROOT/"Source/WebCityChronicles/Private/webcity/WorldSimulationPolicy.cpp"),
(ROOT/"PrototypeModules/TerrainAlgorithms/include/webcity/TerrainAlgorithms.h",ROOT/"Source/WebCityChronicles/Private/webcity/TerrainAlgorithms.h"),
(ROOT/"PrototypeModules/TerrainAlgorithms/src/TerrainAlgorithms.cpp",ROOT/"Source/WebCityChronicles/Private/webcity/TerrainAlgorithms.cpp"),
)
for a,b in PAIRS:
    if not a.is_file() or not b.is_file() or a.read_bytes()!=b.read_bytes():
        raise SystemExit(f"FAIL: portable/Unreal source mismatch: {a.name}")
public=ROOT/"Source/WebCityChronicles/Public"
private=ROOT/"Source/WebCityChronicles/Private"
contracts={
"WorldSimulationQualitySubsystem.h":("WorldSimulationQualitySubsystem.generated.h","EvaluateWorldSimulation"),
"TerrainGenerationSubsystem.h":("TerrainGenerationSubsystem.generated.h","GeneratePoissonDiskSamples","ApplyHydraulicErosion","StepMaterialPointMethod2D"),
}
for name,tokens in contracts.items():
    data=(public/name).read_text(encoding="utf-8")
    includes=re.findall(r"^#include .+$",data,re.M)
    if not includes or tokens[0] not in includes[-1]: raise SystemExit(f"FAIL: generated header order: {name}")
    for token in tokens[1:]:
        if token not in data: raise SystemExit(f"FAIL: missing Blueprint API {token}")
wh=(public/"WorldSimulationQualitySubsystem.h").read_text(encoding="utf-8")
wc=(private/"WorldSimulationQualitySubsystem.cpp").read_text(encoding="utf-8")
features=("InteriorMapping","Cloth","Skin","Grass","Hair","Asphalt","Clouds","Leaves","Flowers","Scales","EnemyQuality",
"Aerodynamics","BallPhysics","ActionPhysics","EnvironmentPhysics","ScreenSpaceReflections","CubeShadowMaps","MaterialPointMethod",
"DepthOfField","HydraulicErosion","PoissonDiskSampling","GaitBlending","ShellFur","SoftParticles","BehaviorTree")
for feature in features:
    if feature not in wh or feature not in wc: raise SystemExit(f"FAIL: missing feature mapping: {feature}")
terrain=(private/"TerrainGenerationSubsystem.cpp").read_text(encoding="utf-8")
for token in ("PoissonDiskSampler","HydraulicErosion","MaterialPointMethod2D"):
    if token not in terrain: raise SystemExit(f"FAIL: missing bridge: {token}")
for module in ("WorldSimulationPolicy","TerrainAlgorithms"):
    cmake=(ROOT/"PrototypeModules"/module/"CMakeLists.txt").read_text(encoding="utf-8")
    for flag in ("-Wall -Wextra -Wpedantic -Werror","-fno-exceptions","/W4 /WX"):
        if flag not in cmake: raise SystemExit(f"FAIL: {module} missing {flag}")
paths=[p for pair in PAIRS for p in pair]+[public/n for n in contracts]+[
private/"WorldSimulationQualitySubsystem.cpp",private/"TerrainGenerationSubsystem.cpp"]
for path in paths:
    data=path.read_text(encoding="utf-8")
    if data.count("{")!=data.count("}"): raise SystemExit(f"FAIL: brace imbalance {path}")
print("PASS: core source mirror byte parity")
print("PASS: 25 feature profiles and Blueprint terrain APIs")
print("PASS: generated-header order, braces and strict CMake flags")
print("NOTE: static check does not replace UHT/UBT/PIE or rendering/physics runtime tests")
