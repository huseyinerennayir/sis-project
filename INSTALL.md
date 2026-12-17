# Installation Guide

## 1. Requirements

- Ubuntu 24.04 or macOS with Docker Desktop
- Git
- Docker Engine or Docker Desktop
- Docker Buildx
- Bash
- Internet connection

The Dockerfile installs the required C++ compiler,
CMake and libpqxx inside the application image.

Docker Compose is not required.

## 2. Clone the Repository

    git clone https://github.com/huseyinerennayir/sis-project.git
    cd sis-project

Use the main branch for the final stable release.

## 3. Verify Docker

    docker --version
    docker info
    docker buildx version

Docker must be running before starting the system.

## 4. Configure Environment Variables

If .env does not already exist:

    cp .env.example .env
    chmod 600 .env
    nano .env

Required variables:

- POSTGRES_USER
- POSTGRES_PASSWORD
- POSTGRES_DB

Replace the example password with a strong password.

Do not commit or publish the .env file.
Existing database volumes retain their original
database credentials.

## 5. Script Permissions

If necessary, make the scripts executable:

    chmod +x scripts/*.sh tests/*.sh

## 6. Start the System

    ./scripts/start.sh

The script prepares the Docker network and volume,
starts PostgreSQL, waits for database readiness,
builds the application and displays CLI usage.

## 7. Verify Installation

    ./scripts/start.sh list
    ./scripts/status.sh

An empty database displays "No students found."

## 8. Run Unit Tests

    docker build -t sis-project-app:test .
    docker run --rm --entrypoint ctest \
      sis-project-app:test --test-dir /app/build \
      --output-on-failure --no-tests=error -LE integration

Integration, CLI and lifecycle tests are executed
automatically by GitHub Actions in a test environment.

See .github/workflows/ci.yml for test commands.

Lifecycle tests include destructive database reset
operations. Run them only with disposable test data.

## 9. Stop the System

    ./scripts/stop.sh

Database records remain stored in the named volume.

## 10. Troubleshooting

Docker unavailable:
Start Docker Desktop or Docker Engine.

Database connection failure:
Check Docker status and .env configuration.

Permission denied:
Verify script execution permissions.

Database status:
    ./scripts/status.sh

Application logs:
    tail -n 20 logs/sis.log

See MANUAL.md for application usage.
