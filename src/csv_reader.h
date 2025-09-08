#pragma once

#include "arena.h"
#include "allocator.h"
#include "iostream.h"
#include "struct_array.h"
#include "struct_string.h"


struct csv_reader {
    struct iostream *iostream;
    struct allocator *allocator;
    struct string chunk;
    size_t chunkSize;
    size_t leftoverSize;
    struct string chunkPtr;
};

struct csv_reader csv_reader_create(struct iostream *iostream, size_t chunkSize, struct allocator *allocator);
void csv_reader_init(struct csv_reader *reader, struct iostream *iostream, size_t chunkSize, struct allocator *allocator);
void csv_reader_cleanup(struct csv_reader *reader);
struct string *csv_reader_nextrow(struct csv_reader *reader, struct arena *arena);
