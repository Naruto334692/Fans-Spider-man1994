#!/usr/bin/env python3
"""Static checks for v1.9 combat animation event routing."""
from pathlib import Path
import re
ROOT = Path(__file__).resolve().parent.parent
FILES = {
    "policy_h": ROOT / "PrototypeModules/CombatPresentationPolicy/include/webcity/CombatPresentationPolicy.h",
    "policy_cpp": ROOT / "PrototypeModules/CombatPresentationPolicy/src/CombatPresentationPolicy.cpp",
    "runtime_h": ROOT / "Source/WebCityChronicles/Private/CombatPresentationPolicy.h",
    "runtime_cpp": ROOT / "Source/WebCityChronicles/Private/CombatPresentationPolicy.cpp",
    "combat_h": ROOT / "Source/WebCityChronicles/Public/HeroCombatComponent.h",
    "combat_cpp": ROOT / "Source/WebCityChronicles/Private/HeroCombatComponent.cpp",
    "anim_h": ROOT / "Source/WebCityChronicles/Public/HeroCombatAnimationComponent.h",
    "anim_cpp": ROOT / "Source/WebCityChronicles/Private/HeroCombatAnimationComponent.cpp",
}
for path in FILES.values():
    if not path.is_file(): raise SystemExit(f"FAIL: missing {path.relative_to(ROOT)}")
for portable, runtime in (("policy_h","runtime_h"),("policy_cpp","runtime_cpp")):
    if FILES[portable].read_bytes() != FILES[runtime].read_bytes():
        raise SystemExit(f"FAIL: {portable}/{runtime} byte parity")
combat_h = FILES["combat_h"].read_text(encoding="utf-8")
combat_cpp = FILES["combat_cpp"].read_text(encoding="utf-8")
anim_h = FILES["anim_h"].read_text(encoding="utf-8")
anim_cpp = FILES["anim_cpp"].read_text(encoding="utf-8")
if "RegisterHeroHitAgainst" not in combat_h or "OnHeroHitConnected.Broadcast" not in combat_cpp:
    raise SystemExit("FAIL: confirmed target-hit event API missing")
if "UENUM(BlueprintType)" not in anim_h or "ECombatPresentationCue" not in anim_h:
    raise SystemExit("FAIL: Blueprint cue enum missing")
includes = [m.start() for m in re.finditer(r"^#include ", anim_h, re.M)]
if not includes or anim_h.find('#include "HeroCombatAnimationComponent.generated.h"') != includes[-1]:
    raise SystemExit("FAIL: generated header must be the final include")
for name in ("HandleComboChanged","HandleHeroHitConnected","HandleCounterWindowOpened",
             "HandleCounterAttackStarted","HandleWebTakedownStarted","HandleWebSnareApplied","HandleStunApplied"):
    if name not in anim_h or name not in anim_cpp: raise SystemExit(f"FAIL: callback {name}")
for name in ("AddUniqueDynamic","RemoveDynamic","Montage_Play","GetAnimInstance","OnCombatPresentationCue.Broadcast"):
    if name not in anim_cpp: raise SystemExit(f"FAIL: runtime animation route {name}")
for key, path in FILES.items():
    source = path.read_text(encoding="utf-8")
    if source.count("{") != source.count("}"): raise SystemExit(f"FAIL: brace balance {key}")
print("PASS: portable/runtime presentation policy byte parity")
print("PASS: Hero target-hit event API")
print("PASS: Blueprint cue enum, delegate handlers and lifecycle unbinding")
print("PASS: Montage routing and generated include ordering")
print("NOTE: UHT/UBT, Editor/PIE and actual Montage playback are not validated")
