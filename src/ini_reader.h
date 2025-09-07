#pragma once

#include "arena.h"
#include "struct_string.h"
#include <stdbool.h>
#include "ioreader.h"
#include "iowriter.h"

#define INI_SECTION_NAME_MAX_LENGTH 255

struct ini_reader {
    struct ioreader *ioreader;
    struct arena *arena;
    struct string chunk;
    size_t chunkSize;
    size_t leftoverSize;
    struct string chunkPtr;

    char current_section_name[INI_SECTION_NAME_MAX_LENGTH];
    struct string current_section;
};


struct ini_value {
    bool valid;
    struct string key;
    struct string value;
    struct string section;
};


void ini_reader_init(struct ini_reader *inir, struct ioreader *ioreader, size_t chunkSize, struct arena *arena);
struct ini_value ini_reader_next(struct ini_reader *inir, struct arena *arena);

ssize_t ini_fill_chunk(struct ini_reader *inir);
ssize_t ini_scan_for(struct ini_reader *inir, struct string *out, struct string delims);

ssize_t ini_write_keyvalue(struct iowriter *iowriter, struct string key, struct string value);
ssize_t ini_write_section(struct iowriter *iowriter, struct string section_name);
