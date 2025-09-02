#pragma once

#include <SDL3/SDL.h>
#include <stddef.h>

enum app_state {
    kAppState_Init = 0,
    kAppState_DataSetup = 1,
};

struct app {
    SDL_Window *window;
    SDL_Renderer *renderer;
    bool running;
    enum app_state state;

    unsigned active_screen_idx;
    struct screen *screens;
    ptrdiff_t screen_count;

    float window_width;
    float window_height;
};

struct screen {
    SDL_AppResult (*setup)(struct app *);
    SDL_AppResult (*event)(struct app *, SDL_Event *event);
    SDL_AppResult (*frame)(struct app *);
    void (*shutdown)(struct app *);
};

void app_initialize(struct app *app, struct screen *screens, ptrdiff_t screen_count);
void app_change_screen(struct app *app, unsigned screen_idx);
