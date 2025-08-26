#include "struct_string.h"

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
