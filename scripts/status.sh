#!/usr/bin/env bash
set -euo pipefail
trap 'echo "status.sh failed (exit $?)" >&2' ERR

cd "$(dirname "$0")/.."
# shellcheck disable=SC1091
source .env

echo "== Containers =="
docker ps -a --filter "name=^${DB_CONTAINER}$" --filter "name=^${APP_CONTAINER}$" \
  --format "table {{.Names}}\t{{.Status}}\t{{.Image}}"

echo
echo "== Network =="
if docker network inspect "$NETWORK_NAME" >/dev/null 2>&1; then
  echo "$NETWORK_NAME: present"
else
  echo "$NETWORK_NAME: missing"
fi

echo
echo "== Volume =="
if docker volume inspect "$VOLUME_NAME" >/dev/null 2>&1; then
  echo "$VOLUME_NAME: present"
else
  echo "$VOLUME_NAME: missing"
fi
