#pragma once

#include <stdbool.h>

#include "ioreader.h"

struct ioreader_libc {
    bool valid;
    int fd;
    struct ioreader as_ioreader;
};

void ioreader_libc_init(struct ioreader_libc *ioreader_libc, int fd);
ssize_t ioreader_libc_read(void *dest, size_t count, void *ctx);
ssize_t ioreader_libc_seek(size_t count, enum SeekPosition pos, void *ctx);
