#!/usr/bin/env bash
set -euo pipefail

PROJECT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"

docker info > /dev/null

had_network=false
had_db=false
db_was_running=false
phase="startup"

if docker network inspect sis-network > /dev/null 2>&1; then
    had_network=true
fi

if docker container inspect sis-db > /dev/null 2>&1; then
    had_db=true
    db_was_running="$(docker inspect --format '{{.State.Running}}' sis-db)"
fi

if docker container inspect sis-app > /dev/null 2>&1; then
    echo "Error: sis-app already exists." >&2
    exit 1
fi

cleanup() {
    local exit_code=$?

    if [ "$exit_code" -ne 0 ]; then

        if [ "$phase" = "startup" ]; then
            echo "Startup failed. Cleaning up..." >&2
        else
            echo "Application execution failed (exit code: $exit_code)." >&2
            echo "Cleaning up temporary resources..." >&2
        fi

        if docker container inspect sis-app > /dev/null 2>&1; then
            docker rm -f sis-app || echo "Application cleanup failed." >&2
        fi

        if docker container inspect sis-db > /dev/null 2>&1; then
            if [ "$had_db" = false ]; then
                docker stop sis-db && docker rm sis-db ||
                    echo "Database cleanup failed." >&2
            elif [ "$db_was_running" = false ]; then
                docker stop sis-db || echo "Database stop failed." >&2
            fi
        fi

        if [ "$had_network" = false ]; then
            if docker network inspect sis-network > /dev/null 2>&1; then
                docker network rm sis-network ||
                    echo "Network cleanup failed." >&2
            fi
        fi

        echo "Database volume was not removed."
    fi

    exit "$exit_code"
}

trap cleanup EXIT
trap 'exit 130' INT
trap 'exit 143' TERM

"$PROJECT_DIR/scripts/db-setup.sh"
"$PROJECT_DIR/scripts/wait-for-db.sh"

echo "Building SIS application image..."
docker build -t sis-project-app:dev "$PROJECT_DIR"

mkdir -p "$PROJECT_DIR/logs"

echo "Starting Student Information System..."

phase="application"

docker run --rm -i \
    --name sis-app \
    --network sis-network \
    --env-file "$PROJECT_DIR/.env" \
    -v "$PROJECT_DIR/logs:/app/logs" \
    sis-project-app:dev "$@"
