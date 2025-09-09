#pragma once

#include <SDL3/SDL.h>
#include <stddef.h>

extern "C" {
#include "allocator.h"
#include "allocator_impl_libc.h"
#include "sheets.h"
}


#define APP_ORG_NAME "nobody"
#define APP_NAME "ffxiv-shop-manager"
#define APP_DATFILE_NAME "ffxiv-shop-manager.dat"
#define APP_PREFS_NAME "ffxiv-shop-manager.ini"


enum app_state {
    kAppState_Startup = 0,
};

struct scene {
    SDL_AppResult (*setup)(struct app *);
    SDL_AppResult (*event)(struct app *, SDL_Event *event);
    SDL_AppResult (*frame)(struct app *);
    void (*shutdown)(struct app *);
};

struct app {
    SDL_Window *window;
    SDL_Renderer *renderer;
    enum app_state state;

    struct string base_path;

    struct scene *scenes;
    size_t scene_count;
    unsigned active_scene_idx;

    float window_width;
    float window_height;

    bool prefsLoaded;
    struct app_preferences {
        struct string save_dir;
        struct string csvs_dir;
    } prefs;

    struct sheets sheets;
    bool datfileLoaded;

    struct arena perm;
    struct allocator *allocator;
};


void app_init(struct app *app, int window_width, int window_height);
void app_change_scene(struct app *app, unsigned scene_idx);
void app_load_preferences(struct app *app, struct arena scratch);
bool app_load_datfile(struct app *app, struct arena scratch);
