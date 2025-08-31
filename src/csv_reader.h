#pragma once


#include "arena.h"
#include "ringbuffer.h"
#include "allocator.h"
#include "ioreader.h"
#include "struct_array.h"
#include "struct_string.h"


struct csv_reader {
    struct ioreader *ioreader;
    struct ringbuffer ringbuf;
    struct allocator *allocator;
};

struct csv_reader csv_reader_create(struct ioreader *ioreader, struct allocator *allocator);
void csv_reader_init(struct csv_reader *reader, struct ioreader *ioreader, struct allocator *allocator);
struct string *csv_reader_nextrow(struct csv_reader *reader, struct arena *arena);
