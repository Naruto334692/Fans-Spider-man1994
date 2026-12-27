#!/usr/bin/env python3
"""Static checks for v1.10 city-agent policy and Unreal Blueprint adapter."""
from pathlib import Path
import re

ROOT = Path(__file__).resolve().parent.parent
MODULE = ROOT / "PrototypeModules/CityActivityPolicy"
PRIVATE = ROOT / "Source/WebCityChronicles/Private"
PUBLIC = ROOT / "Source/WebCityChronicles/Public"

pairs = [
    (MODULE / "include/webcity/CityAgentPolicy.h", PRIVATE / "webcity/CityAgentPolicy.h"),
    (MODULE / "src/CityAgentPolicy.cpp", PRIVATE / "CityAgentPolicy.cpp"),
]
for portable, runtime in pairs:
    if not portable.is_file() or not runtime.is_file():
        raise SystemExit(f"FAIL: missing portable/Unreal source pair: {portable} / {runtime}")
    if portable.read_bytes() != runtime.read_bytes():
        raise SystemExit(f"FAIL: portable/Unreal source mismatch: {portable.name}")

header = PUBLIC / "CityAgentSubsystem.h"
source = PRIVATE / "CityAgentSubsystem.cpp"
for path in (header, source):
    if not path.is_file():
        raise SystemExit(f"FAIL: missing Blueprint adapter file: {path.relative_to(ROOT)}")

h = header.read_text(encoding="utf-8")
cpp = source.read_text(encoding="utf-8")
includes = re.findall(r"^#include .+$", h, re.M)
if not includes or includes[-1] != '#include "CityAgentSubsystem.generated.h"':
    raise SystemExit("FAIL: generated header is not the final include")

for symbol in ("EvaluatePoliceAgent", "EvaluateTrafficAgent", "EvaluateCivilianAgent"):
    if symbol not in h or symbol not in cpp:
        raise SystemExit(f"FAIL: missing subsystem API: {symbol}")
for token in ("safe_for_police", "safe_for_civilians", "remaining_capacity",
              "travel_time_ms", "hazard_pressure", "ToCoreRoutes"):
    if token not in cpp and token not in h:
        raise SystemExit(f"FAIL: missing route conversion field: {token}")

for path in (header, source, PRIVATE / "webcity/CityAgentPolicy.h", PRIVATE / "CityAgentPolicy.cpp"):
    data = path.read_text(encoding="utf-8")
    if data.count("{") != data.count("}"):
        raise SystemExit(f"FAIL: brace imbalance in {path.relative_to(ROOT)}")

cmake = (MODULE / "CMakeLists.txt").read_text(encoding="utf-8")
for test_name in ("CityActivityPolicyTests", "CityActivityRuntimeTests", "CityAgentPolicyTests"):
    if test_name not in cmake:
        raise SystemExit(f"FAIL: test target missing from CMake: {test_name}")

if "if(MSVC)" not in cmake or "/W4 /WX" not in cmake:
    raise SystemExit("FAIL: CMake does not provide MSVC warning flags")

print("PASS: portable city-agent policy mirrors Unreal source byte-for-byte")
print("PASS: Blueprint subsystem exposes police, traffic and civilian decisions")
print("PASS: route safety/capacity fields and generated-header order")
print("PASS: all three CTest targets and MSVC warning flags are declared")
print("NOTE: static checks do not replace UHT/UBT/PIE or Unreal Automation")
