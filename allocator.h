#ifndef ALLOCATOR_H
#define ALLOCATOR_H

// allocator
struct allocator {
    void *user_data;
    void *(*allocate)(struct allocator *self, size_t size);
};


#endif // ALLOCATOR_H


#ifdef ALLOCATOR_LIBC_IMPLEMENTATION
#include <stdlib.h>
void *allocator_libc_malloc(struct allocator *self, size_t size)
{
    return malloc(size);
}

struct allocator kLibcAllocator = {
    .user_data = NULL,
    .allocate = allocator_libc_malloc
};
#endif
