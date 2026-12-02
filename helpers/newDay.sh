#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
TARGET_DIR="$(pwd)"

usage() {
    cat <<EOF
Usage: $(basename -- "$0") [YEAR DAY] [--force]

Run from a day directory such as 2026/02. Copies helpers/main.cpp and
helpers/Makefile into the current directory, then downloads the puzzle input.

Options:
  -f, --force   overwrite existing main.cpp, Makefile, and input.dat
  -h, --help    show this help
EOF
}

FORCE=0
ARGS=()
for arg in "$@"; do
    case "$arg" in
        -f|--force) FORCE=1 ;;
        -h|--help) usage; exit 0 ;;
        *) ARGS+=("$arg") ;;
    esac
done

if [[ ${#ARGS[@]} -gt 2 ]]; then
    usage >&2
    exit 1
fi

DAY_DIR_NAME="$(basename -- "$TARGET_DIR")"
YEAR_DIR_NAME="$(basename -- "$(dirname -- "$TARGET_DIR")")"

if [[ ! "$YEAR_DIR_NAME" =~ ^[0-9]{4}$ || ! "$DAY_DIR_NAME" =~ ^[0-9]{1,2}$ ]]; then
    echo "error: run this from a day directory such as 2026/02" >&2
    exit 1
fi

YEAR="$YEAR_DIR_NAME"
DAY="$DAY_DIR_NAME"
if [[ ${#ARGS[@]} -ge 1 ]]; then YEAR="${ARGS[0]}"; fi
if [[ ${#ARGS[@]} -ge 2 ]]; then DAY="${ARGS[1]}"; fi

if [[ ! "$YEAR" =~ ^[0-9]{4}$ || ! "$DAY" =~ ^[0-9]{1,2}$ ]]; then
    echo "error: YEAR must be four digits and DAY must be one or two digits" >&2
    exit 1
fi

copy_file() {
    local src="$1"
    local dst="$2"
    if [[ -e "$dst" && "$FORCE" -ne 1 ]]; then
        echo "skip $(basename -- "$dst") (already exists; use --force to overwrite)"
        return
    fi
    cp -- "$src" "$dst"
    echo "created $(basename -- "$dst")"
}

copy_file "$SCRIPT_DIR/main.cpp" "$TARGET_DIR/main.cpp"
copy_file "$SCRIPT_DIR/Makefile" "$TARGET_DIR/Makefile"

if [[ -f "$TARGET_DIR/input.dat" && "$FORCE" -ne 1 ]]; then
    echo "skip input.dat (already exists; use --force to re-download)"
else
    echo "downloading $YEAR day $DAY input..."
    (cd -- "$TARGET_DIR" && "$SCRIPT_DIR/downloadInput.sh" "$YEAR" "$DAY")
    if [[ ! -s "$TARGET_DIR/input.dat" ]]; then
        echo "error: input.dat was not created; check helpers/.env and your session cookie" >&2
        exit 1
    fi
    if grep -Eqi 'please log in|<!doctype html' "$TARGET_DIR/input.dat"; then
        echo "error: download returned a login page; check the session cookie in helpers/.env" >&2
        exit 1
    fi
    echo "created input.dat"
fi
