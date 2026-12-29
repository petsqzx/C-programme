#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
cmake -S . -B build-course -DCMAKE_BUILD_TYPE=Release
cmake --build build-course --parallel
ctest --test-dir build-course --output-on-failure
