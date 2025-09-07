#include "ini_reader.h"


#include <sys/param.h>  // MIN
#include <string.h>  // memset


static char ini_section_prefix = '[';
static char ini_section_suffix = ']';
static char ini_kv_separator = '=';
static char ini_lineending = '\n';


void ini_reader_init(struct ini_reader *inir, struct ioreader *ioreader, size_t chunkSize, struct arena *arena)
{
    memset(inir, 0, sizeof(struct ini_reader));
    inir->ioreader = ioreader;
    inir->arena = arena;
    inir->chunk.length = chunkSize;
    inir->chunk.data = arena_alloc(arena, sizeof(char), chunkSize);

    inir->chunkPtr.data = inir->chunk.data;
    inir->chunkPtr.length = 0;
}

struct ini_value ini_reader_next(struct ini_reader *inir, struct arena *arena)
{
    struct ini_value ret = {
        .valid = false
    };

    if (inir->chunkPtr.length < 1) {
        ini_fill_chunk(inir);
    }

    while (inir->chunkPtr.length > 0) {
        if (string_contains(STRING_WHITESPACE, inir->chunkPtr.data[0])) {
            inir->chunkPtr = string_advance(inir->chunkPtr, 1);
        }
        else if (inir->chunkPtr.data[0] == '[') {
            inir->chunkPtr = string_advance(inir->chunkPtr, 1);
            struct string section_name;
            ssize_t bytes_read = ini_scan_for(inir, &section_name, struct_string("]"));
            if (bytes_read < 1) return ret;
            section_name = string_trim(section_name);

            size_t len = MIN(section_name.length, INI_SECTION_NAME_MAX_LENGTH);
            memcpy(inir->current_section_name, section_name.data, len);
            inir->current_section.data = inir->current_section_name;
            inir->current_section.length = section_name.length;

            inir->chunkPtr = string_advance(inir->chunkPtr, bytes_read + 1);
        } else {
            struct string key = inir->chunkPtr;
            ssize_t bytes_read = ini_scan_for(inir, &key, struct_string("="));
            if (bytes_read < 1) return ret;
            ret.key = *arena_copystring(arena, string_trim(key));

            inir->chunkPtr = string_advance(inir->chunkPtr, bytes_read + 1);

            struct string value = inir->chunkPtr;
            bytes_read = ini_scan_for(inir, &value, struct_string("\r\n"));
            if (bytes_read < 1) return ret;

            ret.value = *arena_copystring(arena, string_trim(value));

            if (inir->current_section.length) {
                ret.section = *arena_copystring(arena, inir->current_section);
            }
            ret.valid = true;

            inir->chunkPtr = string_advance(inir->chunkPtr, bytes_read + 1);
            return ret;
        }
    }
    return ret;
}

ssize_t ini_fill_chunk(struct ini_reader *inir)
{
    if (inir->chunkPtr.length > 0) {
        // move chunk remainder to beginning

        ptrdiff_t chunkOffset = inir->chunkPtr.data - inir->chunk.data;
        if (inir->chunkPtr.length <= inir->chunk.length - chunkOffset) {
            memcpy(inir->chunk.data, inir->chunkPtr.data, inir->chunkPtr.length);
        } else {
            // refuse to overflow
            return -2;
        }
    }

    ssize_t bytes_read = ioreader_read(inir->ioreader,
                                       inir->chunk.data + inir->chunkPtr.length,
                                       inir->chunk.length - inir->chunkPtr.length);
    if (bytes_read > 0) {
        inir->chunkPtr.data = inir->chunk.data;
        inir->chunkPtr.length += bytes_read;
    }

    return bytes_read;
}

ssize_t ini_scan_for(struct ini_reader *inir, struct string *out, struct string delims)
{
    ptrdiff_t offset = string_find_any(inir->chunkPtr, delims);
    if (offset == -1) {
        if (ini_fill_chunk(inir) == -1) {
            return -1;
        }
        offset = string_find_any(inir->chunkPtr, delims);
        if (offset == -1) return -1;
    }
    out->data = inir->chunkPtr.data;
    out->length = offset;
    return offset;
}


ssize_t ini_write_keyvalue(struct iowriter *iowriter, struct string key, struct string value)
{
    ssize_t bytes_read = iowriter_write(iowriter, key.data, key.length);
    bytes_read += iowriter_write(iowriter, &ini_kv_separator, 1);
    bytes_read += iowriter_write(iowriter, value.data, value.length);
    bytes_read += iowriter_write(iowriter, &ini_lineending, 1);
    return bytes_read;
}
ssize_t ini_write_section(struct iowriter *iowriter, struct string section_name)
{
    ssize_t bytes_read = iowriter_write(iowriter, &ini_section_prefix, 1);
    bytes_read += iowriter_write(iowriter, section_name.data, section_name.length);
    bytes_read += iowriter_write(iowriter, &ini_section_suffix, 1);
    bytes_read += iowriter_write(iowriter, &ini_lineending, 1);
    return bytes_read;
}
