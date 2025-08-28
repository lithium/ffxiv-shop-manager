#pragma once

#include <stddef.h>

struct allocator {
    void *(*allocate)(size_t size, void *ctx);
    void (*free)(void *ptr, size_t size, void *ctx);
    void *ctx;
};

#define allocator_alloc(allocator, size) ((allocator)->allocate((size), (allocator)->ctx))
#define allocator_free(allocator, ptr, size) ((allocator)->free((ptr), (size), (allocator)->ctx))
