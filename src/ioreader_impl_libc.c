#include "ioreader_impl_libc.h"

#include <unistd.h>  // read
#include <assert.h>

void ioreader_libc_init(struct ioreader_libc *ioreader_libc, int fd)
{
    ioreader_libc->fd = fd;
    ioreader_libc->as_ioreader.read = ioreader_libc_read;
    ioreader_libc->as_ioreader.seek = ioreader_libc_seek;
    ioreader_libc->as_ioreader.ctx = ioreader_libc;
    ioreader_libc->valid = true;
}

ssize_t ioreader_libc_read(void *dest, size_t count, void *ctx)
{
    struct ioreader_libc *ioreader_libc = (struct ioreader_libc*)ctx;
    return read(ioreader_libc->fd, dest, count);
}

ssize_t ioreader_libc_seek(size_t count, enum SeekPosition pos, void *ctx)
{
    struct ioreader_libc *ioreader_libc = (struct ioreader_libc*)ctx;
    int whence = -1;
    switch (pos) {
        case SeekPosition_Start:
            whence = SEEK_SET;
            break;
        case SeekPosition_Current:
            whence = SEEK_CUR;
            break;
        case SeekPosition_End:
            whence = SEEK_END;
            break;
        default:
            assert(false);
    }

    return lseek(ioreader_libc->fd, count, whence);
}
