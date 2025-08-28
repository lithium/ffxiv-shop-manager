#include "arena.h"

#include <string.h> // memset

void arena_create(struct arena *arena, ptrdiff_t capacity, struct allocator *allocator)
{
    arena->capacity = capacity;
    arena->base = allocator_alloc(allocator, capacity);
    arena->sp = arena->base;
}

void arena_destroy(struct arena *arena)
{
    if (!arena) return;
    if (arena->base && arena->allocator) {
        allocator_free(arena->allocator, arena->base, arena->capacity);
        arena->sp = arena->base = NULL;
        arena->capacity = 0;
    }
}

void *arena_alloc(struct arena *arena, ptrdiff_t size, ptrdiff_t count)
{
    ptrdiff_t amount = size * count;
    ptrdiff_t avail = arena->capacity - (arena->sp - arena->base);
    if (avail < 0 || amount > avail) {
        return NULL;
    }
    void *p = arena->sp;
    arena->sp += amount;
    memset(p, 0, amount);
    return p;
}
