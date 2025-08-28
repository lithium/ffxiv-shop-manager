#pragma once

#include <stdlib.h>

#include "allocator.h"


void *allocator_libc_malloc(size_t size, void *ctx);
void allocator_libc_free(void *ptr, size_t size, void *ctx);
struct allocator kLibcAllocator = {
    .allocate = allocator_libc_malloc,
    .free = allocator_libc_free,
    .ctx = NULL,
};
