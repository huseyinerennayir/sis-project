#!/usr/bin/env bash
set -euo pipefail

PROJECT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"

"$PROJECT_DIR/scripts/db-setup.sh"
"$PROJECT_DIR/scripts/wait-for-db.sh"

echo "Building SIS application image..."
docker build -t sis-project-app:dev "$PROJECT_DIR"

echo "Starting Student Information System..."
docker run --rm \
    --name sis-app \
    --network sis-network \
    --env-file "$PROJECT_DIR/.env" \
    sis-project-app:dev
