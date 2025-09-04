#pragma once

#include <stddef.h>
#include <sys/types.h>

#include "ioreader.h"

struct ioreader_buffer {
    char *buffer;
    size_t bufferSize;
    size_t pos;
    struct ioreader as_ioreader;
};

void ioreader_buffer_init(struct ioreader_buffer *iorb, char *buffer, ssize_t size);
ssize_t ioreader_buffer_read(void *dest, size_t count, void *ctx);
