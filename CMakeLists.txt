cmake_minimum_required(VERSION 3.20)
project(cstore VERSION 0.1.0 LANGUAGES C)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

set(CMAKE_C_FLAGS_DEBUG "-g -O0 -fsanitize=address,undefined -fno-sanitize-recover=undefined")
set(CMAKE_EXE_LINKER_FLAGS_DEBUG "-fsanitize=address,undefined")

# Strict warnings, shared by all project targets (not the exercises).
add_library(cstore_warnings INTERFACE)
target_compile_options(cstore_warnings INTERFACE -Wall -Wextra -Werror)

# Everything except main.
add_library(cstore_core STATIC src/buffer.c)
target_include_directories(cstore_core PUBLIC src)
target_link_libraries(cstore_core PUBLIC cstore_warnings)

# The server.
add_executable(cstore src/main.c)
target_link_libraries(cstore PRIVATE cstore_core)

# Tests.
enable_testing()
add_executable(test_buffer tests/test_buffer.c)
target_link_libraries(test_buffer PRIVATE cstore_core)
add_test(NAME buffer COMMAND test_buffer)

# Learning exercises (optional).
option(BUILD_EXERCISES "Build the learning exercises" ON)
if(BUILD_EXERCISES)
    add_subdirectory(exercises)
endif()