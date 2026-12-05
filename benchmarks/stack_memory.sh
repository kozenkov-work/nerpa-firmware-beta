#!/usr/bin/env bash
set -euo pipefail

root="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)"
build_dir="$root/build/benchmarks"
mkdir -p "$build_dir"
cd "$root"

compiler="${CXX:-c++}"
flags=(-std=c++17 -O2 -Wall -Wextra -pedantic -Isrc)
"$compiler" "${flags[@]}" -DNERPA_BENCH_LEGACY benchmarks/stack_memory.cpp \
    src/legacy/stack.cpp src/legacy/value.cpp -o "$build_dir/stack-memory-legacy"
"$compiler" "${flags[@]}" benchmarks/stack_memory.cpp \
    src/data/heap.cpp src/data/value.cpp -o "$build_dir/stack-memory-new"

for version in legacy new; do
    printf '\n%s\n' "$version"
    "$build_dir/stack-memory-$version"
done
