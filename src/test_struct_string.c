#include "struct_string.h"
#include <assert.h>
#include <string.h>  // memcmp

int test_struct_string()
{
    struct string foo = struct_string("foo");
    assert(memcmp(foo.data, "foo", 3) == 0);
    assert(foo.size == 3);

    return 0;
}

int test_string_advance()
{
    struct string base = struct_string("foo:bar:baz");

    struct string p = string_advance(&base, 4);
    assert(p.size == 7);
    assert(memcmp(p.data, "bar:baz", p.size) == 0);

    // advancing to the end returns "empty" string
    p = string_advance(&p, p.size);
    assert(p.size == 0);
    assert(p.data - base.data == base.size);

    // advancing past the end returns "null" string
    p = string_advance(&p, base.size*2);
    assert(p.size == 0);
    assert(p.data == NULL);
    return 0;
}



#define RUN_TEST(test_func_name)    { \
  ret = test_func_name(); \
  if (ret) return ret; \
}

int main(int argc, char **argv)
{
    int ret = 0;

    RUN_TEST(test_struct_string)
    RUN_TEST(test_string_advance)

    return 0;
}
