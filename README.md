# Student Information System (SIS)

![CI](https://github.com/sudebali/sis-project/actions/workflows/ci.yml/badge.svg)

A command-line **Student Information System** written in **C++17**. It stores student records in **PostgreSQL** and runs in two **Docker** containers that are managed with **Bash scripts** (no Docker Compose).

System Programming term project — Sude Naz Balı (230304031), Fenerbahçe University.

## Docker Hub

Application image: [sudebali/sis-project-app](https://hub.docker.com/r/sudebali/sis-project-app)

```bash
docker pull sudebali/sis-project-app:latest
```

## Features

- **CRUD:** add, list, update and delete students (id, name, surname, department, email)
- **PostgreSQL** access with **libpqxx**; every write runs inside a **transaction** (commit / rollback)
- **Input validation** before any database access (id, names, department code, email format)
- **Error handling** with clear messages (duplicate id/email, unknown id, bad input, connection errors)
- **Logging** of every command and error to `logs/sis.log`
- **Bash orchestration:** `start.sh`, `stop.sh`, `reset.sh`, `status.sh`, `push.sh`, `test.sh` — idempotent and shellcheck clean
- **16 automated tests** (10 unit + 6 integration) and a **GitHub Actions** CI pipeline
- Small, non-root runtime image (multi-stage build, ~30 MB)

## Architecture

```
                 your computer (Docker)
 ┌──────────────────────────────────────────────────────┐
 │                 sis-network (bridge)                  │
 │  ┌─────────────────┐        ┌─────────────────────┐  │
 │  │ sis-app         │  SQL   │ sis-postgres        │  │
 │  │ C++ CLI (sis)   │ ─────► │ official postgres   │  │
 │  │ libpqxx         │        │ image               │  │
 │  └─────────────────┘        └──────────┬──────────┘  │
 │                                        │             │
 │                               sis-pgdata (volume)    │
 └──────────────────────────────────────────────────────┘
        ▲
   ./sis <command>   ·   ./scripts/*.sh
```

- `sis-postgres` — official `postgres` image; data is kept in the named volume `sis-pgdata`
- `sis-app` — built from this repository's `Dockerfile`; runs one command and exits
- Both containers are on the private bridge network `sis-network`; the app reaches the database by its container name

## Quick start

Requirements: Docker (Docker Desktop on macOS/Windows), Git, Bash. See [INSTALL.md](INSTALL.md) for details.

```bash
git clone https://github.com/sudebali/sis-project.git
cd sis-project
cp .env.example .env

./scripts/start.sh
./sis add --id 1001 --name Ali --surname Yilmaz --dept CSE --email ali@school.edu
./sis list
./sis update --id 1001 --email ali.yilmaz@school.edu
./sis delete --id 1001
./scripts/stop.sh
```

See [MANUAL.md](MANUAL.md) for every command and option.

## Scripts

| Script | What it does |
|---|---|
| `scripts/start.sh` | Creates network and volume (if missing), starts PostgreSQL, waits with `pg_isready`, builds and runs the app image |
| `scripts/stop.sh` | Stops and removes containers and network (keeps the data volume) |
| `scripts/reset.sh` | Like `stop.sh`, and also deletes the data volume |
| `scripts/status.sh` | Shows container, network and volume status |
| `scripts/push.sh <version>` | Builds for linux/amd64 + linux/arm64 and pushes `<version>` and `latest` to Docker Hub |
| `scripts/test.sh` | Runs unit and integration tests in Docker (PostgreSQL must be running) |
| `./sis <command>` | Runs a CLI command inside the app container |

All scripts use `set -euo pipefail`, a `trap` for error reporting, read settings from `.env`, and pass `shellcheck`.

## Testing

```bash
./scripts/start.sh
./scripts/test.sh
```

- `tests/test_validator.cpp` — 10 unit tests for input validation
- `tests/test_repository.cpp` — 6 integration tests against the real PostgreSQL container

The CI workflow (`.github/workflows/ci.yml`) runs on every push and pull request: shellcheck, checks that no `docker-compose.yml` exists, runs `start.sh` twice (idempotency), runs all tests, does a full CRUD smoke test, then `stop.sh` and `reset.sh`.

## Project structure

```
.
├── CMakeLists.txt          # sis_core library, sis app, unit_tests, integration_tests
├── Dockerfile              # multi-stage build (build stage also builds the tests)
├── .env.example            # settings template (copy to .env)
├── sis                     # wrapper: runs a CLI command in the app container
├── include/                # Database, Student, StudentRepository, Validator, Logger
├── src/                    # implementations + main.cpp (CLI)
├── tests/                  # TestFramework.hpp, unit and integration tests
├── scripts/                # start, stop, reset, status, push, test
└── .github/workflows/ci.yml
```

## Documentation

- [INSTALL.md](INSTALL.md) — installation and troubleshooting
- [MANUAL.md](MANUAL.md) — user manual
- [Project Wiki](https://github.com/sudebali/sis-project/wiki) — weekly progress notes

## License

[MIT](LICENSE)
