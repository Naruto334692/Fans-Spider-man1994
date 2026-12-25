#!/usr/bin/env python3
"""Static validation for the v1.7 portable runtime and Unreal-facing adapter."""
from pathlib import Path
import re

ROOT = Path(__file__).resolve().parent.parent
MODULE = ROOT / "PrototypeModules/CityActivityPolicy"
PRIVATE = ROOT / "Source/WebCityChronicles/Private"
PUBLIC = ROOT / "Source/WebCityChronicles/Public"

pairs = [
    (MODULE / "include/webcity/CityActivityPolicy.h", PRIVATE / "webcity/CityActivityPolicy.h"),
    (MODULE / "src/CityActivityPolicy.cpp", PRIVATE / "CityActivityPolicy.cpp"),
    (MODULE / "include/webcity/CityActivityRuntime.h", PRIVATE / "webcity/CityActivityRuntime.h"),
    (MODULE / "src/CityActivityRuntime.cpp", PRIVATE / "CityActivityRuntime.cpp"),
]
for portable, runtime in pairs:
    if not portable.is_file() or not runtime.is_file():
        raise SystemExit(f"FAIL: missing source pair: {portable} / {runtime}")
    if portable.read_bytes() != runtime.read_bytes():
        raise SystemExit(f"FAIL: portable/runtime source mismatch: {portable.name}")

header = PUBLIC / "CityActivitySubsystem.h"
source = PRIVATE / "CityActivitySubsystem.cpp"
for path in (header, source):
    if not path.is_file():
        raise SystemExit(f"FAIL: missing Unreal adapter file: {path.relative_to(ROOT)}")

h = header.read_text(encoding="utf-8")
cpp = source.read_text(encoding="utf-8")
include_lines = re.findall(r"^#include .+$", h, re.M)
if not include_lines or include_lines[-1] != '#include "CityActivitySubsystem.generated.h"':
    raise SystemExit("FAIL: generated header must be the final header include")

required_api = (
    "UpdateIncident", "BeginMission", "RecordCivilianRescue",
    "RecordCollateralEvent", "MarkThreatNeutralized", "MarkIncidentIgnored",
    "CompleteMission", "OnPolicePhaseChanged", "OnPoliceResponseChanged",
    "OnTrafficDirectiveChanged", "OnCivilianDirectiveChanged", "OnMissionFinalized",
)
for name in required_api:
    if name not in h or name not in cpp:
        raise SystemExit(f"FAIL: missing subsystem API implementation: {name}")

for token in ("CityActivityRuntime", "update_incident", "police_phase_changed",
              "police_response_changed", "traffic_changed", "civilians_changed", "FMath::IsFinite",
              "mission_finalized()", "bWasFinalized"):
    if token not in cpp:
        raise SystemExit(f"FAIL: missing runtime integration guard: {token}")

for path in (header, source, PRIVATE / "webcity/CityActivityRuntime.h",
             PRIVATE / "CityActivityPolicy.cpp", PRIVATE / "CityActivityRuntime.cpp"):
    data = path.read_text(encoding="utf-8")
    if data.count("{") != data.count("}"):
        raise SystemExit(f"FAIL: brace imbalance in {path.relative_to(ROOT)}")

if (ROOT / "WebCityChronicles.uproject").exists() or list(ROOT.glob("*.uproject")):
    project_note = "UE project descriptor present"
else:
    project_note = "NOTE: no .uproject/Target.cs/Build.cs supplied in this repository snapshot; UBT/UHT cannot be run here"
print("PASS: portable/runtime policy byte parity")
print("PASS: Blueprint subsystem API and state-change delegates")
print("PASS: duplicate mission-finalization notification guard")
print("PASS: generated-header include order and source delimiter sanity")
print(project_note)
print("NOTE: static checks do not replace UnrealBuildTool/UnrealHeaderTool compilation")
