#pragma once

#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <math.h>

struct string {
    char *data;
    size_t length;
};
#define struct_string(S)  ((struct string){.data=(char *)(S), .length=sizeof(S)-1})


signed string_compare(struct string a, struct string b);
signed string_comparen(struct string a, struct string b, size_t n);
bool string_equals(struct string a, struct string b);
bool string_startswith(struct string a, struct string b);

struct string string_token(struct string *s, struct string delim);

ptrdiff_t string_find_any(struct string s, struct string cs);
ptrdiff_t string_find_char(struct string s, char c);
ptrdiff_t string_find_char_escaped(struct string s, char c, char escape);

struct string string_advance(struct string s, ptrdiff_t n);


long string_parse_long(struct string s, int base);
double string_parse_double(struct string s, int base);
