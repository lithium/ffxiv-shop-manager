#include "ioreader_impl_libc.h"

#include <unistd.h>  // read

void ioreader_libc_init(struct ioreader_libc *ioreader_libc, int fd)
{
    ioreader_libc->fd = fd;
    ioreader_libc->as_ioreader.read = ioreader_libc_read;
    ioreader_libc->as_ioreader.ctx = ioreader_libc;
}

ssize_t ioreader_libc_read(void *dest, size_t count, void *ctx)
{
    struct ioreader_libc *ioreader_libc = (struct ioreader_libc*)ctx;
    return read(ioreader_libc->fd, dest, count);
}
