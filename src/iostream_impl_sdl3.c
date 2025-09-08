#include "iostream_impl_sdl3.h"

void iostream_sdl_init(struct iostream_sdl *iors, SDL_IOStream *sdl_iostream)
{
    memset(iors, 0, sizeof(struct iostream_sdl));
    iors->sdl_iostream = sdl_iostream;
    iors->as_iostream.read = iostream_sdl_read;
    iors->as_iostream.ctx = iors;
    iors->valid = true;
}
bool iostream_sdl_close(struct iostream_sdl *iors)
{
    if (iors->sdl_iostream) {
        SDL_CloseIO(iors->sdl_iostream);
    }
    memset(iors, 0, sizeof(struct iostream_sdl));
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
