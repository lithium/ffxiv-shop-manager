cmake_minimum_required(VERSION 3.16)

project(ffxiv-shop-manager)

add_executable(ffxiv-shop-manager main.cpp
    struct_string.h
    allocator.h
    strhashmap.h
    struct_string.c
    strhashmap.c
    allocator_impl_libc.c
    ringbuffer.h
    ringbuffer.c
    allocator_impl_libc.h
    arena.h
    arena.c
    app.cpp
    app.h
    screens/screen_init.h
    screens/screen_init.cpp
    csv_reader.c
    struct_array.c
    struct_array.h
    csv_reader.h
)
target_link_libraries(ffxiv-shop-manager
    PRIVATE
    SDL3::SDL3
    SDL3_image::SDL3_image
    imgui
)


enable_testing()
add_executable(test_struct_string test_struct_string.c
    struct_string.h
    struct_string.c
)
add_test(NAME test_struct_string COMMAND test_struct_string)



include(GNUInstallDirs)
install(TARGETS ffxiv-shop-manager
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
