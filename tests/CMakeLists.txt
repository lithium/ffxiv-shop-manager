cmake_minimum_required(VERSION 3.16)

project(ffxiv-shop-manager-tests)


enable_testing()
add_executable(test_struct_string test_struct_string.c
    run_test.h
    ../src/struct_string.h
    ../src/struct_string.c
)
add_test(NAME test_struct_string COMMAND test_struct_string)


add_executable(test_csv_reader test_csv_reader.c
    run_test.h
    ../src/struct_string.h
    ../src/struct_string.c
    ../src/struct_array.h
    ../src/struct_array.c
    ../src/allocator.h
    ../src/allocator_impl_libc.h
    ../src/allocator_impl_libc.c
    ../src/ioreader.h
    ../src/ioreader_impl_libc.h
    ../src/ioreader_impl_libc.c
    ../src/ioreader_impl_buffer.h
    ../src/ioreader_impl_buffer.c
    ../src/arena.h
    ../src/arena.c
    ../src/csv_reader.h
    ../src/csv_reader.c
)
add_test(NAME test_csv_reader COMMAND test_csv_reader)



add_executable(test_ini_reader test_ini_reader.c
    run_test.h
    ../src/struct_string.h
    ../src/struct_string.c
    ../src/allocator.h
    ../src/allocator_impl_libc.h
    ../src/allocator_impl_libc.c
    ../src/ioreader.h
    ../src/ioreader_impl_buffer.h
    ../src/ioreader_impl_buffer.c
    ../src/arena.h
    ../src/arena.c
    ../src/ini_reader.h
    ../src/ini_reader.c
)
add_test(NAME test_ini_reader COMMAND test_ini_reader)
