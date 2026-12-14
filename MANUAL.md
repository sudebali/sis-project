# User Manual

The Student Information System (SIS) is used from the terminal with the `./sis` command, run from the project folder. Start the system first with `./scripts/start.sh` (see [INSTALL.md](INSTALL.md)).

```
./sis <command> [--option value ...]
```

## Commands

### add — add a new student

```bash
./sis add --id 1001 --name Ali --surname Yilmaz --dept CSE --email ali@school.edu
```

All five options are required.

```
[sis] Student 1001 added
```

### list — show all students

```bash
./sis list
```

```
ID      NAME           SURNAME        DEPT      EMAIL
1001    Ali            Yilmaz         CSE       ali@school.edu
1002    Sude           Bali           CENG      sude@school.edu
2 student(s)
```

Students are sorted by id. If the table is empty: `No students found.`

### update — change a student

```bash
./sis update --id 1001 --email ali.yilmaz@school.edu
./sis update --id 1001 --name Mehmet --dept CENG
```

`--id` is required. Give at least one of `--name`, `--surname`, `--dept`, `--email`; only those fields change.

```
[sis] Student 1001 updated
```

### delete — remove a student

```bash
./sis delete --id 1001
```

```
[sis] Student 1001 deleted
```

### db-check — test the database connection

```bash
./sis db-check
```

```
[sis] Connected to database 'sis_db' at sis-postgres:5432
[sis] Table 'students' is ready
```

### help

```bash
./sis help
```

## Options and validation rules

Input is checked **before** anything is sent to the database.

| Option | Rule | Stored as |
|---|---|---|
| `--id` | Whole number greater than 0 (up to 9 digits) | number |
| `--name`, `--surname` | 1–100 characters; letters (Turkish letters allowed), spaces, `-` and `'`; no digits | as typed, surrounding spaces removed |
| `--dept` | 2–10 letters or digits | UPPER CASE (`ceng` → `CENG`) |
| `--email` | `name@domain.tld` format | lower case (`Ali@School.EDU` → `ali@school.edu`) |

Each id and each email can belong to only one student.

## Error messages

| Message | Meaning |
|---|---|
| `missing required option --surname` | A required option was not given |
| `id must be a positive number: 'abc'` | `--id` is not a positive whole number |
| `name may only contain letters, spaces, '-' and '''` | Digits or symbols in a name |
| `dept must be 2-10 characters (e.g. CSE)` | Department code too short or too long |
| `invalid email address: 'ali@'` | Email format is wrong |
| `unknown option '--age'` | Option does not exist |
| `nothing to update: give at least one of ...` | `update` without any field to change |
| `a student with the same id or email already exists` | Duplicate id or email; nothing was saved (transaction rolled back) |
| `student 9999 not found` | `update` / `delete` with an id that does not exist |
| `cannot connect to the database` | PostgreSQL is not running — run `./scripts/start.sh` |
| `unknown command 'xyz'` | Command does not exist — see `./sis help` |

The program exits with code `0` on success and `1` on any error, so it can be used in scripts.

## Logs

Every command is written to `logs/sis.log` in the project folder:

```
2026-12-09T16:47:56Z [INFO] add: student 1003 (ayse@school.edu)
2026-12-09T16:47:56Z [ERROR] add: invalid input: name may only contain letters, spaces, '-' and ''': 'Ali3'
2026-12-09T16:47:57Z [INFO] list: 2 student(s)
```

Times are in UTC. `logs/` is not committed to Git.

```bash
tail -f logs/sis.log     # follow the log live
```

## Managing the system

| Command | Effect |
|---|---|
| `./scripts/start.sh` | Start everything (safe to run again) |
| `./scripts/status.sh` | Show what is running |
| `./scripts/stop.sh` | Stop and remove containers and network — **data is kept** |
| `./scripts/reset.sh` | Stop everything and **delete all data** |
| `./scripts/test.sh` | Run the automated tests |

Data lives in the Docker volume `sis-pgdata`, so students are still there after `stop.sh` and `start.sh`. Only `reset.sh` deletes them.

## Example session

```bash
./scripts/start.sh
./sis add --id 1001 --name Ali --surname Yilmaz --dept CSE --email ali@school.edu
./sis add --id 1002 --name Sude --surname Bali --dept ceng --email sude@school.edu
./sis list
./sis update --id 1001 --email ali.yilmaz@school.edu
./sis delete --id 1002
./sis list
./scripts/stop.sh
```
