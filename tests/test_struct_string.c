#include "../src/struct_string.h"
#include <assert.h>
#include <string.h>  // memcmp

int test_struct_string()
{
    struct string foo = struct_string("foo");
    assert(memcmp(foo.data, "foo", 3) == 0);
    assert(foo.length == 3);

    return 0;
}

int test_string_advance()
{
    struct string base = struct_string("foo:bar:baz");

    struct string p = string_advance(base, 4);
    assert(p.length == 7);
    assert(memcmp(p.data, "bar:baz", p.length) == 0);

    // advancing to the end returns "empty" string
    p = string_advance(p, p.length);
    assert(p.length == 0);
    assert(p.data - base.data == base.length);

    // advancing past the end returns "null" string
    p = string_advance(p, base.length*2);
    assert(p.length == 0);
    assert(p.data == NULL);
    return 0;
}

int test_string_char()
{
    struct string match = struct_string("foo:bar");
    ptrdiff_t offset = string_find_char(match, ':');
    assert(offset == 3);
    assert(string_find_char(match, 'X') == -1);
    return 0;
}

int test_string_char_escaped()
{
    struct string match = struct_string("before\"\"after\"");
    ptrdiff_t offset = string_find_char_escaped(match, '"', '"');
    assert(offset == match.length - 1);

    match = struct_string("\"foo\"");
    offset = string_find_char_escaped(match, '"', '"');
    assert(offset == 0);

    return 0;
}

int test_string_parse_long()
{
    long v = string_parse_long(struct_string("1234567890"), 10);
    assert(v == (long)1234567890);

    return 0;
}

int test_string_parse_double()
{
    double d = string_parse_double(struct_string("3.14159"), 10);
    assert(d == (double)3.14159);

    d = string_parse_double(struct_string("-1"), 10);
    assert(d == (double)-1.0);

    d = string_parse_double(struct_string("-0.186"), 10);
    assert(d == (double)-0.186);
}


#include "run_test.h"

#include <stdio.h>
int main(int argc, char **argv)
{
    RUN_TEST(test_string_parse_double);
    RUN_TEST(test_string_parse_long);
    RUN_TEST(test_struct_string);
    RUN_TEST(test_string_advance);
    RUN_TEST(test_string_char);
    RUN_TEST(test_string_char_escaped);

    printf("All tests passed.\n");
    return 0;
}


