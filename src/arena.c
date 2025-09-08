#include "arena.h"
#include <string.h>  // memcpy
#include <assert.h>

void arena_init(struct arena *arena, size_t capacity, struct allocator *allocator)
{
    arena->capacity = capacity;
    arena->allocator = allocator;
    arena->base = allocator_alloc(allocator, capacity);
    arena->sp = arena->base;
    arena_allocator_init(&(arena->as_allocator), arena);
}

struct arena arena_create(size_t capacity, struct allocator *allocator)
{
    struct arena ret = {0};
    arena_init(&ret, capacity, allocator);
    return ret;
}

void arena_cleanup(struct arena *arena)
{
    if (!arena) return;
    if (arena->base && arena->allocator) {
        allocator_free(arena->allocator, arena->base, arena->capacity);
    }
    memset(arena, 0, sizeof(struct arena));
}

void *arena_alloc(struct arena *arena, size_t size, size_t count)
{
    size_t amount = size * count;
    size_t avail = arena->capacity - (arena->sp - arena->base);
    if (avail < 0 || amount > avail) {
        assert(avail > 0);
        assert(amount <= avail);
        return NULL;
    }
    void *p = arena->sp;
    arena->sp += amount;
    return p;
}



void *arena_allocator_allocate(size_t size, void *ctx)
{
    struct arena *arena = (struct arena *)ctx;
    return arena_alloc(arena, size, 1);
}
void arena_allocator_free(void *ptr, size_t size, void *ctx)
{
    //nop
}

struct allocator *arena_allocator_init(struct allocator *allocator, struct arena *arena)
{
    allocator->allocate = arena_allocator_allocate;
    allocator->free = arena_allocator_free;
    allocator->ctx = arena;
    return allocator;
}

struct allocator *arena_allocator(struct arena *arena)
{
    arena->as_allocator.ctx = arena;
    return &(arena->as_allocator);
}

#include <assert.h>
struct string *arena_copystring(struct arena *arena, struct string s)
{
    struct string *ret = arena_new(arena, struct string, 1);
    ret->data = arena_new(arena, char, s.length);
    if (ret->data == NULL) {
        assert(ret->data != NULL);
    }
    ret->length = s.length;
    memcpy(ret->data, s.data, s.length);
    return ret;
}

struct string string_concat(struct string s1, struct string s2, struct arena *arena)
{
    size_t len = s1.length + s2.length;
    struct string ret = {
        .data = arena_alloc(arena, sizeof(char), len),
        .length = len
    };
    memcpy(ret.data, s1.data, s1.length);
    memcpy(ret.data + s1.length, s2.data, s2.length);
    return ret;
}

const char *string_nullify(struct string s, struct arena *arena)
{
    struct string ret = {
        .data = arena_alloc(arena, sizeof(char), s.length+1),
        .length = s.length
    };
    memcpy(ret.data, s.data, s.length);
    ret.data[s.length] = 0;
    return ret.data;
}
