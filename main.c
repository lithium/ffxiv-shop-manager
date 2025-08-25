#include <stdio.h>
#include <stdint.h>
#include <stddef.h>

#include <fcntl.h>

#include <unistd.h>




#define ALLOCATOR_LIBC_IMPLEMENTATION
#include "allocator.h"

#define STRUCT_STRING_IMPLEMENTATION
#include "struct_string.h"

#define STRHASHMAP_IMPLEMENTATION
#include "strhashmap.h"



struct bar {
    struct string key;
    unsigned value;
};
void foo()
{
    struct strhashmap table;
    struct bar baz = {.key = struct_string("baz"), .value = 42};
    struct bar quux = {.key = struct_string("quux"), .value = 55};

    strhashmap_create(&table, 10, kLibcAllocator);
    strhashmap_put(&table, baz.key, &baz);
    strhashmap_put(&table, quux.key, &quux);


    struct bar *b = (struct bar *)strhashmap_get(&table, struct_string("baz"));
    struct bar *q = (struct bar *)strhashmap_get(&table, struct_string("quux"));
    struct bar *nonexistent = strhashmap_get(&table, struct_string("wakka"));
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

