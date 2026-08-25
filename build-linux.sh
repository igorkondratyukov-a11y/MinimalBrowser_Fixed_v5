#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
BUILD="$ROOT/build-linux"
rm -rf "$BUILD"
cmake -S "$ROOT" -B "$BUILD" -DCMAKE_BUILD_TYPE=Release
cmake --build "$BUILD" --parallel "$(nproc)"
EXE="$BUILD/MinimalBrowser"
if [[ ! -x "$EXE" ]]; then
  echo "ERROR: Linux executable was not produced: $EXE" >&2
  exit 1
fi
printf '\n========================================\n'
printf 'BUILD OK\n'
printf 'Executable: %s\n' "$EXE"
printf 'Run:        %s\n' "$EXE"
printf '========================================\n'
