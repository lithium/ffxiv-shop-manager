#pragma once

#include <stdbool.h>
#include <SDL3/SDL_iostream.h>

#include "ioreader.h"

struct ioreader_sdl3 {
    bool valid;
    SDL_IOStream *sdl_iostream;
    struct ioreader as_ioreader;
};

void ioreader_sdl3_init(struct ioreader_sdl3 *ioreader_sdl3, SDL_IOStream *sdl_iostream);
bool ioreader_sdl3_close(struct ioreader_sdl3 *ioreader_sdl3);
ssize_t ioreader_sdl3_read(void *dest, size_t count, void *ctx);
struct ioreader *ioreader_sdl3_from_file(struct ioreader_sdl3 *ioreader_sdl3, const char *file, const char *mode);
