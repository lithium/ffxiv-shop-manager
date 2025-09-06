#pragma once

#include <stddef.h>
#include <sys/types.h>

struct iowriter {
    ssize_t (*write)(void *src, size_t count, void *ctx);
    void *ctx;
};

#define iowriter_write(iowriter, src, count) ((iowriter)->write((src), (count), (iowriter)->ctx))
