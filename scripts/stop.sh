#!/usr/bin/env bash
# stop.sh - Stops and removes the SIS containers and network.
# The database volume is kept (use reset.sh to remove it).
# Safe to run multiple times (idempotent).
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"
ENV_FILE="$PROJECT_ROOT/.env"

log() {
  echo "[stop] $*"
}

cleanup() {
  local exit_code=$?
  if [ "$exit_code" -ne 0 ]; then
    log "ERROR: stop.sh failed (exit code $exit_code)"
  fi
}
trap cleanup EXIT

if [ ! -f "$ENV_FILE" ]; then
  log "ERROR: .env file not found. Run: cp .env.example .env"
  exit 1
fi
# shellcheck source=/dev/null
source "$ENV_FILE"

remove_container() {
  local name="$1"
  if [ -n "$(docker ps -aq -f "name=^${name}$")" ]; then
    docker rm -f "$name" >/dev/null
    log "Removed container '$name'"
  else
    log "Container '$name' not found (skipping)"
  fi
}

remove_container "$APP_CONTAINER"
remove_container "$DB_CONTAINER"

if docker network inspect "$NETWORK_NAME" >/dev/null 2>&1; then
  docker network rm "$NETWORK_NAME" >/dev/null
  log "Removed network '$NETWORK_NAME'"
else
  log "Network '$NETWORK_NAME' not found (skipping)"
fi

log "Volume '$VOLUME_NAME' is kept. Use reset.sh to delete all data."
log "Done."
