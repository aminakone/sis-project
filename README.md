# Student Information System (SIS)

![CI](https://github.com/aminakone/sis-project/actions/workflows/ci.yml/badge.svg)

A C++ command-line Student Information System that stores student records in PostgreSQL.
The whole system runs in Docker containers orchestrated by Bash scripts (no Docker Compose).
Individual term project for the System Programming course, by Aminata Kone.

## Features

- Add, list, update and delete students (ID, name, surname, department, email)
- PostgreSQL access through libpqxx; every write runs in a transaction (commit on success, rollback on error)
- Input validation with clear error messages and exit codes
- Logging of operations and errors
- Idempotent Bash orchestration: start, stop, reset, status, push
- Unit and integration tests, GitHub Actions CI

## Architecture

```
 host: ./sis wrapper  -- docker exec -->  sis-app (C++ CLI, libpqxx)
                                              |
                              private bridge network "sis-net", port 5432
                                              |
                                          sis-postgres (official postgres image)
                                              |
                                     named volume "sis-pgdata"
```

- **Database container:** official `postgres:latest`, data stored in the named volume `sis-pgdata`.
- **Application container:** built from this repository's `Dockerfile` (multi-stage build, Ubuntu 24.04).
- **Network:** private bridge network `sis-net`; the app reaches the database by the name `sis-postgres`.

## Quick start

```
git clone https://github.com/aminakone/sis-project.git
cd sis-project
./scripts/start.sh
./sis add --id 1001 --name Ali --surname Yilmaz --dept CSE --email ali@school.edu
./sis list
./sis update --id 1001 --email ali.yilmaz@school.edu
./sis delete --id 1001
./scripts/stop.sh
```

See [INSTALL.md](INSTALL.md) for requirements and [MANUAL.md](MANUAL.md) for every command.

## Scripts

| Script | What it does |
|---|---|
| `scripts/start.sh` | Creates network and volume if missing, starts PostgreSQL, waits with `pg_isready`, builds the app image, starts the app container. Safe to run repeatedly. |
| `scripts/stop.sh` | Removes the containers and the network, keeps the data volume. |
| `scripts/reset.sh` | Removes containers, network and the data volume (empty database). |
| `scripts/status.sh` | Shows container, network and volume status. |
| `scripts/test.sh` | Runs the unit and integration tests inside the app container. |
| `scripts/push.sh` | Builds, tags and pushes the image to Docker Hub. |

Configuration lives in `.env` (copy of `.env.example`, created automatically by `start.sh`).

## Tests

```
./scripts/start.sh
./scripts/test.sh
```

15 tests: 7 unit tests (validation) and 8 integration tests (CRUD against PostgreSQL, duplicates, missing records and transaction rollback).
CI runs shellcheck, starts the system with `start.sh`, runs the tests and a CLI smoke test on every push and pull request.

## Docker Hub

Public application image: https://hub.docker.com/r/aminakone/sis-project-app

```
docker pull aminakone/sis-project-app:v1.0
```

## Repository layout

```
src/        C++ sources (main, database, validation, logger)
include/    headers
tests/      unit and integration tests
scripts/    Bash orchestration scripts
.github/    GitHub Actions workflow
Dockerfile  multi-stage image for the application
```

## Workflow

Git Flow-like branching: `main`, `develop`, `feature/*`. All changes go through pull requests with a self-review checklist; issues and the project board track the work.

## License

MIT, see [LICENSE](LICENSE).
