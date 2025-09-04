#include "allocator.h"
#include "struct_string.h"

#include "csv_reader.h"
#include <string.h>  // memset

struct csv_reader csv_reader_create(struct ioreader *ioreader, size_t chunkSize, struct allocator *allocator)
{
    struct csv_reader reader = {0};
    csv_reader_init(&reader, ioreader, chunkSize, allocator);
    return reader;
}
void csv_reader_init(struct csv_reader *reader, struct ioreader *ioreader, size_t chunkSize, struct allocator *allocator)
{
    memset(reader, 0, sizeof(struct csv_reader));
    reader->ioreader = ioreader;
    reader->allocator = allocator;
    reader->chunk.length = chunkSize;
    reader->chunk.data = allocator_alloc(allocator, reader->chunk.length);

    reader->chunkPtr.data = reader->chunk.data;
    reader->chunkPtr.length = 0;
}
void csv_reader_cleanup(struct csv_reader *reader)
{
    if (!reader) return;
    if (reader->chunk.data) {
        allocator_free(reader->allocator, reader->chunk.data, reader->chunk.length);
    }
    memset(reader, 0, sizeof(struct csv_reader));
}

ssize_t csv_reader_read_into_chunk(struct csv_reader *reader)
{
    if (reader->chunkPtr.length > 0) {
        // move leftoverbytes to beginning of chunk
        reader->leftoverSize = reader->chunkPtr.length;
        memcpy(reader->chunk.data, reader->chunkPtr.data, reader->leftoverSize);
    }

    ssize_t bytes_read = ioreader_read(reader->ioreader, reader->chunk.data + reader->leftoverSize, reader->chunk.length - reader->leftoverSize);
    if (bytes_read > 0) {
        reader->chunkPtr.data = reader->chunk.data;
        reader->chunkPtr.length = bytes_read + reader->leftoverSize;
        reader->leftoverSize = 0;
    }
    return bytes_read;
}

struct string *csv_reader_nextrow(struct csv_reader *reader, struct arena *arena)
{
    struct string *fields = struct_array(struct string, arena_allocator(arena));

    for (;;) {
        if (reader->chunkPtr.length < 1) {
            ssize_t bytes_read = csv_reader_read_into_chunk(reader);
            if (bytes_read < 1) {
                return NULL;
            }
        }

        while (reader->chunkPtr.length > 0) {
            struct string f = {0};
            if (reader->chunkPtr.data[0] == '\r' && reader->chunkPtr.length > 1 && reader->chunkPtr.data[1] == '\n') {
                reader->chunkPtr = string_advance(reader->chunkPtr, 2);
                return fields;
            }
            else if (reader->chunkPtr.data[0] == '\n') {
                reader->chunkPtr = string_advance(reader->chunkPtr, 1);
                return fields;
            }
            else if (reader->chunkPtr.data[0] == '"') {
                f.data = reader->chunkPtr.data+1;
                reader->chunkPtr = string_advance(reader->chunkPtr, 1);
                ptrdiff_t o = string_find_char_escaped(reader->chunkPtr, '"', '"');
                while (o == -1) {
                    // end of chunk before next token found
                    ssize_t bytes_read = csv_reader_read_into_chunk(reader);
                    if (bytes_read < 1) {
                        return NULL;
                    }
                    o = string_find_char_escaped(reader->chunkPtr, '"', '"');
                }
                f.length = o;
                reader->chunkPtr = string_advance(reader->chunkPtr, f.length + 1);
                if (reader->chunkPtr.length > 0 && reader->chunkPtr.data[0] == ',') {
                    reader->chunkPtr = string_advance(reader->chunkPtr, 1);
                }
            } else {
                f.data = reader->chunkPtr.data;
                //ptrdiff_t o = string_char(reader->chunkPtr, ',');
                ptrdiff_t o = string_find_any(reader->chunkPtr, struct_string(",\r\n"));
                while (o == -1) {
                    // end of chunk
                    ssize_t bytes_read = csv_reader_read_into_chunk(reader);
                    if (bytes_read < 1) {
                        return NULL;
                    }
                    o = string_find_any(reader->chunkPtr, struct_string(",\r\n"));
                }
                f.length = o;
                reader->chunkPtr = string_advance(reader->chunkPtr, f.length + 1);
            }

            if (f.length == 0) {
                f.data = NULL;
            }
            array_append(fields, *arena_copystring(arena, f));
        }
    }

    return NULL;
}


