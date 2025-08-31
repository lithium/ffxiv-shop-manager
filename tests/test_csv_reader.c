#include "run_test.h"
#include <stdio.h>





#include "../src/struct_string.h"
#include "../src/struct_array.h"
#include "../src/allocator_impl_libc.h"
#include "../src/csv_reader.h"



struct ExVersion {
    struct string id;
    struct string name;
};


struct ioreader_libc {
    int fd;
    struct ioreader as_ioreader;
    bool valid;
};

#include <unistd.h>  // read

ssize_t ioreader_libc_read(void *dest, size_t count, void *ctx)
{
    struct ioreader_libc *ioreader_libc = (struct ioreader_libc*)ctx;
    return read(ioreader_libc->fd, dest, count);
}

void ioreader_libc_init(struct ioreader_libc *ioreader_libc, int fd)
{
    ioreader_libc->fd = fd;
    ioreader_libc->as_ioreader.read = ioreader_libc_read;
    ioreader_libc->as_ioreader.ctx = ioreader_libc;
}


#include <string.h>  // memcpy
struct string *string_copyto(struct arena *arena, struct string s)
{
    struct string *ret = arena_new(arena, struct string, 1);
    ret->data = arena_new(arena, char, s.length);
    ret->length = s.length;
    memcpy(ret->data, s.data, s.length);
    return ret;
 }



#include <fcntl.h>  // open

static int test_csv_reader() {
    struct arena perm = arena_create(0x100000, &kLibcAllocator);
    struct arena scratch = arena_create(0x100000, &kLibcAllocator);

    int fd = open("/home/wiggins/src/ffxiv-shop-manager/.xiv-cache/ExVersion.csv", O_RDONLY);
    struct ioreader_libc ioreader = {0};
    ioreader_libc_init(&ioreader, fd);

    // SDL_IOStream *ios = SDL_IOFromFile("path.csv", "r");

    struct csv_reader reader = csv_reader_create(&(ioreader.as_ioreader), arena_allocator(&scratch));

    csv_reader_nextrow(&reader, &scratch); // skip first row

    //find header field indexes
    struct string *headers = csv_reader_nextrow(&reader, &scratch);
    size_t field_count = array_length(headers);
    ptrdiff_t idFieldIdx = -1;
    ptrdiff_t nameFieldIdx = -1;
    for (unsigned i=0; i < field_count; i++) {
        if (string_equals(headers[i], struct_string("#"))) {
            idFieldIdx = i;
        }
        else if (string_equals(headers[i], struct_string("Name"))) {
            nameFieldIdx = i;
        }
    }

    struct ExVersion *versions = struct_array(struct ExVersion, arena_allocator(&perm));

    // parse rows
    bool lines_available = true;
    while (lines_available) {
        struct string *row = csv_reader_nextrow(&reader, &scratch);
        if (!row) {
            lines_available = false;
            break;
        }

        struct ExVersion version = {
            .id = *string_copyto(&perm, row[idFieldIdx]),
            .name = *string_copyto(&perm, row[nameFieldIdx]),
        };
        array_append(versions, version);
    }

    return 0;
}


int main(int argc, char **argv)
{
    RUN_TEST(test_csv_reader);

    printf("All tests passed.\n");
    return 0;
}
