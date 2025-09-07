#include "run_test.h"
#include <assert.h>
#include <stdio.h>

#include "../src/ini_reader.h"
#include "../src/iobuffer.h"
#include "../src/allocator_impl_libc.h"


static char sample_ini[] = "\n"
"foo = bar\n"
"\n[sectionA ]\n"
"   qux=42\n";

int test_ini_reader()
{
    struct arena perm = arena_create(0x200, &kLibcAllocator);
    struct arena scratch = arena_create(0x2000, &kLibcAllocator);

    struct iobuffer iob = {0};
    iobuffer_init(&iob, sample_ini, sizeof(sample_ini));

    struct ini_reader inir = {0};
    ini_reader_init(&inir, &(iob.as_ioreader), 0x1000, &scratch);

    struct ini_value first_row = ini_reader_next(&inir, &scratch);

    assert(string_equals(first_row.key, struct_string("foo")));
    assert(string_equals(first_row.value, struct_string("bar")));
    assert(first_row.section.length == 0);

    struct ini_value second_row = ini_reader_next(&inir, &scratch);
    assert(string_equals(second_row.section, struct_string("sectionA")));
    assert(string_equals(second_row.key, struct_string("qux")));
    assert(string_equals(second_row.value, struct_string("42")));

    return 0;
}

int test_ini_writing()
{
    struct iobuffer iob = {0};
    char backing[0x1000] = {0};
    iobuffer_init(&iob, backing, sizeof(backing));

    struct iowriter *iowriter = &(iob.as_iowriter);

    ssize_t bytes = 0;
    bytes += ini_write_keyvalue(iowriter, struct_string("foo"), struct_string("bar"));
    bytes += ini_write_section(iowriter, struct_string("sectionA"));
    bytes += ini_write_keyvalue(iowriter, struct_string("qux"), struct_string("42"));

    struct string expected = struct_string("foo=bar\n[sectionA]\nqux=42\n");
    struct string actual = {
        .data = backing,
        .length = bytes
    };
    assert(string_equals(actual, expected));

    return 0;
}





int main(int argc, char **argv)
{
    RUN_TEST(test_ini_writing);
    RUN_TEST(test_ini_reader);
    printf("All tests passed.\n");
    return 0;
}
