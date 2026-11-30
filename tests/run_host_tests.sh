#!/usr/bin/env sh
set -eu
ROOT="$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)"
cmake -S "$ROOT" -B "$ROOT/build-host" -DMJ360_HOST_TEST=ON
cmake --build "$ROOT/build-host" --parallel
ctest --test-dir "$ROOT/build-host" --output-on-failure
