#pragma once

#include <stddef.h>

#include "allocator.h"

struct arena {
    ptrdiff_t capacity;
    char *base;
    char *sp;
    struct allocator *allocator;
    struct allocator as_allocator;
};

struct arena arena_create(ptrdiff_t capacity, struct allocator *allocator);
void arena_init(struct arena *arena, ptrdiff_t capacity, struct allocator *allocator);
void arena_cleanup(struct arena *arena);
void *arena_alloc(struct arena *arena, ptrdiff_t size, ptrdiff_t count);

#define arena_new(arena, type, count) (type *)arena_alloc(arena, sizeof(type), (count))

struct allocator *arena_allocator_init(struct allocator *allocator, struct arena *arena);
struct allocator *arena_allocator(struct arena *arena);




