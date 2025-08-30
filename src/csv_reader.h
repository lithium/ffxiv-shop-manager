#pragma once

#include <SDL3/SDL_iostream.h>

#include "arena.h"
#include "ringbuffer.h"
#include "allocator.h"
#include "struct_array.h"
#include "struct_string.h"


struct csv_reader {
    SDL_IOStream *ios;
    struct ringbuffer ringbuf;
    struct allocator *allocator;
};

struct csv_reader csv_reader_create(SDL_IOStream *ios, struct allocator *allocator);
void csv_reader_init(struct csv_reader *reader, SDL_IOStream *ios, struct allocator *allocator);
struct string *csv_reader_nextrow(struct csv_reader *reader, struct arena *arena);
