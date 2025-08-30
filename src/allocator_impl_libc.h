#pragma once

#include <stdlib.h>

#include "allocator.h"


void *allocator_libc_malloc(size_t size, void *ctx);
void allocator_libc_free(void *ptr, size_t size, void *ctx);
extern struct allocator kLibcAllocator;
