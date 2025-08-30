#include "allocator.h"
#include "struct_string.h"
#include "ringbuffer.h"

#include <SDL3/SDL_iostream.h>


#include "csv_reader.h"

static const size_t kInputBufferSize = 0x4000;
static const size_t kChunkSize = 0x1000;

struct csv_reader csv_reader_create(SDL_IOStream *ios, struct allocator *allocator)
{
    struct csv_reader reader = {0};
    csv_reader_init(&reader, ios, allocator);
    return reader;
}
void csv_reader_init(struct csv_reader *reader, SDL_IOStream *ios, struct allocator *allocator)
{
    reader->ios = ios;
    reader->allocator = allocator;
    ringbuffer_init(&(reader->ringbuf), kInputBufferSize, allocator);
}

struct string *csv_reader_nextrow(struct csv_reader *reader, struct arena *arena)
{
    struct string line = {0};
    line = ringbuffer_readline(&(reader->ringbuf), arena);

    while (!line.data) {
        struct string dest = ringbuffer_available_space(&(reader->ringbuf), kChunkSize);
        size_t bytes_read = SDL_ReadIO(reader->ios, dest.data, dest.length);
        if (bytes_read == 0) {
            return NULL;
        }

        line = ringbuffer_readline(&(reader->ringbuf), arena);
    }

    struct string *fields = struct_array(struct string, arena_allocator(arena));
    struct string p = line;
    while (p.length > 0) {
        struct string f = {0};
        if (p.data[0] == '"') {
            f.data = p.data+1;
            f.length = string_char_escaped(p, '"', '"');
            p = string_advance(p, 1 + f.length + 1);
            if (p.data[p.length] == ',') {
                p = string_advance(p, 1);
            }
        } else {
            f.data = p.data;
            f.length = string_char(p, ',');
            p = string_advance(p, f.length + 1);
        }
        array_append(fields, f);
    }
    return fields;
}




struct ExVersion {
    struct string id;
    struct string name;
};


#include "struct_string.h"
#include "struct_array.h"
#include "allocator_impl_libc.h"
static void bar() {
    struct arena perm = arena_create(0x10000, &kLibcAllocator);
    struct arena scratch = arena_create(0x1000, &kLibcAllocator);

    SDL_IOStream *ios = SDL_IOFromFile("path.csv", "r");
    struct csv_reader reader = csv_reader_create(ios, arena_allocator(&scratch));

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

    struct ExVersion *versions = struct_array(struct ExVersion, arena_allocator(&perm));

    // parse rows
    bool lines_available = true;
    while (lines_available) {
        struct string *row = csv_reader_nextrow(&reader, &scratch);
        if (!row) {
            lines_available = false;
            break;
        }

        struct ExVersion version = {
            0
            // .id = *string_copyto(&perm, row[idFieldIdx]),
            // .name = *string_copyto(&perm, row[nameFieldIdx]),
        };
        array_append(versions, version);
    }
}
