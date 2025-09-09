#include "path.h"

#include <string.h> //memcpy

struct string path_join(struct string dirname, struct string filename, struct arena *scratch)
{
    if (dirname.data[dirname.length-1] == '/') {
        dirname.length--;
    }

    size_t len = dirname.length + filename.length + 1;
    struct string ret = {
        .data = arena_new(scratch, char, len + 1), // extra byte for null terminator
        .length = len,
    };
    memcpy(ret.data, dirname.data, dirname.length);

    ret.data[dirname.length] = '/';
    memcpy(ret.data + dirname.length + 1, filename.data, filename.length);
    ret.data[ret.length] = 0; // null terminate
    return ret;
}
