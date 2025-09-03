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
static signed field_title = -1;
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
static struct CsvFieldDef fields_ExVersion[] = {
    {.name = struct_string("#"), .fieldIdx = &field_id},
    {.name = struct_string("Name"), .fieldIdx = &field_name},
};
static void sheet_row_ExVersion(struct SheetManager *manager, struct string *headers, struct string *row, struct arena scratch)
{
    struct ExVersion version = {
        .id = string_parse_long(row[field_id], 10),
        .name = *arena_copystring(&(manager->arena), row[field_name]),
    };
    array_append(manager->ExVersion, version);
}


/*
 * ItemUICategory
 */
static struct CsvFieldDef fields_ItemUICategory[] = {
    {.name = struct_string("#"), .fieldIdx = &field_id},
    {.name = struct_string("Name"), .fieldIdx = &field_name},
    {.name = struct_string("Icon"), .fieldIdx = &field_icon},
    {.name = struct_string("Order{Minor}"), .fieldIdx = &field_orderMinor},
    {.name = struct_string("Order{Major}"), .fieldIdx = &field_orderMajor},
};
static void sheet_row_ItemUICategory(struct SheetManager *manager, struct string *headers, struct string *row, struct arena scratch)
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


/*
 * ItemSearchCategory
 */
static struct CsvFieldDef fields_ItemSearchCategory[] = {
    {.name = struct_string("#"), .fieldIdx = &field_id},
    {.name = struct_string("Name"), .fieldIdx = &field_name},
    {.name = struct_string("Icon"), .fieldIdx = &field_icon},
    {.name = struct_string("Category"), .fieldIdx = &field_searchCategory},
    {.name = struct_string("Order"), .fieldIdx = &field_orderMajor},
};
static void sheet_row_ItemSearchCategory(struct SheetManager *manager, struct string *headers, struct string *row, struct arena scratch)
{
    struct ItemSearchCategory ret = {
        .id = string_parse_long(row[field_id], 10),
        .name = *arena_copystring(&(manager->arena), row[field_name]),
        .icon = *arena_copystring(&(manager->arena), row[field_icon]),
        .category = string_parse_long(row[field_searchCategory], 10),
        .order = string_parse_long(row[field_orderMajor], 10),
    };
    array_append(manager->ItemSearchCategory, ret);
}


/*
 * Item
 */
static struct CsvFieldDef fields_Item[] = {
    {.name = struct_string("#"), .fieldIdx = &field_id},
    {.name = struct_string("Name"), .fieldIdx = &field_name},
    {.name = struct_string("Plural"), .fieldIdx = &field_namePlural},
    {.name = struct_string("Description"), .fieldIdx = &field_description},
    {.name = struct_string("Icon"), .fieldIdx = &field_icon},
    {.name = struct_string("ItemUICategory"), .fieldIdx = &field_uiCategory},
    {.name = struct_string("ItemSearchCategory"), .fieldIdx = &field_searchCategory},
    {.name = struct_string("Price{Mid}"), .fieldIdx = &field_priceMid},
    {.name = struct_string("Price{Low}"), .fieldIdx = &field_priceLow},
};
static void sheet_row_Item(struct SheetManager *manager, struct string *headers, struct string *row, struct arena scratch)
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

/*
 * ENpc
 */
static struct CsvFieldDef fields_ENpcResident[] = {
    {.name = struct_string("#"), .fieldIdx = &field_id},
    {.name = struct_string("Singular"), .fieldIdx = &field_name},
    {.name = struct_string("Title"), .fieldIdx = &field_title},
};
static void sheet_row_ENpc(struct SheetManager *manager, struct string *headers, struct string *row, struct arena scratch)
{
    struct ENpc ret = {
        .id = string_parse_long(row[field_id], 10),
        .name = *arena_copystring(&(manager->arena), row[field_name]),
        .title = *arena_copystring(&(manager->arena), row[field_title]),
    };
    array_append(manager->ENpc, ret);
}
static struct CsvFieldDef fields_ENpcBase[] = {
    {.name = struct_string("#"), .fieldIdx = &field_id},
};
static void sheet_row_ENpcBase(struct SheetManager *manager, struct string *headers, struct string *row, struct arena scratch)
{
    int_fast32_t npcId = string_parse_long(row[field_id], 10);
    hashmap_key32 key = hashmap_hash32(npcId);
    struct ENpc *npc = (struct ENpc *)hashmap_get(&(manager->ENpcIndex), key);

    if (npc) {
        struct string prefix = struct_string("ENpcData[");
        for (int i = 0; i < array_length(headers); i++) {
            if (string_startswith(headers[i], prefix)) {
                struct string idxstr = string_advance(headers[i], prefix.length);
                idxstr.length -= 1; // trim ]
                long idx = string_parse_long(idxstr, 10);
                npc->enpcData[idx] = string_parse_long(row[i], 10);
            }
        }
    }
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
                break;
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
    void (*row_fn)(struct SheetManager *manager, struct string *headers, struct string *row, struct arena scratch);
    void *collectionArray;
    size_t memberSize;
    ptrdiff_t keyOffset;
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
    char *sp = params.scratch.sp;
    for (;;) {
        params.scratch.sp = sp;
        struct string *row = csv_reader_nextrow(&reader, &(params.scratch));
        if (!row) break;

        params.row_fn(params.manager, headers, row, params.scratch);
    }

    // build index
    if (params.collectionArray) {
        unsigned row_count = array_length(params.collectionArray);
        hashmap_init(params.hashIndex, row_count, arena_allocator(&(params.manager->arena)));
        for (unsigned i = 0; i < row_count; i++) {
            void *value = params.collectionArray + (params.memberSize * i);
            int_fast32_t *keyp = (int_fast32_t *)(value + params.keyOffset);
            hashmap_key32 key = hashmap_hash32(*keyp);
            hashmap_put(params.hashIndex, key, value);
        }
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
        .field_count = countof(fields_ExVersion),
        .fields = fields_ExVersion,
        .row_fn = sheet_row_ExVersion,
        .collectionArray = manager->ExVersion,
        .memberSize = sizeof(struct ExVersion),
        .keyOffset = offsetof(struct ExVersion, id),
        .hashIndex = &(manager->ExVersionIndex),
        .scratch = scratch,
    });


    //ItemUICategory
    manager->ItemUICategory = (struct ItemUICategory *)array_create(sizeof(struct ItemUICategory), 0x80, perm_allocator);
    load_sheet((struct load_sheet_params){
        .manager = manager,
        .csv_directory_path = csv_directory_path,
        .sheet_name = struct_string("ItemUICategory.csv"),
        .field_count = countof(fields_ItemUICategory),
        .fields = fields_ItemUICategory,
        .row_fn = sheet_row_ItemUICategory,
        .collectionArray = manager->ItemUICategory,
        .memberSize = sizeof(struct ItemUICategory),
        .keyOffset = offsetof(struct ItemUICategory, id),
        .hashIndex = &(manager->ItemUICategoryIndex),
        .scratch = scratch,
    });

    //ItemSearchCategory
    manager->ItemSearchCategory = (struct ItemSearchCategory *)array_create(sizeof(struct ItemSearchCategory), 0x80, perm_allocator);
    load_sheet((struct load_sheet_params){
        .manager = manager,
        .csv_directory_path = csv_directory_path,
        .sheet_name = struct_string("ItemSearchCategory.csv"),
        .field_count = countof(fields_ItemSearchCategory),
        .fields = fields_ItemSearchCategory,
        .row_fn = sheet_row_ItemSearchCategory,
        .collectionArray = manager->ItemSearchCategory,
        .memberSize = sizeof(struct ItemSearchCategory),
        .keyOffset = offsetof(struct ItemSearchCategory, id),
        .hashIndex = &(manager->ItemSearchCategoryIndex),
        .scratch = scratch,
    });

    //Item
    manager->Item = (struct Item *)array_create(sizeof(struct ItemUICategory), 0x20000, perm_allocator);
    load_sheet((struct load_sheet_params){
        .manager = manager,
        .csv_directory_path = csv_directory_path,
        .sheet_name = struct_string("Item.csv"),
        .field_count = countof(fields_Item),
        .fields = fields_Item,
        .row_fn = sheet_row_Item,
        .collectionArray = manager->Item,
        .memberSize = sizeof(struct Item),
        .keyOffset = offsetof(struct Item, id),
        .hashIndex = &(manager->ItemIndex),
        .scratch = scratch,
    });

    //ENpc
    manager->ENpc = (struct ENpc *)array_create(sizeof(struct ENpc), 0x10000, perm_allocator);
    load_sheet((struct load_sheet_params){
        .manager = manager,
        .csv_directory_path = csv_directory_path,
        .sheet_name = struct_string("ENpcResident.csv"),
        .field_count = countof(fields_ENpcResident),
        .fields = fields_ENpcResident,
        .row_fn = sheet_row_ENpc,
        .collectionArray = manager->ENpc,
        .memberSize = sizeof(struct ENpc),
        .keyOffset = offsetof(struct ENpc, id),
        .hashIndex = &(manager->ENpcIndex),
        .scratch = scratch,
    });
    load_sheet((struct load_sheet_params){
        .manager = manager,
        .csv_directory_path = csv_directory_path,
        .sheet_name = struct_string("ENpcBase.csv"),
        .field_count = countof(fields_ENpcBase),
        .fields = fields_ENpcBase,
        .row_fn = sheet_row_ENpcBase,
        .collectionArray = NULL,
        .scratch = scratch,
    });

    size_t item_count = array_length(manager->Item);
    size_t npc_count = array_length(manager->ENpc);
    struct ENpc *wilmetta = (struct ENpc *)hashmap_get(&(manager->ENpcIndex), hashmap_hash32(1037312));


    arena_cleanup(&scratch);
    return true;
}


