#include "ringbuffer.h"

#include <string.h>  // memchr
#include <unistd.h>  // read
#include <sys/param.h>    // MIN

void ringbuffer_init(struct ringbuffer *buf, ptrdiff_t capacity, struct allocator *allocator)
{
    buf->capacity = capacity;
    buf->allocator = allocator;
    buf->data = allocator_alloc(allocator, capacity * sizeof(uint8_t));
    ringbuffer_reset(buf);
}
struct ringbuffer ringbuffer_create(ptrdiff_t capacity, struct allocator *allocator)
{
    struct ringbuffer buf = {0};
    ringbuffer_init(&buf, capacity, allocator);
    return buf;
}

void ringbuffer_cleanup(struct ringbuffer *buf)
{
    if (!buf) return;
    allocator_free(buf->allocator, buf->data, buf->capacity * sizeof(uint8_t));
}

void ringbuffer_reset(struct ringbuffer *buf)
{
    buf->head = buf->tail = buf->data;
}

ptrdiff_t ringbuffer_available(struct ringbuffer *buf) {
    if (buf->head >= buf->tail) {
        return buf->capacity - (buf->head - buf->tail);
    }
    return buf->capacity - (buf->tail - buf->head);
}

void ringbuffer_advance(struct ringbuffer *buf, ptrdiff_t amount) {
    if (buf->head < buf->tail) {
        buf->head += MIN(amount, buf->tail - buf->head) + 1;
    } else {
        buf->head = buf->data + (amount - (buf->head - buf->data)) + 1;
    }
}

ssize_t ringbuffer_find_byte(struct ringbuffer *buf, uint8_t c)
{
    uint8_t *p = NULL;

    if (buf->head == buf->tail) {
        // empty
        return -1;
    }

    if (buf->head > buf->tail) {
        // wrap scan
        // from head to end of buffer
        p = memchr(buf->head, c, buf->capacity - (buf->head - buf->data));
        if (p) {
            return p - buf->data;
        }
        // from start of buffer to tail
        p = memchr(buf->data, c, buf->tail - buf->data);
        if (p) {
            return p - buf->data;
        }
    }

    // from head to tail
    p = memchr(buf->head, c, buf->tail - buf->head);
    if (p) {
        return p - buf->head;
    }

    // not found!
    return -1;
}

void ringbuffer_copy_from(struct ringbuffer *buf, void *dest, ptrdiff_t n)
{
    ptrdiff_t avail = ringbuffer_available(buf);
    ptrdiff_t head_index = (buf->head - buf->data);
    ptrdiff_t amount = MIN(avail, n);
    ptrdiff_t til_end = buf->capacity - head_index;

    memcpy(dest, buf->head, amount);
    if (amount > til_end) {
        // wrapped
        memcpy(dest+amount, buf->data, n - amount);
        buf->head = buf->data + (n - amount) + 1;
    } else {
        buf->head += amount+1;
    }
}

struct string ringbuffer_available_space(struct ringbuffer *buf, ptrdiff_t n)
{
    struct string ret = {
        .data = buf->tail,
        .length = MIN(n, buf->capacity - (buf->tail - buf->data)),
    };
    return ret;
}

ssize_t ringbuffer_read_into(struct ringbuffer *buf, int fd, ptrdiff_t n)
{
    if (n > buf->capacity) {
        // read would overflow entire buffer!
        return -1;
    }

    ptrdiff_t avail = buf->capacity - (buf->tail - buf->data);
    if (avail > n) {
        ssize_t amount = read(fd, buf->tail, n);
        buf->tail += amount;
        return amount;
    } else {
        //need to wrap
        // read enough to fill to end of buffer
        ssize_t end_count = read(fd, buf->tail, avail);

        // read the rest and put at start of buffer
        ssize_t start_count = read(fd, buf->data, n - end_count);
        buf->tail = buf->data + ((start_count + 1) % buf->capacity);

        return end_count + start_count;
    }
}

struct string ringbuffer_readline(struct ringbuffer *buf, struct arena *arena)
{
    struct string line = {
        .data = NULL,
        .length = 0
    };
    ssize_t len = ringbuffer_find_byte(buf, '\n');

    if (len > 0) {
        line.data = arena_alloc(arena, sizeof(char), len);
        line.length = len;
        ringbuffer_copy_from(buf, (void*)line.data, line.length);
        if (line.data[line.length-1] == '\r') { // truncate dos line endings
            line.length -= 1;
        }
    };
    return line;
}
