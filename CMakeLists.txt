
cmake_minimum_required(VERSION 3.20)

project(cstore VERSION 0.1.0 LANGUAGES C)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

set(CMAKE_C_FLAGS_DEBUG "-g -O0 -fsanitize=address,undefined")
set(CMAKE_EXE_LINKER_FLAGS_DEBUG "-fsanitize=address,undefined")

add_executable(cstore "src/main.c")

add_executable(ex1 "exercises/Step 2 - Pointers & Memory/ex1.c"
        "exercises/Step 2 - Pointers & Memory/ex1.h")

add_executable(ex2 "exercises/Step 2 - Pointers & Memory/ex2.c"
        "exercises/Step 2 - Pointers & Memory/ex2.h")

add_executable(ex3 "exercises/Step 2 - Pointers & Memory/ex3.c"
        "exercises/Step 2 - Pointers & Memory/ex3.h")

add_executable(ex4 "exercises/Step 2 - Pointers & Memory/ex4.c"
        "exercises/Step 2 - Pointers & Memory/ex4.h")

add_executable(ex5 "exercises/Step 2 - Pointers & Memory/ex5.c"
        "exercises/Step 2 - Pointers & Memory/ex5.h")

add_executable(ex6 "exercises/Step 2 - Pointers & Memory/ex6.c"
        "exercises/Step 2 - Pointers & Memory/ex6.h")

add_executable(ex7 "exercises/Step 2 - Pointers & Memory/ex7_bugs.c"
        "exercises/Step 2 - Pointers & Memory/ex7_bugs.h")
target_compile_options(ex7 PRIVATE -Wno-error)

target_compile_options(cstore PRIVATE
        -Wall
        -Wextra
        -Werror
        -g
        -O0
        -fsanitize=address,undefined
)

target_link_options(cstore PRIVATE
        -fsanitize=address,undefined
)
