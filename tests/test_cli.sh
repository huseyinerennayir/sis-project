#!/usr/bin/env bash
set -euo pipefail

PROJECT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
IMAGE="${1:-sis-project-app:test}"

mkdir -p "$PROJECT_DIR/logs"
LOG_DIR="$(mktemp -d "$PROJECT_DIR/logs/cli-test.XXXXXX")"

NETWORK="sis-cli-test-$$"
DATABASE="sis-cli-db-$$"

cleanup() {
    docker rm -f -v "$DATABASE" >/dev/null 2>&1 || true
    docker network rm "$NETWORK" >/dev/null 2>&1 || true
    rm -rf -- "$LOG_DIR"
}

trap cleanup EXIT

docker network create "$NETWORK" >/dev/null

docker run -d --rm \
    --name "$DATABASE" \
    --network "$NETWORK" \
    --network-alias sis-db \
    -e POSTGRES_USER=sis_test \
    -e POSTGRES_PASSWORD=test_only \
    -e POSTGRES_DB=sis_test \
    postgres:latest >/dev/null

for ((i=1; i<=60; i++)); do
    if docker exec "$DATABASE" \
        pg_isready -h 127.0.0.1 \
        -U sis_test -d sis_test >/dev/null 2>&1; then
        break
    fi

    if [ "$i" -eq 60 ]; then
        echo "Test database is not ready."
        exit 1
    fi

    sleep 1
done

run_expect() {
    local expected_code="$1"
    local expected_message="$2"
    shift 2

    local output
    local code=0

    output="$(docker run --rm -i \
        --network "$NETWORK" \
        -e POSTGRES_USER=sis_test \
        -e POSTGRES_PASSWORD=test_only \
        -e POSTGRES_DB=sis_test \
        -v "$LOG_DIR:/app/logs" \
        "$IMAGE" "$@" 2>&1)" || code=$?

    if [ "$code" -ne "$expected_code" ] ||
       [[ "$output" != *"$expected_message"* ]]; then
        echo "FAILED: $*"
        echo "$output"
        return 1
    fi

    echo "PASSED: $*"
}

run_expect 0 "Student added successfully." \
    add --id 1001 --name Ali --surname Yilmaz \
    --dept CSE --email ali@school.edu

run_expect 1 "Student ID already exists." \
    add --id 1001 --name Ali --surname Yilmaz \
    --dept CSE --email ali@school.edu

run_expect 1 "Invalid email format." \
    update --id 1001 --email invalid

printf 'no\n' | run_expect 0 "Deletion cancelled." \
    delete --id 1001

run_expect 0 "1001 | Ali | Yilmaz | CSE | ali@school.edu" \
    list

run_expect 0 "Student updated successfully." \
    update --id 1001 --name Mehmet

run_expect 0 "1001 | Mehmet | Yilmaz | CSE | ali@school.edu" \
    list

run_expect 1 "Student not found." \
    update --id 9999 --name Ali

printf 'yes\n' | run_expect 1 "Student not found." \
    delete --id 9999

printf 'yes\n' | run_expect 0 "Student deleted successfully." \
    delete --id 1001

run_expect 0 "No students found." list

run_expect 1 "Invalid command." random

grep -Fq "[ERROR] Duplicate student ID." "$LOG_DIR/sis.log"
grep -Fq "[INFO] Deletion cancelled." "$LOG_DIR/sis.log"
grep -Fq "[ERROR] Invalid input or command." "$LOG_DIR/sis.log"

if grep -Eq 'test_only|ali@school.edu' "$LOG_DIR/sis.log"; then
    echo "FAILED: Sensitive information found in logs."
    exit 1
fi

echo "Logging and privacy checks: PASSED"
echo "All CLI tests PASSED."
