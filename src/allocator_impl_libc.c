#include "allocator_impl_libc.h"


struct allocator kLibcAllocator = {
    .allocate = allocator_libc_malloc,
    .free = allocator_libc_free,
    .ctx = NULL,
};

void *allocator_libc_malloc(size_t size, void *ctx)
{
    return malloc(size);
}
void allocator_libc_free(void *ptr, size_t size, void *ctx)
{
    return free(ptr);
}
