#include "hashmap.h"

#include <string.h>  // memset


static const hashmap_key32 FNV32_BASIS = 0x811c9dc5;
static const hashmap_key32 FNV32_PRIME = 0x01000193;

hashmap_key32 hashmap_hash32(uint_fast32_t inputKey)
{
    hashmap_key32 hash = FNV32_BASIS;
    for (unsigned i = 0; i < 32; i += 8) {
        uint_fast8_t v = (inputKey >> i) & 0xFF;
        hash ^= v;
        hash *= FNV32_PRIME;
    }
    return hash;
}

hashmap_key32 hashmap_hash_string(struct string stringKey)
{
    hashmap_key32 hash = FNV32_BASIS;
    for (unsigned i=0; i < stringKey.length; i++) {
        uint_fast8_t v = stringKey.data[i];
        hash ^= v;
        hash *= FNV32_PRIME;
    }
    return hash;
}

struct hashmap hashmap_create(unsigned capacity, struct allocator *allocator)
{
    struct hashmap map = {0};
    hashmap_init(&map, capacity, allocator);
    return map;
}

void hashmap_init(struct hashmap *map, unsigned capacity, struct allocator *allocator)
{
    map->capacity = capacity;
    map->length = 0;
    map->allocator = allocator;

    size_t size = capacity * sizeof(struct hashmap_entry);
    map->entries = allocator_alloc(allocator, size);
    memset(map->entries, 0, size);
}
void hashmap_cleanup(struct hashmap *map)
{
    if (!map) return;
    if (map->entries && map->allocator) {
        allocator_free(map->allocator, map->entries, map->capacity * sizeof(struct hashmap_entry));
    }
}

// linear probe closed address
void *hashmap_get(struct hashmap *map, hashmap_key32 key)
{
    ptrdiff_t hash = key % map->capacity;

    //probe from hash .. end of entries
    for(ptrdiff_t i = hash; i < map->capacity; i++) {
        struct hashmap_entry *e = map->entries + i;
        if (!e) return NULL; // not found

        if (key == e->key) {
            return e->value;
        }
    }

    // probe from start of entries..hash
    for (ptrdiff_t i = 0; i < hash; i++) {
        struct hashmap_entry *e = map->entries + i;
        if (!e) return NULL; // not found

        if (key == e->key) {
            return e->value;
        }
    }

    return NULL;
}


void hashmap_put(struct hashmap *map, hashmap_key32 key, void *value)
{
    ptrdiff_t hash = key % map->capacity;
    struct hashmap_entry *e = map->entries + hash;

    if (e->key) {
        //collision, probe to find free space
        for (ptrdiff_t i = hash; i < map->capacity; i++) {
            struct hashmap_entry *e = map->entries + i;
            if (!e->key) {
                e->key = key;
                e->value = value;
                map->length += 1;
                return;
            }
        }
        //reached end of entries, search from beginning
        for (ptrdiff_t i = 0; i < hash; i++) {
            struct hashmap_entry *e = map->entries + i;
            if (!e->key) {
                e->key = key;
                e->value = value;
                map->length += 1;
                return;
            }
        }
        //found no free space, map is full, noop.
    } else {
        e->key = key;
        e->value = value;
        map->length += 1;
    }
}
