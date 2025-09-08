#include "scene_startup.h"

#include "SDL3/SDL_filesystem.h"

extern "C" {
#include "../sheets/SheetManager.h"
#include "../task.h"
#include "../path.h"
#include "../allocator_impl_libc.h"
}

const struct scene kSceneStartup = {
    .setup = scene_startup_setup,
    .event = scene_startup_event,
    .frame = scene_startup_frame,
    .shutdown = scene_startup_shutdown,
};


static SDL_Texture *spinnerTexture = NULL;

static const size_t csv_input_buffer_size = 0x100;
static char *csv_input_buffer = NULL;
static bool csv_input_looks_valid = false;
static struct arena scratch = {0};
static void ask_for_csv_dir(struct app *app);


static struct task load_data_task = {0};
static int load_data_main(struct task *task, void *ctx)
{
    struct app *app = (struct app *)ctx;


    app_load_preferences(app, scratch);
    //app_load_datfile(app, &scratch);

    // struct string dirname = struct_string("/home/wiggins/src/ffxiv-shop-manager/.xiv-cache");
    // SheetManager_loadFromCsv(&(app->sheetManager), dirname);

    return 0;
}


SDL_AppResult scene_startup_setup(struct app *app)
{
    arena_init(&scratch, 0x1000, &kLibcAllocator);
    csv_input_buffer = arena_new(&scratch, char, csv_input_buffer_size);
    csv_input_buffer[0] = 0;


    // load assets
    static SDL_Surface *surface = NULL;
    surface = IMG_Load("/home/wiggins/src/ffxiv-shop-manager/assets/loading.png");
    SDL_SetSurfaceColorKey(surface, true, SDL_MapSurfaceRGB(surface, 0, 0xFF, 0xFF));
    spinnerTexture = SDL_CreateTextureFromSurface(app->renderer, surface);
    SDL_DestroySurface(surface);


    SheetManager_init(&(app->sheetManager), app->allocator);

    task_init(&load_data_task, struct_string("ffxiv-shop-manager-loader"), load_data_main, app);
    task_start(&load_data_task);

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
    if (!load_data_task.finished && task_try_finished(&load_data_task)) {
        SDL_Log("Thread Done only once!!");
        if (!app->datfileLoaded) {
            memcpy(csv_input_buffer, app->prefs.csvs_dir.data, app->prefs.csvs_dir.length);
        } else {
            // TODO: transition to new scene
        }
    }


    ImGui_ImplSDLRenderer3_NewFrame();
    ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();

    ImGui::SetNextWindowPos(ImVec2(0,0));
    ImGui::SetNextWindowSize(ImVec2(app->window_width, app->window_height));

    ImGui::Begin("main", NULL, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoNavFocus);
    if (load_data_task.finished) {
        ask_for_csv_dir(app);
    } else {
        ImGui::Text("Loading...");
    }
    ImGui::End();


    // render ImGuI
    SDL_SetRenderDrawColor(app->renderer, 0,0,0,255);
    SDL_RenderClear(app->renderer);
    ImGui::Render();
    ImGui_ImplSDLRenderer3_RenderDrawData(ImGui::GetDrawData(), app->renderer);


    if (!load_data_task.finished) {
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


void check_csv_input_dir(struct arena arena) {
    struct string items_path = path_join(struct_string0(csv_input_buffer), struct_string("Item.csv"), &arena);
    SDL_PathInfo info = {.size = 0};
    bool exists = SDL_GetPathInfo(items_path.data, &info) && info.size > 0;
    csv_input_looks_valid = exists;
}

#include <SDL3/SDL_dialog.h>
static void dialogfile_callback(void *userdata, const char * const *filelist, int filter)
{
    int foo = 42;
    if (*filelist) {
        struct string path = struct_string0(*filelist);
        memcpy(csv_input_buffer, path.data, path.length+1);
        check_csv_input_dir(scratch);
    }
}


void ask_for_csv_dir(struct app *app)
{
    ImGui::Text("No datfile found.");
    if (ImGui::InputText("CSVs Directory", csv_input_buffer, csv_input_buffer_size, 0, NULL, NULL)) {
        check_csv_input_dir(scratch);
    }
    ImGui::SameLine();
    if (ImGui::Button("Browse...")) {
        SDL_ShowOpenFolderDialog(dialogfile_callback, app, app->window, csv_input_buffer, false);
    }

    if (csv_input_looks_valid) {
        ImGui::Button("Generate datfile");
    } else {
        ImGui::Text("Does not seem like a valid CSV directory.");
    }
}
