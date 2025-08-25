#ifndef STRHASHMAP_H
#define STRHASHMAP_H

#undef ALLOCATOR_LIBC_IMPLEMENTATION
#include "allocator.h"

#undef STRUCT_STRING_IMPLEMENTATION
#include "struct_string.h"

struct strhashmap_entry {
    struct string key;
    void *value;
};

struct strhashmap {
    ptrdiff_t size;
    ptrdiff_t capacity;
    struct strhashmap_entry *entries;
    struct allocator allocator;
};

void strhashmap_create(struct strhashmap *map, ptrdiff_t capacity, struct allocator allocator);
void strhashmap_destroy(struct strhashmap *map);
void *strhashmap_get(struct strhashmap *map, struct string key);
void strhashmap_put(struct strhashmap *map, struct string key, void *value);
ptrdiff_t strhashmap_hashfn(struct string key);


#endif // STRHASHMAP_H




#ifdef STRHASHMAP_IMPLEMENTATION
ptrdiff_t strhashmap_hashfn(struct string key)
{
    const ptrdiff_t BASE = 0x811c9dc5;
    const ptrdiff_t PRIME = 0x01000193;
    ptrdiff_t hash = BASE;
    for (ptrdiff_t i=0; i < key.size; i++) {
        unsigned char v = key.data[i];
        hash ^= v;
        hash *= PRIME;
    }
    return hash;
}

#include <string.h>
void strhashmap_create(struct strhashmap *map, ptrdiff_t capacity, struct allocator allocator)
{
    map->capacity = capacity;
    map->size = 0;
    map->allocator = allocator;

    size_t amount = capacity * sizeof(struct strhashmap_entry);
    map->entries = allocator.allocate(&allocator, amount);
    memset(map->entries, 0, amount);
}
void strhashmap_destroy(struct strhashmap *map)
{
    if (!map) return;
    map->allocator.free(map->entries);
}

// linear probe closed address
void *strhashmap_get(struct strhashmap *map, struct string key)
{
    ptrdiff_t hash = strhashmap_hashfn(key) % map->capacity;

    //probe from hash .. end of entries
    for(ptrdiff_t i = hash; i < map->capacity; i++) {
        struct strhashmap_entry *e = map->entries + i;
        if (!e) return NULL; // not found

        if (string_equals(key, e->key)) {
            return e->value;
        }
    }

    // probe from start of entries..hash
    for (ptrdiff_t i = 0; i < hash; i++) {
        struct strhashmap_entry *e = map->entries + i;
        if (!e) return NULL; // not found

        if (string_equals(key, e->key)) {
            return e->value;
        }
    }
}


void strhashmap_put(struct strhashmap *map, struct string key, void *value)
{
    ptrdiff_t hash = strhashmap_hashfn(key) % map->capacity;
    struct strhashmap_entry *e = map->entries + hash;

    if (e->key.data) {
        //collision, probe to find free space
        for (ptrdiff_t i = hash; i < map->capacity; i++) {
            struct strhashmap_entry *e = map->entries + i;
            if (!e->key.data) {
                e->key = key;
                e->value = value;
                map->size += 1;
                return;
            }
        }
        //reached end of entries, search from beginning
        for (ptrdiff_t i = 0; i < hash; i++) {
            struct strhashmap_entry *e = map->entries + i;
            if (!e->key.data) {
                e->key = key;
                e->value = value;
                map->size += 1;
                return;
            }
        }
        //found no free space, map is full, noop.
    } else {
        e->key = key;
        e->value = value;
        map->size += 1;
    }
}

#endif
