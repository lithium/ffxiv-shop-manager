#include <stdio.h>
#include <stdint.h>
#include <stddef.h>

#include <fcntl.h>

#include <unistd.h>



// string
struct string {
    const char *data;
    int size;
};
#define string_literal(S)  ((struct string){.data=(S), .size=sizeof(S)-1})

struct stringbuf {
    char *data;
    int size;
    int capacity;
};



// allocator
struct allocator {
    void *user_data;
    void *(*allocate)(struct allocator *self, size_t size);
};


#include <stdlib.h>
void *allocator_libc_malloc(struct allocator *self, size_t size)
{
    return malloc(size);
}

struct allocator kLibcAllocator = {
    .user_data = NULL,
    .allocate = allocator_libc_malloc
};



// strhashmap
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





struct bar {
    struct string key;
    unsigned value;
};
void foo()
{
    struct strhashmap table;
    struct bar baz = {.key = string_literal("baz"), .value = 42};
    struct bar quux = {.key = string_literal("quux"), .value = 55};

    strhashmap_create(&table, 10, kLibcAllocator);
    strhashmap_put(&table, baz.key, &baz);
    strhashmap_put(&table, quux.key, &quux);


    struct bar *b = (struct bar *)strhashmap_get(&table, string_literal("baz"));
    struct bar *q = (struct bar *)strhashmap_get(&table, string_literal("quux"));
    struct bar *nonexistent = strhashmap_get(&table, string_literal("wakka"));
    unsigned huhhhh = 42;
}



struct ExVersion {
    struct string id;
    struct string name;
};



int main()
{
    uint8_t buffer[4096];
    int fd = open("/home/wiggins/src/ffxiv-shop-manager/.xiv-cache/ExVersion.csv", O_RDONLY);
    int filesize = read(fd, buffer, 4096);


    foo();
    printf("Hello World!\n");
    return 0;
}

