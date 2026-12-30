#!/usr/bin/env python3
from pathlib import Path
import re
root=Path(__file__).resolve().parents[1]
core_h=root/"PrototypeModules/WorldSimulationPolicy/include/webcity/WorldSimulationPolicy.h"
core_c=root/"PrototypeModules/WorldSimulationPolicy/src/WorldSimulationPolicy.cpp"
mirror_h=root/"Source/WebCityChronicles/Private/webcity/WorldSimulationPolicy.h"
mirror_c=root/"Source/WebCityChronicles/Private/webcity/WorldSimulationPolicy.cpp"
ue_h=root/"Source/WebCityChronicles/Public/WorldSimulationQualitySubsystem.h"
ue_c=root/"Source/WebCityChronicles/Private/WorldSimulationQualitySubsystem.cpp"
for a,b in ((core_h,mirror_h),(core_c,mirror_c)):
 if a.read_bytes()!=b.read_bytes(): raise SystemExit(f"FAIL mirror mismatch: {a}")
h=core_h.read_text(); c=core_c.read_text(); uh=ue_h.read_text(); uc=ue_c.read_text()
enum=re.search(r"enum class WorldFeature[^{]*{(.*?)};",h,re.S).group(1)
names=[x.strip().split("=")[0].strip() for x in enum.replace("\n"," ").split(",") if x.strip() and x.strip()!="Count"]
if len(names)!=55: raise SystemExit(f"FAIL core feature count {len(names)} != 55")
costs=re.search(r"kBaseCosts\{\{(.*?)\}\}",c,re.S).group(1)
if len(re.findall(r"\d+",costs))!=55: raise SystemExit("FAIL base-cost table does not contain 55 entries")
ue_enum=re.search(r"enum class EWorldSimulationFeature[^{]*{(.*?)};",uh,re.S).group(1)
if len([x for x in ue_enum.split(",") if x.strip()])!=55: raise SystemExit("FAIL UE enum count")
req=re.search(r"const bool Requested\[\] = \{(.*?)\};",uc,re.S).group(1)
if len(re.findall(r"Actor\.b[A-Za-z0-9_]+",req))!=55: raise SystemExit("FAIL actor mapping count")
if "WorldSimulationPolicy" not in uc or "EvaluateWorldSimulation" not in uh: raise SystemExit("FAIL UE adapter entry point")
if '#include "WorldSimulationQualitySubsystem.generated.h"' not in uh: raise SystemExit("FAIL generated include")
for path in (core_h,core_c,mirror_h,mirror_c,ue_h,ue_c):
 s=path.read_text()
 if s.count("{")!=s.count("}"): raise SystemExit(f"FAIL brace balance: {path}")
alg_h=root/"PrototypeModules/WorldEffectsAlgorithms/include/webcity/WorldEffectsAlgorithms.h"
alg_c=root/"PrototypeModules/WorldEffectsAlgorithms/src/WorldEffectsAlgorithms.cpp"
alg_t=root/"PrototypeModules/WorldEffectsAlgorithms/tests/WorldEffectsAlgorithmsTests.cpp"
for p in (alg_h,alg_c,alg_t):
 if not p.is_file(): raise SystemExit(f"FAIL missing world effects source: {p}")
for token in ("evaluate_gerstner","assign_voronoi_cells","sample_wind_field"):
 if token not in alg_h.read_text() or token not in alg_c.read_text(): raise SystemExit(f"FAIL missing algorithm {token}")
print("PASS: 55 core profiles, 55 costs, 55 Blueprint enum entries and 55 input mappings")
print("PASS: portable/Unreal policy mirrors are byte-identical")
print("PASS: Gerstner, Voronoi and wind reference algorithms are present")
