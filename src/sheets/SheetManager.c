#include "SheetManager.h"

#include <string.h>  //memset, memcpy
#include <fcntl.h>   //open
#include <assert.h>

#define countof(a) (sizeof(a) / sizeof(*(a)))

#include "../csv_reader.h"
#include "../ioreader_impl_libc.h"


struct CsvFieldDef {
    struct string name;
    signed *fieldIdx;
};

static bool extract_indices(struct string header, struct string prefix, signed *out_a, signed *out_b);


void SheetManager_init(struct SheetManager *manager, struct allocator *allocator)
{
    memset(manager, 0, sizeof(struct SheetManager));
    manager->allocator = allocator;
    arena_init(&(manager->arena), 0x4000000, allocator);  // 64MB

}

void SheetManager_cleanup(struct SheetManager *manager)
{
    arena_cleanup(&(manager->arena));
    memset(manager, 0, sizeof(struct SheetManager));
}



/*
 * shared field column numbers
 */

struct field_indices {
    signed id;
    signed name;
    signed namePlural;
    signed title;
    signed description;
    signed icon;
    signed uiCategory;
    signed searchCategory;
    signed orderMinor;
    signed orderMajor;
    signed priceMid;
    signed priceLow;
    signed x,y,z;
    signed yaw;
    signed radius;
    signed type;
    signed object;
    signed map;
    signed filename;
    signed territory;
    signed sizeFactor;
    signed nameRegion;
    signed nameZone;
    signed version;
    signed quest;
};
static struct field_indices fieldIdx = {-1};

/*
 * ExVersion
 */
static struct CsvFieldDef fields_ExVersion[] = {
    {.name = struct_string("#"), .fieldIdx = &fieldIdx.id},
    {.name = struct_string("Name"), .fieldIdx = &fieldIdx.name},
};
static void sheet_row_ExVersion(struct SheetManager *manager, struct string *headers, struct string *row, struct arena scratch)
{
    assert(fieldIdx.id != -1 && fieldIdx.name != -1);

    struct ExVersion version = {
        .id = string_parse_long(row[fieldIdx.id], 10),
        .name = *arena_copystring(&(manager->arena), row[fieldIdx.name]),
    };
    array_append(manager->ExVersion, version);
}


/*
 * ItemUICategory
 */
static struct CsvFieldDef fields_ItemUICategory[] = {
    {.name = struct_string("#"), .fieldIdx = &fieldIdx.id},
    {.name = struct_string("Name"), .fieldIdx = &fieldIdx.name},
    {.name = struct_string("Icon"), .fieldIdx = &fieldIdx.icon},
    {.name = struct_string("Order{Minor}"), .fieldIdx = &fieldIdx.orderMinor},
    {.name = struct_string("Order{Major}"), .fieldIdx = &fieldIdx.orderMajor},
};
static void sheet_row_ItemUICategory(struct SheetManager *manager, struct string *headers, struct string *row, struct arena scratch)
{
    assert (fieldIdx.id != -1 &&
            fieldIdx.name != -1 &&
            fieldIdx.icon != -1 &&
            fieldIdx.orderMinor != -1 &&
            fieldIdx.orderMajor != -1);
    struct ItemUICategory ret = {
        .id = string_parse_long(row[fieldIdx.name], 10),
        .name = *arena_copystring(&(manager->arena), row[fieldIdx.name]),
        .icon = *arena_copystring(&(manager->arena), row[fieldIdx.icon]),
        .orderMinor = string_parse_long(row[fieldIdx.orderMinor], 10),
        .orderMajor = string_parse_long(row[fieldIdx.orderMajor], 10),
    };
    array_append(manager->ItemUICategory, ret);
}


/*
 * ItemSearchCategory
 */
static struct CsvFieldDef fields_ItemSearchCategory[] = {
    {.name = struct_string("#"), .fieldIdx = &fieldIdx.id},
    {.name = struct_string("Name"), .fieldIdx = &fieldIdx.name},
    {.name = struct_string("Icon"), .fieldIdx = &fieldIdx.icon},
    {.name = struct_string("Category"), .fieldIdx = &fieldIdx.searchCategory},
    {.name = struct_string("Order"), .fieldIdx = &fieldIdx.orderMajor},
};
static void sheet_row_ItemSearchCategory(struct SheetManager *manager, struct string *headers, struct string *row, struct arena scratch)
{
    assert (fieldIdx.id != -1 &&
            fieldIdx.name != -1 &&
            fieldIdx.icon != -1 &&
            fieldIdx.searchCategory != -1 &&
            fieldIdx.orderMajor != -1);
    struct ItemSearchCategory ret = {
        .id = string_parse_long(row[fieldIdx.id], 10),
        .name = *arena_copystring(&(manager->arena), row[fieldIdx.name]),
        .icon = *arena_copystring(&(manager->arena), row[fieldIdx.icon]),
        .category = string_parse_long(row[fieldIdx.searchCategory], 10),
        .order = string_parse_long(row[fieldIdx.orderMajor], 10),
    };
    array_append(manager->ItemSearchCategory, ret);
}


/*
 * Item
 */
static struct CsvFieldDef fields_Item[] = {
    {.name = struct_string("#"), .fieldIdx = &fieldIdx.id},
    {.name = struct_string("Name"), .fieldIdx = &fieldIdx.name},
    {.name = struct_string("Plural"), .fieldIdx = &fieldIdx.namePlural},
    {.name = struct_string("Description"), .fieldIdx = &fieldIdx.description},
    {.name = struct_string("Icon"), .fieldIdx = &fieldIdx.icon},
    {.name = struct_string("ItemUICategory"), .fieldIdx = &fieldIdx.uiCategory},
    {.name = struct_string("ItemSearchCategory"), .fieldIdx = &fieldIdx.searchCategory},
    {.name = struct_string("Price{Mid}"), .fieldIdx = &fieldIdx.priceMid},
    {.name = struct_string("Price{Low}"), .fieldIdx = &fieldIdx.priceLow},
};
static void sheet_row_Item(struct SheetManager *manager, struct string *headers, struct string *row, struct arena scratch)
{
    assert (fieldIdx.id != -1 &&
            fieldIdx.name != -1 &&
            fieldIdx.namePlural != -1 &&
            fieldIdx.description != -1 &&
            fieldIdx.icon != -1 &&
            fieldIdx.uiCategory != -1 &&
            fieldIdx.searchCategory != -1 &&
            fieldIdx.priceMid != -1 &&
            fieldIdx.priceLow != -1);
    struct Item ret = {
        .id = string_parse_long(row[fieldIdx.id], 10),
        .name = *arena_copystring(&(manager->arena), row[fieldIdx.name]),
        .namePlural = *arena_copystring(&(manager->arena), row[fieldIdx.namePlural]),
        .description = *arena_copystring(&(manager->arena), row[fieldIdx.description]),
        .icon = *arena_copystring(&(manager->arena), row[fieldIdx.icon]),
        .uiCategoryId = string_parse_long(row[fieldIdx.uiCategory], 10),
        .searchCategoryId = string_parse_long(row[fieldIdx.searchCategory], 10),
        .priceMid = string_parse_long(row[fieldIdx.priceMid], 10),
        .priceLow = string_parse_long(row[fieldIdx.priceLow], 10),
    };
    array_append(manager->Item, ret);
}

/*
 * ENpc
 */
static struct CsvFieldDef fields_ENpcResident[] = {
    {.name = struct_string("#"), .fieldIdx = &fieldIdx.id},
    {.name = struct_string("Singular"), .fieldIdx = &fieldIdx.name},
    {.name = struct_string("Title"), .fieldIdx = &fieldIdx.title},
};
static void sheet_row_ENpc(struct SheetManager *manager, struct string *headers, struct string *row, struct arena scratch)
{
    assert (fieldIdx.id != -1 &&
            fieldIdx.name != -1 &&
            fieldIdx.title != -1);
    struct ENpc ret = {
        .id = string_parse_long(row[fieldIdx.id], 10),
        .name = *arena_copystring(&(manager->arena), row[fieldIdx.name]),
        .title = *arena_copystring(&(manager->arena), row[fieldIdx.title]),
    };
    array_append(manager->ENpc, ret);
}
static struct CsvFieldDef fields_ENpcBase[] = {
    {.name = struct_string("#"), .fieldIdx = &fieldIdx.id},
};
static void sheet_row_ENpcBase(struct SheetManager *manager, struct string *headers, struct string *row, struct arena scratch)
{
    assert (fieldIdx.id != -1);

    int_fast32_t npcId = string_parse_long(row[fieldIdx.id], 10);
    hashmap_key32 key = hashmap_hash32(npcId);
    struct ENpc *npc = (struct ENpc *)hashmap_get(&(manager->ENpcIndex), key);

    if (npc) {
        struct string dataPrefix = struct_string("ENpcData");
        for (int i=0; i < array_length(row); i++) {
            struct string col = row[i];
            struct string header = i < array_length(headers) ? headers[i] : (struct string){.data = NULL, .length = 0};
            if (!header.length) continue;

            signed first = -1;
            if (string_startswith(header, dataPrefix)) {
                if (extract_indices(header, dataPrefix, &first, NULL)) {
                    assert(first >= 0 && first < 32);
                    npc->enpcData[first] = string_parse_long(col, 10);
                }
            }
        }
    }
}

/*
 * Level
 */
static struct CsvFieldDef fields_Level[] = {
    {.name = struct_string("#"), .fieldIdx = &fieldIdx.id},
    {.name = struct_string("X"), .fieldIdx = &fieldIdx.x},
    {.name = struct_string("Y"), .fieldIdx = &fieldIdx.y},
    {.name = struct_string("Z"), .fieldIdx = &fieldIdx.z},
    {.name = struct_string("Yaw"), .fieldIdx = &fieldIdx.yaw},
    {.name = struct_string("Radius"), .fieldIdx = &fieldIdx.radius},
    {.name = struct_string("Type"), .fieldIdx = &fieldIdx.type},
    {.name = struct_string("Object"), .fieldIdx = &fieldIdx.object},
    {.name = struct_string("Map"), .fieldIdx = &fieldIdx.map},
};
static void sheet_row_Level(struct SheetManager *manager, struct string *headers, struct string *row, struct arena scratch)
{
    assert (fieldIdx.id != -1 &&
            fieldIdx.x != -1 && fieldIdx.y != -1 && fieldIdx.z != -1 &&
            fieldIdx.yaw != -1 &&
            fieldIdx.radius != -1 &&
            fieldIdx.type != -1 &&
            fieldIdx.object != -1 &&
            fieldIdx.map != -1);
    struct Level ret = {
        .id = string_parse_long(row[fieldIdx.id], 10),
        .x = string_parse_double(row[fieldIdx.x], 10),
        .y = string_parse_double(row[fieldIdx.y], 10),
        .z = string_parse_double(row[fieldIdx.z], 10),
        .yaw = string_parse_double(row[fieldIdx.yaw], 10),
        .radius = string_parse_double(row[fieldIdx.radius], 10),
        .type = string_parse_long(row[fieldIdx.type], 10),
        .object = string_parse_long(row[fieldIdx.object], 10),
        .mapId = string_parse_long(row[fieldIdx.map], 10),
    };
    array_append(manager->Level, ret);
}

/*
 * PlaceName
 */
static struct CsvFieldDef fields_PlaceName[] = {
    {.name = struct_string("#"), .fieldIdx = &fieldIdx.id},
    {.name = struct_string("Name"), .fieldIdx = &fieldIdx.name},
};
static void sheet_row_PlaceName(struct SheetManager *manager, struct string *headers, struct string *row, struct arena scratch)
{
    assert (fieldIdx.id != -1 && fieldIdx.name != -1);
    struct PlaceName ret = {
        .id = string_parse_long(row[fieldIdx.id], 10),
        .name = *arena_copystring(&(manager->arena), row[fieldIdx.name]),
    };
    array_append(manager->PlaceName, ret);
}

/*
 * Map
 */
static struct CsvFieldDef fields_Map[] = {
    {.name = struct_string("#"), .fieldIdx = &fieldIdx.id},
    {.name = struct_string("Id"), .fieldIdx = &fieldIdx.filename},
    {.name = struct_string("TerritoryType"), .fieldIdx = &fieldIdx.territory},
    {.name = struct_string("Offset{X}"), .fieldIdx = &fieldIdx.x},
    {.name = struct_string("Offset{Y}"), .fieldIdx = &fieldIdx.y},
    {.name = struct_string("SizeFactor"), .fieldIdx = &fieldIdx.sizeFactor},
};
static void sheet_row_Map(struct SheetManager *manager, struct string *headers, struct string *row, struct arena scratch)
{
    assert (fieldIdx.id != -1 &&
            fieldIdx.filename != -1 &&
            fieldIdx.territory != -1 &&
            fieldIdx.x != -1 &&
            fieldIdx.y != -1 &&
            fieldIdx.sizeFactor != -1);
    struct Map ret = {
        .id = string_parse_long(row[fieldIdx.id], 10),
        .filename = *arena_copystring(&(manager->arena), row[fieldIdx.filename]),
        .territoryTypeId = string_parse_long(row[fieldIdx.territory], 10),
        .offsetX = string_parse_long(row[fieldIdx.x], 10),
        .offsetY = string_parse_long(row[fieldIdx.y], 10),
        .sizeFactor = string_parse_long(row[fieldIdx.sizeFactor], 10),
    };
    array_append(manager->Map, ret);
}

/*
 * TerritoryType
 */
static struct CsvFieldDef fields_TerritoryType[] = {
    {.name = struct_string("#"), .fieldIdx = &fieldIdx.id},
    {.name = struct_string("PlaceName"), .fieldIdx = &fieldIdx.name},
    {.name = struct_string("PlaceName{Region}"), .fieldIdx = &fieldIdx.nameRegion},
    {.name = struct_string("PlaceName{Zone}"), .fieldIdx = &fieldIdx.nameZone},
    {.name = struct_string("ExVersion"), .fieldIdx = &fieldIdx.version},
};
static void sheet_row_TerritoryType(struct SheetManager *manager, struct string *headers, struct string *row, struct arena scratch)
{
    assert (fieldIdx.id != -1 &&
            fieldIdx.name != -1 &&
            fieldIdx.nameRegion != -1 &&
            fieldIdx.nameZone != -1 &&
            fieldIdx.version);
    struct TerritoryType ret = {
        .id = string_parse_long(row[fieldIdx.id], 10),
        .placeNameId = string_parse_long(row[fieldIdx.name], 10),
        .placeNameRegionId = string_parse_long(row[fieldIdx.nameRegion], 10),
        .placeNameZoneId = string_parse_long(row[fieldIdx.nameZone], 10),
        .exVersionId = string_parse_long(row[fieldIdx.version], 10),
    };
    array_append(manager->TerritoryType, ret);
}

/*
 * SpecialShop
 */
static struct CsvFieldDef fields_SpecialShop[] = {
    {.name = struct_string("#"), .fieldIdx = &fieldIdx.id},
    {.name = struct_string("Name"), .fieldIdx = &fieldIdx.name},
    {.name = struct_string("Quest{Unlock}"), .fieldIdx = &fieldIdx.quest},
};
static void sheet_row_SpecialShop(struct SheetManager *manager, struct string *headers, struct string *row, struct arena scratch)
{
    assert (fieldIdx.id != -1 && fieldIdx.name != -1 && fieldIdx.quest);
    struct SpecialShop ret = {
        .id = string_parse_long(row[fieldIdx.id], 10),
        .name = *arena_copystring(&(manager->arena), row[fieldIdx.name]),
        .unlockQuestId = string_parse_long(row[fieldIdx.quest], 10),
    };

    struct string itemIdPrefix = struct_string("Item{Receive}");
    struct string itemCountPrefix = struct_string("Count{Receive}");
    struct string currencyIdPrefix = struct_string("Item{Cost}");
    struct string currencyCountPrefix = struct_string("Count{Cost}");
    struct string questPrefix = struct_string("Quest{Item}");
    struct string achievementPrefix = struct_string("AchievementUnlock");

    int header_len = array_length(headers);
    int row_len = array_length(row);

    for (int i=0; i < row_len; i++) {
        struct string col = row[i];
        struct string header = (i < header_len) ? headers[i] : (struct string){.data = NULL, .length = 0};
        if (!header.length) {
            continue;
        }
        signed first = -1;
        signed second = -2;
        if (string_startswith(header, itemIdPrefix)) {
            if (extract_indices(header, itemIdPrefix, &first, &second)) {
                assert(first >= 0 && first < 60 && second >= 0 && second < 2);
                ret.inventory[first].itemIds[second] = string_parse_long(col, 10);
            }
        }
        else if (string_startswith(header, itemCountPrefix)) {
            if (extract_indices(header, itemCountPrefix, &first, &second)) {
                assert(first >= 0 && first < 60 && second >= 0 && second < 2);
                ret.inventory[first].itemCounts[second] = string_parse_long(col, 10);
            }
        }
        else if (string_startswith(header, currencyIdPrefix)) {
            if (extract_indices(header, currencyIdPrefix, &first, &second)) {
                assert(first >= 0 && first < 60 && second >= 0 && second < 3);
                ret.inventory[first].currencyItemIds[second] = string_parse_long(col, 10);
            }
        }
        else if (string_startswith(header, currencyCountPrefix)) {
            if (extract_indices(header, currencyCountPrefix, &first, &second)) {
                assert(first >= 0 && first < 60 && second >= 0 && second < 3);
                ret.inventory[first].currencyCounts[second] = string_parse_long(col, 10);
            }
        }
        else if (string_startswith(header, questPrefix)) {
            if (extract_indices(header, questPrefix, &first, NULL)) {
                assert(first >= 0 && first < 60);
                ret.inventory[first].questId = string_parse_long(col, 10);
            }
        }
        else if (string_startswith(header, achievementPrefix)) {
            if (extract_indices(header, achievementPrefix, &first, NULL)) {
                assert(first >= 0 && first < 60);
                ret.inventory[first].achievementId = string_parse_long(col, 10);
            }
        }
    }

    array_append(manager->SpecialShop, ret);
}

/*
 * FateShop
 */
static struct CsvFieldDef fields_FateShop[] = {
    {.name = struct_string("#"), .fieldIdx = &fieldIdx.id},
};
static void sheet_row_FateShop(struct SheetManager *manager, struct string *headers, struct string *row, struct arena scratch)
{
    assert (fieldIdx.id != -1);
    struct FateShop ret = {
        .id = string_parse_long(row[fieldIdx.id], 10),
    };

    struct string specialShopPrefix = struct_string("SpecialShop");
    for (int i=0; i < array_length(row); i++) {
        struct string col = row[i];
        struct string header = i < array_length(headers) ? headers[i] : (struct string){.data = NULL, .length = 0};
        if (!header.length) {
            continue;
        }
        signed first = -1;
        if (string_startswith(header, specialShopPrefix)) {
            if (extract_indices(header, specialShopPrefix, &first, NULL)) {
                assert(first >= 0 && first < 3);
                ret.specialShopIds[first] = string_parse_long(col, 10);
            }
        }
    }

    array_append(manager->FateShop, ret);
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
    struct csv_reader reader = csv_reader_create(&(ioreader.as_ioreader), 0x100000, arena_allocator(&(params.scratch))); // 1mb backing buffer

    //set all fieldIdx fields to -1
    int field_count = sizeof(fieldIdx)/sizeof(signed);
    signed *p = (signed*)&fieldIdx;
    for (int i=0; i < field_count; i++) {
        p[i] = -1;
    }

    struct string *first_row = csv_reader_nextrow(&reader, &(params.scratch)); // skip first row
    int first_row_len = array_length(first_row);

    // parse headers
    struct string *headers = csv_reader_nextrow(&reader, &(params.scratch));
    find_header_fields(headers, params.field_count, params.fields);
    int header_len = array_length(headers);

    struct string *third_row = csv_reader_nextrow(&reader, &(params.scratch)); // skip third row
    int third_row_len = array_length(third_row);

    // read rows
    char *sp = params.scratch.sp;
    for (int row_count = 0; true; row_count++) {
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

    //Level
    manager->Level = (struct Level *)array_create(sizeof(struct Level), 0x10000, perm_allocator);
    load_sheet((struct load_sheet_params){
        .manager = manager,
        .csv_directory_path = csv_directory_path,
        .sheet_name = struct_string("Level.csv"),
        .field_count = countof(fields_Level),
        .fields = fields_Level,
        .row_fn = sheet_row_Level,
        .collectionArray = manager->Level,
        .memberSize = sizeof(struct Level),
        .keyOffset = offsetof(struct Level, id),
        .hashIndex = &(manager->LevelIndex),
        .scratch = scratch,
    });

    //PlaceName
    manager->PlaceName = (struct PlaceName *)array_create(sizeof(struct PlaceName), 0x2000, perm_allocator);
    load_sheet((struct load_sheet_params){
        .manager = manager,
        .csv_directory_path = csv_directory_path,
        .sheet_name = struct_string("PlaceName.csv"),
        .field_count = countof(fields_PlaceName),
        .fields = fields_PlaceName,
        .row_fn = sheet_row_PlaceName,
        .collectionArray = manager->PlaceName,
        .memberSize = sizeof(struct PlaceName),
        .keyOffset = offsetof(struct PlaceName, id),
        .hashIndex = &(manager->PlaceNameIndex),
        .scratch = scratch,
    });

    //Map
    manager->Map = (struct Map *)array_create(sizeof(struct Map), 0x800, perm_allocator);
    load_sheet((struct load_sheet_params){
        .manager = manager,
        .csv_directory_path = csv_directory_path,
        .sheet_name = struct_string("Map.csv"),
        .field_count = countof(fields_Map),
        .fields = fields_Map,
        .row_fn = sheet_row_Map,
        .collectionArray = manager->Map,
        .memberSize = sizeof(struct Map),
        .keyOffset = offsetof(struct Map, id),
        .hashIndex = &(manager->MapIndex),
        .scratch = scratch,
    });

    // TerritoryType
    manager->TerritoryType = (struct TerritoryType *)array_create(sizeof(struct TerritoryType), 0x800, perm_allocator);
    load_sheet((struct load_sheet_params){
        .manager = manager,
        .csv_directory_path = csv_directory_path,
        .sheet_name = struct_string("TerritoryType.csv"),
        .field_count = countof(fields_TerritoryType),
        .fields = fields_TerritoryType,
        .row_fn = sheet_row_TerritoryType,
        .collectionArray = manager->TerritoryType,
        .memberSize = sizeof(struct TerritoryType),
        .keyOffset = offsetof(struct TerritoryType, id),
        .hashIndex = &(manager->TerritoryTypeIndex),
        .scratch = scratch,
    });

    // SpecialShop
    manager->SpecialShop = (struct SpecialShop *)array_create(sizeof(struct SpecialShop), 0x800, perm_allocator);
    load_sheet((struct load_sheet_params){
        .manager = manager,
        .csv_directory_path = csv_directory_path,
        .sheet_name = struct_string("SpecialShop.csv"),
        .field_count = countof(fields_SpecialShop),
        .fields = fields_SpecialShop,
        .row_fn = sheet_row_SpecialShop,
        .collectionArray = manager->SpecialShop,
        .memberSize = sizeof(struct SpecialShop),
        .keyOffset = offsetof(struct SpecialShop, id),
        .hashIndex = &(manager->SpecialShopIndex),
        .scratch = scratch,
    });

    // FateShop
    manager->FateShop = (struct FateShop *)array_create(sizeof(struct FateShop), 0x20, perm_allocator);
    load_sheet((struct load_sheet_params){
        .manager = manager,
        .csv_directory_path = csv_directory_path,
        .sheet_name = struct_string("FateShop.csv"),
        .field_count = countof(fields_FateShop),
        .fields = fields_FateShop,
        .row_fn = sheet_row_FateShop,
        .collectionArray = manager->FateShop,
        .memberSize = sizeof(struct FateShop),
        .keyOffset = offsetof(struct FateShop, id),
        .hashIndex = &(manager->FateShopIndex),
        .scratch = scratch,
    });


    size_t item_count = array_length(manager->Item);
    size_t npc_count = array_length(manager->ENpc);
    struct ENpc *wilmetta = (struct ENpc *)hashmap_get(&(manager->ENpcIndex), hashmap_hash32(1037312));
    struct SpecialShop *special_shop = (struct SpecialShop *)hashmap_get(&(manager->SpecialShopIndex), hashmap_hash32(1770476));
    struct FateShop *fate_shop = (struct FateShop *)hashmap_get(&(manager->FateShopIndex), hashmap_hash32(1049528));

    arena_cleanup(&scratch);
    return true;
}



static bool extract_indices(struct string header, struct string prefix, signed *out_a, signed *out_b)
{
    ptrdiff_t first_bracket_idx = string_find_char(header, '[');
    if (string_startswith(header, prefix) && first_bracket_idx != -1) {
        struct string first = string_advance(header, first_bracket_idx + 1);
        first.length = string_find_char(first, ']');
        *out_a = string_parse_long(first, 10);
        if (out_b != NULL) {
            struct string second = string_advance(header, first_bracket_idx + 1);
            ptrdiff_t second_bracket_idx = string_find_char(second, '[');
            if (second_bracket_idx == -1) {
                return false;
            }
            second = string_advance(second, second_bracket_idx+1);
            second.length = string_find_char(second, ']');
            *out_b = string_parse_long(second, 10);
        }
        return true;
    }
    return false;
}
