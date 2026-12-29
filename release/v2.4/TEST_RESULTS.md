# Verification — v2.4

| Check | Result |
|---|---|
| C++17 Release / strict warnings | PASS |
| -fno-exceptions | PASS |
| CTest | 1/1 PASS |
| ASan + UBSan CTest | 1/1 PASS |
| Portable/Unreal source parity | PASS |
| Blueprint adapter structural checks | PASS |

Not run: UHT/UBT, UE Editor/PIE, Blueprint compile, BT/StateTree runtime or Windows packaging. The current repository snapshot lacks .uproject, Target.cs and Build.cs.