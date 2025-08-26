#include <stdlib.h>

#include "allocator.h"

void *allocator_libc_malloc(struct allocator *self, size_t size)
{
    return malloc(size);
}
void allocator_libc_free(struct allocator *self, void *ptr, size_t size)
{
    return free(ptr);
}
void *allocator_libc_realloc(struct allocator *self, void *ptr, size_t size)
{
    return realloc(ptr, size);
}
