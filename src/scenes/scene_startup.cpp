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


static bool versions_table(struct app *app)
{
    int shop_count = array_length(app->sheetManager.SpecialShop);
    int column_count = 3;

    ImGui::Begin("SpecialShop", NULL);

    if (ImGui::BeginTable("SpecialShops", column_count, ImGuiTableFlags_Resizable)) {

        ImGui::TableSetupColumn("#", ImGuiTableColumnFlags_WidthFixed, 25.0);
        ImGui::TableSetupColumn("Name");
        ImGui::TableSetupColumn("Count");
        ImGui::TableHeadersRow();

        ImGuiListClipper clipper;
        clipper.Begin(shop_count);
        while (clipper.Step()) {
            for (int i=clipper.DisplayStart; i < clipper.DisplayEnd; i++) {
                struct SpecialShop *shop = app->sheetManager.SpecialShop + i;
                ImGui::TableNextRow();

                ImGui::TableNextColumn();
                ImGui::Text("%zu", shop->id);

                ImGui::TableNextColumn();
                if (shop->name.data && shop->name.length) {
                    ImGui::TextUnformatted(shop->name.data, shop->name.data + shop->name.length);
                }
            }
        }
        ImGui::EndTable();
    }

    ImGui::End();

    return true;
}

static bool items_table(struct app *app)
{
    int item_count = array_length(app->sheetManager.Item);
    int column_count = 5;

    ImGui::Begin("Item", NULL);

    if (ImGui::BeginTable("Items", column_count, ImGuiTableFlags_Resizable)) {
        ImGui::TableSetupColumn("#", ImGuiTableColumnFlags_WidthFixed, 25.0);
        ImGui::TableSetupColumn("Name");
        ImGui::TableSetupColumn("UI Category");
        ImGui::TableSetupColumn("Search Category");
        ImGui::TableSetupColumn("Description");
        ImGui::TableHeadersRow();

        ImGuiListClipper clipper;
        clipper.Begin(item_count);
        while(clipper.Step()) {
            for (int i=clipper.DisplayStart; i < clipper.DisplayEnd; i++) {
                struct Item *item = app->sheetManager.Item + i;
                hashmap_key32 key = hashmap_hash32(item->uiCategoryId);
                struct ItemUICategory *uiCategory = (struct ItemUICategory *)hashmap_get(&(app->sheetManager.ItemUICategoryIndex), key);
                struct ItemSearchCategory *searchCategory = (struct ItemSearchCategory *)hashmap_get(&(app->sheetManager.ItemSearchCategoryIndex), hashmap_hash32(item->searchCategoryId));

                ImGui::TableNextRow();

                ImGui::TableNextColumn();
                ImGui::Text("%zu", item->id);

                ImGui::TableNextColumn();
                ImGui::TextUnformatted(item->name.data, item->name.data + item->name.length);

                ImGui::TableNextColumn();
                if (uiCategory) {
                    ImGui::TextUnformatted(uiCategory->name.data, uiCategory->name.data + uiCategory->name.length);
                }

                ImGui::TableNextColumn();
                if (searchCategory) {
                    ImGui::TextUnformatted(searchCategory->name.data, searchCategory->name.data + searchCategory->name.length);
                }

                ImGui::TableNextColumn();
                ImGui::TextUnformatted(item->description.data, item->description.data + item->description.length);
            }
        }
        ImGui::EndTable();
    }

    ImGui::End();

    return true;
}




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
