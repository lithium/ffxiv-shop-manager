#include "struct_array.h"

#include <string.h>   // memcpy

void *array_create(size_t member_size, size_t capacity, struct allocator *allocator)
{
   size_t size = member_size * capacity + sizeof(struct array);
   struct array *header = allocator_alloc(allocator, size);
   header->capacity = capacity;
   header->length = 0;
   header->allocator = allocator;
   void *data = header + 1;
   return data;
}

void *array_ensure_capacity(void *a, size_t additional_length, size_t member_size)
{
    struct array *header = array_header(a);
    size_t desired = header->length + additional_length;
    if (desired > header->capacity) {
        size_t new_capacity = header->capacity * 2;
        while (new_capacity < desired) {
            new_capacity *= 2;
        }

        void *new_a = array_create(member_size, new_capacity, header->allocator);
        struct array *new_header = array_header(new_a);
        memcpy(new_a, a, header->length * member_size);
        new_header->length = header->length;
        allocator_free(header->allocator, header, header->capacity * member_size + sizeof(struct array));
        return new_a;
    }
    return a;
}


#include "arena.h"
struct vec3 {
    float x,y,z;
};

static void usage()
{
    struct arena scratch = {0};
    arena_create(&scratch, 0x1000, kLibcAllocator);
    struct allocator allocator = {0};
    arena_allocator_init(&allocator, &scratch);

    struct vec3 *vertices = struct_array(struct vec3, &allocator);

    struct vec3 a = {1,2,3};
    struct vec3 b = {4,5,6};
    struct vec3 c = {7,8,9};
    array_append(vertices, a);
    array_append(vertices, b);
    array_append(vertices, c);
}
