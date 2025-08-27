
#include "imgui.h"
#include "imgui_impl_sdl3.h"
#include "imgui_impl_sdlrenderer3.h"
#include <SDL3/SDL.h>

#include <stdbool.h>

#include <unistd.h>
#define printerr(S) write(2, (S), sizeof(S))
#define print(S)  write(1, (S), sizeof(S))


#define WINDOW_WIDTH 1280
#define WINDOW_HEIGHT 780

struct app {
    SDL_Window *window;
    SDL_Renderer *renderer;
    bool running;
};

bool setup(struct app *app);
void shutdown(struct app *app);
void frame(struct app *);

int main(int, char **)
{
    struct app app = {0};
    if (!setup(&app)) {
        return -1;
    }

    app.running = true;
    while (app.running) {
        frame(&app);
    }

    shutdown(&app);
}


void frame(struct app *app)
{
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        ImGui_ImplSDL3_ProcessEvent(&event);
        if (event.type == SDL_EVENT_QUIT) {
            app->running = false;
        }
    }

    ImGui_ImplSDLRenderer3_NewFrame();
    ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();

    ImGui::Begin("Hello");
    ImGui::Text("Hello, Man.");
    ImGui::End();

    ImGui::Render();
    SDL_SetRenderDrawColor(app->renderer, 0,0,0,255);
    SDL_RenderClear(app->renderer);
    ImGui_ImplSDLRenderer3_RenderDrawData(ImGui::GetDrawData(), app->renderer);
    SDL_RenderPresent(app->renderer);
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
