#pragma once

#include <stddef.h>

#include "allocator.h"
#include "struct_string.h"

struct arena {
    size_t capacity;
    char *base;
    char *sp;
    struct allocator *allocator;
    struct allocator as_allocator;
};

struct arena arena_create(size_t capacity, struct allocator *allocator);
void arena_init(struct arena *arena, size_t capacity, struct allocator *allocator);
void arena_cleanup(struct arena *arena);
void *arena_alloc(struct arena *arena, size_t size, size_t count);

#define arena_new(arena, type, count) (type *)arena_alloc(arena, sizeof(type), (count))

struct allocator *arena_allocator_init(struct allocator *allocator, struct arena *arena);
struct allocator *arena_allocator(struct arena *arena);


struct string *arena_copystring(struct arena *arena, struct string s);


struct string string_concat(struct string s, struct string s2, struct arena *arena);
const char *string_nullify(struct string s, struct arena *arena);

