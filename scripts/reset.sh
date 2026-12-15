#!/usr/bin/env bash
# reset.sh - Removes the SIS containers, network AND the database volume.
# WARNING: all student data is deleted. Safe to run multiple times (idempotent).
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"
ENV_FILE="$PROJECT_ROOT/.env"

log() {
  echo "[reset] $*"
}

cleanup() {
  local exit_code=$?
  if [ "$exit_code" -ne 0 ]; then
    log "ERROR: reset.sh failed (exit code $exit_code)"
  fi
}
trap cleanup EXIT

if [ ! -f "$ENV_FILE" ]; then
  log "ERROR: .env file not found. Run: cp .env.example .env"
  exit 1
fi
# shellcheck source=/dev/null
source "$ENV_FILE"

log "Removing containers, network and volume '$VOLUME_NAME' (all data will be deleted)"

# Containers and network: same steps as stop.sh
"$SCRIPT_DIR/stop.sh"

# Named volume with the database files
if docker volume inspect "$VOLUME_NAME" >/dev/null 2>&1; then
  docker volume rm "$VOLUME_NAME" >/dev/null
  log "Removed volume '$VOLUME_NAME'"
else
  log "Volume '$VOLUME_NAME' not found (skipping)"
fi

log "Done. Run ./scripts/start.sh to start with an empty database."
