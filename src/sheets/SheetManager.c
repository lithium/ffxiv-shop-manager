#include "SheetManager.h"

#include <string.h>  //memset, memcpy
#include <fcntl.h>   //open
#define countof(a) (sizeof(a) / sizeof(*(a)))

#include "../csv_reader.h"
#include "../ioreader_impl_libc.h"



void SheetManager_init(struct SheetManager *manager, struct allocator *allocator)
{
    memset(manager, 0, sizeof(struct SheetManager));
    manager->allocator = allocator;
    arena_init(&(manager->arena), 0x3200000, allocator);  // 50MB
}

void SheetManager_cleanup(struct SheetManager *manager)
{
    arena_cleanup(&(manager->arena));
    memset(manager, 0, sizeof(struct SheetManager));
}



struct FieldDef {
    struct string name;
    signed *fieldIdx;
};

static unsigned find_header_fields(struct string *headers, size_t field_count, struct FieldDef fields[static field_count])
{
    unsigned fieldsFound = 0;
    for (unsigned h=0; h < array_length(headers); h++) {
        for (unsigned f = 0; f < field_count; f++) {
            if (string_equals(headers[h], fields[f].name)) {
                *(fields[f].fieldIdx) = h;
                if (++fieldsFound >= field_count) {
                    return fieldsFound;
                }
            }
        }
    }
    return fieldsFound;
}

static signed fieldExVersion_id = -1;
static signed fieldExVersion_name = -1;
static struct FieldDef fieldsExVersion[] = {
    {.name = struct_string("#"), .fieldIdx = &fieldExVersion_id},
    {.name = struct_string("Name"), .fieldIdx = &fieldExVersion_name},
};
static void sheet_callback_ExVersion(struct SheetManager *manager, struct string *row, struct arena scratch)
{
    struct ExVersion version = {
        .id = string_parse_long(row[fieldExVersion_id], 10),
        .name = *arena_copystring(&(manager->arena), row[fieldExVersion_name]),
    };
    array_append(manager->ExVersion, version);
}

static struct string path_join(struct string dirname, struct string filename, struct arena *scratch)
{
    size_t len = dirname.length + filename.length + 1;
    struct string ret = {
        .data = arena_new(scratch, char, len + 1), // extra byte for null terminator
        .length = len,
    };
    memcpy(ret.data, dirname.data, dirname.length);
    ret.data[dirname.length] = '/';
    memcpy(ret.data + dirname.length + 1, filename.data, filename.length);
    ret.data[ret.length] = 0; // null terminate
    return ret;
}

static void load_sheet(
    struct SheetManager *manager,
    struct string csv_directory_path,
    struct string sheet_name,
    unsigned field_count,
    struct FieldDef fields[static field_count],
    void (*callback)(struct SheetManager *manager, struct string *row, struct arena scratch),
    struct arena scratch
) {
    struct string path = path_join(csv_directory_path, sheet_name, &scratch);
    int fd = open(path.data, O_RDONLY);
    struct ioreader_libc ioreader = {0};
    ioreader_libc_init(&ioreader, fd);
    struct csv_reader reader = csv_reader_create(&(ioreader.as_ioreader), arena_allocator(&scratch));

    csv_reader_nextrow(&reader, &scratch); // skip first row

    struct string *headers = csv_reader_nextrow(&reader, &scratch);
    find_header_fields(headers, field_count, fields);

    csv_reader_nextrow(&reader, &scratch); // skip third row

    for (;;) {
        struct string *row = csv_reader_nextrow(&reader, &scratch);
        if (!row) break;

        callback(manager, row, scratch);
    }
}


bool SheetManager_loadFromCsv(struct SheetManager *manager, struct string csv_directory_path)
{
    struct arena scratch = arena_create(0x1000000, manager->allocator); // 16MB

    manager->ExVersion = struct_array(struct ExVersion, arena_allocator(&(manager->arena)));
    load_sheet(
        manager,
        csv_directory_path,
        struct_string("ExVersion.csv"),
        countof(fieldsExVersion),
        fieldsExVersion,
        sheet_callback_ExVersion,
        scratch
    );


    return true;
}
