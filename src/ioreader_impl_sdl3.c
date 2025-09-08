#include "ioreader_impl_sdl3.h"

void ioreader_sdl3_init(struct ioreader_sdl3 *iors, SDL_IOStream *sdl_iostream)
{
    memset(iors, 0, sizeof(struct ioreader_sdl3));
    iors->sdl_iostream = sdl_iostream;
    iors->as_ioreader.read = ioreader_sdl3_read;
    iors->as_ioreader.ctx = iors;
    iors->valid = true;
}
bool ioreader_sdl3_close(struct ioreader_sdl3 *iors)
{
    if (iors->sdl_iostream) {
        SDL_CloseIO(iors->sdl_iostream);
    }
    memset(iors, 0, sizeof(struct ioreader_sdl3));
}

ssize_t ioreader_sdl3_read(void *dest, size_t count, void *ctx)
{
    struct ioreader_sdl3 *iors = (struct ioreader_sdl3 *)ctx;
    return SDL_ReadIO(iors->sdl_iostream, dest, count);
}

struct ioreader *ioreader_sdl3_from_file(struct ioreader_sdl3 *iors, const char *file, const char *mode)
{
    SDL_IOStream *sdlios = SDL_IOFromFile(file, mode);
    if (sdlios == NULL) {
        iors->valid = false;
        return NULL;
    }

    ioreader_sdl3_init(iors, sdlios);
    return &(iors->as_ioreader);
}
