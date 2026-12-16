# Installation Guide

## Requirements

- Linux (Ubuntu 22.04 or newer recommended), or macOS / Windows with WSL2
- Docker Engine 24 or newer, able to run without sudo
- git and Bash
- Optional: shellcheck (to lint the scripts)

You do not need a C++ compiler or libpqxx on the host: the application is built inside Docker.

## 1. Install Docker (Ubuntu)

```
curl -fsSL https://get.docker.com | sudo sh
sudo usermod -aG docker $USER
newgrp docker
docker run hello-world
```

## 2. Get the code

```
git clone https://github.com/aminakone/sis-project.git
cd sis-project
```

## 3. Configure

```
cp .env.example .env
```

Edit `.env` and set a password in `POSTGRES_PASSWORD`. `.env` is git-ignored. If you skip this step, `start.sh` creates it from the template.

## 4. Start

```
./scripts/start.sh
```

The first run downloads the PostgreSQL image and builds the application image, which takes a few minutes. Running it again is safe.

## 5. Verify

```
./sis list
./scripts/status.sh
./scripts/test.sh
```

`./sis list` prints `No students.` on a fresh database, and the tests finish with `15 passed, 0 failed`.

## Stop and clean up

```
./scripts/stop.sh    # keeps the database volume
./scripts/reset.sh   # also deletes the database volume
```

## Troubleshooting

| Problem | Fix |
|---|---|
| `permission denied` on the Docker socket | Run `sudo usermod -aG docker $USER`, then log out and in (or `newgrp docker`). |
| `apt` says a release file is "not valid yet" during the build | The clock of the machine or VM is wrong. Correct it and rebuild. |
| `start.sh` reports PostgreSQL did not become ready | Check `docker logs sis-postgres`, then run `./scripts/reset.sh` and start again. |
| `cannot connect to the database` from `./sis` | Run `./scripts/start.sh` first. |
