#!/usr/bin/env bash
# Jalankan SEMUA test Fase 1 sekaligus (configure + build + ctest).
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
BUILD="${BUILD_DIR:-$ROOT/build}"

echo "== Configure =="
cmake -S "$ROOT" -B "$BUILD"

echo "== Build =="
cmake --build "$BUILD" -j

echo "== Test =="
ctest --test-dir "$BUILD" --output-on-failure
