#pragma once

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include "imgui.h"
#include "imgui_impl_sdl3.h"
#include "imgui_impl_sdlrenderer3.h"

#include "../app.h"
extern "C" {
#include "../sheets/SheetManager.h"
}


SDL_AppResult scene_startup_frame(struct app *app);
SDL_AppResult scene_startup_setup(struct app *app);
void scene_startup_shutdown(struct app *app);
SDL_AppResult scene_startup_event(struct app *app, SDL_Event *event);


extern const struct scene kSceneStartup;
