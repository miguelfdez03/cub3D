#!/usr/bin/env bash
set -u

ROOT_DIR="$(cd "$(dirname "$0")" && pwd)"
BIN="${ROOT_DIR}/cub3D"

if [[ ! -x "$BIN" ]]; then
  echo "Error: binary not found or not executable: $BIN"
  echo "Build first with: make"
  exit 1
fi

if [[ $# -gt 0 ]]; then
  MAPS=("$@")
else
  MAPS=(
    "maps/invalid_char.cub"
    "maps/invalid_cross_open.cub"
    "maps/invalid_spaces_open.cub"
    "maps/invalid_open.cub"
    "maps/test.cub"
  )
fi

echo "Running Valgrind leak check on ${#MAPS[@]} map(s)..."
echo

cd "$ROOT_DIR" || exit 1

for map in "${MAPS[@]}"; do
  if [[ ! -f "${map}" ]]; then
    echo "[SKIP] ${map} (file not found)"
    echo
    continue
  fi

  echo "=== ${map} ==="
  valgrind --leak-check=summary ./cub3D "${map}"

  echo

done
