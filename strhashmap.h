#ifndef STRHASHMAP_H
#define STRHASHMAP_H

#undef ALLOCATOR_LIBC_IMPLEMENTATION
#include "allocator.h"

#undef STRUCT_STRING_IMPLEMENTATION
#include "struct_string.h"

struct strhashmap {
    size_t size;
    size_t capacity;
    void **buckets;
    struct allocator allocator;
};

void strhashmap_create(struct strhashmap *map, size_t capacity, struct allocator allocator);
void *strhashmap_get(struct strhashmap *map, struct string key);
void strhashmap_put(struct strhashmap *map, struct string key, void *value);
size_t strhashmap_hashfn(struct string key);


#endif // STRHASHMAP_H


#ifdef STRHASHMAP_IMPLEMENTATION
size_t strhashmap_hashfn(struct string key)
{
    const size_t BASE = 0x811c9dc5;
    const size_t PRIME = 0x01000193;
    size_t hash = BASE;
    for (size_t i=0; i < key.size; i++) {
        unsigned char v = key.data[i];
        hash ^= v;
        hash *= PRIME;
    }
    return hash;
}

#include <string.h>
void strhashmap_create(struct strhashmap *map, size_t capacity, struct allocator allocator)
{
    map->capacity = capacity;
    map->size = 0;
    map->allocator = allocator;

    size_t size = capacity * sizeof(void*);
    map->buckets = allocator.allocate(&allocator, size);
    memset(map->buckets, 0, size);
}

void *strhashmap_get(struct strhashmap *map, struct string key)
{
    size_t hashed = strhashmap_hashfn(key) % map->capacity;
    return map->buckets[hashed];
}

void strhashmap_put(struct strhashmap *map, struct string key, void *value)
{
    size_t hashed = strhashmap_hashfn(key) % map->capacity;
    map->buckets[hashed] = value;
    map->size += 1;
}
#endif
