#ifndef STRUCT_STRING_H
#define STRUCT_STRING_H

#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

#include <math.h>

struct string {
    const char *data;
    ptrdiff_t size;
};
#define struct_string(S)  ((struct string){.data=(S), .size=sizeof(S)-1})

ptrdiff_t string_compare(struct string a, struct string b);
ptrdiff_t string_comparen(struct string a, struct string b, ptrdiff_t n);
bool string_equals(struct string a, struct string b);

#endif // STRUCT_STRING_H



#ifdef STRUCT_STRING_IMPLEMENTATION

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

#endif // STRUCT_STRING_IMPLEMENTATION
