
#include "imgui.h"
#include "imgui_impl_sdl3.h"
#include "imgui_impl_sdlrenderer3.h"
#include <SDL3/SDL.h>

#define SDL_MAIN_USE_CALLBACKS
#include <SDL3/SDL_main.h>

#include <stdbool.h>







#define WINDOW_WIDTH 1280
#define WINDOW_HEIGHT 780

#include "app.h"
#include "screens/screen_init.h"


static struct app app = {0};
static struct screen screens[] = {
    { // kAppState_Init
        .setup = screen_init_setup,
        .event = screen_init_event,
        .frame = screen_init_frame,
        .shutdown = screen_init_shutdown,
    },
};
static const size_t screen_count = sizeof(screens) / sizeof(struct screen);



SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[])
{

    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD)) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error: SDL_Init(): %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    app.window = SDL_CreateWindow("ffxiv-shop-manager", WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE);
    if (!app.window) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error: SDL_CreateWindow(): %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    app.renderer = SDL_CreateRenderer(app.window, NULL);
    SDL_SetRenderVSync(app.renderer, 1);

    if (!app.renderer) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error: SDL_CreateRenderer(): %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    SDL_ShowWindow(app.window);

    ImGui::CreateContext();
    ImGui_ImplSDL3_InitForSDLRenderer(app.window, app.renderer);
    ImGui_ImplSDLRenderer3_Init(app.renderer);


    // initialize app state
    *appstate = &app;
    app.window_width = WINDOW_WIDTH;
    app.window_height = WINDOW_HEIGHT;
    app_initialize(&app, screens, screen_count);
    app.screens[0].setup(&app);

    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event)
{
    struct app *app = (struct app *)appstate;
    struct screen *screen = app->screens + app->active_screen_idx;
    if (screen && screen->event)
        return screen->event(app, event);
    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void *appstate)
{
    struct app *app = (struct app *)appstate;
    struct screen *screen = app->screens + app->active_screen_idx;
    if (screen && screen->frame)
        return screen->frame(app);
    return SDL_APP_CONTINUE;
}


void SDL_AppQuit(void *appstate, SDL_AppResult result)
{
    struct app *app = (struct app *)appstate;
    ImGui_ImplSDLRenderer3_Shutdown();
    ImGui_ImplSDL3_Shutdown();
    ImGui::DestroyContext();

    SDL_DestroyRenderer(app->renderer);
    SDL_DestroyWindow(app->window);
    SDL_Quit();
}
