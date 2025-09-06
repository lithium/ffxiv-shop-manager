#include "scene_startup.h"

extern "C" {
#include "../sheets/SheetManager.h"
}

const struct scene kSceneStartup = {
    .setup = scene_startup_setup,
    .event = scene_startup_event,
    .frame = scene_startup_frame,
    .shutdown = scene_startup_shutdown,
};


static SDL_Texture *spinnerTexture = NULL;


SDL_Mutex *test_mutex = NULL;
bool test_thread_finished = false;
static int TestThread(void *ctx)
{
    struct app *app = (struct app *)ctx;
    SDL_LockMutex(test_mutex);

    struct string dirname = struct_string("/home/wiggins/src/ffxiv-shop-manager/.xiv-cache");
    SheetManager_loadFromCsv(&(app->sheetManager), dirname);

    SDL_UnlockMutex(test_mutex);
    return 0;
}


SDL_AppResult scene_startup_setup(struct app *app)
{
    // load assets
    static SDL_Surface *surface = NULL;
    surface = IMG_Load("/home/wiggins/src/ffxiv-shop-manager/assets/loading.png");
    SDL_SetSurfaceColorKey(surface, true, SDL_MapSurfaceRGB(surface, 0, 0xFF, 0xFF));
    spinnerTexture = SDL_CreateTextureFromSurface(app->renderer, surface);
    SDL_DestroySurface(surface);

    SheetManager_init(&(app->sheetManager), app->allocator);

    test_mutex = SDL_CreateMutex();
    SDL_Thread *thread = SDL_CreateThread(TestThread, "TestThread", app);
    if (thread) {
        SDL_DetachThread(thread);
    }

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


bool versions_table(struct app *app);
bool items_table(struct app *app);

SDL_AppResult scene_startup_frame(struct app *app)
{
    if (!test_thread_finished && SDL_TryLockMutex(test_mutex)) {
        SDL_Log("Thread Done only once!!");
        test_thread_finished = true;
        SDL_UnlockMutex(test_mutex);
    }


    ImGui_ImplSDLRenderer3_NewFrame();
    ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();

    ImGui::SetNextWindowPos(ImVec2(0,0));
    ImGui::SetNextWindowSize(ImVec2(app->window_width, app->window_height));

    if (test_thread_finished) {
        ImGui::Begin("main");
        ImGui::End();
        versions_table(app);
        items_table(app);
    } else {
        ImGui::Begin("main", NULL, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoNavFocus);
        ImGui::Text("Loading...");
        ImGui::End();
    }


    // render ImGuI
    SDL_SetRenderDrawColor(app->renderer, 0,0,0,255);
    SDL_RenderClear(app->renderer);
    ImGui::Render();
    ImGui_ImplSDLRenderer3_RenderDrawData(ImGui::GetDrawData(), app->renderer);


    if (!test_thread_finished) {
        SDL_FRect rect = {
            .x=app->window_width/2 - 12,
            .y=app->window_height/2 - 12,
            .w=24,
            .h=24,
        };
        unsigned ticks = SDL_GetTicks();
        float t = (ticks % 500) / 500.0f;
        float angle = 360.0f * t;
        SDL_RenderTextureRotated(app->renderer, spinnerTexture, NULL, &rect, angle, NULL, SDL_FLIP_NONE);
    }

    SDL_RenderPresent(app->renderer);

    return SDL_APP_CONTINUE;
}
