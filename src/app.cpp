#include "app.h"
#include "scenes/scene_startup.h"


static struct scene kAllScenes[] = {
    kSceneStartup
};
static const size_t kSceneCount = sizeof(kAllScenes) / sizeof(struct scene);


void app_init(struct app *app, int window_width, int window_height)
{
    app->scenes = kAllScenes;
    app->scene_count = kSceneCount;
    app->window_width = window_width;
    app->window_height = window_height;
    app->active_scene_idx = 0;
    app->state = kAppState_Startup;
}

void app_change_scene(struct app *app, unsigned scene_idx)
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
