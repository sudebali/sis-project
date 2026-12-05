#!/usr/bin/env bash
# status.sh - Shows the status of SIS containers, network and volume
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"
ENV_FILE="$PROJECT_ROOT/.env"

log() {
  echo "[status] $*"
}

cleanup() {
  local exit_code=$?
  if [ "$exit_code" -ne 0 ]; then
    log "ERROR: status.sh failed (exit code $exit_code)"
  fi
}
trap cleanup EXIT

if [ ! -f "$ENV_FILE" ]; then
  log "ERROR: .env file not found. Run: cp .env.example .env"
  exit 1
fi
# shellcheck source=/dev/null
source "$ENV_FILE"

show_container() {
  local name="$1"
  local state
  state="$(docker inspect -f '{{.State.Status}}' "$name" 2>/dev/null || true)"
  if [ -n "$state" ]; then
    log "Container '$name': $state"
  else
    log "Container '$name': not found"
  fi
}

show_resource() {
  local type="$1"
  local name="$2"
  if docker "$type" inspect "$name" >/dev/null 2>&1; then
    log "$type '$name': exists"
  else
    log "$type '$name': not found"
  fi
}

log "--- Containers ---"
show_container "$DB_CONTAINER"
show_container "$APP_CONTAINER"
log "(the app container runs on demand and is removed after each command)"
log "--- Network and volume ---"
show_resource network "$NETWORK_NAME"
show_resource volume "$VOLUME_NAME"
log "--- docker ps ---"
docker ps -a --filter "name=sis-" --format "table {{.Names}}\t{{.Status}}\t{{.Image}}"
