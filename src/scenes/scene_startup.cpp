#include "scene_startup.h"


const struct scene kSceneStartup = {
    .setup = scene_startup_setup,
    .event = scene_startup_event,
    .frame = scene_startup_frame,
    .shutdown = scene_startup_shutdown,
};



static SDL_Texture *spinnerTexture = NULL;


SDL_AppResult scene_startup_frame(struct app *app)
{
    ImGui_ImplSDLRenderer3_NewFrame();
    ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();

    ImGui::SetNextWindowPos(ImVec2(0,0));
    ImGui::SetNextWindowSize(ImVec2(app->window_width, app->window_height));
    ImGui::Begin("main", NULL, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove);
    ImGui::Text("Hello, Man.");
    ImGui::End();

    ImGui::Render();

    SDL_SetRenderDrawColor(app->renderer, 0,0,0,255);
    SDL_RenderClear(app->renderer);
    ImGui_ImplSDLRenderer3_RenderDrawData(ImGui::GetDrawData(), app->renderer);


    SDL_FRect rect = {
        .x=app->window_width/2,
        .y=app->window_height/2,
        .w=24,
        .h=24,
    };
    unsigned ticks = SDL_GetTicks();
    float t = (SDL_GetTicks() % 500) / 500.0f;
    float angle = 360.0f * t;
    SDL_RenderTextureRotated(app->renderer, spinnerTexture, NULL, &rect, angle, NULL, SDL_FLIP_NONE);


    SDL_RenderPresent(app->renderer);

    return SDL_APP_CONTINUE;
}

SDL_AppResult scene_startup_setup(struct app *app)
{
    static SDL_Surface *surface = NULL;
    surface = IMG_Load("/home/wiggins/src/ffxiv-shop-manager/assets/loading.png");
    SDL_SetSurfaceColorKey(surface, true, SDL_MapSurfaceRGB(surface, 0, 0xFF, 0xFF));
    spinnerTexture = SDL_CreateTextureFromSurface(app->renderer, surface);
    SDL_DestroySurface(surface);
    return SDL_APP_CONTINUE;
}

void scene_startup_shutdown(struct app *app)
{

}

SDL_AppResult scene_startup_event(struct app *app, SDL_Event *event)
{
    ImGui_ImplSDL3_ProcessEvent(event);
    if (event->type == SDL_EVENT_QUIT) {
        return SDL_APP_SUCCESS;
    }
    return SDL_APP_CONTINUE;
}



