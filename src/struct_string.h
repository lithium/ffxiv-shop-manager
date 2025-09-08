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

struct string struct_string0(const char *nullterminated_string);

signed string_compare(struct string a, struct string b);
signed string_comparen(struct string a, struct string b, size_t n);
bool string_equals(struct string a, struct string b);
bool string_startswith(struct string a, struct string b);

struct string string_token(struct string *s, struct string delim);

ptrdiff_t string_find_any(struct string s, struct string cs);
ptrdiff_t string_find_char(struct string s, char c);
ptrdiff_t string_find_char_escaped(struct string s, char c, char escape);

bool string_contains(struct string s, char c);

struct string string_advance(struct string s, ptrdiff_t n);

struct string string_trim(struct string s);
struct string string_trim_with(struct string s, struct string chars_to_trim);


long string_parse_long(struct string s, int base);
double string_parse_double(struct string s, int base);

extern struct string STRING_WHITESPACE;


