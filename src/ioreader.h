#pragma once

#include <stddef.h>
#include <sys/types.h>


enum SeekPosition {
    SeekPosition_Start,
    SeekPosition_Current,
    SeekPosition_End,
};

struct ioreader {
    ssize_t (*read)(void *dest, size_t count, void *ctx);
    ssize_t (*seek)(size_t count, enum SeekPosition position, void *ctx);
    void *ctx;
};

#define ioreader_read(ioreader, dest, count) ((ioreader)->read((dest), (count), (ioreader)->ctx))
#define ioreader_seek(ioreader, count, pos) ((ioreader)->seek((count), (pos), (ioreader)->ctx))
