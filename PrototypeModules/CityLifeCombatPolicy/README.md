# City Life & Combat Policy (v2.8)

Portable C++17 reference policy module. Build and test:

    cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
    cmake --build build --parallel
    ctest --test-dir build --output-on-failure

Includes wanted-level/heat policy, mass-speed impact impulse, distance-falloff explosion impulse, ballistic projectile kinematics, golden-hour lighting parameters, skeleton locomotion/hit-reaction selection, crowd animation/update LOD and deterministic facade material/damage variants.

This module deliberately returns decisions and reference math only. It does not spawn police, drive vehicles, render materials, load skeletal meshes, play Animation Montages, perform collision traces or apply Chaos impulses. Unreal adapters and content assets must call these policies from authoritative gameplay systems; do not apply gameplay-critical damage solely from cosmetic animation events.
