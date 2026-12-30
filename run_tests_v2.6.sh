#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")" && pwd)"
BASE="${1:-$ROOT/build-v2.6}"
cmake -S "$ROOT/PrototypeModules/WorldSimulationPolicy" -B "$BASE/world-policy" -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build "$BASE/world-policy" --parallel
ctest --test-dir "$BASE/world-policy" --output-on-failure
cmake -S "$ROOT/PrototypeModules/TerrainAlgorithms" -B "$BASE/terrain-algorithms" -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build "$BASE/terrain-algorithms" --parallel
ctest --test-dir "$BASE/terrain-algorithms" --output-on-failure
python3 "$ROOT/Scripts/validate_v26_terrain.py"
