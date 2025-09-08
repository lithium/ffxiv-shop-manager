#pragma once
#include <stddef.h>
#include <stdbool.h>

#include "struct_string.h"
#include "arena.h"
#include "iostream.h"


struct datfile_header {
    bool valid;
    struct string cookie;
    struct string version;
    struct string identifier;
};

struct datfile_section_header {
    bool valid;
    struct string name;
    size_t member_size;
    size_t member_count;
};


ssize_t datfile_write_header(struct iostream *writer, struct string version, struct string identifier);
ssize_t datfile_write_section(struct iostream *writer, struct string section_name, void *data, size_t member_size, size_t member_count);
ssize_t datfile_write_footer(struct iostream *writer);

struct datfile_header datfile_read_header(struct iostream *reader, struct arena *arena);
struct datfile_section_header datfile_read_section_header(struct iostream *reader, struct arena *arena);
ssize_t datfile_read_section(struct iostream *reader, struct datfile_section_header header, void *dest);
ssize_t datfile_skip_section(struct iostream *reader, struct datfile_section_header header);


// internal
ssize_t datfile_write_string(struct iostream *writer, struct string s);
ssize_t datfile_read_string(struct iostream *reader, struct string *out_string, struct arena *arena);
ssize_t datfile_write_size(struct iostream *writer, size_t size);
ssize_t datfile_read_size(struct iostream *reader, size_t *out_size);
