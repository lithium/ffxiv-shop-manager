#pragma once

#include <SDL3/SDL.h>
#include "imgui.h"
#include "imgui_impl_sdl3.h"
#include "imgui_impl_sdlrenderer3.h"

#include "../app.h"

extern "C" {
}


SDL_AppResult scene_discovery_frame(struct app *app);
SDL_AppResult scene_discovery_setup(struct app *app);
void scene_discovery_shutdown(struct app *app);
SDL_AppResult scene_discovery_event(struct app *app, SDL_Event *event);


extern const struct scene kSceneDiscovery;
