#!/usr/bin/env bash
set -euo pipefail

echo "Waiting for PostgreSQL..."

for ((attempt=1; attempt<=30; attempt++)); do
    if docker exec sis-db sh -c 'pg_isready -h 127.0.0.1 -U "$POSTGRES_USER" -d "$POSTGRES_DB"' > /dev/null 2>&1; then
        echo "PostgreSQL is ready."
        exit 0
    fi
    sleep 1
done

echo "Error: PostgreSQL is not ready." >&2
exit 1
