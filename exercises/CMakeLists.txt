foreach(n 1 2 3 4 5 6)
    add_executable(ex${n} "Step 2 - Pointers & Memory/ex${n}.c")
endforeach()

add_executable(ex7 "Step 2 - Pointers & Memory/ex7_bugs.c")