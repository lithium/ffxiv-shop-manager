#include "struct_string.h"

#include <string.h> // memcpy

ptrdiff_t string_comparen(struct string a, struct string b, ptrdiff_t n)
{
    for (ptrdiff_t i=0; i < n; i++) {
        ptrdiff_t d = a.data[i] - b.data[i];
        if (d != 0) {
            return d;
        }
    }
    return 0;

}
ptrdiff_t string_compare(struct string a, struct string b)
{
    if (a.size != b.size)
        return a.size - b.size;

    return string_comparen(a, b, a.size);
}
bool string_equals(struct string a, struct string b)
{
    return string_compare(a, b) == 0;
}


struct string string_token(struct string *s, struct string delim)
{
    ptrdiff_t n = s->size - delim.size;
    for (ptrdiff_t i = 0; i < n; i++) {
        struct string scan = {
            .data = s->data + i,
            .size = s->size - i,
        };
        if (string_comparen(scan, delim, delim.size) == 0) {
            // found delim
            struct string ret = {
                .data = s->data,
                .size = i,
            };
            s->data += i + delim.size;
            s->size -= i + delim.size;
            return ret;
        }
    }
    // not found
    return (struct string){.data = NULL, .size = 0};


}


struct string *string_copyto(struct arena *arena, struct string s)
{
    struct string *ret = arena_new(arena, struct string, 1);
    ret->data = arena_new(arena, char, s.size);
    ret->size = s.size;
    memcpy(ret->data, s.data, s.size);
    return ret;
}

ptrdiff_t string_char(struct string *s, char c)
{
    for (ptrdiff_t i = 0; i < s->size; i++) {
        if (s->data[i] == c)
            return i;
    }
    return -1;
}
ptrdiff_t string_char_escaped(struct string *s, char c, char escape)
{
    for (ptrdiff_t i = 0; i < s->size; i++) {
        if (s->data[i] == escape && i < s->size-1 && s->data[i+1] == c) {
            i += 1;  // escaped, skip
        }
        else if (s->data[i] == c)
            return i;
    }
    return -1;
}

struct string string_advance(struct string *s, ptrdiff_t n)
{
    if (n > s->size) {
        struct string empty = {
            .data = NULL,
            .size = 0,
        };
        return empty;
    }
    struct string ret = {
        .data = s->data + n,
        .size = s->size - n,
    };
    return ret;
}
