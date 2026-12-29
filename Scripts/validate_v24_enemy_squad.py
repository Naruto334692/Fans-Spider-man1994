#!/usr/bin/env python3
"""Static source parity and Blueprint-adapter validation for v2.4."""
from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[1]
MODULE = ROOT / "PrototypeModules/EnemySquadPolicy"
PRIVATE = ROOT / "Source/WebCityChronicles/Private"
PUBLIC = ROOT / "Source/WebCityChronicles/Public"

pairs = (
    (MODULE / "include/webcity/EnemySquadPolicy.h", PRIVATE / "webcity/EnemySquadPolicy.h"),
    (MODULE / "src/EnemySquadPolicy.cpp", PRIVATE / "EnemySquadPolicy.cpp"),
)
for portable, unreal in pairs:
    if not portable.is_file() or not unreal.is_file():
        raise SystemExit(f"FAIL: missing source pair {portable} / {unreal}")
    if portable.read_bytes() != unreal.read_bytes():
        raise SystemExit(f"FAIL: portable/Unreal source mismatch: {portable.name}")

header = PUBLIC / "EnemySquadTacticsSubsystem.h"
source = PRIVATE / "EnemySquadTacticsSubsystem.cpp"
for path in (header, source):
    if not path.is_file():
        raise SystemExit(f"FAIL: missing Blueprint adapter source: {path}")

h = header.read_text(encoding="utf-8")
cpp = source.read_text(encoding="utf-8")
includes = re.findall(r"^#include .+$", h, re.M)
if not includes or includes[-1] != '#include "EnemySquadTacticsSubsystem.generated.h"':
    raise SystemExit("FAIL: generated header must be the final include")

for symbol in ("EvaluateSquadTactics", "Initialize", "Deinitialize"):
    if symbol not in h or symbol not in cpp:
        raise SystemExit(f"FAIL: missing subsystem implementation: {symbol}")
if "EnemySquadPolicy" not in cpp:
    raise SystemExit("FAIL: Unreal adapter does not instantiate the portable policy")
for token in ("CoreMembers", "CommittedAttackers", "NewAttackers", "Flankers"):
    if token not in cpp and token not in h:
        raise SystemExit(f"FAIL: missing adapter mapping: {token}")

cmake = (MODULE / "CMakeLists.txt").read_text(encoding="utf-8")
for token in ("EnemySquadPolicyTests", "-Wall -Wextra -Wpedantic -Werror", "/W4 /WX"):
    if token not in cmake:
        raise SystemExit(f"FAIL: CMake missing build/test configuration: {token}")

for path in (header, source, PRIVATE / "webcity/EnemySquadPolicy.h", PRIVATE / "EnemySquadPolicy.cpp"):
    content = path.read_text(encoding="utf-8")
    if content.count("{") != content.count("}"):
        raise SystemExit(f"FAIL: brace imbalance in {path.relative_to(ROOT)}")

print("PASS: portable policy mirrors Unreal source byte-for-byte")
print("PASS: Blueprint subsystem API and result mapping")
print("PASS: generated-header order and C++ delimiters")
print("PASS: CMake test target, GCC/Clang and MSVC warning flags")
print("NOTE: static checks do not replace UHT/UBT/PIE or Unreal Automation")
