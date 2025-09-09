#include "app.h"
#include "scenes/scene_startup.h"
#include "scenes/scene_discovery.h"

#include <string.h>  // memset

extern "C" {
#include "iostream_impl_sdl3.h"
#include "ini_reader.h"
#include "path.h"
}


// must be in enum Scene_index order!!
static struct scene kAllScenes[] = {
    kSceneStartup,
    kSceneDiscovery
};
static const size_t kSceneCount = sizeof(kAllScenes) / sizeof(struct scene);


void app_init(struct app *app, int window_width, int window_height)
{
    memset(app, 0, sizeof(struct app));
    app->scenes = kAllScenes;
    app->scene_count = kSceneCount;
    app->active_scene_idx = Scene_startup;
    app->window_width = window_width;
    app->window_height = window_height;
    app->allocator = &kLibcAllocator;
    arena_init(&app->perm, 0x10000, app->allocator);
    sheets_init(&app->sheets, app->allocator);
}

void app_change_scene(struct app *app, enum Scene_index scene_idx)
{
    struct scene *leaving = &kAllScenes[app->active_scene_idx];
    struct scene *entering = &kAllScenes[scene_idx];
    if (leaving && leaving->shutdown) {
        leaving->shutdown(app);
    }

    app->active_scene_idx = scene_idx;

    if (entering && entering->setup) {
        entering->setup(app);
    }
}


void app_load_preferences(struct app *app, struct arena scratch)
{
    char *pref_path = SDL_GetPrefPath(APP_ORG_NAME, APP_NAME);

    struct string ini_path = string_concat(struct_string0(pref_path), struct_string(APP_PREFS_NAME), &scratch);
    struct iostream_sdl prefs_file = {0};
    struct iostream *prefs_io = iostream_sdl_from_file(&prefs_file, string_nullify(ini_path, &scratch), "r");
    if (prefs_io != NULL) {
        struct ini_reader prefs_ini = {0};
        ini_reader_init(&prefs_ini, prefs_io, 0x1000, &scratch);

        for (char *sp = scratch.sp; true; scratch.sp = sp) {
            struct ini_value row = ini_reader_next(&prefs_ini, &scratch);
            if (row.valid && row.section.length == 0) {
                if (string_equals(row.key, struct_string("save_directory"))) {
                    app->prefs.save_dir = *arena_copystring(&app->perm, row.value);
                }
                else if (string_equals(row.key, struct_string("csv_directory"))) {
                    app->prefs.csvs_dir = *arena_copystring(&app->perm, row.value);
                }
            }
        }

        iostream_sdl_close(&prefs_file);
    }

    if (!app->prefs.save_dir.length) {
        app->prefs.save_dir = *arena_copystring(&app->perm, struct_string0(pref_path));
    }
    if (!app->prefs.csvs_dir.length) {
        app->prefs.csvs_dir = app->prefs.save_dir;
    }
    app->prefsLoaded = true;
}

bool app_load_datfile(struct app *app, struct arena scratch)
{
    struct string datfile_path = path_join(app->prefs.save_dir, struct_string(APP_DATFILE_NAME), &scratch);
    app->datfileLoaded = sheets_load_datfile(&app->sheets, datfile_path, scratch);
    if (app->datfileLoaded) {
        sheets_build_indices(&app->sheets);
    }
    return app->datfileLoaded;
}
