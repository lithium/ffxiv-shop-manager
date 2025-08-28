#include "app.h"


void app_initialize(struct app *app, struct screen *screens, ptrdiff_t screen_count)
{
    app->screens = screens;
    app->screen_count = screen_count;
    app->active_screen_idx = 0;
    app->running = false;
    app->state = kAppState_Init;
}

void app_dispatch_frame(struct app *app)
{
    struct screen *screen = app->screens + app->active_screen_idx;
    if (screen)
        screen->frame(app);
}

void app_change_screen(struct app *app, unsigned screen_idx)
{
    struct screen *leaving = app->screens + app->active_screen_idx;
    struct screen *entering = app->screens + screen_idx;
    if (leaving && leaving->shutdown) {
        leaving->shutdown(app);
    }

    app->active_screen_idx = screen_idx;

    if (entering && entering->setup) {
        entering->setup(app);
    }
}
