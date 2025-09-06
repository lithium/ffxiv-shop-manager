#pragma once

#include "iowriter.h"
#include <stdbool.h>


struct iowriter_libc {
    int fd;
    struct iowriter as_iowriter;
    bool valid;
};

void iowriter_libc_init(struct iowriter_libc *iow_libc, int fd);
ssize_t iowriter_libc_write(void *src, size_t count, void *ctx);

