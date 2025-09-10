#include "scene_discovery.h"



const struct scene kSceneDiscovery = {
    .setup = scene_discovery_setup,
    .event = scene_discovery_event,
    .frame = scene_discovery_frame,
    .shutdown = scene_discovery_shutdown,
};



SDL_AppResult scene_discovery_setup(struct app *app)
{
    return SDL_APP_CONTINUE;
}

void scene_discovery_shutdown(struct app *app)
{

}

SDL_AppResult scene_discovery_event(struct app *app, SDL_Event *event)
{
    ImGui_ImplSDL3_ProcessEvent(event);
    if (event->type == SDL_EVENT_QUIT) {
        return SDL_APP_SUCCESS;
    }
    return SDL_APP_CONTINUE;
}

bool items_table(struct app *app); // demo.cpp

bool window_specialshop(struct app *app);

SDL_AppResult scene_discovery_frame(struct app *app)
{
    ImGui_ImplSDLRenderer3_NewFrame();
    ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();


    items_table(app);
    window_specialshop(app);


    // render ImGuI
    SDL_SetRenderDrawColor(app->renderer, 0,0,0,255);
    SDL_RenderClear(app->renderer);
    ImGui::Render();
    ImGui_ImplSDLRenderer3_RenderDrawData(ImGui::GetDrawData(), app->renderer);

    SDL_RenderPresent(app->renderer);
    return SDL_APP_CONTINUE;
}
