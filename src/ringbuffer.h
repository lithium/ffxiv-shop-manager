#pragma once

#include <stdint.h>
#include <stddef.h>
#include <sys/types.h>

#include "allocator.h"
#include "arena.h"
#include "struct_string.h"


struct ringbuffer {
    uint8_t *data;
    ptrdiff_t capacity;
    uint8_t *head;
    uint8_t *tail;
    struct allocator *allocator;
};


struct ringbuffer ringbuffer_create(ptrdiff_t capacity, struct allocator *allocator);
void ringbuffer_init(struct ringbuffer *buf, ptrdiff_t capacity, struct allocator *allocator);
void ringbuffer_cleanup(struct ringbuffer *buf);
void ringbuffer_reset(struct ringbuffer *buf);

void ringbuffer_advance(struct ringbuffer *buf, ptrdiff_t amount);
ptrdiff_t ringbuffer_available(struct ringbuffer *buf);
ssize_t ringbuffer_find_byte(struct ringbuffer *buf, uint8_t c);

// void ringbuffer_copy_into(struct ringbuffer *buf, void *src, ptrdiff_t n);
void ringbuffer_copy_from(struct ringbuffer *buf, void *dest, ptrdiff_t n);
ssize_t ringbuffer_read_into(struct ringbuffer *buf, int fd, ptrdiff_t n);
// void ringbuffer_write_from(struct ringbuffer *buf, int fd, ptrdiff_t n);

struct string ringbuffer_readline(struct ringbuffer *buf, struct arena *arena);
struct string ringbuffer_available_space(struct ringbuffer *buf, ptrdiff_t n);
