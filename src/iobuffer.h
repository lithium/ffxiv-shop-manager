#pragma once

#include <stddef.h>
#include <sys/types.h>

#include "iostream.h"

struct iobuffer {
    char *buffer;
    size_t bufferSize;
    size_t pos;
    struct iostream as_iostream;
};

void iobuffer_init(struct iobuffer *iorb, char *buffer, ssize_t size);
ssize_t iobuffer_read(void *dest, size_t count, void *ctx);
ssize_t iobuffer_write(void *src, size_t count, void *ctx);
