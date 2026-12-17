#!/usr/bin/env bash
set -euo pipefail

PROJECT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"

docker info > /dev/null

if [ ! -f "$PROJECT_DIR/.env" ]; then
    echo "Error: .env file not found."
    exit 1
fi

if ! docker network inspect sis-network > /dev/null 2>&1; then
    docker network create --driver bridge sis-network
fi

if ! docker volume inspect sis-db-data > /dev/null 2>&1; then
    docker volume create sis-db-data
fi

if docker container inspect sis-db > /dev/null 2>&1; then
    docker start sis-db
else
    docker run -d \
        --name sis-db \
        --network sis-network \
        --env-file "$PROJECT_DIR/.env" \
        -v sis-db-data:/var/lib/postgresql \
        postgres:latest
fi

echo "Database infrastructure is ready."
