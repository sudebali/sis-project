#!/usr/bin/env bash
# stop.sh - Stops and removes the SIS containers and network
# (the database volume is kept; use reset.sh to remove it)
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

log "TODO: stop and remove application container '${APP_CONTAINER}'"
log "TODO: stop and remove PostgreSQL container '${DB_CONTAINER}'"
log "TODO: remove Docker network '${NETWORK_NAME}'"
log "Done."
