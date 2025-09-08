#pragma once

#include "arena.h"
#include "struct_string.h"

struct string path_join(struct string dirname, struct string filename, struct arena *scratch);
