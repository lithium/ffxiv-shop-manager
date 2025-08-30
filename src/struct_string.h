#pragma once

#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <math.h>

#include "arena.h"

struct string {
    char *data;
    ptrdiff_t size;
};
#define struct_string(S)  ((struct string){.data=(S), .size=sizeof(S)-1})


ptrdiff_t string_compare(struct string a, struct string b);
ptrdiff_t string_comparen(struct string a, struct string b, ptrdiff_t n);
bool string_equals(struct string a, struct string b);

struct string string_token(struct string *s, struct string delim);

ptrdiff_t string_char(struct string *s, char c);
ptrdiff_t string_char_escaped(struct string *s, char c, char escape);

struct string string_advance(struct string *s, ptrdiff_t n);

struct string *string_copyto(struct arena *arena, struct string s);
