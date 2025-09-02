#pragma once

#include "allocator.h"
#include "struct_string.h"

typedef uint_fast32_t hashmap_key32;

struct hashmap_entry {
    hashmap_key32 key;
    void *value;
};

struct hashmap {
    unsigned length;
    unsigned capacity;
    struct hashmap_entry *entries;
    struct allocator *allocator;
};

void hashmap_init(struct hashmap *map, unsigned capacity, struct allocator *allocator);
struct hashmap hashmap_create(unsigned capacity, struct allocator *allocator);
void hashmap_cleanup(struct hashmap *map);
void *hashmap_get(struct hashmap *map, hashmap_key32 key);
void hashmap_put(struct hashmap *map, hashmap_key32 key, void *value);
hashmap_key32 hashmap_hash_string(struct string stringKey);
hashmap_key32 hashmap_hash32(uint_fast32_t inputKey);
