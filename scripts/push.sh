#!/usr/bin/env bash
# push.sh - Builds the application image for amd64 + arm64 and pushes it to Docker Hub
# Usage: ./scripts/push.sh <version>    e.g. ./scripts/push.sh v1.0
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"
ENV_FILE="$PROJECT_ROOT/.env"

log() {
  echo "[push] $*"
}

cleanup() {
  local exit_code=$?
  if [ "$exit_code" -ne 0 ]; then
    log "ERROR: push.sh failed (exit code $exit_code)"
  fi
}
trap cleanup EXIT

VERSION="${1:-}"
if [ -z "$VERSION" ]; then
  log "Usage: ./scripts/push.sh <version>   (example: ./scripts/push.sh v1.0)"
  exit 1
fi

if [ ! -f "$ENV_FILE" ]; then
  log "ERROR: .env file not found. Run: cp .env.example .env"
  exit 1
fi
# shellcheck source=/dev/null
source "$ENV_FILE"

log "Building and pushing ${APP_IMAGE}:${VERSION} and ${APP_IMAGE}:latest (linux/amd64, linux/arm64)..."
docker buildx build \
  --platform linux/amd64,linux/arm64 \
  -t "${APP_IMAGE}:${VERSION}" \
  -t "${APP_IMAGE}:latest" \
  --push \
  "$PROJECT_ROOT"
log "Done: https://hub.docker.com/r/${APP_IMAGE}"
