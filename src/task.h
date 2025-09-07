#pragma once

#include <stdbool.h>
#include <SDL3/SDL_thread.h>
#include <SDL3/SDL_mutex.h>

#include "struct_string.h"


struct task {
    SDL_Thread *thread;
    SDL_Mutex *mutex;  //task holds lock until finished
    struct string name;
    bool started;
    bool finished;
    void *ctx;
    int (*main)(struct task *task, void *ctx);
};


void task_init(struct task *task, struct string name, int (*func)(struct task *task, void *ctx), void *ctx);
bool task_start(struct task *task);
int task_main_wrapper(void *ctx);
bool task_try_finished(struct task *task);
