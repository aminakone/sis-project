#!/usr/bin/env bash
set -euo pipefail

cd "$(dirname "$0")/.."

if [ ! -f .env ]; then
  cp .env.example .env
  echo "Created .env from .env.example"
fi
# shellcheck disable=SC1091
source .env

cleanup() {
  local code=$?
  if [ "$code" -ne 0 ]; then
    echo "start.sh failed (exit code $code). Run ./scripts/status.sh to inspect." >&2
  fi
}
trap cleanup EXIT

docker network inspect "$NETWORK_NAME" >/dev/null 2>&1 || docker network create "$NETWORK_NAME" >/dev/null
docker volume inspect "$VOLUME_NAME" >/dev/null 2>&1 || docker volume create "$VOLUME_NAME" >/dev/null

if [ -n "$(docker ps -q -f "name=^${DB_CONTAINER}$")" ]; then
  echo "PostgreSQL container already running."
else
  docker rm -f "$DB_CONTAINER" >/dev/null 2>&1 || true
  docker run -d --name "$DB_CONTAINER" --network "$NETWORK_NAME" \
    -e POSTGRES_USER="$POSTGRES_USER" \
    -e POSTGRES_PASSWORD="$POSTGRES_PASSWORD" \
    -e POSTGRES_DB="$POSTGRES_DB" \
    -v "$VOLUME_NAME":/var/lib/postgresql \
    postgres:latest >/dev/null
  echo "Started PostgreSQL container."
fi

echo "Waiting for PostgreSQL..."
ready=0
for _ in $(seq 1 30); do
  if docker exec "$DB_CONTAINER" pg_isready -h 127.0.0.1 -U "$POSTGRES_USER" -d "$POSTGRES_DB" >/dev/null 2>&1; then
    ready=1
    break
  fi
  sleep 2
done
if [ "$ready" -ne 1 ]; then
  echo "PostgreSQL did not become ready in time." >&2
  exit 1
fi
echo "PostgreSQL is ready."

docker build -t "$APP_IMAGE" .

docker rm -f "$APP_CONTAINER" >/dev/null 2>&1 || true
docker run -d --name "$APP_CONTAINER" --network "$NETWORK_NAME" \
  -e DB_HOST="$DB_HOST" \
  -e DB_PORT="$DB_PORT" \
  -e POSTGRES_USER="$POSTGRES_USER" \
  -e POSTGRES_PASSWORD="$POSTGRES_PASSWORD" \
  -e POSTGRES_DB="$POSTGRES_DB" \
  "$APP_IMAGE" >/dev/null

echo "System is up. Try: ./sis"
