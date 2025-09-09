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


enum datfile_descriptor_type {
    DATFILE_UINT32,
    DATFILE_INT32,
    DATFILE_STRING,
    DATFILE_INT8,
    DATFILE_INT32_ARRAY,
    DATFILE_FLOAT,
    DATFILE_TABLE
};

struct datfile_descriptor;
struct datfile_descriptor {
    enum datfile_descriptor_type type;
    size_t offset;
    size_t count;					   // used for ARRAY and TABLE
    struct datfile_descriptor *descr;  // used for TABLE
    size_t descr_count;
    size_t member_size;				   // used for TABLE
};

ssize_t datfile_write_header(struct iostream *writer, struct string version, struct string identifier);
ssize_t datfile_write_section(struct iostream *writer, struct string section_name, void *data, size_t member_size, size_t member_count);
ssize_t datfile_write_section_descriptors(struct iostream *writer, struct string section_name, void *data, size_t member_size, size_t member_count, struct datfile_descriptor *descr, size_t descr_count);
ssize_t datfile_write_footer(struct iostream *writer);

struct datfile_header datfile_read_header(struct iostream *reader, struct arena *arena);
struct datfile_section_header datfile_read_section_header(struct iostream *reader, struct arena *arena);
ssize_t datfile_read_section(struct iostream *reader, struct datfile_section_header header, void *dest);
ssize_t datfile_read_section_descriptors(struct iostream *reader, struct datfile_section_header header, void **dest, struct datfile_descriptor *descr, size_t descr_count, struct arena *arena);
ssize_t datfile_skip_section(struct iostream *reader, struct datfile_section_header header);


// internal
ssize_t datfile_write_string(struct iostream *writer, struct string s);
ssize_t datfile_read_string(struct iostream *reader, struct string *out_string, struct arena *arena);

ssize_t datfile_write_size(struct iostream *writer, size_t size);
ssize_t datfile_read_size(struct iostream *reader, size_t *out_size);
ssize_t datfile_write_uint32(struct iostream *writer, uint_fast32_t v);
ssize_t datfile_read_uint32(struct iostream *reader, uint_fast32_t *out_size);
ssize_t datfile_write_int32(struct iostream *writer, int_fast32_t v);
ssize_t datfile_read_int32(struct iostream *reader, int_fast32_t *out_size);
ssize_t datfile_write_int8(struct iostream *writer, int_fast8_t v);
ssize_t datfile_read_int8(struct iostream *reader, int_fast8_t *out_size);
ssize_t datfile_write_float(struct iostream *writer, float v);
ssize_t datfile_read_float(struct iostream *reader, float *out_size);
