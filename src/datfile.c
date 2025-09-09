#include "datfile.h"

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
    // file is big endian
    uint32_t be = htobe32(size);
    return iostream_write(writer, &be, sizeof(uint32_t));
}
ssize_t datfile_read_size(struct iostream *reader, size_t *out)
{
    // file is big endian
    uint32_t be = 0;
    ssize_t ret = iostream_read(reader, &be, sizeof(uint32_t));
    if (ret == -1) return -1;
    *out = be32toh(be);
    return ret;
}
