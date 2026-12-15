#!/usr/bin/env bash
# start.sh - Starts the Student Information System environment
# Creates network + volume, starts PostgreSQL and waits until it is ready.
# Safe to run multiple times (idempotent).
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

if ! command -v docker >/dev/null 2>&1; then
  log "ERROR: docker command not found. Is Docker Desktop running?"
  exit 1
fi

# 1) Private bridge network
if docker network inspect "$NETWORK_NAME" >/dev/null 2>&1; then
  log "Network '$NETWORK_NAME' already exists"
else
  docker network create "$NETWORK_NAME" >/dev/null
  log "Created network '$NETWORK_NAME'"
fi

# 2) Named volume for database data
if docker volume inspect "$VOLUME_NAME" >/dev/null 2>&1; then
  log "Volume '$VOLUME_NAME' already exists"
else
  docker volume create "$VOLUME_NAME" >/dev/null
  log "Created volume '$VOLUME_NAME'"
fi

# 3) PostgreSQL container
if [ -n "$(docker ps -q -f "name=^${DB_CONTAINER}$")" ]; then
  log "PostgreSQL container '$DB_CONTAINER' is already running"
elif [ -n "$(docker ps -aq -f "name=^${DB_CONTAINER}$")" ]; then
  docker start "$DB_CONTAINER" >/dev/null
  log "Started existing PostgreSQL container '$DB_CONTAINER'"
else
  docker run -d \
    --name "$DB_CONTAINER" \
    --network "$NETWORK_NAME" \
    -v "$VOLUME_NAME":/var/lib/postgresql \
    -e POSTGRES_USER="$POSTGRES_USER" \
    -e POSTGRES_PASSWORD="$POSTGRES_PASSWORD" \
    -e POSTGRES_DB="$POSTGRES_DB" \
    postgres:latest >/dev/null
  log "Created PostgreSQL container '$DB_CONTAINER'"
fi

# 4) Wait for database readiness
log "Waiting for PostgreSQL to be ready..."
retries=30
until docker exec "$DB_CONTAINER" pg_isready -h localhost -U "$POSTGRES_USER" -d "$POSTGRES_DB" >/dev/null 2>&1; do
  retries=$((retries - 1))
  if [ "$retries" -le 0 ]; then
    log "ERROR: PostgreSQL did not become ready in time"
    exit 1
  fi
  sleep 1
done
log "PostgreSQL is ready"

# 5) Build the application image from our Dockerfile
log "Building application image '${APP_IMAGE}:${APP_TAG}'..."
docker build -q -t "${APP_IMAGE}:${APP_TAG}" "$PROJECT_ROOT" >/dev/null
log "Image '${APP_IMAGE}:${APP_TAG}' is ready"

# 6) Run the application container on the same network
log "Running application container '$APP_CONTAINER'..."
docker run --rm \
  --name "$APP_CONTAINER" \
  --network "$NETWORK_NAME" \
  --env-file "$ENV_FILE" \
  "${APP_IMAGE}:${APP_TAG}" help
log "Done. System is up."
