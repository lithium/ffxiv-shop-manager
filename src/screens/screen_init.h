#pragma once

#include "../app.h"

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include "imgui.h"
#include "imgui_impl_sdl3.h"
#include "imgui_impl_sdlrenderer3.h"

SDL_AppResult screen_init_frame(struct app *app);
SDL_AppResult screen_init_setup(struct app *app);
void screen_init_shutdown(struct app *app);
SDL_AppResult screen_init_event(struct app *app, SDL_Event *event);
