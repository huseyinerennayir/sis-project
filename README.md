# Student Information System (SIS)

System Programming Individual Term Project

## Project Overview

A C++17 command-line Student Information System
using PostgreSQL, libpqxx, Docker and Bash scripting.

## Features

- Add, list, update and delete student records.
- Input validation and parameterized SQL queries.
- Database transactions and rollback.
- Persistent database storage.
- Error handling and persistent logging.
- Automated unit, integration and CLI tests.
- GitHub Actions continuous integration.

## Technologies

- C++17
- PostgreSQL
- libpqxx
- Ubuntu 24.04
- Docker
- Bash
- CMake and CTest
- Git and GitHub
- GitHub Actions
- ShellCheck

## System Architecture

The application consists of two Docker containers:

- sis-app: C++ command-line application.
- sis-db: Official PostgreSQL database.

Both containers communicate through the private
sis-network bridge network.

Database records are stored in the sis-db-data
named volume.

Docker Compose is not used.

## Getting Started

See [INSTALL.md](INSTALL.md) for installation instructions
and [MANUAL.md](MANUAL.md) for usage examples.

## Management Scripts

| Script | Purpose |
|---|---|
| start.sh | Prepare infrastructure, build and run the application |
| stop.sh | Stop the system while preserving database data |
| status.sh | Display Docker resource status |
| reset.sh | Remove resources and database data after confirmation |
| push.sh | Build and publish the Docker image |
| db-setup.sh | Prepare database infrastructure |
| wait-for-db.sh | Check PostgreSQL readiness |

## Basic Usage

```sh
./scripts/start.sh list
./scripts/status.sh
./scripts/stop.sh
```

## Testing

- 10 unit tests
- 10 PostgreSQL integration tests
- 12 CLI test scenarios
- Logging and privacy checks
- System lifecycle and persistence tests
- ShellCheck verification

All 32 automated test scenarios passed during
development and GitHub Actions verification.

## Continuous Integration

GitHub Actions automatically builds and tests
the application on Ubuntu 24.04.

https://github.com/huseyinerennayir/sis-project/actions

## Docker Hub

https://hub.docker.com/r/huseyinerennayir/sis-project-app

Verified development image: v0.4.0-issue21-test

Supported platforms:
- linux/amd64
- linux/arm64

## Release v1.0

Final release tags: v1.0 and latest.

The release includes all CRUD operations,
persistent logging, database transactions,
32 automated test scenarios and Ubuntu CI verification.

See [DEMO.md](DEMO.md) for the demonstration steps.
See [Q_AND_A.md](Q_AND_A.md) for technical explanations.

## Project Structure

- src/: C++ implementation
- include/: Header files
- scripts/: Bash orchestration
- tests/: Automated tests
- .github/workflows/: CI configuration

## Project Management

- main: Stable releases
- develop: Development integration
- feature/*: Individual development tasks

Issues, milestones, pull requests, self-reviews,
GitHub Projects and Wiki are used to track progress.

## License

See the LICENSE file.

## References and Development Assistance

See [REFERENCES.md](REFERENCES.md).
