#!/usr/bin/env bash
# Сборка всех программ варианта 14.
set -euo pipefail
cd "$(dirname "$0")"

MPICXX="${MPICXX:-mpicxx}"
CXXFLAGS="-std=c++17 -O2 -Wall -Wextra"

for dir in 1M 2M 3M 4M 5M; do
    for src in "$dir"/*.cpp; do
        out="${src%.cpp}"
        echo "== $src"
        "$MPICXX" $CXXFLAGS "$src" -o "$out"
    done
done

echo "OK: all programs built"
