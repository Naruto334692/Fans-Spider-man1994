#!/usr/bin/env python3
"""Static validation of v1.8 HeroCombatPolicy and Unreal Blueprint adapter."""
from pathlib import Path
import re
ROOT = Path(__file__).resolve().parent.parent
FILES = {
    "portable_h": ROOT / "PrototypeModules/HeroCombatPolicy/include/webcity/HeroCombatPolicy.h",
    "portable_cpp": ROOT / "PrototypeModules/HeroCombatPolicy/src/HeroCombatPolicy.cpp",
    "tests": ROOT / "PrototypeModules/HeroCombatPolicy/tests/HeroCombatPolicyTests.cpp",
    "runtime_h": ROOT / "Source/WebCityChronicles/Private/HeroCombatPolicy.h",
    "runtime_cpp": ROOT / "Source/WebCityChronicles/Private/HeroCombatPolicy.cpp",
    "component_h": ROOT / "Source/WebCityChronicles/Public/HeroCombatComponent.h",
    "component_cpp": ROOT / "Source/WebCityChronicles/Private/HeroCombatComponent.cpp",
}
for path in FILES.values():
    if not path.is_file():
        raise SystemExit(f"FAIL: missing {path.relative_to(ROOT)}")
if FILES["portable_h"].read_bytes() != FILES["runtime_h"].read_bytes():
    raise SystemExit("FAIL: portable/runtime policy header mismatch")
if FILES["portable_cpp"].read_bytes() != FILES["runtime_cpp"].read_bytes():
    raise SystemExit("FAIL: portable/runtime policy source mismatch")
header = FILES["component_h"].read_text(encoding="utf-8")
component_cpp = FILES["component_cpp"].read_text(encoding="utf-8")
include_positions = [m.start() for m in re.finditer(r"^#include ", header, re.M)]
if not include_positions or header.find('#include "HeroCombatComponent.generated.h"') != include_positions[-1]:
    raise SystemExit("FAIL: generated header is not the last include")
for name in ("TryBeginCounterAttack", "TryBeginWebTakedown", "IsWebTakedownActive", "ConsumeCounterWindow"):
    if name not in header or name not in component_cpp:
        raise SystemExit(f"FAIL: missing Blueprint/runtime symbol {name}")
for name in ("OnCounterAttackStarted", "OnWebTakedownStarted"):
    if name not in header or name not in component_cpp:
        raise SystemExit(f"FAIL: missing delegate {name}")
for name in ("consume_counter", "begin_web_takedown", "is_takedown_active", "is_valid"):
    if name not in FILES["portable_h"].read_text(encoding="utf-8") or name not in FILES["portable_cpp"].read_text(encoding="utf-8"):
        raise SystemExit(f"FAIL: policy method {name} missing")
for key in ("portable_h", "portable_cpp", "tests"):
    source = FILES[key].read_text(encoding="utf-8")
    if any(token in source for token in ("throw ", "std::exception", "<stdexcept>")):
        raise SystemExit(f"FAIL: exception dependency in {key}")
if "-fno-exceptions" not in (ROOT / "PrototypeModules/HeroCombatPolicy/CMakeLists.txt").read_text(encoding="utf-8"):
    raise SystemExit("FAIL: CMake no-exceptions compile option missing")
for key, path in FILES.items():
    source = path.read_text(encoding="utf-8")
    if source.count("{") != source.count("}"):
        raise SystemExit(f"FAIL: brace balance in {key}")
print("PASS: portable/runtime policy byte parity")
print("PASS: Blueprint component API and delegate wiring")
print("PASS: no-exceptions source and CMake configuration")
print("PASS: UHT include order and source delimiter sanity")
print("NOTE: UnrealBuildTool/UnrealHeaderTool/Editor/PIE are not run by this validator")
