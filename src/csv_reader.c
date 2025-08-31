#include "allocator.h"
#include "struct_string.h"
#include "ringbuffer.h"


#include "csv_reader.h"

static const size_t kInputBufferSize = 0x4000;
static const size_t kChunkSize = 0x1000;

struct csv_reader csv_reader_create(struct ioreader *ioreader, struct allocator *allocator)
{
    struct csv_reader reader = {0};
    csv_reader_init(&reader, ioreader, allocator);
    return reader;
}
void csv_reader_init(struct csv_reader *reader, struct ioreader *ioreader, struct allocator *allocator)
{
    reader->ioreader = ioreader;
    reader->allocator = allocator;
    ringbuffer_init(&(reader->ringbuf), kInputBufferSize, allocator);
}

struct string *csv_reader_nextrow(struct csv_reader *reader, struct arena *arena)
{
    struct string line = {0};
    line = ringbuffer_readline(&(reader->ringbuf), arena);

    while (!line.data) {
        struct string dest = ringbuffer_available_space(&(reader->ringbuf), kChunkSize);
        ssize_t bytes_read = ioreader_read(reader->ioreader, dest.data, dest.length);
        if (bytes_read < 1) {
            return NULL;
        }
        reader->ringbuf.tail += bytes_read;
        line = ringbuffer_readline(&(reader->ringbuf), arena);
    }

    struct string *fields = struct_array(struct string, arena_allocator(arena));
    struct string p = line;
    while (p.length > 0) {
        struct string f = {0};
        if (p.data[0] == '"') {
            f.data = p.data+1;
            p = string_advance(p, 1);
            ptrdiff_t o = string_char_escaped(p, '"', '"');
            f.length = o != -1 ? o : p.length;  // TODO: error? or multiline field...
            p = string_advance(p, f.length + 1);
            if (p.data[p.length] == ',') {
                p = string_advance(p, 1);
            }
        } else {
            f.data = p.data;
            ptrdiff_t o = string_char(p, ',');
            f.length = o != -1 ? o : p.length;
            p = string_advance(p, f.length + 1);
        }
        array_append(fields, f);
    }
    return fields;
}


