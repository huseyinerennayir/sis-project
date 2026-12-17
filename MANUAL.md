# Student Information System - User Manual

## 1. Start the Application

    ./scripts/start.sh

The application displays available CLI commands.

## 2. Add a Student (Create)

    ./scripts/start.sh add \
      --id 1001 \
      --name Ali \
      --surname Yilmaz \
      --dept CSE \
      --email ali@school.edu

All five fields are required.
Student IDs must be unique.

## 3. List Students (Read)

    ./scripts/start.sh list

Records are displayed in the following format:

    ID | Name | Surname | Department | Email

## 4. Update a Student (Update)

    ./scripts/start.sh update \
      --id 1001 --email ali.yilmaz@school.edu

Multiple fields can also be updated:

    ./scripts/start.sh update \
      --id 1001 \
      --name Mehmet \
      --dept "Industrial Engineering"

Unspecified fields remain unchanged.
The student ID identifies the existing record.

## 5. Delete a Student (Delete)

    ./scripts/start.sh delete --id 1001

Type yes to confirm deletion.
Type no to cancel.

## 6. Input Validation

- Student IDs must contain only digits.
- Required fields must not be empty.
- Email addresses must have a valid basic format.
- Duplicate student IDs are rejected.
- Invalid commands and options are rejected.

## 7. Error Handling

Examples of application messages:

- Student ID already exists.
- Student not found.
- Invalid email format.
- Invalid command.
- Database connection failed.
- Database operation failed.

Exit code 0 indicates successful execution or
a cancelled deletion.

Exit code 1 indicates an application error.

## 8. Logging

    tail -n 20 logs/sis.log

Logs contain UTC timestamps and INFO or ERROR levels.
They record application operations and errors.
Database passwords are not intentionally logged.

## 9. System Management

Display Docker resources:

    ./scripts/status.sh

Stop the system while preserving student records:

    ./scripts/stop.sh

Restart and list existing records:

    ./scripts/start.sh list

## 10. Reset the Database

    ./scripts/reset.sh

WARNING: Confirming with yes permanently deletes
all database records by removing the named volume.

Type no to cancel.

Use stop.sh instead of reset.sh when database
records must be preserved.

## 11. Docker Hub Publishing

Publishing requires Docker Hub authentication
and permission to write to the repository.

    docker login

Publish a development test version:

    ./scripts/push.sh v0.4.0-issue21-test

Publish the final release:

    ./scripts/push.sh v1.0

The final release command publishes both v1.0
and latest for linux/amd64 and linux/arm64.

Repository:
https://hub.docker.com/r/huseyinerennayir/sis-project-app

## 12. Data Storage and Safety

PostgreSQL stores records in sis-db-data.
The application and database communicate through
sis-network.

Parameterized SQL queries, transaction management
and input validation protect database operations.

Stopping the application does not delete records.
Resetting the database removes stored records.

Use fictional student information for testing.
