#include "allocator_impl_libc.h"

void *allocator_libc_malloc(size_t size, void *ctx)
{
    return malloc(size);
}
void allocator_libc_free(void *ptr, size_t size, void *ctx)
{
    return free(ptr);
}
