#include "iostream_impl_libc.h"

#include <unistd.h>  // read, write, close, lseek
#include <assert.h>

void iostream_libc_init(struct iostream_libc *ioslibc, int fd)
{
    ioslibc->fd = fd;
    ioslibc->as_iostream.read = iostream_libc_read;
    ioslibc->as_iostream.write = iostream_libc_write;
    ioslibc->as_iostream.seek = iostream_libc_seek;
    ioslibc->as_iostream.close = iostream_libc_close;
    ioslibc->as_iostream.ctx = ioslibc;
    ioslibc->valid = true;
}

ssize_t iostream_libc_read(void *dest, size_t count, void *ctx)
{
    struct iostream_libc *ioslibc = (struct iostream_libc*)ctx;
    return read(ioslibc->fd, dest, count);
}
ssize_t iostream_libc_write(void *src, size_t count, void *ctx)
{
    struct iostream_libc *ioslibc = (struct iostream_libc*)ctx;
    return write(ioslibc->fd, src, count);
}
bool iostream_libc_close(void *ctx)
{
    struct iostream_libc *ioslibc = (struct iostream_libc*)ctx;
    return close(ioslibc->fd) == 0;
}

ssize_t iostream_libc_seek(size_t count, enum iostream_seek_pos pos, void *ctx)
{
    struct iostream_libc *ioslibc = (struct iostream_libc*)ctx;
    int whence = -1;
    switch (pos) {
        case iostream_seek_pos_start:
            whence = SEEK_SET;
            break;
        case iostream_seek_pos_current:
            whence = SEEK_CUR;
            break;
        case iostream_seek_pos_end:
            whence = SEEK_END;
            break;
        default:
            assert(false);
    }

    return lseek(ioslibc->fd, count, whence);
}
