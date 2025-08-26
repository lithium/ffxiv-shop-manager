cmake_minimum_required(VERSION 3.16)

project(ffxiv-shop-manager LANGUAGES C)

add_executable(ffxiv-shop-manager main.c
    struct_string.h
    allocator.h
    strhashmap.h
    struct_string.c
    strhashmap.c
    allocator_libc_impl.c
    ringbuffer.h
    ringbuffer.c
    allocator_libc.h
    arena.h
    arena.c
)
target_link_libraries(ffxiv-shop-manager
    PRIVATE
    SDL3::SDL3
    imgui
)

include(GNUInstallDirs)
install(TARGETS ffxiv-shop-manager
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
