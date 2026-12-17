#!/usr/bin/env bash
set -euo pipefail

PROJECT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"

trap 'echo "Reset failed. Check Docker resources." >&2' ERR

echo "WARNING: All SIS database records will be deleted."

read -r -p "Continue? (yes/no): " confirmation

if [[ "$confirmation" != "yes" ]]; then
    echo "Reset cancelled."
    exit 0
fi

"$PROJECT_DIR/scripts/stop.sh"

if docker volume inspect sis-db-data > /dev/null 2>&1; then
    docker volume rm sis-db-data
else
    echo "Database volume does not exist."
fi

echo "SIS reset completed successfully."
