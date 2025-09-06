#include "iowriter_impl_libc.h"

#include <unistd.h>  // write


void iowriter_libc_init(struct iowriter_libc *iow_libc, int fd)
{
    iow_libc->fd = fd;
    iow_libc->as_iowriter.write = iowriter_libc_write;
    iow_libc->as_iowriter.ctx = iow_libc;
    iow_libc->valid = true;
}
ssize_t iowriter_libc_write(void *src, size_t count, void *ctx)
{
    struct iowriter_libc *iow_libc = (struct iowriter_libc *)ctx;
    return write(iow_libc->fd, src, count);
}
