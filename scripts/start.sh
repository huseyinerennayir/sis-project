#!/usr/bin/env bash

set -euo pipefail

PROJECT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"

echo "Building SIS application image..."
docker build -t sis-project-app:dev "$PROJECT_DIR"

echo "Starting Student Information System..."
docker run --rm --name sis-app sis-project-app:dev
