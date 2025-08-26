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
