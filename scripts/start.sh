#!/usr/bin/env bash
# start.sh - Starts the Student Information System environment
# (PostgreSQL container + C++ application container)
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"
ENV_FILE="$PROJECT_ROOT/.env"

log() {
  echo "[start] $*"
}

cleanup() {
  local exit_code=$?
  if [ "$exit_code" -ne 0 ]; then
    log "ERROR: start.sh failed (exit code $exit_code)"
  fi
}
trap cleanup EXIT

if [ ! -f "$ENV_FILE" ]; then
  log "ERROR: .env file not found. Run: cp .env.example .env"
  exit 1
fi
# shellcheck source=/dev/null
source "$ENV_FILE"

log "TODO: create Docker network '${NETWORK_NAME}' (if missing)"
log "TODO: create Docker volume '${VOLUME_NAME}' (if missing)"
log "TODO: start PostgreSQL container '${DB_CONTAINER}'"
log "TODO: wait for database readiness with pg_isready"
log "TODO: build and run application image '${APP_IMAGE}:${APP_TAG}'"
log "Done."
