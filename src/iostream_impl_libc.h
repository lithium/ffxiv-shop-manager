#pragma once

#include <stdbool.h>

#include "iostream.h"

struct iostream_libc {
    bool valid;
    int fd;
    struct iostream as_iostream;
};

void iostream_libc_init(struct iostream_libc *ioreader_libc, int fd);
ssize_t iostream_libc_read(void *dest, size_t count, void *ctx);
ssize_t iostream_libc_seek(size_t count, enum iostream_seek_pos pos, void *ctx);
ssize_t iostream_libc_write(void *src, size_t count, void *ctx);
bool iostream_libc_close(void *ctx);
