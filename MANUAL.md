# User Manual

All commands go through the `./sis` wrapper in the repository root. Start the system first with `./scripts/start.sh`.

## Commands

| Command | Description |
|---|---|
| `./sis add --id N --name NAME --surname SURNAME --dept DEPT --email EMAIL` | Add a student (all options required) |
| `./sis list` | List all students ordered by ID |
| `./sis update --id N [--name X] [--surname X] [--dept X] [--email X]` | Change one or more fields |
| `./sis delete --id N` | Delete a student |

### Examples

```
./sis add --id 1001 --name Ali --surname Yilmaz --dept CSE --email ali@school.edu
./sis list
./sis update --id 1001 --email ali.yilmaz@school.edu
./sis delete --id 1001
```

## Validation rules

| Field | Rule |
|---|---|
| ID | Required, digits only, positive, at most 9 digits, unique |
| Name, surname | Required, at most 50 characters, letters, spaces, hyphen and apostrophe |
| Department | Required, at most 30 characters, letters, digits, spaces and hyphen |
| Email | Required, valid format, at most 100 characters, unique |

## Exit codes

| Code | Meaning |
|---|---|
| 0 | Success |
| 1 | Runtime or database error (duplicate, missing record, no connection) |
| 2 | Usage or validation error |

## Transactions

Every write runs in a database transaction. If anything fails, the transaction is rolled back and nothing is changed.

## Logs

Operations and errors are written with timestamps to `/var/log/sis.log` inside the application container:

```
docker exec sis-app cat /var/log/sis.log
```

## Managing the system

| Command | Effect |
|---|---|
| `./scripts/start.sh` | Start everything (safe to repeat) |
| `./scripts/status.sh` | Show containers, network and volume |
| `./scripts/stop.sh` | Stop and remove containers and network, keep the data |
| `./scripts/reset.sh` | Remove everything including the data volume |
| `./scripts/test.sh [all|unit|integration]` | Run the tests |
| `./scripts/push.sh [tag]` | Push the image to Docker Hub (needs `DOCKERHUB_USER` in `.env` and `docker login`) |

Data survives `stop.sh` and restarts because it lives in the named volume `sis-pgdata`.
