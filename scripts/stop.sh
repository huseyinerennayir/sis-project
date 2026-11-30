#!/usr/bin/env bash

set -euo pipefail

docker info > /dev/null

if docker container inspect sis-app > /dev/null 2>&1; then
    docker rm -f sis-app
    echo "SIS container stopped and removed."
else
    echo "SIS container is not running."
fi
