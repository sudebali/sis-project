#!/usr/bin/env bash
# test.sh - Builds the test image and runs unit + integration tests
# against the running PostgreSQL container (start it with ./scripts/start.sh).
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"
ENV_FILE="$PROJECT_ROOT/.env"

log() {
  echo "[test] $*"
}

cleanup() {
  local exit_code=$?
  if [ "$exit_code" -ne 0 ]; then
    log "ERROR: tests failed (exit code $exit_code)"
  fi
}
trap cleanup EXIT

if [ ! -f "$ENV_FILE" ]; then
  log "ERROR: .env file not found. Run: cp .env.example .env"
  exit 1
fi
# shellcheck source=/dev/null
source "$ENV_FILE"

if [ -z "$(docker ps -q -f "name=^${DB_CONTAINER}$")" ]; then
  log "ERROR: PostgreSQL is not running. Run ./scripts/start.sh first"
  exit 1
fi

TEST_IMAGE="${APP_IMAGE}:test"
log "Building test image '$TEST_IMAGE' (build stage of the Dockerfile)..."
docker build -q --target build -t "$TEST_IMAGE" "$PROJECT_ROOT" >/dev/null

log "Running unit and integration tests..."
docker run --rm \
  --network "$NETWORK_NAME" \
  --env-file "$ENV_FILE" \
  -e LOG_FILE=/tmp/sis-test.log \
  "$TEST_IMAGE" \
  sh -c 'echo "--- unit tests ---" && build/unit_tests && echo "--- integration tests ---" && build/integration_tests'
log "All tests passed"
