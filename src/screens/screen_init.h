#ifndef SCREEN_INIT_H
#define SCREEN_INIT_H

#include "../app.h"

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include "imgui.h"
#include "imgui_impl_sdl3.h"
#include "imgui_impl_sdlrenderer3.h"

void screen_init_frame(struct app *app);
void screen_init_setup(struct app *app);
void screen_init_shutdown(struct app *app);

#endif
