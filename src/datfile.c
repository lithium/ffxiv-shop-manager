#include "datfile.h"
#include <assert.h>

static struct string FILE_COOKIE = struct_string("DATFILE1");
static struct string SECTION_COOKIE = struct_string("SECTION");
static struct string FOOTER_COOKIE = struct_string("DATFILEND");


ssize_t datfile_write_header(struct iostream *writer, struct string version, struct string identifier)
{
    size_t total = 0;
    ssize_t ret;

    ret = datfile_write_string(writer, FILE_COOKIE);
    if (ret == -1) return -1;
    else total += ret;

    ret = datfile_write_string(writer, version);
    if (ret == -1) return -1;
    else total += ret;

    ret = datfile_write_string(writer, identifier);
    if (ret == -1) return -1;
    else total += ret;

    return total;
}

struct datfile_header datfile_read_header(struct iostream *reader, struct arena *arena)
{
    struct datfile_header header = {.valid = false};
    ssize_t ret = datfile_read_string(reader, &(header.cookie), arena);
    if (ret == -1) return header;
    if (!string_equals(header.cookie, FILE_COOKIE)) return header;

    ret = datfile_read_string(reader, &(header.version), arena);
    if (ret == -1) return header;

    ret = datfile_read_string(reader, &(header.identifier), arena);
    if (ret == -1) return header;

    header.valid = true;
    return header;
}

ssize_t datfile_write_section(struct iostream *writer, struct string section_name, void *data, size_t member_size, size_t member_count)
{
    ssize_t total = 0;
    ssize_t ret = datfile_write_string(writer, SECTION_COOKIE);
    if (ret == -1) return -1;
    else total += ret;

    ret = datfile_write_string(writer, section_name);
    if (ret == -1) return -1;
    else total += ret;

    ret = datfile_write_size(writer, member_size);
    if (ret == -1) return -1;
    else total += ret;

    ret = datfile_write_size(writer, member_count);
    if (ret == -1) return -1;
    else total += ret;

    if (data && member_size && member_count) {
        ret = iostream_write(writer, data, member_size * member_count);
        if (ret == -1) return -1;
        else total += ret;
    }

    return total;
}

static ssize_t datfile_write_descriptor_table(struct iostream *writer, void *p, struct datfile_descriptor *descr, size_t descr_count)
{
    ssize_t ret = -1;
    size_t total = 0;

    for (int i=0; i < descr_count; i++) {
        struct datfile_descriptor *d = &descr[i];
        switch (d->type) {
            case DATFILE_INT8:
                ret = datfile_write_int8(writer, *(int_fast8_t*)(p + d->offset));
                if (ret == -1) return -1;
                else total += ret;
                break;
            case DATFILE_INT32:
                ret = datfile_write_int32(writer, *(int_fast32_t*)(p + d->offset));
                if (ret == -1) return -1;
                else total += ret;
                break;
            case DATFILE_INT32_ARRAY: {
                int_fast32_t *arr = (int_fast32_t*)(p + d->offset);
                for (int idx=0; idx < d->count; idx++) {
                    ret = datfile_write_int32(writer, arr[idx]);
                    if (ret == -1) return -1;
                    else total += ret;
                }
                break;
            }
            case DATFILE_FLOAT:
                ret = datfile_write_float(writer, *(float*)(p + d->offset));
                if (ret == -1) return -1;
                else total += ret;
                break;
            case DATFILE_UINT32:
                ret = datfile_write_uint32(writer, *(uint_fast32_t*)(p + d->offset));
                if (ret == -1) return -1;
                else total += ret;
                break;
            case DATFILE_STRING: {
                struct string *sp = (struct string *)(p + d->offset);
                ret = datfile_write_string(writer, *sp);
                if (ret == -1) return -1;
                else total += ret;
                break;
            }
            case DATFILE_TABLE: {
                void *row = p + d->offset;
                for (int idx=0; idx < d->count; idx++) {
                    ret = datfile_write_descriptor_table(writer, row, d->descr, d->descr_count);
                    if (ret == -1) return -1;
                    else total += ret;

                    row += d->member_size;
                }
                break;
            }
            default:
                assert(false);
        }
    }

    return total;
}

static ssize_t datfile_read_descriptor_table(struct iostream *reader, void *p, struct datfile_descriptor *descr, size_t descr_count, struct arena *arena)
{
    ssize_t ret = -1;
    size_t total = 0;
    for (int i=0; i < descr_count; i++) {
        struct datfile_descriptor *d = &descr[i];
        switch (d->type) {
        case DATFILE_INT8:
            ret = datfile_read_int8(reader, (int_fast8_t*)(p + d->offset));
            if (ret == -1) return -1;
            else total += ret;
            break;
        case DATFILE_INT32:
            ret = datfile_read_int32(reader, (int_fast32_t*)(p + d->offset));
            if (ret == -1) return -1;
            else total += ret;
            break;
        case DATFILE_INT32_ARRAY: {
            int_fast32_t *arr = (int_fast32_t *)(p + d->offset);
            for (int idx=0; idx < d->count; idx++) {
                ret = datfile_read_int32(reader, &arr[idx]);
                if (ret == -1) return -1;
                else total += ret;
            }
            break;
        }
        case DATFILE_FLOAT:
            ret = datfile_read_float(reader, (float*)(p + d->offset));
            if (ret == -1) return -1;
            else total += ret;
            break;
        case DATFILE_UINT32:
            ret = datfile_read_uint32(reader, (uint_fast32_t*)(p + d->offset));
            if (ret == -1) return -1;
            else total += ret;
            break;
        case DATFILE_STRING: {
            struct string *stringptr = (struct string *)(p + d->offset);
            ret = datfile_read_string(reader, stringptr, arena);
            if (ret == -1) return -1;
            else total += ret;
            break;
        }
        case DATFILE_TABLE: {
            void *row = p + d->offset;
            for (int idx=0; idx < d->count; idx++) {
                ret = datfile_read_descriptor_table(reader, row, d->descr, d->descr_count, arena);
                if (ret == -1) return -1;
                else total += ret;

                row += d->member_size;
            }
            break;
        }
        default:
            assert(false);
        }
    }
    return total;
}

ssize_t datfile_write_section_descriptors(struct iostream *writer, struct string section_name, void *data, size_t member_size, size_t member_count, struct datfile_descriptor *descr, size_t descr_count)
{
    ssize_t total = 0;
    ssize_t ret = datfile_write_string(writer, SECTION_COOKIE);
    if (ret == -1) return -1;
    else total += ret;

    ret = datfile_write_string(writer, section_name);
    if (ret == -1) return -1;
    else total += ret;

    ret = datfile_write_size(writer, member_size);
    if (ret == -1) return -1;
    else total += ret;

    ret = datfile_write_size(writer, member_count);
    if (ret == -1) return -1;
    else total += ret;

    for (int m=0; m < member_count; m++) {
        void *p = data + (m*member_size);
        ret = datfile_write_descriptor_table(writer, p, descr, descr_count);
        if (ret == -1) return -1;
        else total += ret;
    }

    return total;
}
ssize_t datfile_read_section_descriptors(struct iostream *reader, struct datfile_section_header section_head, void **dest, struct datfile_descriptor *descr, size_t descr_count, struct arena *arena)
{
    ssize_t ret = -1;
    size_t total = 0;

    *dest = arena_alloc(arena, section_head.member_size, section_head.member_count);
    for (int m=0; m < section_head.member_count; m++) {
        void *p = *dest + (m*section_head.member_size);
        ret = datfile_read_descriptor_table(reader, p, descr, descr_count, arena);
        if (ret == -1) return -1;
        else total += ret;
    }

    return total;
}

ssize_t datfile_write_footer(struct iostream *writer)
{
    return datfile_write_section(writer, FOOTER_COOKIE, NULL, 0, 0);
}

struct datfile_section_header datfile_read_section_header(struct iostream *reader, struct arena *arena)
{
   struct datfile_section_header header = {.valid = false};
   size_t total = 0;

   struct string cookie = {0};
   ssize_t ret = datfile_read_string(reader, &cookie, arena);
   if (ret == -1 || !string_equals(SECTION_COOKIE, cookie)) return header;

   ret = datfile_read_string(reader, &(header.name), arena);
   if (ret == -1) return header;

   if (string_equals(header.name, FOOTER_COOKIE)) {
       return header;
   }

   ret = datfile_read_size(reader, &(header.member_size));
   if (ret == -1) return header;

   ret = datfile_read_size(reader, &(header.member_count));
   if (ret == -1) return header;

   header.valid = true;
   return header;
}
ssize_t datfile_read_section(struct iostream *reader, struct datfile_section_header header, void *dest)
{
    if (!header.valid) return -1;
    return iostream_read(reader, dest, header.member_size * header.member_count);
}
ssize_t datfile_skip_section(struct iostream *reader, struct datfile_section_header header)
{
    return iostream_seek(reader, header.member_size * header.member_count, iostream_seek_pos_current);
}


ssize_t datfile_write_string(struct iostream *writer, struct string s)
{
    ssize_t total = 0;
    ssize_t ret = datfile_write_size(writer, s.length);
    if (ret == -1) return -1;
    else total += ret;

    ret = iostream_write(writer, s.data, s.length);
    if (ret == -1) return -1;
    else total += ret;

    return total;
}

ssize_t datfile_read_string(struct iostream *reader, struct string *s, struct arena *arena)
{
    size_t bytes_read = 0;

    ssize_t ret = datfile_read_size(reader, &(s->length));
    if (ret == -1) return -1;
    else bytes_read += ret;

    s->data = arena_alloc(arena, sizeof(char), s->length);

    ret = iostream_read(reader, s->data, s->length);
    if (ret == -1) return -1;
    else bytes_read += ret;

    return bytes_read;
}

ssize_t datfile_write_size(struct iostream *writer, size_t size)
{
    return datfile_write_uint32(writer, size);
}
ssize_t datfile_read_size(struct iostream *reader, size_t *out)
{
    uint_fast32_t v = 0;
    int ret = datfile_read_uint32(reader, &v);
    *out = v;
    return ret;
}



ssize_t datfile_write_uint32(struct iostream *writer, uint_fast32_t v)
{
    uint_fast32_t be = htobe32(v);
    return iostream_write(writer, &be, sizeof(uint_fast32_t));
}
ssize_t datfile_read_uint32(struct iostream *reader, uint_fast32_t *out)
{
    uint_fast32_t be = 0;
    ssize_t ret = iostream_read(reader, &be, sizeof(uint_fast32_t));
    if (ret == -1) return -1;
    *out = be32toh(be);
    return ret;
}

ssize_t datfile_write_int32(struct iostream *writer, int_fast32_t v)
{
    int_fast32_t be = htobe32(v);
    return iostream_write(writer, &be, sizeof(int_fast32_t));
}
ssize_t datfile_read_int32(struct iostream *reader, int_fast32_t *out)
{
    int_fast32_t be = 0;
    ssize_t ret = iostream_read(reader, &be, sizeof(int_fast32_t));
    if (ret == -1) return -1;
    *out = be32toh(be);
    return ret;
}

ssize_t datfile_write_int8(struct iostream *writer, int_fast8_t v)
{
    return iostream_write(writer, &v, sizeof(int_fast8_t));
}
ssize_t datfile_read_int8(struct iostream *reader, int_fast8_t *out)
{
    return iostream_read(reader, out, sizeof(int_fast8_t));
}


ssize_t datfile_write_float(struct iostream *writer, float v)
{
    uint_fast32_t temp = (uint_fast32_t)v;
    return datfile_write_uint32(writer, temp);
}
ssize_t datfile_read_float(struct iostream *reader, float *out_size)
{
    uint_fast32_t temp = 0;
    ssize_t ret = datfile_read_uint32(reader, &temp);
    *out_size = (float)temp;
    return ret;
}
