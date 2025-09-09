#pragma once

#include <stddef.h>
#include <sys/types.h>
#include <stdbool.h>

enum iostream_seek_pos {
    iostream_seek_pos_start,
    iostream_seek_pos_current,
    iostream_seek_pos_end,
};

struct iostream {
    ssize_t (*read)(void *dest, size_t count, void *ctx);
    ssize_t (*write)(void *src, size_t count, void *ctx);
    ssize_t (*seek)(size_t count, enum iostream_seek_pos position, void *ctx);
    bool (*close)(void *ctx);
    void *ctx;
};

#define iostream_read(ios, dest, count) ((ios)->read((dest), (count), (ios)->ctx))
#define iostream_seek(ios, count, pos) ((ios)->seek((count), (pos), (ios)->ctx))
#define iostream_write(ios, src, count) ((ios)->write((src), (count), (ios)->ctx))
#define iostream_close(ios) ((ios)->close((ios)->ctx))
