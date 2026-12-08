# Student Information System (SIS)

## Project Overview

This project is an individual term project for the
System Programming course at Fenerbahce University.

The aim is to develop a C++ command-line Student
Information System using PostgreSQL and Docker containers.

## Technologies

- C++
- Ubuntu 24.04 LTS
- PostgreSQL
- libpqxx
- Docker
- Bash Scripting
- CMake
- Git and GitHub
- GitHub Actions
- ShellCheck

## Planned Features

- Add student records
- List student records
- Update student information
- Delete student records
- Database transaction management
- Input validation
- Error handling and logging
- Unit and integration testing

## Project Structure

- src/ : C++ source files
- include/ : Header files
- scripts/ : Bash orchestration scripts
- tests/ : Unit and integration tests

## Development Schedule

- Week 1: Project setup and planning
- Week 2: Docker and Bash orchestration
- Week 3: Application development, testing and documentation

## Project Status

Currently under development - Week 2.

## License

This project is licensed under the MIT License.

## Docker Hub

- Repository: https://hub.docker.com/r/huseyinerennayir/sis-project-app
- Current version: v0.2.0
- Supported platforms: linux/amd64 and linux/arm64

### Pull the application image

docker pull huseyinerennayir/sis-project-app:v0.2.0

### Docker Management Scripts

- start.sh: Start the system.
- stop.sh: Stop the system while preserving database data.
- status.sh: Display Docker resource status.
- db-setup.sh: Configure database infrastructure.
- wait-for-db.sh: Check PostgreSQL readiness.

Docker orchestration is implemented. C++ database connectivity
and CRUD operations are planned for Week 3.
