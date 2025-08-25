#include <stdio.h>
#include <stdint.h>
#include <stddef.h>

#include <fcntl.h>

#include <unistd.h>




#define ALLOCATOR_LIBC_IMPLEMENTATION
#include "allocator.h"

#define STRHASHMAP_IMPLEMENTATION
#include "strhashmap.h"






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

