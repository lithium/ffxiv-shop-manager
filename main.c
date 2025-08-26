
#include <fcntl.h>
#include <unistd.h>
#include <stdbool.h>




#include "allocator_libc.h"

#include "struct_string.h"
#include "strhashmap.h"

#include "ringbuffer.h"
#include "arena.h"

struct ExVersion {
    struct string id;
    struct string name;
};




int main()
{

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

    struct arena scratch = {0};
    arena_create(&scratch, 0x1000, &kLibcAllocator); //4k

    struct ringbuffer buffer = {0};
    ringbuffer_create(&buffer, 0x4000, &kLibcAllocator); //16k

    int fd = open("/home/wiggins/src/ffxiv-shop-manager/.xiv-cache/ExVersion.csv", O_RDONLY);
    bool bytes_available = true;
    while (bytes_available) {
        ssize_t bytes_read = ringbuffer_read_into(&buffer, fd, 4096);
        if (bytes_read < 1) {
            bytes_available = false;
            break;
        }

        char *scratch_sp = scratch.sp;
        bool lines_available = true;
        while (lines_available) {
            scratch.sp = scratch_sp; // reset scratch arena

            ssize_t line_length = ringbuffer_find_byte(&buffer, '\n');
            if (line_length < 1) {
                lines_available = false;
                break;
            }

            struct string line = {
                .data = arena_alloc(&scratch, sizeof(char), line_length),
                .size = line_length
            };
            ringbuffer_copy_from(&buffer, (void*)line.data, line.size);

            write(1, line.data, line.size);
            write(1, "\n", 1);
        }
    }


    // struct string msg = struct_string("Hello World!\n");
    // write(1, msg.data, msg.size);
    return 0;
}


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


