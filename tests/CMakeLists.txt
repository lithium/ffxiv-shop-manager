cmake_minimum_required(VERSION 3.16)

project(ffxiv-shop-manager-tests)


enable_testing()
add_executable(test_struct_string test_struct_string.c
    ../src/struct_string.h
    ../src/struct_string.c
)
add_test(NAME test_struct_string COMMAND test_struct_string)
