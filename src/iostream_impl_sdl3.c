#include "iostream_impl_sdl3.h"
#include <assert.h>

void iostream_sdl_init(struct iostream_sdl *iors, SDL_IOStream *sdl_iostream)
{
    memset(iors, 0, sizeof(struct iostream_sdl));
    iors->sdl_iostream = sdl_iostream;
    iors->as_iostream.read = iostream_sdl_read;
    iors->as_iostream.write = iostream_sdl_write;
    iors->as_iostream.seek = iostream_sdl_seek;
    iors->as_iostream.close = iostream_sdl_close;
    iors->as_iostream.ctx = iors;
    iors->valid = true;
}

ssize_t iostream_sdl_read(void *dest, size_t count, void *ctx)
{
    struct iostream_sdl *iors = (struct iostream_sdl *)ctx;
    return SDL_ReadIO(iors->sdl_iostream, dest, count);
}
ssize_t iostream_sdl_write(void *src, size_t count, void *ctx)
{
    struct iostream_sdl *iors = (struct iostream_sdl *)ctx;
    return SDL_WriteIO(iors->sdl_iostream, src, count);
}
ssize_t iostream_sdl_seek(size_t count, enum iostream_seek_pos position, void *ctx)
{
    struct iostream_sdl *iors = (struct iostream_sdl *)ctx;
    SDL_IOWhence whence;
    switch (position) {
        case iostream_seek_pos_start:
            whence = SDL_IO_SEEK_SET;
            break;
        case iostream_seek_pos_current:
            whence = SDL_IO_SEEK_CUR;
            break;
        case iostream_seek_pos_end:
            whence = SDL_IO_SEEK_END;
            break;
        default:
            assert(false);
    }
    return SDL_SeekIO(iors->sdl_iostream, count, whence);
}
bool iostream_sdl_close(void *ctx)
{
    struct iostream_sdl *iors = (struct iostream_sdl *)ctx;
    return SDL_CloseIO(iors->sdl_iostream);
}

struct iostream *iostream_sdl_from_file(struct iostream_sdl *iors, const char *file, const char *mode)
{
    SDL_IOStream *sdlios = SDL_IOFromFile(file, mode);
    if (sdlios == NULL) {
        iors->valid = false;
        return NULL;
    }

    iostream_sdl_init(iors, sdlios);
    return &iors->as_iostream;
}
