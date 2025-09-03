#pragma once

#include <stdbool.h>

#include "ioreader.h"

struct ioreader_libc {
    int fd;
    struct ioreader as_ioreader;
    bool valid;
};

void ioreader_libc_init(struct ioreader_libc *ioreader_libc, int fd);
ssize_t ioreader_libc_read(void *dest, size_t count, void *ctx);
