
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

    struct arena arena_perm = {0};
    arena_create(&arena_perm, 0x1000000, &kLibcAllocator); // 16m

    struct ringbuffer buffer = {0};
    ringbuffer_create(&buffer, 0x4000, &kLibcAllocator); //16k
    #define CHUNK_SIZE 4096

    struct strhashmap version_map = {0};
    strhashmap_create(&version_map, 100, &kLibcAllocator);

    int fd = open("/home/wiggins/src/ffxiv-shop-manager/.xiv-cache/ExVersion.csv", O_RDONLY);
    bool bytes_available = true;
    while (bytes_available) {
        ssize_t bytes_read = ringbuffer_read_into(&buffer, fd, CHUNK_SIZE);
        if (bytes_read < 1) {
            bytes_available = false;
            break;
        }

        for (unsigned lines_to_skip = 3; lines_to_skip > 0; lines_to_skip--) {
            ssize_t l = ringbuffer_find_byte(&buffer, '\n');
            ringbuffer_advance(&buffer, l);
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

            struct ExVersion *version = arena_new(&arena_perm, struct ExVersion, 1);
            struct string s = line;

            struct string delim = struct_string(",");
            struct string id = string_token(&s, delim);
            struct string name = string_token(&s, delim);

            version->id = *string_copyto(&arena_perm, id);
            version->name = *string_copyto(&arena_perm, name);
            strhashmap_put(&version_map, version->id, version);
        }
    }

    // find all entries in hashmap
    for (ptrdiff_t i=0, c=0; c < version_map.size && i < version_map.capacity; i++) {
        struct strhashmap_entry *e = version_map.entries + i;

        if (e->key.data) {
            c++;
            struct ExVersion *version = (struct ExVersion *)e->value;
            write(1, ".id=", 4);
            write(1, version->id.data, version->id.size);
            write(1, " .name=", 7);
            write(1, version->name.data, version->name.size);
            write(1, "\n", 1);
        }
    }

    return 0;
}



