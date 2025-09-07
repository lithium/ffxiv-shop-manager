#include "iobuffer.h"

#include <sys/param.h>  // MIN
#include <string.h> // memcpy

void iobuffer_init(struct iobuffer *iob, char *buffer, ssize_t size)
{
    iob->buffer = buffer;
    iob->bufferSize = size;
    iob->pos = 0;
    iob->as_ioreader.read = iobuffer_read;
    iob->as_ioreader.ctx = iob;

    iob->as_iowriter.write = iobuffer_write;
    iob->as_iowriter.ctx = iob;
}

ssize_t iobuffer_read(void *dest, size_t count, void *ctx)
{
    struct iobuffer *iob = (struct iobuffer *)ctx;

    size_t left = iob->bufferSize - iob->pos;
    size_t amount = MIN(left, count);
    memcpy(dest, iob->buffer + iob->pos, amount);
    iob->pos += amount;
    return amount;
}

ssize_t iobuffer_write(void *src, size_t count, void *ctx)
{
    struct iobuffer *iob = (struct iobuffer *)ctx;
    if (iob->pos + count > iob->bufferSize) {
        // overflow
        return -2;
    }
    memcpy(iob->buffer + iob->pos, src, count);
    iob->pos += count;
    return count;
}
