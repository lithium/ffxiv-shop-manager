#include "SheetManager.h"

#include <string.h>  //memset, memcpy
#include <fcntl.h>   //open
#define countof(a) (sizeof(a) / sizeof(*(a)))

#include "../csv_reader.h"
#include "../ioreader_impl_libc.h"


struct CsvFieldDef {
    struct string name;
    signed *fieldIdx;
};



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



/*
 * shared field column numbers
 */
static signed field_id = -1;
static signed field_name = -1;
static signed field_namePlural = -1;
static signed field_description = -1;
static signed field_icon = -1;
static signed field_uiCategory = -1;
static signed field_searchCategory = -1;
static signed field_orderMinor = -1;
static signed field_orderMajor = -1;
static signed field_priceMid = -1;
static signed field_priceLow = -1;


/*
 * ExVersion
 */
static struct CsvFieldDef fieldsExVersion[] = {
    {.name = struct_string("#"), .fieldIdx = &field_id},
    {.name = struct_string("Name"), .fieldIdx = &field_name},
};
static void sheet_row_ExVersion(struct SheetManager *manager, struct string *row, struct arena scratch)
{
    struct ExVersion version = {
        .id = string_parse_long(row[field_id], 10),
        .name = *arena_copystring(&(manager->arena), row[field_name]),
    };
    array_append(manager->ExVersion, version);
}
static struct hashmap_entry sheet_key_ExVersion(struct SheetManager *manager, unsigned i)
{
    struct ExVersion *value = &(manager->ExVersion[i]);
    return (struct hashmap_entry){
        .key = hashmap_hash32(value->id),
        .value = value
    };
}


/*
 * ItemUICategory
 */
static struct CsvFieldDef fieldsItemsUICategory[] = {
    {.name = struct_string("#"), .fieldIdx = &field_id},
    {.name = struct_string("Name"), .fieldIdx = &field_name},
    {.name = struct_string("Icon"), .fieldIdx = &field_icon},
    {.name = struct_string("Order{Minor}"), .fieldIdx = &field_orderMinor},
    {.name = struct_string("Order{Major}"), .fieldIdx = &field_orderMajor},
};
static void sheet_row_ItemUICategory(struct SheetManager *manager, struct string *row, struct arena scratch)
{
    struct ItemUICategory ret = {
        .id = string_parse_long(row[field_id], 10),
        .name = *arena_copystring(&(manager->arena), row[field_name]),
        .icon = *arena_copystring(&(manager->arena), row[field_icon]),
        .orderMinor = string_parse_long(row[field_orderMinor], 10),
        .orderMajor = string_parse_long(row[field_orderMajor], 10),
    };
    array_append(manager->ItemUICategory, ret);
}
static struct hashmap_entry sheet_key_ItemUICategory(struct SheetManager *manager, unsigned i)
{
    struct ItemUICategory *value = &(manager->ItemUICategory[i]);
    return (struct hashmap_entry){
        .key = hashmap_hash32(value->id),
        .value = value
    };
}


/*
 * Item
 */
static struct CsvFieldDef fieldsItem[] = {
    {.name = struct_string("#"), .fieldIdx = &field_id},
    {.name = struct_string("Name"), .fieldIdx = &field_name},
    {.name = struct_string("NamePlural"), .fieldIdx = &field_namePlural},
    {.name = struct_string("Description"), .fieldIdx = &field_description},
    {.name = struct_string("Icon"), .fieldIdx = &field_icon},
    {.name = struct_string("ItemUICategory"), .fieldIdx = &field_uiCategory},
    {.name = struct_string("ItemSearchCategory"), .fieldIdx = &field_searchCategory},
    {.name = struct_string("Price{Mid}"), .fieldIdx = &field_priceMid},
    {.name = struct_string("Price{Low}"), .fieldIdx = &field_priceLow},
};
static void sheet_row_Item(struct SheetManager *manager, struct string *row, struct arena scratch)
{
    struct Item ret = {
        .id = string_parse_long(row[field_id], 10),
        .name = *arena_copystring(&(manager->arena), row[field_name]),
        .namePlural = *arena_copystring(&(manager->arena), row[field_namePlural]),
        .description = *arena_copystring(&(manager->arena), row[field_description]),
        .icon = *arena_copystring(&(manager->arena), row[field_icon]),
        .uiCategoryId = string_parse_long(row[field_uiCategory], 10),
        .searchCategoryId = string_parse_long(row[field_searchCategory], 10),
        .priceMid = string_parse_long(row[field_priceMid], 10),
        .priceLow = string_parse_long(row[field_priceLow], 10),
    };
    array_append(manager->Item, ret);
}
static struct hashmap_entry sheet_key_Item(struct SheetManager *manager, unsigned i)
{
    struct Item *value = &(manager->Item[i]);
    return (struct hashmap_entry){
        .key = hashmap_hash32(value->id),
        .value = value
    };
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

static unsigned find_header_fields(struct string *headers, size_t field_count, struct CsvFieldDef fields[static field_count])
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




struct load_sheet_params {
    struct SheetManager *manager;
    struct string csv_directory_path;
    struct string sheet_name;
    unsigned field_count;
    struct CsvFieldDef *fields;
    void (*row_fn)(struct SheetManager *manager, struct string *row, struct arena scratch);
    struct hashmap_entry (*key_fn)(struct SheetManager *manager, unsigned collectionIndex);
    void *collectionArray;
    struct hashmap *hashIndex;
    struct arena scratch;
};
static void load_sheet(struct load_sheet_params params)
{
    struct string path = path_join(params.csv_directory_path, params.sheet_name, &params.scratch);
    int fd = open(path.data, O_RDONLY);
    struct ioreader_libc ioreader = {0};
    ioreader_libc_init(&ioreader, fd);
    struct csv_reader reader = csv_reader_create(&(ioreader.as_ioreader), arena_allocator(&(params.scratch)));

    csv_reader_nextrow(&reader, &(params.scratch)); // skip first row

    // parse headers
    struct string *headers = csv_reader_nextrow(&reader, &(params.scratch));
    find_header_fields(headers, params.field_count, params.fields);

    csv_reader_nextrow(&reader, &(params.scratch)); // skip third row

    // read rows
    for (;;) {
        struct string *row = csv_reader_nextrow(&reader, &(params.scratch));
        if (!row) break;

        params.row_fn(params.manager, row, params.scratch);
    }

    // build index
    unsigned row_count = array_length(params.collectionArray);
    hashmap_init(params.hashIndex, row_count, arena_allocator(&(params.manager->arena)));
    for (unsigned i = 0; i < row_count; i++) {
        struct hashmap_entry e = params.key_fn(params.manager, i);
        hashmap_put(params.hashIndex, e.key, e.value);
    }
}



bool SheetManager_loadFromCsv(struct SheetManager *manager, struct string csv_directory_path)
{
    struct arena scratch = arena_create(0x1000000, manager->allocator); // 16MB

    struct allocator *perm_allocator = arena_allocator(&(manager->arena));

    //ExVersion
    manager->ExVersion = struct_array(struct ExVersion, perm_allocator);
    load_sheet((struct load_sheet_params){
        .manager = manager,
        .csv_directory_path = csv_directory_path,
        .sheet_name = struct_string("ExVersion.csv"),
        .field_count = countof(fieldsExVersion),
        .fields = fieldsExVersion,
        .row_fn = sheet_row_ExVersion,
        .key_fn = sheet_key_ExVersion,
        .collectionArray = manager->ExVersion,
        .hashIndex = &(manager->ExVersionIndex),
        .scratch = scratch,
    });

    //ItemUICategory
    manager->ItemUICategory = (struct ItemUICategory *)array_create(sizeof(struct ItemUICategory), 0x80, perm_allocator);
    load_sheet((struct load_sheet_params){
        .manager = manager,
        .csv_directory_path = csv_directory_path,
        .sheet_name = struct_string("ItemUICategory.csv"),
        .field_count = countof(fieldsItemsUICategory),
        .fields = fieldsItemsUICategory,
        .row_fn = sheet_row_ItemUICategory,
        .key_fn = sheet_key_ItemUICategory,
        .collectionArray = manager->ItemUICategory,
        .hashIndex = &(manager->ItemUICategoryIndex),
        .scratch = scratch,
    });

    //Item
    manager->Item = (struct Item *)array_create(sizeof(struct ItemUICategory), 0x20000, perm_allocator);
    load_sheet((struct load_sheet_params){
        .manager = manager,
        .csv_directory_path = csv_directory_path,
        .sheet_name = struct_string("Item.csv"),
        .field_count = countof(fieldsItem),
        .fields = fieldsItem,
        .row_fn = sheet_row_Item,
        .key_fn = sheet_key_Item,
        .collectionArray = manager->Item,
        .hashIndex = &(manager->ItemIndex),
        .scratch = scratch,
    });


    arena_cleanup(&scratch);
    return true;
}


