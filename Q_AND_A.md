# Technical Questions and Answers

## Why Docker?
To provide a consistent and isolated execution environment.

## Why two containers?
To separate the application from the PostgreSQL database.

## What is a Docker network?
It enables communication between containers.

## What is a Docker volume?
It preserves database data outside the container lifecycle.

## What is CRUD?
Create, Read, Update and Delete.

## What is libpqxx?
A C++ library for communicating with PostgreSQL.

## What is a transaction?
A group of database operations managed as a logical unit.

## What is rollback?
Reverting uncommitted database changes after a failure.

## Why parameterized SQL?
To separate SQL statements from input values and prevent SQL injection.

## What is idempotency?
Repeated execution without unintended additional effects.

## What is ShellCheck?
A static analysis tool for shell scripts.

## What is CI?
Automated building and testing of source code.

## Unit versus integration tests?
Unit tests verify individual functions.
Integration tests verify cooperation between components.

## What is a pull request?
A request to review and merge branch changes.

## Why use environment variables?
To configure database credentials outside the source code.

## What is logging?
Recording application operations and errors.

## Stop versus reset?
Stop preserves the database volume.
Reset removes it after confirmation.
