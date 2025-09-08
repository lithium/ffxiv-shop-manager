#include "struct_string.h"

struct string STRING_WHITESPACE = struct_string(" \f\n\r\t\v");


struct string struct_string0(const char *nullterminated_string)
{
    struct string ret = {
        .data = (char *)nullterminated_string,
    };
    for (const char *p = nullterminated_string; p && *p; p++) {
        ret.length++;
    }
    return ret;
}

signed string_comparen(struct string a, struct string b, size_t n)
{
    for (size_t i=0; i < n; i++) {
        signed d = a.data[i] - b.data[i];
        if (d != 0) {
            return d;
        }
    }
    return 0;

}
signed string_compare(struct string a, struct string b)
{
    if (a.length != b.length)
        return a.length - b.length;

    return string_comparen(a, b, a.length);
}
bool string_equals(struct string a, struct string b)
{
    return string_compare(a, b) == 0;
}
bool string_startswith(struct string a, struct string b)
{
    return string_comparen(a, b, b.length) == 0;
}

struct string string_token(struct string *s, struct string delim)
{
    ptrdiff_t n = s->length - delim.length;
    for (ptrdiff_t i = 0; i < n; i++) {
        struct string scan = {
            .data = s->data + i,
            .length = s->length - i,
        };
        if (string_comparen(scan, delim, delim.length) == 0) {
            // found delim
            struct string ret = {
                .data = s->data,
                .length = i,
            };
            s->data += i + delim.length;
            s->length -= i + delim.length;
            return ret;
        }
    }
    // not found
    return (struct string){.data = NULL, .length = 0};
}

ptrdiff_t string_find_any(struct string s, struct string cs)
{
    for (ptrdiff_t i = 0; i < s.length; i++) {
        ptrdiff_t x = string_find_char(cs, s.data[i]);
        if (x != -1) return i;
    }
    return -1;
}
ptrdiff_t string_find_char(struct string s, char c)
{
    for (ptrdiff_t i = 0; i < s.length; i++) {
        if (s.data[i] == c)
            return i;
    }
    return -1;
}
ptrdiff_t string_find_char_escaped(struct string s, char c, char escape)
{
    for (ptrdiff_t i = 0; i < s.length; i++) {
        if (s.data[i] == escape && i < s.length-1 && s.data[i+1] == c) {
            i += 1;  // escaped, skip
        }
        else if (s.data[i] == c)
            return i;
    }
    return -1;
}

struct string string_advance(struct string s, ptrdiff_t n)
{
    if (n > s.length) {
        struct string empty = {
            .data = NULL,
            .length = 0,
        };
        return empty;
    }
    struct string ret = {
        .data = s.data + n,
        .length = s.length - n,
    };
    return ret;
}

static double simple_pow(double base, double exponent)
{
    bool neg = false;
    if (exponent < 0) {
        neg = true;
        exponent *= -1;
    }
    double ret = 1;
    while (exponent--) {
        if (neg) {
            ret /= base;
        } else {
            ret *= base;
        }
    }
    return ret;
}

long string_parse_long(struct string s, int base)
{
    long ret = 0;
    int place = 0;
    for (char *p = s.data + s.length - 1; p >= s.data; p--, place++) {
        int d = *p - '0';
        ret += d * simple_pow(base, place);
    }
    return ret;
}

double string_parse_double(struct string s, int base)
{
    double ret = 0.0;
    bool is_negative = false;
    if (s.data[0] == '-') {
        is_negative = true;
        s = string_advance(s, 1);
    }

    ptrdiff_t decimal_idx = string_find_char(s, '.');
    for (char *p = s.data + s.length - 1; p >= s.data; p--) {
        ptrdiff_t i = p - s.data;
        double digit = *p - '0';
        if (i == decimal_idx) {
            continue;
        } else if (decimal_idx != -1 && i > decimal_idx) {
            ret += digit * simple_pow(base, -1 * (i - decimal_idx));
        } else if (decimal_idx != -1) {
            ret += digit * simple_pow(base, decimal_idx - i - 1);
        } else {
            ret += digit * simple_pow(base, s.length - (p - s.data + 1));
        }
    }

    return is_negative ? ret * -1 : ret;
}


bool string_contains(struct string s, char c)
{
    for (char *p=s.data; p < s.data + s.length; p++) {
        if (*p == c) return true;
    }
    return false;
}

struct string string_trim(struct string s)
{
    return string_trim_with(s, STRING_WHITESPACE);
}

struct string string_trim_with(struct string s, struct string chars_to_trim)
{
    while (s.length > 0 && string_contains(chars_to_trim, s.data[0]) ) {
        s = string_advance(s, 1);
    }

    while (s.length > 0 && string_contains(chars_to_trim, s.data[s.length-1])) {
        s.length--;
    }

    return s;
}
