#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")" && pwd)"
cmake -S "$ROOT/PrototypeModules/WorldSimulationPolicy" -B "$ROOT/build/v27-policy" -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build "$ROOT/build/v27-policy" --parallel
ctest --test-dir "$ROOT/build/v27-policy" --output-on-failure
cmake -S "$ROOT/PrototypeModules/WorldEffectsAlgorithms" -B "$ROOT/build/v27-effects" -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build "$ROOT/build/v27-effects" --parallel
ctest --test-dir "$ROOT/build/v27-effects" --output-on-failure
python3 "$ROOT/Scripts/validate_v27_world.py"
