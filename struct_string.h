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


