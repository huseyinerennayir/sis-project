#!/usr/bin/env bash
set -euo pipefail

docker info > /dev/null

echo "=== Container Status ==="

for container in sis-app sis-db; do
    if docker container inspect "$container" > /dev/null 2>&1; then
        docker container inspect \
            --format '{{.Name}}: {{.State.Status}}' "$container"
    else
        echo "$container: not created"
    fi
done

echo "=== Network Status ==="

if docker network inspect sis-network > /dev/null 2>&1; then
    echo "sis-network: exists"
else
    echo "sis-network: not created"
fi

echo "=== Volume Status ==="

if docker volume inspect sis-db-data > /dev/null 2>&1; then
    echo "sis-db-data: exists"
else
    echo "sis-db-data: not created"
fi
