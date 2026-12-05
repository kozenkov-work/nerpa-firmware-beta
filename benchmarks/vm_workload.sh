#!/usr/bin/env bash
set -euo pipefail

root="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)"
build_dir="$root/build/benchmarks"
mkdir -p "$build_dir"
cd "$root"

compiler="${CXX:-c++}"
flags=(-std=c++17 -O2 -Wall -Wextra -pedantic -Isrc)
python3 benchmarks/sum_squares.py "$build_dir"
"$compiler" "${flags[@]}" -DNERPA_BENCH_LEGACY benchmarks/vm_workload.cpp \
    src/legacy/{stack,value,tokenizer,vm}.cpp src/hosts/desktop/desktop_host.cpp \
    -o "$build_dir/vm-workload-legacy"
"$compiler" "${flags[@]}" benchmarks/vm_workload.cpp \
    src/vm/vm.cpp src/data/*.cpp src/decoder/*.cpp src/instructions/*.cpp \
    src/instructions/handlers/*.cpp src/instructions/handlers/math/*.cpp \
    src/hosts/desktop/desktop_host.cpp -o "$build_dir/vm-workload-new"

for version in legacy new; do
    printf '\n%s\n' "$version"
    printf '%s\n' 'steps,vm_object_bytes,prepared_heap_bytes,prepare_peak_heap_bytes,run_peak_heap_bytes,allocations,prepare_ms,run_ms'
    for run in 1 2 3; do
        "$build_dir/vm-workload-$version" "$build_dir/sum-squares-$version.txt"
    done
done
