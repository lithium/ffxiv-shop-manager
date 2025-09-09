#pragma once

#include <stdbool.h>
#include <SDL3/SDL_iostream.h>

#include "iostream.h"

struct iostream_sdl {
    bool valid;
    SDL_IOStream *sdl_iostream;
    struct iostream as_iostream;
};

void iostream_sdl_init(struct iostream_sdl *ioreader_sdl3, SDL_IOStream *sdl_iostream);
ssize_t iostream_sdl_read(void *dest, size_t count, void *ctx);
ssize_t iostream_sdl_write(void *src, size_t count, void *ctx);
ssize_t iostream_sdl_seek(size_t count, enum iostream_seek_pos position, void *ctx);
bool iostream_sdl_close(void *ctx);
struct iostream *iostream_sdl_from_file(struct iostream_sdl *ioreader_sdl3, const char *file, const char *mode);
