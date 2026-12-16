#!/usr/bin/env bash
set -euo pipefail

cd "$(dirname "$0")/.."
# shellcheck disable=SC1091
source .env

: "${DOCKERHUB_USER:?Set DOCKERHUB_USER in .env (your Docker Hub username)}"

VERSION="${1:-v1.0}"
REPO="${DOCKERHUB_USER}/sis-project-app"

cleanup() {
  local code=$?
  if [ "$code" -ne 0 ]; then
    echo "push.sh failed (exit code $code). Did you run 'docker login'?" >&2
  fi
}
trap cleanup EXIT

docker build -t "$APP_IMAGE" .
docker tag "$APP_IMAGE" "${REPO}:${VERSION}"
docker tag "$APP_IMAGE" "${REPO}:latest"
docker push "${REPO}:${VERSION}"
docker push "${REPO}:latest"

echo "Pushed ${REPO}:${VERSION} and ${REPO}:latest"
