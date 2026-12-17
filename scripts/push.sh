#!/usr/bin/env bash
set -euo pipefail

PROJECT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"

trap 'echo "Docker image push failed." >&2' ERR

IMAGE="huseyinerennayir/sis-project-app"
TAG="${1:-v1.0}"

if [[ $# -gt 1 || ! "$TAG" =~ ^v[0-9]+\.[0-9]+(\.[0-9]+)?(-[A-Za-z0-9.-]+)?$ ]]; then
    echo "Usage: $0 [version-tag]" >&2
    exit 1
fi

docker info > /dev/null

TAGS=(--tag "$IMAGE:$TAG")

if [[ "$TAG" == "v1.0" ]]; then
    TAGS+=(--tag "$IMAGE:latest")
fi

docker buildx build \
    --platform linux/amd64,linux/arm64 \
    "${TAGS[@]}" \
    --push "$PROJECT_DIR"

echo "Docker image published successfully."
