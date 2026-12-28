#!/usr/bin/env python3
"""Static source checks for Web City Chronicles v2.0 hit windows."""
from pathlib import Path
import re
ROOT = Path(__file__).resolve().parent.parent
FILES = {
    "portable_h": ROOT / "PrototypeModules/CombatHitPolicy/include/webcity/CombatHitPolicy.h",
    "portable_cpp": ROOT / "PrototypeModules/CombatHitPolicy/src/CombatHitPolicy.cpp",
    "tests": ROOT / "PrototypeModules/CombatHitPolicy/tests/CombatHitPolicyTests.cpp",
    "runtime_h": ROOT / "Source/WebCityChronicles/Private/webcity/CombatHitPolicy.h",
    "runtime_cpp": ROOT / "Source/WebCityChronicles/Private/CombatHitPolicy.cpp",
    "combat_h": ROOT / "Source/WebCityChronicles/Public/HeroCombatComponent.h",
    "combat_cpp": ROOT / "Source/WebCityChronicles/Private/HeroCombatComponent.cpp",
    "notify_h": ROOT / "Source/WebCityChronicles/Public/HeroCombatHitWindowNotifyState.h",
    "notify_cpp": ROOT / "Source/WebCityChronicles/Private/HeroCombatHitWindowNotifyState.cpp",
}
for path in FILES.values():
    if not path.is_file():
        raise SystemExit(f"FAIL: missing {path.relative_to(ROOT)}")
for portable, runtime in (("portable_h", "runtime_h"), ("portable_cpp", "runtime_cpp")):
    if FILES[portable].read_bytes() != FILES[runtime].read_bytes():
        raise SystemExit(f"FAIL: {portable}/{runtime} byte parity")
combat_h = FILES["combat_h"].read_text(encoding="utf-8")
combat_cpp = FILES["combat_cpp"].read_text(encoding="utf-8")
notify_h = FILES["notify_h"].read_text(encoding="utf-8")
notify_cpp = FILES["notify_cpp"].read_text(encoding="utf-8")
for symbol in ("BeginAttackHitWindow", "EndAttackHitWindow", "GetActiveAttackHitWindowId", "TryApplyHitInWindow", "TryApplyHitInActiveWindow"):
    if symbol not in combat_h or symbol not in combat_cpp:
        raise SystemExit(f"FAIL: missing hit-window API {symbol}")
for token in ("UGameplayStatics::ApplyDamage", "HasAuthority()", "OnHeroDamageApplied.Broadcast", "RegisterHeroHitAgainst(Target)", "HitWindows.clear()", "MaxTargets > 32"):
    if token not in combat_cpp:
        raise SystemExit(f"FAIL: missing safe damage route {token}")
for token in ("NotifyBegin", "NotifyEnd", "BeginAttackHitWindow", "EndAttackHitWindow"):
    if token not in notify_h + notify_cpp:
        raise SystemExit(f"FAIL: Notify State integration token {token}")
if "TryApplyHitInActiveWindow" not in combat_h:
    raise SystemExit("FAIL: active-window hit API is missing")
include_positions = [m.start() for m in re.finditer(r"^#include ", notify_h, re.M)]
if not include_positions or notify_h.find('#include "HeroCombatHitWindowNotifyState.generated.h"') != include_positions[-1]:
    raise SystemExit("FAIL: generated header must be final include")
for name, path in FILES.items():
    source = path.read_text(encoding="utf-8")
    if source.count("{") != source.count("}"):
        raise SystemExit(f"FAIL: brace balance in {name}")
print("PASS: portable/runtime policy byte parity")
print("PASS: hit-window Blueprint API and duplicate-target guard")
print("PASS: authority-gated ApplyDamage route and damage delegate")
print("PASS: AnimNotifyState begin/end lifecycle and generated include order")
print("NOTE: UHT/UBT/Editor/PIE/actual damage routing remain unverified")
