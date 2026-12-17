#!/usr/bin/env bash
set -euo pipefail

docker info > /dev/null

for container in sis-app sis-db; do
    if docker container inspect "$container" > /dev/null 2>&1; then
        docker stop "$container"

        if docker container inspect "$container" > /dev/null 2>&1; then
            docker rm "$container"
        fi
    else
        echo "$container does not exist."
    fi
done

if docker network inspect sis-network > /dev/null 2>&1; then
    docker network rm sis-network
fi

echo "SIS stopped successfully."
echo "Database volume preserved."
