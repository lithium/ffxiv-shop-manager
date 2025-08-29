#include "allocator.h"
#include "struct_string.h"
#include "ringbuffer.h"

#include <SDL3/SDL_iostream.h>


struct ExVersion {
    struct string id;
    struct string name;
};


#include "struct_string.h"
#include "struct_array.h"
static void bar() {
    struct arena scratch = struct_arena(0x1000, kLibcAllocator);

    SDL_IOStream *ios = SDL_IOFromFile("path.csv", "r");
    struct csv_reader reader = {0};
    csv_reader_create(&reader, ios);

    csv_reader_nextrow(&reader, &scratch); // skip first row

    //find header field indexes
    struct string *headers = csv_reader_nextrow(&reader, &scratch);
    size_t field_count = array_length(headers);
    ptrdiff_t idFieldIdx = -1;
    ptrdiff_t nameFieldIdx = -1;
    for (unsigned i=0; i < field_count; i++) {
        if (string_equals(headers[i], struct_string("#"))) {
            idFieldIdx = i;
        }
        else if (string_equals(headers[i], struct_string("Name"))) {
            nameFieldIdx = i;
        }
    }

    struct arena perm = struct_arena(0x10000, kLibcAllocator);
    struct ExVersion *versions = struct_array(struct ExVersion, &perm);

    // parse rows
    bool lines_available = true;
    while (lines_available) {
        struct string *row = csv_reader_nextrow(&reader, &scratch);
        if (!row) {
            lines_available = false;
            break;
        }

        struct ExVersion version = {
            .id = *string_copyto(&perm, row[idFieldIdx]),
            .name = *string_copyto(&perm, row[nameFieldIdx]),
        };
        array_append(versions, version);
    }
}
