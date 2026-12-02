#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"

YEAR="${1:-$(date +%Y)}"
DAY="${2:-$(date +%-d)}"

if [[ ! "$YEAR" =~ ^[0-9]{4}$ || ! "$DAY" =~ ^[0-9]{1,2}$ ]]; then
    echo "usage: $(basename -- "$0") [YEAR DAY]" >&2
    exit 1
fi

# AoC expects /day/2, not /day/02.
YEAR=$((10#$YEAR))
DAY=$((10#$DAY))

source "$SCRIPT_DIR/.env"
curl -fL "https://adventofcode.com/$YEAR/day/$DAY/input" \
    --cookie "session=$SESSION" > input.dat
