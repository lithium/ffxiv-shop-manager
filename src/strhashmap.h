#ifndef STRHASHMAP_H
#define STRHASHMAP_H

#include "allocator.h"
#include "struct_string.h"

struct strhashmap_entry {
    struct string key;
    void *value;
};

struct strhashmap {
    ptrdiff_t size;
    ptrdiff_t capacity;
    struct strhashmap_entry *entries;
    struct allocator *allocator;
};

void strhashmap_create(struct strhashmap *map, ptrdiff_t capacity, struct allocator *allocator);
void strhashmap_destroy(struct strhashmap *map);
void *strhashmap_get(struct strhashmap *map, struct string key);
void strhashmap_put(struct strhashmap *map, struct string key, void *value);
ptrdiff_t strhashmap_hashfn(struct string key);


#endif // STRHASHMAP_H



