#include "run_test.h"
#include <stdio.h>





#include "../src/struct_string.h"
#include "../src/struct_array.h"
#include "../src/allocator_impl_libc.h"
#include "../src/ioreader_impl_libc.h"
#include "../src/csv_reader.h"



#include <fcntl.h>  // open

static int test_csv_reader() {
    struct arena scratch = arena_create(0x200000, &kLibcAllocator);

    int fd = open("/home/wiggins/src/ffxiv-shop-manager/.xiv-cache/Item.csv", O_RDONLY);
    struct ioreader_libc ioreader = {0};
    ioreader_libc_init(&ioreader, fd);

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
        else if (string_equals(headers[i], struct_string("Singular"))) {
            nameFieldIdx = i;
        }
    }

    // parse rows
    char *sp = scratch.sp;
    bool lines_available = true;
    unsigned line_count = 0;
    struct string id = {0};
    struct string name = {0};
    while (lines_available) {
        scratch.sp = sp; // reset scratch
        struct string *row = csv_reader_nextrow(&reader, &scratch);
        if (!row) {
            lines_available = false;
            break;
        }
        id = row[idFieldIdx];
        name = row[nameFieldIdx];

        line_count++;
    }

    return 0;
}


int main(int argc, char **argv)
{
    RUN_TEST(test_csv_reader);

    printf("All tests passed.\n");
    return 0;
}
