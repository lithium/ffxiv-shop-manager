#pragma once

#include <stddef.h>
#include <sys/types.h>

struct ioreader {
    ssize_t (*read)(void *dest, size_t count, void *ctx);
    void *ctx;
};

#define ioreader_read(ioreader, dest, count) ((ioreader)->read((dest), (count), (ioreader)->ctx))
