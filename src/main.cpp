
#include "imgui.h"
#include "imgui_impl_sdl3.h"
#include "imgui_impl_sdlrenderer3.h"
#include <SDL3/SDL.h>

#include <stdbool.h>

#include <unistd.h>
#define printerr(S) write(2, (S), sizeof(S))


#define WINDOW_WIDTH 1280
#define WINDOW_HEIGHT 780

#include "app.h"

static bool setup(struct app *app);
static void shutdown(struct app *app);

#include "screens/screen_init.h"


// should be in enum app_state order
static struct screen screens[] = {
    { // kAppState_Init
        .setup = screen_init_setup,
        .frame = screen_init_frame,
        .shutdown = screen_init_shutdown,
    },
};
static struct app app = {0};


#define countof(a)   (sizeof(a) / sizeof(*(a)))


int main(int, char **)
{
    app.window_width = WINDOW_WIDTH;
    app.window_height = WINDOW_HEIGHT;
    app_initialize(&app, screens, countof(screens));

    if (!setup(&app)) {
        return -1;
    }

    app.running = true;

    // start state
    app.screens[0].setup(&app);

    while (app.running) {
        app_dispatch_frame(&app);
    }

    shutdown(&app);
}


bool setup(struct app *app)
{
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD)) {
        printerr("Error: SDL_Init(): ");
        return false;
    }

    app->window = SDL_CreateWindow("ffxiv-shop-manager", WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE);
    if (!app->window) {
        printerr("Error: SDL_CreateWindow()");
        return false;
    }

    app->renderer = SDL_CreateRenderer(app->window, NULL);
    SDL_SetRenderVSync(app->renderer, 1);

    if (!app->renderer) {
        printerr("Error: SDL_CreateRenderer()");
        return false;
    }

    SDL_ShowWindow(app->window);

    ImGui::CreateContext();
    ImGui_ImplSDL3_InitForSDLRenderer(app->window, app->renderer);
    ImGui_ImplSDLRenderer3_Init(app->renderer);

    return true;
}

void shutdown(struct app *app)
{
    ImGui_ImplSDLRenderer3_Shutdown();
    ImGui_ImplSDL3_Shutdown();
    ImGui::DestroyContext();

    SDL_DestroyRenderer(app->renderer);
    SDL_DestroyWindow(app->window);
    SDL_Quit();
}
