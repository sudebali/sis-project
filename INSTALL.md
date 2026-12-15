# Installation Guide

This guide explains how to install and run the Student Information System (SIS) from scratch.

## 1. Requirements

| Tool | Why | Check |
|---|---|---|
| **Docker** (Docker Desktop on macOS / Windows, Docker Engine on Linux) | Runs the PostgreSQL and application containers | `docker --version` |
| **Git** | Downloads the project | `git --version` |
| **Bash** | Runs the orchestration scripts | `bash --version` |

- **macOS:** install Docker Desktop from docker.com (choose *Apple Silicon* or *Intel*) and drag it into **Applications**. Git comes with the Xcode Command Line Tools (`xcode-select --install`).
- **Linux:** install Docker Engine and add your user to the `docker` group.
- **Windows:** use WSL2 (Ubuntu) together with Docker Desktop, and run all commands inside the WSL2 terminal.

No C++ compiler or PostgreSQL installation is needed on your computer: both are inside the Docker images.

## 2. Get the code

```bash
git clone https://github.com/sudebali/sis-project.git
cd sis-project
```

## 3. Configure

```bash
cp .env.example .env
```

`.env` holds all settings. You can keep the defaults; for real use, change `POSTGRES_PASSWORD`.

| Variable | Default | Meaning |
|---|---|---|
| `POSTGRES_USER` | `sis_user` | Database user |
| `POSTGRES_PASSWORD` | `change_me` | Database password |
| `POSTGRES_DB` | `sis_db` | Database name |
| `DB_HOST` | `sis-postgres` | Database host (the PostgreSQL container name) |
| `DB_PORT` | `5432` | Database port |
| `NETWORK_NAME` | `sis-network` | Private Docker bridge network |
| `VOLUME_NAME` | `sis-pgdata` | Named volume for database files |
| `DB_CONTAINER` | `sis-postgres` | PostgreSQL container name |
| `APP_CONTAINER` | `sis-app` | Application container name |
| `APP_IMAGE` | `sudebali/sis-project-app` | Application image name |
| `APP_TAG` | `latest` | Application image tag |

`.env` is listed in `.gitignore` and is never committed.

## 4. Start

Make sure Docker is running (on macOS the whale icon in the menu bar is steady), then:

```bash
./scripts/start.sh
```

`start.sh` will:

1. create the network `sis-network` and the volume `sis-pgdata` if they do not exist,
2. start the `postgres` container (or reuse it),
3. wait until the database answers `pg_isready`,
4. build the application image from the `Dockerfile` and run it once.

The first run downloads images and compiles the program, which can take a few minutes. Later runs are fast. Running `start.sh` again is safe (idempotent).

## 5. Verify

```bash
./scripts/status.sh      # containers, network, volume
./sis db-check           # connects to PostgreSQL and checks the students table
./scripts/test.sh        # 16 unit + integration tests
```

## 6. Use

```bash
./sis add --id 1001 --name Ali --surname Yilmaz --dept CSE --email ali@school.edu
./sis list
```

See [MANUAL.md](MANUAL.md) for all commands.

## 7. Stop / reset

```bash
./scripts/stop.sh    # removes containers and network, keeps the data
./scripts/reset.sh   # removes containers, network AND all data
```

## 8. Use the published image (optional)

The application image is on Docker Hub, built for both `linux/amd64` and `linux/arm64`:

```bash
docker pull sudebali/sis-project-app:latest
```

`start.sh` builds the image locally from the `Dockerfile`; maintainers publish new versions with `./scripts/push.sh v1.0`.

## Troubleshooting

| Problem | Solution |
|---|---|
| `docker: command not found` | Open a **new** terminal window after installing Docker Desktop, and make sure Docker Desktop is running. |
| `Cannot connect to the Docker daemon` | Start Docker Desktop and wait until it is ready. |
| Docker Desktop freezes on macOS | Make sure it runs from the **Applications** folder, not from the downloaded `.dmg` or the Desktop. |
| `.env file not found` | Run `cp .env.example .env` in the project folder. |
| `PostgreSQL did not become ready in time` | Run `./scripts/status.sh`, then `docker logs sis-postgres`; try `./scripts/stop.sh` and `./scripts/start.sh` again. |
| `Error: cannot connect to the database` | PostgreSQL is not running: run `./scripts/start.sh`. |
| Want a clean database | `./scripts/reset.sh` then `./scripts/start.sh`. |
| `permission denied` when running a script | `chmod +x sis scripts/*.sh` |
