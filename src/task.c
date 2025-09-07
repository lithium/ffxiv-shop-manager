#include "task.h"

#include <string.h> //memset

void task_init(struct task *task, struct string name, int (*func)(struct task *task, void *ctx), void *ctx)
{
    memset(task, 0, sizeof(struct task));
    task->name = name;
    task->mutex = SDL_CreateMutex();
    task->ctx = ctx;
    task->main = func;
}

bool task_start(struct task *task)
{
    task->started = true;
    task->thread = SDL_CreateThread(task_main_wrapper, task->name.data, task);
    if (!task->thread) return false;
    SDL_DetachThread(task->thread);
    return true;
}

int task_main_wrapper(void *ctx)
{
    struct task *task = (struct task *)ctx;
    SDL_LockMutex(task->mutex);

    int ret = task->main(task, task->ctx);

    SDL_UnlockMutex(task->mutex);
    return ret;
}

bool task_try_finished(struct task *task)
{
    if (!task->started) return false;
    if (task->finished) return true;

    if (SDL_TryLockMutex(task->mutex)) {
        task->finished = true;
        SDL_UnlockMutex(task->mutex);
        return true;
    }
    return false;
}
