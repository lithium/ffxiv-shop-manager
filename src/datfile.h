#pragma once
#include <stddef.h>
#include <stdbool.h>

#include "struct_string.h"
#include "arena.h"
#include "iowriter.h"
#include "ioreader.h"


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


ssize_t datfile_write_header(struct iowriter *writer, struct string version, struct string identifier);
ssize_t datfile_write_section(struct iowriter *writer, struct string section_name, void *data, size_t member_size, size_t member_count);
ssize_t datfile_write_footer(struct iowriter *writer);

struct datfile_header datfile_read_header(struct ioreader *reader, struct arena *arena);
struct datfile_section_header datfile_read_section_header(struct ioreader *reader, struct arena *arena);
ssize_t datfile_read_section(struct ioreader *reader, struct datfile_section_header header, void *dest);
ssize_t datfile_skip_section(struct ioreader *reader, struct datfile_section_header header);


// internal
ssize_t datfile_write_string(struct iowriter *writer, struct string s);
ssize_t datfile_read_string(struct ioreader *reader, struct string *out_string, struct arena *arena);
ssize_t datfile_write_size(struct iowriter *writer, size_t size);
ssize_t datfile_read_size(struct ioreader *reader, size_t *out_size);
