#!/usr/bin/env bash
# Usage: ./scripts/test.sh [all|unit|integration]
set -euo pipefail

cd "$(dirname "$0")/.."
# shellcheck disable=SC1091
source .env

docker exec "$APP_CONTAINER" sis_tests "${1:-all}"
