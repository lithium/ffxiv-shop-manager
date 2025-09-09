#include "scene_startup.h"

#include "SDL3/SDL_filesystem.h"
#include <SDL3/SDL_dialog.h>

#include "../app.h"

extern "C" {
#include "../sheets.h"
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

static struct string datfile_name = struct_string(APP_DATFILE_NAME);

static SDL_Texture *spinnerTexture = NULL;

static const size_t input_buffer_size = 0x100;
static char *csv_input_buffer = NULL;
static bool csv_input_looks_valid = false;

static char *save_input_buffer = NULL;
static bool save_input_looks_valid = false;

static struct arena scratch = {0};

static void prompt_for_prefs(struct app *app);
static void check_csv_input_dir(struct arena arena);


static struct task load_data_task = {0};
static int load_data_main(struct task *task, void *ctx)
{
    struct app *app = (struct app *)ctx;

    app_load_preferences(app, scratch);
    app_load_datfile(app, scratch);

    return 0;
}

static struct task generate_datfile_task = {0};
static int generate_datfile_main(struct task *task, void *ctx)
{
    struct app *app = (struct app *)ctx;

    struct string csvs_dir = struct_string0(csv_input_buffer);
    if (sheets_build_from_csvs(&app->sheets, csvs_dir)) {
        struct string save_dir = struct_string0(save_input_buffer);
        app->prefs.save_dir = save_dir;
        struct string datfile_path = path_join(save_dir, datfile_name, &scratch);
        sheets_save_datfile(&app->sheets, datfile_path);
    }

    return 0;
}

SDL_AppResult scene_startup_setup(struct app *app)
{
    arena_init(&scratch, 0x1000, &kLibcAllocator);
    csv_input_buffer = arena_new(&scratch, char, input_buffer_size);
    csv_input_buffer[0] = 0;

    save_input_buffer = arena_new(&scratch, char, input_buffer_size);
    save_input_buffer[0] = 0;

    const char *env_base_dir = SDL_getenv("SHOPMANAGER_BASEDIR");
    if (env_base_dir) {
        app->base_path = struct_string0(env_base_dir);
    } else {
        app->base_path = struct_string0(SDL_GetBasePath());
    }

    // load texture assets
    char *sp = scratch.sp;

    struct string loading_path = path_join(app->base_path, struct_string("assets/loading.png"), &scratch);
    SDL_IOStream *sdlio = SDL_IOFromFile(loading_path.data, "r");
    SDL_Surface *surface = IMG_Load_IO(sdlio, true);
    SDL_SetSurfaceColorKey(surface, true, SDL_MapSurfaceRGB(surface, 0, 0xFF, 0xFF));
    spinnerTexture = SDL_CreateTextureFromSurface(app->renderer, surface);
    SDL_DestroySurface(surface);

    scratch.sp = sp;


    task_init(&generate_datfile_task, struct_string("ffxiv-shopmanager-datfile"), generate_datfile_main, app);
    task_init(&load_data_task, struct_string("ffxiv-shopmanager-loader"), load_data_main, app);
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

SDL_AppResult scene_startup_frame(struct app *app)
{
    if (!load_data_task.finished && task_try_finished(&load_data_task)) {
        SDL_Log("Thread Done only once!!");
        if (!app->datfileLoaded) {
            memcpy(save_input_buffer, app->prefs.save_dir.data, app->prefs.save_dir.length);
            memcpy(csv_input_buffer, app->prefs.csvs_dir.data, app->prefs.csvs_dir.length);
        } else {
            app_change_scene(app, Scene_discovery);
            return SDL_APP_CONTINUE;
        }
    }

    if (generate_datfile_task.started && !generate_datfile_task.finished && task_try_finished(&generate_datfile_task)) {
        app_change_scene(app, Scene_discovery);
        return SDL_APP_CONTINUE;
    }


    bool show_spinner = (!load_data_task.finished || (generate_datfile_task.started && !generate_datfile_task.finished));

    ImGui_ImplSDLRenderer3_NewFrame();
    ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();

    ImGui::SetNextWindowPos(ImVec2(0,0));
    ImGui::SetNextWindowSize(ImVec2(app->window_width, app->window_height));

    ImGui::Begin("main", NULL, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoNavFocus);
    if (!show_spinner) {
        prompt_for_prefs(app);
    } else {
        if (generate_datfile_task.started) {
            ImGui::Text("Generating...");
        } else {
            ImGui::Text("Loading...");
        }
    }
    ImGui::End();


    // render ImGuI
    SDL_SetRenderDrawColor(app->renderer, 0,0,0,255);
    SDL_RenderClear(app->renderer);
    ImGui::Render();
    ImGui_ImplSDLRenderer3_RenderDrawData(ImGui::GetDrawData(), app->renderer);


    if (show_spinner) {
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


static void check_csv_input_dir(struct arena arena)
{
    struct string items_path = path_join(struct_string0(csv_input_buffer), struct_string("Item.csv"), &arena);
    SDL_PathInfo info = {.size = 0};
    bool exists = SDL_GetPathInfo(items_path.data, &info) && info.size > 0;
    csv_input_looks_valid = exists;
}
static void csv_dialog_callback(void *userdata, const char * const *filelist, int filter)
{
    if (*filelist) {
        struct string path = struct_string0(*filelist);
        memcpy(csv_input_buffer, path.data, path.length+1);
        check_csv_input_dir(scratch);
    }
}

static void check_save_input(struct arena arena)
{
    struct string datfile_path = path_join(struct_string0(save_input_buffer), datfile_name, &arena);
    SDL_PathInfo info = {.size = 0};
    bool exists = SDL_GetPathInfo(datfile_path.data, &info) && info.size > 0;
    save_input_looks_valid = exists;
}
static void save_dialog_callback(void *userdata, const char * const *filelist, int filter)
{
    if (*filelist) {
        struct string path = struct_string0(*filelist);
        memcpy(save_input_buffer, path.data, path.length+1);
        check_save_input(scratch);
    }
}

static void prompt_for_prefs(struct app *app)
{

    ImGui::Dummy(ImVec2(0,20));
    if (ImGui::InputText("Save Directory", save_input_buffer, input_buffer_size, 0, NULL, NULL)) {
        check_save_input(scratch);
    }
    ImGui::SameLine();
    if (ImGui::Button("Browse...##save")) {
        SDL_ShowOpenFolderDialog(save_dialog_callback, app, app->window, save_input_buffer, false);
    }
    if (save_input_looks_valid) {
        ImGui::Button("Load datfile");
    } else {
        ImGui::Text("No datfile found.");
    }

    ImGui::Dummy(ImVec2(0,35));
    ImGui::Separator();
    ImGui::Dummy(ImVec2(0,20));


    if (ImGui::InputText("CSVs Directory", csv_input_buffer, input_buffer_size, 0, NULL, NULL)) {
        check_csv_input_dir(scratch);
    }
    ImGui::SameLine();
    if (ImGui::Button("Browse...##csv")) {
        SDL_ShowOpenFolderDialog(csv_dialog_callback, app, app->window, csv_input_buffer, false);
    }
    if (csv_input_looks_valid) {
        if (ImGui::Button("Generate datfile")) {
            task_start(&generate_datfile_task);
        }
    } else {
        ImGui::Text("Does not seem like a valid CSV directory.");
    }

}
