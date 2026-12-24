#!/usr/bin/env python3
"""Static checks for the v1.5 Unreal-facing combat adapter and policy parity."""
from pathlib import Path
import re
ROOT = Path(__file__).resolve().parent.parent
paths = {
 "portable_h": ROOT / "PrototypeModules/HeroCombatPolicy/include/webcity/HeroCombatPolicy.h",
 "portable_cpp": ROOT / "PrototypeModules/HeroCombatPolicy/src/HeroCombatPolicy.cpp",
 "runtime_h": ROOT / "Source/WebCityChronicles/Private/HeroCombatPolicy.h",
 "runtime_cpp": ROOT / "Source/WebCityChronicles/Private/HeroCombatPolicy.cpp",
 "component_h": ROOT / "Source/WebCityChronicles/Public/HeroCombatComponent.h",
 "component_cpp": ROOT / "Source/WebCityChronicles/Private/HeroCombatComponent.cpp",
}
for path in paths.values():
    if not path.is_file(): raise SystemExit(f"FAIL: missing {path.relative_to(ROOT)}")
if paths["portable_h"].read_bytes() != paths["runtime_h"].read_bytes():
    raise SystemExit("FAIL: portable/runtime policy header mismatch")
if paths["portable_cpp"].read_bytes() != paths["runtime_cpp"].read_bytes():
    raise SystemExit("FAIL: portable/runtime policy source mismatch")
header = paths["component_h"].read_text(encoding="utf-8")
cpp = paths["component_cpp"].read_text(encoding="utf-8")
includes = [m.start() for m in re.finditer(r"^#include ", header, re.M)]
generated = header.find('#include "HeroCombatComponent.generated.h"')
if not includes or generated != includes[-1]:
    raise SystemExit("FAIL: generated header is not the last include")
for symbol in ("RegisterHeroHit","RegisterSuccessfulDodge","CanCounter","ConsumeCounterWindow",
               "ApplyWebSnare","ApplyStun","CanWebTakedown","IsTargetSnared","IsTargetStunned","ResetCombo"):
    if symbol not in header or symbol not in cpp: raise SystemExit(f"FAIL: {symbol}")
for symbol in ("FPlatformTime::Seconds","Targets.CreateIterator","It.RemoveCurrent","OnComboChanged.Broadcast"):
    if symbol not in cpp: raise SystemExit(f"FAIL: {symbol}")
for key in ("runtime_h","runtime_cpp","component_h","component_cpp"):
    s=paths[key].read_text(encoding="utf-8")
    if s.count("{") != s.count("}"): raise SystemExit(f"FAIL: brace count in {key}")
print("PASS: portable/runtime policy parity")
print("PASS: Unreal component API/event static checks")
print("PASS: generated include order and delimiter sanity")
print("NOTE: UnrealBuildTool/UnrealHeaderTool are not run by this script")
