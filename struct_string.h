#ifndef STRUCT_STRING_H
#define STRUCT_STRING_H

struct string {
    const char *data;
    int size;
};
#define string_literal(S)  ((struct string){.data=(S), .size=sizeof(S)-1})

struct stringbuf {
    char *data;
    int size;
    int capacity;
};

#endif // STRUCT_STRING_H
