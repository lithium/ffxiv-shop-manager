#include "allocator.h"
#include "struct_string.h"
#include "ringbuffer.h"

#include <SDL3/SDL_iostream.h>

void stream_lines(
    SDL_IOStream *ios,
    void (*handle_line)(struct string line, struct arena scratch, void *ctx),
    void *ctx,
    struct allocator *allocator
) {
    struct arena scratch = {0};
    arena_create(&scratch, 0x1000, allocator);

    struct ringbuffer buffer = {0};
    ringbuffer_create(&buffer, 0x4000, allocator);
    unsigned kChunkSize = 4096;

    bool bytes_available = true;
    while (bytes_available) {
        // is there a full line in the buffer?
        struct string line = ringbuffer_readline(&buffer, &scratch);
        if (line.data) {
            handle_line(line, scratch, ctx);
        }

        // read more into the buffer
        struct string d = ringbuffer_available_space(&buffer, kChunkSize);
        size_t bytes_read = SDL_ReadIO(ios, d.data, d.size);
        if (bytes_read == 0) {
            bytes_available = false;
            break;
        }
    }

    ringbuffer_destroy(&buffer);
    arena_destroy(&scratch);
}


#include "struct_string.h"

struct exversion_ctx {
    signed idFieldIdx;
    signed nameFieldIdx;
    bool skipNext;
    struct arena perm;
};

struct string csv_next_field(struct string *line)
{
    struct string ret = {0};
    return ret;
}

void parse_version_csv(struct string line, struct arena scratch, void *ctxptr)
{
    struct exversion_ctx *ctx = (struct exversion_ctx *)ctxptr;

    // skip first line
    if (ctx->skipNext) {
        ctx->skipNext = false;
        return;
    }

    // second line has our field names
    if (ctx->idFieldIdx == -1) {
        // first line -- parse headers
        for (unsigned i = 0; line.size; i++) {
            struct string field = csv_next_field(&line);
            if (string_equals(field, struct_string("#"))) {
                ctx->idFieldIdx = i;
            }
            else  if (string_equals(field, struct_string("Name"))) {
                ctx->nameFieldIdx = i;
            }
        }
    }
}

static void foo() {
    struct exversion_ctx ctx = {
        .skipNext = true,
        .perm = arena_create(&(ctx.perm), 0x1000, kLibcAllocator)
    };

    SDL_IOStream *ios = SDL_IOFromFile("path.csv", "r");
    stream_lines(ios, parse_version_csv, &ctx, kLibcAllocator);
}
