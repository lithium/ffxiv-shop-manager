#include "ioreader_impl_buffer.h"

#include <sys/param.h>  // MIN
#include <string.h> // memcpy

void ioreader_buffer_init(struct ioreader_buffer *iorb, char *buffer, ssize_t size)
{
    iorb->buffer = buffer;
    iorb->bufferSize = size;
    iorb->pos = 0;
    iorb->as_ioreader.read = ioreader_buffer_read;
    iorb->as_ioreader.ctx = iorb;
}

ssize_t ioreader_buffer_read(void *dest, size_t count, void *ctx)
{
    struct ioreader_buffer *iorb = (struct ioreader_buffer *)ctx;

    size_t left = iorb->bufferSize - iorb->pos;
    size_t amount = MIN(left, count);
    memcpy(dest, iorb->buffer + iorb->pos, amount);
    iorb->pos += amount;
    return amount;
}
