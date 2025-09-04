#include "run_test.h"
#include <stdio.h>





#include "../src/struct_string.h"
#include "../src/struct_array.h"
#include "../src/allocator_impl_libc.h"
#include "../src/ioreader_impl_libc.h"
#include "../src/ioreader_impl_buffer.h"
#include "../src/csv_reader.h"

#include <fcntl.h>  // open
#include <assert.h>



static char sample_csv[] = ""
"key,0,1,2,3,4\r\n"
"#,Zero,,Two,,\r\n"
"1,\"\",one1,two1,three1,four1\r\n"
"2,zero2,one2,two2,three2,four2\r\n"
;


static int test_csv_sample() {
    struct arena scratch = arena_create(0x100000, &kLibcAllocator);
    struct ioreader_buffer ior = {0};
    ioreader_buffer_init(&ior, sample_csv, sizeof(sample_csv));
    struct csv_reader reader = csv_reader_create(&(ior.as_ioreader), 0x1000, arena_allocator(&scratch));

    struct string *first_row = csv_reader_nextrow(&reader, &scratch);
    int first_row_len = array_length(first_row);

    struct string *headers = csv_reader_nextrow(&reader, &scratch);
    int headers_len = array_length(headers);

    assert(string_equals(headers[1], struct_string("Zero")));
    assert(string_equals(headers[3], struct_string("Two")));


    struct string *third_row = csv_reader_nextrow(&reader, &scratch);
    int third_row_len = array_length(third_row);
    assert(string_equals(third_row[2], struct_string("one1")));

    struct string *fourth_row = csv_reader_nextrow(&reader, &scratch);
    int fourth_row_len = array_length(fourth_row);

    assert(string_equals(fourth_row[5], struct_string("four2")));
    return 0;
}


static int test_csv_reader() {
    struct arena scratch = arena_create(0x200000, &kLibcAllocator);

    int fd = open("/home/wiggins/src/ffxiv-shop-manager/.xiv-cache/Item.csv", O_RDONLY);
    struct ioreader_libc ioreader = {0};
    ioreader_libc_init(&ioreader, fd);

    struct csv_reader reader = csv_reader_create(&(ioreader.as_ioreader), 0x100000, arena_allocator(&scratch));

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
    RUN_TEST(test_csv_sample);
    RUN_TEST(test_csv_reader);

    printf("All tests passed.\n");
    return 0;
}
