
#include <fcntl.h>
#include <unistd.h>




#define ALLOCATOR_LIBC_IMPLEMENTATION
#include "allocator.h"

#include "struct_string.h"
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

    strhashmap_create(&table, 10, &kLibcAllocator);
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
    const ptrdiff_t bufsize = 4096;
    uint8_t buffer[bufsize];
    int fd = open("/home/wiggins/src/ffxiv-shop-manager/.xiv-cache/ExVersion.csv", O_RDONLY);


    /*
     *   - fill ring buffer with next chunk
     *   - find index of first \n in ringbuffer
     *   - allocate space in scratch arena for line
     *   - copy line out of ringbuffer into scratch arena
     *
     *   - allocate space in perm arena for struct
     *   - parse csv line into a struct
     *   	- copy used fields out of scratch arena into perm arena
     *   	- store struct records in perm arena
     *
     *   - reset scratch arena
     *   - process all lines in buffer, process all chunks in file
     */


    foo();
    struct string msg = struct_string("Hello World!\n");
    write(1, msg.data, msg.size);
    return 0;
}

