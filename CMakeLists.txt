cmake_minimum_required(VERSION 3.16)

project(StudentInformationSystem LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(PkgConfig REQUIRED)
pkg_check_modules(PQXX REQUIRED IMPORTED_TARGET libpqxx)

add_executable(sis
    src/main.cpp
    src/database.cpp
    src/validation.cpp
    src/logger.cpp
)

target_include_directories(sis PRIVATE include)
target_link_libraries(sis PRIVATE PkgConfig::PQXX)

include(CTest)

if(BUILD_TESTING)
    add_executable(test_validation
        tests/test_validation.cpp
        src/validation.cpp
    )

    target_include_directories(test_validation PRIVATE include)

    foreach(test_case
        valid_student
        leading_zero_id
        empty_id
        invalid_id
        empty_name
        blank_name
        empty_surname
        empty_department
        empty_email
        invalid_email
    )
        add_test(
            NAME ${test_case}
            COMMAND test_validation ${test_case}
        )
    endforeach()
endif()

if(BUILD_TESTING)
    add_executable(test_database
        tests/test_database.cpp
        src/database.cpp
        src/validation.cpp
    )

    target_include_directories(test_database PRIVATE include)
    target_link_libraries(test_database PRIVATE PkgConfig::PQXX)

    foreach(test_case
        db_connection
        db_empty_list
        db_create_read
        db_duplicate_id
        db_update
        db_update_missing
        db_invalid_update
        db_delete
        db_delete_missing
        db_rollback
    )
        add_test(
            NAME ${test_case}
            COMMAND test_database ${test_case}
        )
        set_tests_properties(${test_case}
            PROPERTIES LABELS integration TIMEOUT 30
        )
    endforeach()
endif()
