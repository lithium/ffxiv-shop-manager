#ifndef ALLOCATOR_H
#define ALLOCATOR_H

#include <stddef.h>


struct allocator {
    void *user_data;
    void *(*allocate)(struct allocator *self, size_t size);
    void (*free)(struct allocator *self, void *ptr, size_t size);
    void *(*reallocate)(struct allocator *self, void *ptr, size_t size);
};


#endif // ALLOCATOR_H


#ifdef ALLOCATOR_LIBC_IMPLEMENTATION
#include <stdlib.h>
void *allocator_libc_malloc(struct allocator *self, size_t size);
void allocator_libc_free(struct allocator *self, void *ptr, size_t size);
void *allocator_libc_realloc(struct allocator *self, void *ptr, size_t size);
struct allocator kLibcAllocator = {
    .user_data = NULL,
    .allocate = allocator_libc_malloc,
    .free = allocator_libc_free,
    .reallocate = allocator_libc_realloc,
};
#endif
