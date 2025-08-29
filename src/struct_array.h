#pragma once

#include "allocator.h"
#include <stddef.h>

struct array {
    size_t length;
    size_t capacity;
    struct allocator *allocator;
};

void *array_create(size_t member_size, size_t capacity, struct allocator *allocator);
void *array_ensure_capacity(void *a, size_t additional_length, size_t member_size);

#define STRUCT_ARRAY_INITIAL_CAPACITY 16
#define struct_array(T, allocator)  ((T *)array_create(sizeof(T), STRUCT_ARRAY_INITIAL_CAPACITY, allocator))

#define array_header(a) ((struct array *)(a) - 1)
#define array_length(a) (array_header(a)->length)
#define array_capacity(a) (array_header(a)->capacity)

#define array_append(a, v) ( \
    (a) = array_ensure_capacity((a), 1, sizeof(v)), \
    (a)[array_header(a)->length] = (v), \
    &(a)[array_header(a)->length++] )



