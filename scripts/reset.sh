#!/usr/bin/env bash
set -euo pipefail
trap 'echo "reset.sh failed (exit $?)" >&2' ERR

cd "$(dirname "$0")/.."
# shellcheck disable=SC1091
source .env

docker rm -f "$APP_CONTAINER" "$DB_CONTAINER" >/dev/null 2>&1 || true
docker network rm "$NETWORK_NAME" >/dev/null 2>&1 || true
docker volume rm "$VOLUME_NAME" >/dev/null 2>&1 || true
echo "Removed containers, network and data volume. Database is now empty."
