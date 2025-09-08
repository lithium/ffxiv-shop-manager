cmake_minimum_required(VERSION 3.16)

project(ffxiv-shop-manager)

add_executable(ffxiv-shop-manager main.cpp
    struct_string.h
    allocator.h
    hashmap.h
    struct_string.c
    hashmap.c
    allocator_impl_libc.c
    allocator_impl_libc.h
    arena.h
    arena.c
    app.cpp
    app.h
    scenes/scene_startup.h
    scenes/scene_startup.cpp
    csv_reader.c
    struct_array.c
    struct_array.h
    csv_reader.h
    ioreader.h
    sheets/sheet_shopitem.h
    sheets/SheetManager.h
    sheets/SheetManager.c
    ioreader_impl_libc.h
    ioreader_impl_libc.c
    iobuffer.h
    iobuffer.c
    scenes/demo.cpp

    iowriter.h
    iowriter_impl_libc.h
    iowriter_impl_libc.c
    datfile.c
    datfile.h
    task.h
    task.c
    ini_reader.h
    ini_reader.c
    path.c
    path.h
    ioreader_impl_sdl3.h
    ioreader_impl_sdl3.c



)
target_link_libraries(ffxiv-shop-manager
    PRIVATE
    SDL3::SDL3
    SDL3_image::SDL3_image
    imgui
)



include(GNUInstallDirs)
install(TARGETS ffxiv-shop-manager
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
