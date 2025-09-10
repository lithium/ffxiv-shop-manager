#include "sheets.h"

#include <string.h>  //memset, memcpy
#include <assert.h>

#define countof(a) (sizeof(a) / sizeof(*(a)))

#include "path.h"
#include "csv_reader.h"
#include "iostream_impl_sdl3.h"
#include "datfile.h"

static struct string DATFILE_VERSION = struct_string("1.0");
static struct string DATFILE_IDENTIFIER = struct_string("ffxiv-shop-manager.dat");


struct CsvFieldDef {
    struct string name;
    signed *fieldIdx;
};
static struct hashmap npcsById = {0};

static bool extract_indices(struct string header, struct string prefix, signed *out_a, signed *out_b);


void sheets_init(struct sheets *sheets, struct allocator *allocator)
{
    memset(sheets, 0, sizeof(struct sheets));
    sheets->allocator = allocator;
    arena_init(&sheets->arena, 0x4000000, allocator);  // 64MB

}

void sheets_cleanup(struct sheets *sheets)
{
    arena_cleanup(&sheets->arena);
    memset(sheets, 0, sizeof(struct sheets));
}



/*
 * shared field column numbers
 */

union field_indices_union {
    signed id;

    struct {
        signed id;
        signed name;
    } ExVersion;

    struct {
        signed id;
        signed name;
        signed icon;
        signed orderMinor;
        signed orderMajor;
    } ItemUICategory;

    struct {
        signed id;
        signed name;
        signed icon;
        signed order;
        signed category;
    } ItemSearchCategory;

    struct {
        signed id;
        signed name;
        signed namePlural;
        signed description;
        signed icon;
        signed uiCategory;
        signed searchCategory;
        signed priceMid;
        signed priceLow;
        signed unique;
        signed untradeable;
        signed indisposable;
    } Item;

    struct {
        signed id;
        signed name;
        signed title;
    } ENpc;

    struct {
        signed id;
        signed x,y,z;
        signed yaw;
        signed radius;
        signed type;
        signed object;
        signed map;
    } Level;

    struct {
        signed id;
        signed name;
    } PlaceName;

    struct {
        signed id;
        signed filename;
        signed territory;
        signed x;
        signed y;
        signed sizeFactor;
    } Map;

    struct {
        signed id;
        signed name;
        signed nameRegion;
        signed nameZone;
        signed version;
    } TerritoryType;

    struct {
        signed id;
        signed name;
        signed quest;
    } SpecialShop;

    struct {
        signed id;
        signed placeName;
        signed aethernetName;
        signed territory;
        signed isAetheryte;
        signed aethernetGroup;
        signed map;
        signed x;
        signed y;
        signed order;
    } Aetheryte;
};
static union field_indices_union fields;

/*
 * ExVersion
 */
static struct CsvFieldDef fields_ExVersion[] = {
    {.name = struct_string("#"), .fieldIdx = &fields.ExVersion.id},
    {.name = struct_string("Name"), .fieldIdx = &fields.ExVersion.name},
};
static void sheet_row_ExVersion(struct sheets *sheets, struct string *headers, struct string *row, struct arena scratch)
{
    assert(fields.ExVersion.id != -1 && fields.ExVersion.name != -1);

    struct ExVersion version = {
        .id = string_parse_long(row[fields.ExVersion.id], 10),
        .name = *arena_copystring(&sheets->arena, row[fields.ExVersion.name]),
    };
    array_append(sheets->ExVersion.rows, version);
}


/*
 * ItemUICategory
 */
static struct CsvFieldDef fields_ItemUICategory[] = {
    {.name = struct_string("#"), .fieldIdx = &fields.ItemUICategory.id},
    {.name = struct_string("Name"), .fieldIdx = &fields.ItemUICategory.name},
    {.name = struct_string("Icon"), .fieldIdx = &fields.ItemUICategory.icon},
    {.name = struct_string("Order{Minor}"), .fieldIdx = &fields.ItemUICategory.orderMinor},
    {.name = struct_string("Order{Major}"), .fieldIdx = &fields.ItemUICategory.orderMajor},
};
static void sheet_row_ItemUICategory(struct sheets *sheets, struct string *headers, struct string *row, struct arena scratch)
{
    assert (fields.ItemUICategory.id != -1 &&
            fields.ItemUICategory.name != -1 &&
            fields.ItemUICategory.icon != -1 &&
            fields.ItemUICategory.orderMinor != -1 &&
            fields.ItemUICategory.orderMajor != -1);
    struct ItemUICategory ret = {
        .id = string_parse_long(row[fields.ItemUICategory.id], 10),
        .name = *arena_copystring(&sheets->arena, row[fields.ItemUICategory.name]),
        .icon = *arena_copystring(&sheets->arena, row[fields.ItemUICategory.icon]),
        .orderMinor = string_parse_long(row[fields.ItemUICategory.orderMinor], 10),
        .orderMajor = string_parse_long(row[fields.ItemUICategory.orderMajor], 10),
    };
    array_append(sheets->ItemUICategory.rows, ret);
}


/*
 * ItemSearchCategory
 */
static struct CsvFieldDef fields_ItemSearchCategory[] = {
    {.name = struct_string("#"), .fieldIdx = &fields.ItemSearchCategory.id},
    {.name = struct_string("Name"), .fieldIdx = &fields.ItemSearchCategory.name},
    {.name = struct_string("Icon"), .fieldIdx = &fields.ItemSearchCategory.icon},
    {.name = struct_string("Category"), .fieldIdx = &fields.ItemSearchCategory.category},
    {.name = struct_string("Order"), .fieldIdx = &fields.ItemSearchCategory.order},
};
static void sheet_row_ItemSearchCategory(struct sheets *sheets, struct string *headers, struct string *row, struct arena scratch)
{
    assert (fields.ItemSearchCategory.id != -1 &&
            fields.ItemSearchCategory.name != -1 &&
            fields.ItemSearchCategory.icon != -1 &&
            fields.ItemSearchCategory.category != -1 &&
            fields.ItemSearchCategory.order != -1);
    struct ItemSearchCategory ret = {
        .id = string_parse_long(row[fields.ItemSearchCategory.id], 10),
        .name = *arena_copystring(&sheets->arena, row[fields.ItemSearchCategory.name]),
        .icon = *arena_copystring(&sheets->arena, row[fields.ItemSearchCategory.icon]),
        .category = string_parse_long(row[fields.ItemSearchCategory.category], 10),
        .order = string_parse_long(row[fields.ItemSearchCategory.order], 10),
    };
    array_append(sheets->ItemSearchCategory.rows, ret);
}


/*
 * Item
 */
static struct CsvFieldDef fields_Item[] = {
    {.name = struct_string("#"), .fieldIdx = &fields.Item.id},
    {.name = struct_string("Name"), .fieldIdx = &fields.Item.name},
    {.name = struct_string("Plural"), .fieldIdx = &fields.Item.namePlural},
    {.name = struct_string("Description"), .fieldIdx = &fields.Item.description},
    {.name = struct_string("Icon"), .fieldIdx = &fields.Item.icon},
    {.name = struct_string("ItemUICategory"), .fieldIdx = &fields.Item.uiCategory},
    {.name = struct_string("ItemSearchCategory"), .fieldIdx = &fields.Item.searchCategory},
    {.name = struct_string("Price{Mid}"), .fieldIdx = &fields.Item.priceMid},
    {.name = struct_string("Price{Low}"), .fieldIdx = &fields.Item.priceLow},
    {.name = struct_string("IsUnique"), .fieldIdx = &fields.Item.unique},
    {.name = struct_string("IsUntradable"), .fieldIdx = &fields.Item.untradeable},
    {.name = struct_string("IsIndisposable"), .fieldIdx = &fields.Item.indisposable},
};
static void sheet_row_Item(struct sheets *sheets, struct string *headers, struct string *row, struct arena scratch)
{
    assert (fields.Item.id != -1 &&
            fields.Item.name != -1 &&
            fields.Item.namePlural != -1 &&
            fields.Item.description != -1 &&
            fields.Item.icon != -1 &&
            fields.Item.uiCategory != -1 &&
            fields.Item.searchCategory != -1 &&
            fields.Item.priceMid != -1 &&
            fields.Item.priceLow != -1 &&
            fields.Item.unique != -1 &&
            fields.Item.untradeable != -1 &&
            fields.Item.indisposable != -1);
    struct Item ret = {
        .id = string_parse_long(row[fields.Item.id], 10),
        .name = *arena_copystring(&sheets->arena, row[fields.Item.name]),
        .namePlural = *arena_copystring(&sheets->arena, row[fields.Item.namePlural]),
        .description = *arena_copystring(&sheets->arena, row[fields.Item.description]),
        .icon = *arena_copystring(&sheets->arena, row[fields.Item.icon]),
        .uiCategoryId = string_parse_long(row[fields.Item.uiCategory], 10),
        .searchCategoryId = string_parse_long(row[fields.Item.searchCategory], 10),
        .priceMid = string_parse_long(row[fields.Item.priceMid], 10),
        .priceLow = string_parse_long(row[fields.Item.priceLow], 10),
        .unique = string_parse_long(row[fields.Item.unique], 10),
        .untradeable = string_parse_long(row[fields.Item.untradeable], 10),
        .indisposable = string_parse_long(row[fields.Item.indisposable], 10),
    };
    array_append(sheets->Item.rows, ret);
}

/*
 * ENpc
 */
static struct CsvFieldDef fields_ENpcResident[] = {
    {.name = struct_string("#"), .fieldIdx = &fields.ENpc.id},
    {.name = struct_string("Singular"), .fieldIdx = &fields.ENpc.name},
    {.name = struct_string("Title"), .fieldIdx = &fields.ENpc.title},
};
static void sheet_row_ENpc(struct sheets *sheets, struct string *headers, struct string *row, struct arena scratch)
{
    assert (fields.ENpc.id != -1 &&
            fields.ENpc.name != -1 &&
            fields.ENpc.title != -1);
    struct ENpc ret = {
        .id = string_parse_long(row[fields.ENpc.id], 10),
        .name = *arena_copystring(&sheets->arena, row[fields.ENpc.name]),
        .title = *arena_copystring(&sheets->arena, row[fields.ENpc.title]),
    };
    array_append(sheets->ENpc.rows, ret);
}
static struct CsvFieldDef fields_ENpcBase[] = {
    {.name = struct_string("#"), .fieldIdx = &fields.ENpc.id},
};
static void sheet_row_ENpcBase(struct sheets *sheets, struct string *headers, struct string *row, struct arena scratch)
{
    assert (fields.ENpc.id != -1);

    int_fast32_t npcId = string_parse_long(row[fields.ENpc.id], 10);
    hashmap_key32 key = hashmap_hash32(npcId);
    struct ENpc *npc = (struct ENpc *)hashmap_get(&npcsById, key);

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
    {.name = struct_string("#"), .fieldIdx = &fields.Level.id},
    {.name = struct_string("X"), .fieldIdx = &fields.Level.x},
    {.name = struct_string("Y"), .fieldIdx = &fields.Level.y},
    {.name = struct_string("Z"), .fieldIdx = &fields.Level.z},
    {.name = struct_string("Yaw"), .fieldIdx = &fields.Level.yaw},
    {.name = struct_string("Radius"), .fieldIdx = &fields.Level.radius},
    {.name = struct_string("Type"), .fieldIdx = &fields.Level.type},
    {.name = struct_string("Object"), .fieldIdx = &fields.Level.object},
    {.name = struct_string("Map"), .fieldIdx = &fields.Level.map},
};
static void sheet_row_Level(struct sheets *sheets, struct string *headers, struct string *row, struct arena scratch)
{
    assert (fields.Level.id != -1 &&
            fields.Level.x != -1 && fields.Level.y != -1 && fields.Level.z != -1 &&
            fields.Level.yaw != -1 &&
            fields.Level.radius != -1 &&
            fields.Level.type != -1 &&
            fields.Level.object != -1 &&
            fields.Level.map != -1);
    struct Level ret = {
        .id = string_parse_long(row[fields.Level.id], 10),
        .x = string_parse_double(row[fields.Level.x], 10),
        .y = string_parse_double(row[fields.Level.y], 10),
        .z = string_parse_double(row[fields.Level.z], 10),
        .yaw = string_parse_double(row[fields.Level.yaw], 10),
        .radius = string_parse_double(row[fields.Level.radius], 10),
        .type = string_parse_long(row[fields.Level.type], 10),
        .object = string_parse_long(row[fields.Level.object], 10),
        .mapId = string_parse_long(row[fields.Level.map], 10),
    };
    array_append(sheets->Level.rows, ret);
}

/*
 * PlaceName
 */
static struct CsvFieldDef fields_PlaceName[] = {
    {.name = struct_string("#"), .fieldIdx = &fields.PlaceName.id},
    {.name = struct_string("Name"), .fieldIdx = &fields.PlaceName.name},
};
static void sheet_row_PlaceName(struct sheets *sheets, struct string *headers, struct string *row, struct arena scratch)
{
    assert (fields.PlaceName.id != -1 && fields.PlaceName.name != -1);
    struct PlaceName ret = {
        .id = string_parse_long(row[fields.PlaceName.id], 10),
        .name = *arena_copystring(&sheets->arena, row[fields.PlaceName.name]),
    };
    array_append(sheets->PlaceName.rows, ret);
}

/*
 * Map
 */
static struct CsvFieldDef fields_Map[] = {
    {.name = struct_string("#"), .fieldIdx = &fields.Map.id},
    {.name = struct_string("Id"), .fieldIdx = &fields.Map.filename},
    {.name = struct_string("TerritoryType"), .fieldIdx = &fields.Map.territory},
    {.name = struct_string("Offset{X}"), .fieldIdx = &fields.Map.x},
    {.name = struct_string("Offset{Y}"), .fieldIdx = &fields.Map.y},
    {.name = struct_string("SizeFactor"), .fieldIdx = &fields.Map.sizeFactor},
};
static void sheet_row_Map(struct sheets *sheets, struct string *headers, struct string *row, struct arena scratch)
{
    assert (fields.Map.id != -1 &&
            fields.Map.filename != -1 &&
            fields.Map.territory != -1 &&
            fields.Map.x != -1 &&
            fields.Map.y != -1 &&
            fields.Map.sizeFactor != -1);
    struct Map ret = {
        .id = string_parse_long(row[fields.Map.id], 10),
        .filename = *arena_copystring(&sheets->arena, row[fields.Map.filename]),
        .territoryTypeId = string_parse_long(row[fields.Map.territory], 10),
        .offsetX = string_parse_long(row[fields.Map.x], 10),
        .offsetY = string_parse_long(row[fields.Map.y], 10),
        .sizeFactor = string_parse_long(row[fields.Map.sizeFactor], 10),
    };
    array_append(sheets->Map.rows, ret);
}

/*
 * TerritoryType
 */
static struct CsvFieldDef fields_TerritoryType[] = {
    {.name = struct_string("#"), .fieldIdx = &fields.TerritoryType.id},
    {.name = struct_string("PlaceName"), .fieldIdx = &fields.TerritoryType.name},
    {.name = struct_string("PlaceName{Region}"), .fieldIdx = &fields.TerritoryType.nameRegion},
    {.name = struct_string("PlaceName{Zone}"), .fieldIdx = &fields.TerritoryType.nameZone},
    {.name = struct_string("ExVersion"), .fieldIdx = &fields.TerritoryType.version},
};
static void sheet_row_TerritoryType(struct sheets *sheets, struct string *headers, struct string *row, struct arena scratch)
{
    assert (fields.TerritoryType.id != -1 &&
            fields.TerritoryType.name != -1 &&
            fields.TerritoryType.nameRegion != -1 &&
            fields.TerritoryType.nameZone != -1 &&
            fields.TerritoryType.version);
    struct TerritoryType ret = {
        .id = string_parse_long(row[fields.TerritoryType.id], 10),
        .placeNameId = string_parse_long(row[fields.TerritoryType.name], 10),
        .placeNameRegionId = string_parse_long(row[fields.TerritoryType.nameRegion], 10),
        .placeNameZoneId = string_parse_long(row[fields.TerritoryType.nameZone], 10),
        .exVersionId = string_parse_long(row[fields.TerritoryType.version], 10),
    };
    array_append(sheets->TerritoryType.rows, ret);
}

/*
 * SpecialShop
 */
static struct CsvFieldDef fields_SpecialShop[] = {
    {.name = struct_string("#"), .fieldIdx = &fields.SpecialShop.id},
    {.name = struct_string("Name"), .fieldIdx = &fields.SpecialShop.name},
    {.name = struct_string("Quest{Unlock}"), .fieldIdx = &fields.SpecialShop.quest},
};
static void sheet_row_SpecialShop(struct sheets *sheets, struct string *headers, struct string *row, struct arena scratch)
{
    assert (fields.SpecialShop.id != -1 && fields.SpecialShop.name != -1 && fields.SpecialShop.quest);
    struct SpecialShop ret = {
        .id = string_parse_long(row[fields.SpecialShop.id], 10),
        .name = *arena_copystring(&sheets->arena, row[fields.SpecialShop.name]),
        .unlockQuestId = string_parse_long(row[fields.SpecialShop.quest], 10),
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

    array_append(sheets->SpecialShop.rows, ret);
}

/*
 * FateShop
 */
static struct CsvFieldDef fields_FateShop[] = {
    {.name = struct_string("#"), .fieldIdx = &fields.id},
};
static void sheet_row_FateShop(struct sheets *sheets, struct string *headers, struct string *row, struct arena scratch)
{
    assert (fields.id != -1);
    struct FateShop ret = {
        .id = string_parse_long(row[fields.id], 10),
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

    array_append(sheets->FateShop.rows, ret);
}

/*
 * CustomTalk
 */
static struct CsvFieldDef fields_CustomTalk[] = {
    {.name = struct_string("#"), .fieldIdx = &fields.id},
};
static void sheet_row_CustomTalk(struct sheets *sheets, struct string *headers, struct string *row, struct arena scratch)
{
    assert (fields.id != -1);
    struct CustomTalk ret = {
        .id = string_parse_long(row[fields.id], 10),
    };

    struct string instructionPrefix = struct_string("Script{Instruction}");
    struct string argPrefix = struct_string("Script{Arg}");
    for (int i=0; i < array_length(row); i++) {
        struct string col = row[i];
        struct string header = i < array_length(headers) ? headers[i] : (struct string){.data = NULL, .length = 0};
        if (!header.length) {
            continue;
        }
        signed first = -1;
        if (string_startswith(header, instructionPrefix)) {
            if (extract_indices(header, instructionPrefix, &first, NULL)) {
                assert(first >= 0 && first < 30);
                ret.script[first].instruction = *arena_copystring(&(sheets->arena), col);
            }
        }
        else if (string_startswith(header, argPrefix)) {
            if (extract_indices(header, argPrefix, &first, NULL)) {
                assert(first >= 0 && first < 30);
                ret.script[first].arg = string_parse_long(col, 10);
            }
        }
    }

    array_append(sheets->CustomTalk.rows, ret);
}

/*
 * Aetheryte
 */
static struct CsvFieldDef fields_Aetheryte[] = {
    {.name = struct_string("#"), .fieldIdx = &fields.Aetheryte.id},
    {.name = struct_string("PlaceName"), .fieldIdx = &fields.Aetheryte.placeName},
    {.name = struct_string("AethernetName"), .fieldIdx = &fields.Aetheryte.aethernetName},
    {.name = struct_string("Territory"), .fieldIdx = &fields.Aetheryte.territory},
    {.name = struct_string("IsAetheryte"), .fieldIdx = &fields.Aetheryte.isAetheryte},
    {.name = struct_string("AethernetGroup"), .fieldIdx = &fields.Aetheryte.aethernetGroup},
    {.name = struct_string("Map"), .fieldIdx = &fields.Aetheryte.map},
    {.name = struct_string("Aetherstream{X}"), .fieldIdx = &fields.Aetheryte.x},
    {.name = struct_string("Aetherstream{Y}"), .fieldIdx = &fields.Aetheryte.y},
    {.name = struct_string("Order"), .fieldIdx = &fields.Aetheryte.order},
};
static void sheet_row_Aetheryte(struct sheets *sheets, struct string *headers, struct string *row, struct arena scratch)
{
    assert (fields.Aetheryte.id != -1 &&
            fields.Aetheryte.placeName != -1 &&
            fields.Aetheryte.aethernetName != -1 &&
            fields.Aetheryte.territory != -1 &&
            fields.Aetheryte.isAetheryte != -1 &&
            fields.Aetheryte.aethernetGroup != -1 &&
            fields.Aetheryte.map != -1 &&
            fields.Aetheryte.x != -1 &&
            fields.Aetheryte.y != -1 &&
            fields.Aetheryte.order != -1);
    struct Aetheryte ret = {
        .id = string_parse_long(row[fields.Aetheryte.id], 10),
        .placeNameId = string_parse_long(row[fields.Aetheryte.placeName], 10),
        .aethernetPlaceNameId = string_parse_long(row[fields.Aetheryte.aethernetName], 10),
        .territoryTypeId = string_parse_long(row[fields.Aetheryte.territory], 10),
        .isAetheryte = string_parse_long(row[fields.Aetheryte.isAetheryte], 10),
        .aethernetGroup = string_parse_long(row[fields.Aetheryte.aethernetGroup], 10),
        .mapId = string_parse_long(row[fields.Aetheryte.map], 10),
        .aetherstreamX = string_parse_long(row[fields.Aetheryte.x], 10),
        .aetherstreamY = string_parse_long(row[fields.Aetheryte.y], 10),
        .order = string_parse_long(row[fields.Aetheryte.order], 10),
    };

    struct string levelPrefix = struct_string("Level");
    for (int i=0; i < array_length(row); i++) {
        struct string col = row[i];
        struct string header = i < array_length(headers) ? headers[i] : (struct string){.data = NULL, .length = 0};
        if (!header.length)  continue;

        signed first = -1;
        if (string_startswith(header, levelPrefix)) {
            if (extract_indices(header, levelPrefix, &first, NULL)) {
                assert(first >= 0 && first < 4);
                ret.levelId[first] = string_parse_long(col, 10);
            }
        }
    }

    array_append(sheets->Aetheryte.rows, ret);
}




static void reset_field_idxs()
{
    int field_count = sizeof(fields)/sizeof(signed);
    signed *p = (signed*)&fields;
    for (int i=0; i < field_count; i++) {
        p[i] = -1;
    }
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
    struct sheets *sheets;
    struct string csv_directory_path;
    struct string sheet_name;
    unsigned field_count;
    struct CsvFieldDef *fields;
    void (*row_fn)(struct sheets *sheets, struct string *headers, struct string *row, struct arena scratch);
    void *collectionArray;
    size_t *collectionCount;
    struct arena scratch;
};
static void load_sheet(struct load_sheet_params params)
{
    struct string path = path_join(params.csv_directory_path, params.sheet_name, &params.scratch);
    struct iostream_sdl iosdl = {0};
    struct iostream *ios = iostream_sdl_from_file(&iosdl, path.data, "r");
    struct csv_reader reader = csv_reader_create(ios, 0x100000, arena_allocator(&params.scratch)); // 1mb backing buffer

    reset_field_idxs();

    csv_reader_nextrow(&reader, &params.scratch); // skip first row

    // parse headers
    struct string *headers = csv_reader_nextrow(&reader, &params.scratch);
    find_header_fields(headers, params.field_count, params.fields);

    csv_reader_nextrow(&reader, &params.scratch); // skip third row

    // read rows
    char *sp = params.scratch.sp;
    for (int row_count = 0; true; row_count++) {
        params.scratch.sp = sp;
        struct string *row = csv_reader_nextrow(&reader, &params.scratch);
        if (!row) break;

        params.row_fn(params.sheets, headers, row, params.scratch);
    }

    if (params.collectionArray && params.collectionCount) {
        *params.collectionCount = array_length(params.collectionArray);
    }
}

struct build_index_params {
    void *rows;
    size_t count;
    struct hashmap *hashmap;
    size_t memberSize;
    ptrdiff_t keyOffset;
    struct allocator *allocator;
};
static void build_index(struct build_index_params params)
{
    hashmap_init(params.hashmap, params.count, params.allocator);
    for (unsigned i = 0; i < params.count; i++) {
        void *value = params.rows + (params.memberSize * i);
        int_fast32_t *keyp = (int_fast32_t *)(value + params.keyOffset);
        hashmap_key32 key = hashmap_hash32(*keyp);
        hashmap_put(params.hashmap, key, value);
    }
}

void sheets_build_indices(struct sheets *sheets)
{
    struct build_index_params params_set[] = {
        {
            .rows = sheets->ExVersion.rows,
            .count = sheets->ExVersion.count,
            .hashmap = &sheets->ExVersion.byId,
            .memberSize = sizeof(struct ExVersion),
            .keyOffset = offsetof(struct ExVersion, id),
            .allocator = arena_allocator(&sheets->arena),
        },
        {
            .rows = sheets->ItemUICategory.rows,
            .count = sheets->ItemUICategory.count,
            .hashmap = &sheets->ItemUICategory.byId,
            .memberSize = sizeof(struct ItemUICategory),
            .keyOffset = offsetof(struct ItemUICategory, id),
            .allocator = arena_allocator(&sheets->arena),
        },
        {
            .rows = sheets->ItemSearchCategory.rows,
            .count = sheets->ItemSearchCategory.count,
            .hashmap = &sheets->ItemSearchCategory.byId,
            .memberSize = sizeof(struct ItemSearchCategory),
            .keyOffset = offsetof(struct ItemSearchCategory, id),
            .allocator = arena_allocator(&sheets->arena),
        },
        {
            .rows = sheets->Item.rows,
            .count = sheets->Item.count,
            .hashmap = &sheets->Item.byId,
            .memberSize = sizeof(struct Item),
            .keyOffset = offsetof(struct Item, id),
            .allocator = arena_allocator(&sheets->arena),
        },
        {
            .rows = sheets->ENpc.rows,
            .count = sheets->ENpc.count,
            .hashmap = &sheets->ENpc.byId,
            .memberSize = sizeof(struct ENpc),
            .keyOffset = offsetof(struct ENpc, id),
            .allocator = arena_allocator(&sheets->arena),
        },
        {
            .rows = sheets->Level.rows,
            .count = sheets->Level.count,
            .hashmap = &sheets->Level.byObject,
            .memberSize = sizeof(struct Level),
            .keyOffset = offsetof(struct Level, object),
            .allocator = arena_allocator(&sheets->arena),
        },
        {
            .rows = sheets->PlaceName.rows,
            .count = sheets->PlaceName.count,
            .hashmap = &sheets->PlaceName.byId,
            .memberSize = sizeof(struct PlaceName),
            .keyOffset = offsetof(struct PlaceName, id),
            .allocator = arena_allocator(&sheets->arena),
        },
        {
            .rows = sheets->Map.rows,
            .count = sheets->Map.count,
            .hashmap = &sheets->Map.byId,
            .memberSize = sizeof(struct Map),
            .keyOffset = offsetof(struct Map, id),
            .allocator = arena_allocator(&sheets->arena),
        },
        {
            .rows = sheets->TerritoryType.rows,
            .count = sheets->TerritoryType.count,
            .hashmap = &sheets->TerritoryType.byId,
            .memberSize = sizeof(struct TerritoryType),
            .keyOffset = offsetof(struct TerritoryType, id),
            .allocator = arena_allocator(&sheets->arena),
        },
        {
            .rows = sheets->SpecialShop.rows,
            .count = sheets->SpecialShop.count,
            .hashmap = &sheets->SpecialShop.byId,
            .memberSize = sizeof(struct SpecialShop),
            .keyOffset = offsetof(struct SpecialShop, id),
            .allocator = arena_allocator(&sheets->arena),
        },
        {
            .rows = sheets->FateShop.rows,
            .count = sheets->FateShop.count,
            .hashmap = &sheets->FateShop.byId,
            .memberSize = sizeof(struct FateShop),
            .keyOffset = offsetof(struct FateShop, id),
            .allocator = arena_allocator(&sheets->arena),
        },
        {
            .rows = sheets->Aetheryte.rows,
            .count = sheets->Aetheryte.count,
            .hashmap = &sheets->Aetheryte.byId,
            .memberSize = sizeof(struct Aetheryte),
            .keyOffset = offsetof(struct Aetheryte, id),
            .allocator = arena_allocator(&sheets->arena),
        },
        {
            .rows = sheets->CustomTalk.rows,
            .count = sheets->CustomTalk.count,
            .hashmap = &sheets->CustomTalk.byId,
            .memberSize = sizeof(struct CustomTalk),
            .keyOffset = offsetof(struct CustomTalk, id),
            .allocator = arena_allocator(&sheets->arena),
        },
    };

    for (int i=0; i < countof(params_set); i++) {
        build_index(params_set[i]);
    }

    build_details(sheets);
}

void build_details(struct sheets *sheets)
{
    struct allocator *allocator = arena_allocator(&sheets->arena);

    // ShopDetails
    sheets->SpecialShop.detailById = hashmap_create(sheets->SpecialShop.count, allocator);
    sheets->SpecialShop.details = arena_new(&sheets->arena, struct ShopDetails, sheets->SpecialShop.count);
    for (int i=0; i < sheets->SpecialShop.count; i++) {
        struct SpecialShop *shop = &sheets->SpecialShop.rows[i];

        sheets->SpecialShop.details[i] = (struct ShopDetails){
            .specialShop = shop,
            .currencies = struct_array(struct Item *, allocator),
            .npcDetails = struct_array(struct NpcDetails *, allocator),
            .inventoryCount = 0,
        };
        hashmap_put(&sheets->SpecialShop.detailById, hashmap_hash32(shop->id), &sheets->SpecialShop.details[i]);

        for (int inv=0; inv < countof(shop->inventory); inv++) {
            if (shop->inventory[inv].itemIds[0]) {
                sheets->SpecialShop.details[i].inventoryCount++;
                for (int c=0; c < 3; c ++) {
                    int_fast32_t currencyId = shop->inventory[inv].currencyItemIds[c];
                    if (currencyId) {
                        struct Item *item = hashmap_get(&sheets->Item.byId, hashmap_hash32(currencyId));
                        array_append(sheets->SpecialShop.details[i].currencies, item);
                    }
                }
            }
        }
    }

    //ENpcs
    sheets->ENpc.detailById = hashmap_create(sheets->ENpc.count, allocator);
    sheets->ENpc.details = arena_new(&sheets->arena, struct NpcDetails, sheets->ENpc.count);
    for (int i=0; i < sheets->ENpc.count; i++) {
        struct ENpc *npc = &sheets->ENpc.rows[i];
        struct Level *level = hashmap_get(&sheets->Level.byObject, hashmap_hash32(npc->id));
        struct Map *map = (level && level->mapId) ? hashmap_get(&sheets->Map.byId, hashmap_hash32(level->mapId)) : NULL;
        struct TerritoryType *territory = (level && level->territoryTypeId) ? hashmap_get(&sheets->TerritoryType.byId, hashmap_hash32(level->territoryTypeId)) : NULL;

        sheets->ENpc.details[i] = (struct NpcDetails){
            .npc = npc,
            .level = level,
            .territoryType = territory,
            .map = map,
            .shopDetails = struct_array(struct ShopDetails *, allocator),
            .customTalks = struct_array(struct CustomTalk *, allocator),
        };
        hashmap_put(&sheets->ENpc.detailById, hashmap_hash32(npc->id), &sheets->ENpc.details[i]);

        for (int d=0; d < countof(npc->enpcData); d++) {
            if (npc->enpcData[d]) {
                struct ShopDetails *shopDetail = hashmap_get(&sheets->SpecialShop.detailById, hashmap_hash32(npc->enpcData[d]));
                if (shopDetail) {
                    array_append(sheets->ENpc.details[i].shopDetails, shopDetail);
                    array_append(shopDetail->npcDetails, &sheets->ENpc.details[i]);
                }

                struct CustomTalk *customTalk = hashmap_get(&sheets->CustomTalk.byId, hashmap_hash32(npc->enpcData[d]));
                if (customTalk) {
                    array_append(sheets->ENpc.details[i].customTalks, customTalk);
                }
            }
        }
    }
}


bool sheets_build_from_csvs(struct sheets *sheets, struct string csv_directory_path)
{
    struct arena scratch = arena_create(0x1000000, sheets->allocator); // 16MB
    struct allocator *perm_allocator = arena_allocator(&(sheets->arena));

    //ExVersion
    sheets->ExVersion.rows = struct_array(struct ExVersion, perm_allocator);
    load_sheet((struct load_sheet_params){
        .sheets = sheets,
        .csv_directory_path = csv_directory_path,
        .sheet_name = struct_string("ExVersion.csv"),
        .field_count = countof(fields_ExVersion),
        .fields = fields_ExVersion,
        .row_fn = sheet_row_ExVersion,
        .collectionArray = sheets->ExVersion.rows,
        .collectionCount = &sheets->ExVersion.count,
        .scratch = scratch,
    });

    //ItemUICategory
    sheets->ItemUICategory.rows = (struct ItemUICategory *)array_create(sizeof(struct ItemUICategory), 0x80, perm_allocator);
    load_sheet((struct load_sheet_params){
        .sheets = sheets,
        .csv_directory_path = csv_directory_path,
        .sheet_name = struct_string("ItemUICategory.csv"),
        .field_count = countof(fields_ItemUICategory),
        .fields = fields_ItemUICategory,
        .row_fn = sheet_row_ItemUICategory,
        .collectionArray = sheets->ItemUICategory.rows,
        .collectionCount = &sheets->ItemUICategory.count,
        .scratch = scratch,
    });

    //ItemSearchCategory
    sheets->ItemSearchCategory.rows = (struct ItemSearchCategory *)array_create(sizeof(struct ItemSearchCategory), 0x80, perm_allocator);
    load_sheet((struct load_sheet_params){
        .sheets = sheets,
        .csv_directory_path = csv_directory_path,
        .sheet_name = struct_string("ItemSearchCategory.csv"),
        .field_count = countof(fields_ItemSearchCategory),
        .fields = fields_ItemSearchCategory,
        .row_fn = sheet_row_ItemSearchCategory,
        .collectionArray = sheets->ItemSearchCategory.rows,
        .collectionCount = &sheets->ItemSearchCategory.count,
        .scratch = scratch,
    });

    //Item
    sheets->Item.rows = (struct Item *)array_create(sizeof(struct ItemUICategory), 0x20000, perm_allocator);
    load_sheet((struct load_sheet_params){
        .sheets = sheets,
        .csv_directory_path = csv_directory_path,
        .sheet_name = struct_string("Item.csv"),
        .field_count = countof(fields_Item),
        .fields = fields_Item,
        .row_fn = sheet_row_Item,
        .collectionArray = sheets->Item.rows,
        .collectionCount = &sheets->Item.count,
        .scratch = scratch,
    });

    //ENpc
    sheets->ENpc.rows = (struct ENpc *)array_create(sizeof(struct ENpc), 0x10000, perm_allocator);
    load_sheet((struct load_sheet_params){
        .sheets = sheets,
        .csv_directory_path = csv_directory_path,
        .sheet_name = struct_string("ENpcResident.csv"),
        .field_count = countof(fields_ENpcResident),
        .fields = fields_ENpcResident,
        .row_fn = sheet_row_ENpc,
        .collectionArray = sheets->ENpc.rows,
        .collectionCount = &sheets->ENpc.count,
        .scratch = scratch,
    });
    // build npcbyId index
    size_t npc_count = array_length(sheets->ENpc.rows);
    hashmap_init(&npcsById, npc_count, arena_allocator(&scratch));
    for (unsigned i = 0; i < npc_count; i++) {
        struct ENpc *npc = &sheets->ENpc.rows[i];
        hashmap_key32 key = hashmap_hash32(npc->id);
        hashmap_put(&npcsById, key, npc);
    }
    //associate ENpcBase with ENpc
    load_sheet((struct load_sheet_params){
        .sheets = sheets,
        .csv_directory_path = csv_directory_path,
        .sheet_name = struct_string("ENpcBase.csv"),
        .field_count = countof(fields_ENpcBase),
        .fields = fields_ENpcBase,
        .row_fn = sheet_row_ENpcBase,
        .collectionArray = NULL,
        .scratch = scratch,
    });

    //Level
    sheets->Level.rows = (struct Level *)array_create(sizeof(struct Level), 0x10000, perm_allocator);
    load_sheet((struct load_sheet_params){
        .sheets = sheets,
        .csv_directory_path = csv_directory_path,
        .sheet_name = struct_string("Level.csv"),
        .field_count = countof(fields_Level),
        .fields = fields_Level,
        .row_fn = sheet_row_Level,
        .collectionArray = sheets->Level.rows,
        .collectionCount = &sheets->Level.count,
        .scratch = scratch,
    });

    //PlaceName
    sheets->PlaceName.rows = (struct PlaceName *)array_create(sizeof(struct PlaceName), 0x2000, perm_allocator);
    load_sheet((struct load_sheet_params){
        .sheets = sheets,
        .csv_directory_path = csv_directory_path,
        .sheet_name = struct_string("PlaceName.csv"),
        .field_count = countof(fields_PlaceName),
        .fields = fields_PlaceName,
        .row_fn = sheet_row_PlaceName,
        .collectionArray = sheets->PlaceName.rows,
        .collectionCount = &sheets->PlaceName.count,
        .scratch = scratch,
    });

    //Map
    sheets->Map.rows = (struct Map *)array_create(sizeof(struct Map), 0x800, perm_allocator);
    load_sheet((struct load_sheet_params){
        .sheets = sheets,
        .csv_directory_path = csv_directory_path,
        .sheet_name = struct_string("Map.csv"),
        .field_count = countof(fields_Map),
        .fields = fields_Map,
        .row_fn = sheet_row_Map,
        .collectionArray = sheets->Map.rows,
        .collectionCount = &sheets->Map.count,
        .scratch = scratch,
    });

    // TerritoryType
    sheets->TerritoryType.rows = (struct TerritoryType *)array_create(sizeof(struct TerritoryType), 0x800, perm_allocator);
    load_sheet((struct load_sheet_params){
        .sheets = sheets,
        .csv_directory_path = csv_directory_path,
        .sheet_name = struct_string("TerritoryType.csv"),
        .field_count = countof(fields_TerritoryType),
        .fields = fields_TerritoryType,
        .row_fn = sheet_row_TerritoryType,
        .collectionArray = sheets->TerritoryType.rows,
        .collectionCount = &sheets->TerritoryType.count,
        .scratch = scratch,
    });

    // Aetheryte
    sheets->Aetheryte.rows = (struct Aetheryte *)array_create(sizeof(struct Aetheryte), 0x100, perm_allocator);
    load_sheet((struct load_sheet_params){
        .sheets = sheets,
        .csv_directory_path = csv_directory_path,
        .sheet_name = struct_string("Aetheryte.csv"),
        .field_count = countof(fields_Aetheryte),
        .fields = fields_Aetheryte,
        .row_fn = sheet_row_Aetheryte,
        .collectionArray = sheets->Aetheryte.rows,
        .collectionCount = &sheets->Aetheryte.count,
        .scratch = scratch,
    });

    // SpecialShop
    sheets->SpecialShop.rows = (struct SpecialShop *)array_create(sizeof(struct SpecialShop), 0x800, perm_allocator);
    load_sheet((struct load_sheet_params){
        .sheets = sheets,
        .csv_directory_path = csv_directory_path,
        .sheet_name = struct_string("SpecialShop.csv"),
        .field_count = countof(fields_SpecialShop),
        .fields = fields_SpecialShop,
        .row_fn = sheet_row_SpecialShop,
        .collectionArray = sheets->SpecialShop.rows,
        .collectionCount = &sheets->SpecialShop.count,
        .scratch = scratch,
    });

    // FateShop
    sheets->FateShop.rows = (struct FateShop *)array_create(sizeof(struct FateShop), 0x20, perm_allocator);
    load_sheet((struct load_sheet_params){
        .sheets = sheets,
        .csv_directory_path = csv_directory_path,
        .sheet_name = struct_string("FateShop.csv"),
        .field_count = countof(fields_FateShop),
        .fields = fields_FateShop,
        .row_fn = sheet_row_FateShop,
        .collectionArray = sheets->FateShop.rows,
        .collectionCount = &sheets->FateShop.count,
        .scratch = scratch,
    });

    // CustomTalk
    sheets->CustomTalk.rows = (struct CustomTalk *)array_create(sizeof(struct CustomTalk), 0x400, perm_allocator);
    load_sheet((struct load_sheet_params){
        .sheets = sheets,
        .csv_directory_path = csv_directory_path,
        .sheet_name = struct_string("CustomTalk.csv"),
        .field_count = countof(fields_CustomTalk),
        .fields = fields_CustomTalk,
        .row_fn = sheet_row_CustomTalk,
        .collectionArray = sheets->CustomTalk.rows,
        .collectionCount = &sheets->CustomTalk.count,
        .scratch = scratch,
    });

    /*
     * TODO: calculations, do now and store in datfile or defer to build_indices?
     *
     *  - determine which ENpc.enpcData points to SpecialShops
     *  - determine which ENpc.enpcData points to GilShops
     *  - determine which ENpc.enpcData points to CustomTalk
     *
     *  - determine required FATE rank for FateShop inventories
     *  - do shb gemstone shop CustomTalk unravel
     *
     *  - associate GilShopItem and GilShop
     *  - determine required society rank for Gilshop/SpecialShop inventories
     */

    arena_cleanup(&scratch);

    sheets_build_indices(sheets);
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



static struct datfile_descriptor ExVersion_descr[] = {
    {DATFILE_INT32, offsetof(struct ExVersion, id)},
    {DATFILE_STRING, offsetof(struct ExVersion, name)},
};
static struct datfile_descriptor ItemUICategory_descr[] = {
    {DATFILE_INT32, offsetof(struct ItemUICategory, id)},
    {DATFILE_STRING, offsetof(struct ItemUICategory, name)},
    {DATFILE_STRING, offsetof(struct ItemUICategory, icon)},
    {DATFILE_INT8, offsetof(struct ItemUICategory, orderMinor)},
    {DATFILE_INT8, offsetof(struct ItemUICategory, orderMajor)},
};
static struct datfile_descriptor ItemSearchCategory_descr[] = {
    {DATFILE_INT32, offsetof(struct ItemSearchCategory, id)},
    {DATFILE_STRING, offsetof(struct ItemSearchCategory, name)},
    {DATFILE_STRING, offsetof(struct ItemSearchCategory, icon)},
    {DATFILE_INT8, offsetof(struct ItemSearchCategory, order)},
    {DATFILE_INT8, offsetof(struct ItemSearchCategory, category)},
};
static struct datfile_descriptor Item_descr[] = {
    {DATFILE_INT32, offsetof(struct Item, id)},
    {DATFILE_STRING, offsetof(struct Item, name)},
    {DATFILE_STRING, offsetof(struct Item, namePlural)},
    {DATFILE_STRING, offsetof(struct Item, description)},
    {DATFILE_STRING, offsetof(struct Item, icon)},
    {DATFILE_INT32, offsetof(struct Item, uiCategoryId)},
    {DATFILE_INT32, offsetof(struct Item, searchCategoryId)},
    {DATFILE_UINT32, offsetof(struct Item, priceMid)},
    {DATFILE_UINT32, offsetof(struct Item, priceLow)},
    {DATFILE_INT8, offsetof(struct Item, unique)},
    {DATFILE_INT8, offsetof(struct Item, untradeable)},
    {DATFILE_INT8, offsetof(struct Item, indisposable)},
};
static struct datfile_descriptor ENpc_descr[] = {
    {DATFILE_INT32, offsetof(struct ENpc, id)},
    {DATFILE_STRING, offsetof(struct ENpc, name)},
    {DATFILE_STRING, offsetof(struct ENpc, title)},
    {DATFILE_INT32_ARRAY, offsetof(struct ENpc, enpcData), 32},
};
static struct datfile_descriptor Level_descr[] = {
    {DATFILE_INT32, offsetof(struct Level, id)},
    {DATFILE_FLOAT, offsetof(struct Level, x)},
    {DATFILE_FLOAT, offsetof(struct Level, y)},
    {DATFILE_FLOAT, offsetof(struct Level, z)},
    {DATFILE_FLOAT, offsetof(struct Level, yaw)},
    {DATFILE_FLOAT, offsetof(struct Level, radius)},
    {DATFILE_INT8, offsetof(struct Level, type)},
    {DATFILE_INT32, offsetof(struct Level, object)},
    {DATFILE_INT32, offsetof(struct Level, mapId)},
};
static struct datfile_descriptor PlaceName_descr[] = {
    {DATFILE_INT32, offsetof(struct PlaceName, id)},
    {DATFILE_STRING, offsetof(struct PlaceName, name)},
};
static struct datfile_descriptor Map_descr[] = {
    {DATFILE_INT32, offsetof(struct Map, id)},
    {DATFILE_STRING, offsetof(struct Map, filename)},
    {DATFILE_INT32, offsetof(struct Map, offsetX)},
    {DATFILE_INT32, offsetof(struct Map, offsetY)},
    {DATFILE_UINT32, offsetof(struct Map, sizeFactor)},
};
static struct datfile_descriptor TerritoryType_descr[] = {
    {DATFILE_INT32, offsetof(struct TerritoryType, id)},
    {DATFILE_INT32, offsetof(struct TerritoryType, placeNameId)},
    {DATFILE_INT32, offsetof(struct TerritoryType, placeNameRegionId)},
    {DATFILE_INT32, offsetof(struct TerritoryType, placeNameZoneId)},
    {DATFILE_INT32, offsetof(struct TerritoryType, exVersionId)},
};
static struct datfile_descriptor Aetheryte_descr[] = {
    {DATFILE_INT32, offsetof(struct Aetheryte, id)},
    {DATFILE_INT32, offsetof(struct Aetheryte, placeNameId)},
    {DATFILE_INT32, offsetof(struct Aetheryte, aethernetPlaceNameId)},
    {DATFILE_INT32, offsetof(struct Aetheryte, territoryTypeId)},
    {DATFILE_INT8, offsetof(struct Aetheryte, isAetheryte)},
    {DATFILE_INT32, offsetof(struct Aetheryte, aethernetGroup)},
    {DATFILE_INT32, offsetof(struct Aetheryte, mapId)},
    {DATFILE_INT32, offsetof(struct Aetheryte, aetherstreamX)},
    {DATFILE_INT32, offsetof(struct Aetheryte, aetherstreamY)},
    {DATFILE_INT32, offsetof(struct Aetheryte, order)},
    {DATFILE_INT32_ARRAY, offsetof(struct Aetheryte, levelId), .count=4},
};

static struct datfile_descriptor SpecialShopInventory_descr[] = {
    {DATFILE_INT32_ARRAY, offsetof(struct SpecialShopInventory, itemIds), 2},
    {DATFILE_INT32_ARRAY, offsetof(struct SpecialShopInventory, itemCounts), 2},
    {DATFILE_INT32_ARRAY, offsetof(struct SpecialShopInventory, currencyItemIds), 3},
    {DATFILE_INT32_ARRAY, offsetof(struct SpecialShopInventory, currencyCounts), 3},
    {DATFILE_INT32, offsetof(struct SpecialShopInventory, questId)},
    {DATFILE_INT32, offsetof(struct SpecialShopInventory, achievementId)},
};
static struct datfile_descriptor SpecialShop_descr[] = {
    {.type=DATFILE_INT32, .offset=offsetof(struct SpecialShop, id)},
    {.type=DATFILE_STRING, .offset=offsetof(struct SpecialShop, name)},
    {.type=DATFILE_INT32, .offset=offsetof(struct SpecialShop, unlockQuestId)},
    {
        .type=DATFILE_TABLE,
        .offset=offsetof(struct SpecialShop, inventory),
        .count=60,
        .descr=SpecialShopInventory_descr,
        .descr_count=countof(SpecialShopInventory_descr),
        .member_size=sizeof(struct SpecialShopInventory)
    },
};
static struct datfile_descriptor FateShop_descr[] = {
    {DATFILE_INT32, offsetof(struct FateShop, id)},
    {DATFILE_INT32_ARRAY, offsetof(struct FateShop, specialShopIds), .count=3},
};

static struct datfile_descriptor CustomTalkScript_descr[] = {
    {DATFILE_STRING, offsetof(struct CustomTalkScript, instruction)},
    {DATFILE_INT32, offsetof(struct CustomTalkScript, arg)},
};
static struct datfile_descriptor CustomTalk_descr[] = {
    {DATFILE_INT32, offsetof(struct CustomTalk, id)},
    {
        .type=DATFILE_TABLE,
        .offset=offsetof(struct CustomTalk, script),
        .count=30,
        .descr=CustomTalkScript_descr,
        .descr_count=countof(CustomTalkScript_descr),
        .member_size=sizeof(struct CustomTalkScript)
    },
};

bool sheets_save_datfile(struct sheets *sheets, struct string datfile_path)
{
    struct iostream_sdl iosdl = {0};
    struct iostream *ios = iostream_sdl_from_file(&iosdl, datfile_path.data, "w");

    ssize_t ret = datfile_write_header(ios, DATFILE_VERSION, DATFILE_IDENTIFIER);
    if (ret == -1) {
        iostream_close(ios);
        return false;
    }

    struct datfile_save_section_descr {
        struct string name;
        void *rows;
        size_t member_size;
        size_t count;
        struct datfile_descriptor *descr;
        size_t descr_count;
    } sections[] = {
        {
            .name = struct_string("ExVersion"),
            .rows = sheets->ExVersion.rows,
            .member_size = sizeof(struct ExVersion),
            .count = sheets->ExVersion.count,
            .descr = ExVersion_descr,
            .descr_count = countof(ExVersion_descr),
        },
        {
            .name = struct_string("ItemUICategory"),
            .rows = sheets->ItemUICategory.rows,
            .member_size = sizeof(struct ItemUICategory),
            .count = sheets->ItemUICategory.count,
            .descr = ItemUICategory_descr,
            .descr_count = countof(ItemUICategory_descr),
        },
        {
            .name = struct_string("ItemSearchCategory"),
            .rows = sheets->ItemSearchCategory.rows,
            .member_size = sizeof(struct ItemSearchCategory),
            .count = sheets->ItemSearchCategory.count,
            .descr = ItemSearchCategory_descr,
            .descr_count = countof(ItemSearchCategory_descr),
        },
        {
            .name = struct_string("Item"),
            .rows = sheets->Item.rows,
            .member_size = sizeof(struct Item),
            .count = sheets->Item.count,
            .descr = Item_descr,
            .descr_count = countof(Item_descr),
        },
        {
            .name = struct_string("ENpc"),
            .rows = sheets->ENpc.rows,
            .member_size = sizeof(struct ENpc),
            .count = sheets->ENpc.count,
            .descr = ENpc_descr,
            .descr_count = countof(ENpc_descr),
        },
        {
            .name = struct_string("Level"),
            .rows = sheets->Level.rows,
            .member_size = sizeof(struct Level),
            .count = sheets->Level.count,
            .descr = Level_descr,
            .descr_count = countof(Level_descr),
        },
        {
            .name = struct_string("PlaceName"),
            .rows = sheets->PlaceName.rows,
            .member_size = sizeof(struct PlaceName),
            .count = sheets->PlaceName.count,
            .descr = PlaceName_descr,
            .descr_count = countof(PlaceName_descr),
        },
        {
            .name = struct_string("Map"),
            .rows = sheets->Map.rows,
            .member_size = sizeof(struct Map),
            .count = sheets->Map.count,
            .descr = Map_descr,
            .descr_count = countof(Map_descr),
        },
        {
            .name = struct_string("TerritoryType"),
            .rows = sheets->TerritoryType.rows,
            .member_size = sizeof(struct TerritoryType),
            .count = sheets->TerritoryType.count,
            .descr = TerritoryType_descr,
            .descr_count = countof(TerritoryType_descr),
        },
        {
            .name = struct_string("Aetheryte"),
            .rows = sheets->Aetheryte.rows,
            .member_size = sizeof(struct Aetheryte),
            .count = sheets->Aetheryte.count,
            .descr = Aetheryte_descr,
            .descr_count = countof(Aetheryte_descr),
        },
        {
            .name = struct_string("SpecialShop"),
            .rows = sheets->SpecialShop.rows,
            .member_size = sizeof(struct SpecialShop),
            .count = sheets->SpecialShop.count,
            .descr = SpecialShop_descr,
            .descr_count = countof(SpecialShop_descr),
        },
        {
            .name = struct_string("FateShop"),
            .rows = sheets->FateShop.rows,
            .member_size = sizeof(struct FateShop),
            .count = sheets->FateShop.count,
            .descr = FateShop_descr,
            .descr_count = countof(FateShop_descr),
        },
        {
            .name = struct_string("CustomTalk"),
            .rows = sheets->CustomTalk.rows,
            .member_size = sizeof(struct CustomTalk),
            .count = sheets->CustomTalk.count,
            .descr = CustomTalk_descr,
            .descr_count = countof(CustomTalk_descr),
        },
    };

    for (int i=0; i < countof(sections); i++) {
        struct datfile_save_section_descr *d = &sections[i];
        ret = datfile_write_section_descriptors(ios, d->name, d->rows, d->member_size, d->count, d->descr, d->descr_count);
        if (ret == -1) {
            iostream_close(ios);
            return false;
        }
    }

    iostream_close(ios);
    return true;
}


bool sheets_load_datfile(struct sheets *sheets, struct string datfile_path, struct arena scratch)
{
    struct iostream_sdl iosdl = {0};
    struct iostream *ios = iostream_sdl_from_file(&iosdl, datfile_path.data, "r");
    if (!ios) {
        // file not found
        return false;
    }

    struct datfile_header header = datfile_read_header(ios, &scratch);
    if (!header.valid || !string_equals(header.identifier, DATFILE_IDENTIFIER)) {
        iostream_close(ios);
        return false;
    }

    struct {
        struct string name;
        void **dest;
        size_t member_size;
        size_t *count;
        struct datfile_descriptor *descr;
        size_t descr_count;
    } sheet_refs[] = {
        {
            .name = struct_string("ExVersion"),
            .dest = (void**)&sheets->ExVersion.rows,
            .member_size = sizeof(struct ExVersion),
            .count = &sheets->ExVersion.count,
            .descr = ExVersion_descr,
            .descr_count = countof(ExVersion_descr),
        },
        {
            .name = struct_string("ItemUICategory"),
            .dest = (void**)&sheets->ItemUICategory.rows,
            .member_size = sizeof(struct ItemUICategory),
            .count = &sheets->ItemUICategory.count,
            .descr = ItemUICategory_descr,
            .descr_count = countof(ItemUICategory_descr),
        },
        {
            .name = struct_string("ItemSearchCategory"),
            .dest = (void**)&sheets->ItemSearchCategory.rows,
            .member_size = sizeof(struct ItemSearchCategory),
            .count = &sheets->ItemSearchCategory.count,
            .descr = ItemSearchCategory_descr,
            .descr_count = countof(ItemSearchCategory_descr),
        },
        {
            .name = struct_string("Item"),
            .dest = (void**)&sheets->Item.rows,
            .member_size = sizeof(struct Item),
            .count = &sheets->Item.count,
            .descr = Item_descr,
            .descr_count = countof(Item_descr),
        },
        {
            .name = struct_string("ENpc"),
            .dest = (void**)&sheets->ENpc.rows,
            .member_size = sizeof(struct ENpc),
            .count = &sheets->ENpc.count,
            .descr = ENpc_descr,
            .descr_count = countof(ENpc_descr),
        },
        {
            .name = struct_string("Level"),
            .dest = (void**)&sheets->Level.rows,
            .member_size = sizeof(struct Level),
            .count = &sheets->Level.count,
            .descr = Level_descr,
            .descr_count = countof(Level_descr),
        },
        {
            .name = struct_string("PlaceName"),
            .dest = (void**)&sheets->PlaceName.rows,
            .member_size = sizeof(struct PlaceName),
            .count = &sheets->PlaceName.count,
            .descr = PlaceName_descr,
            .descr_count = countof(PlaceName_descr),
        },
        {
            .name = struct_string("Map"),
            .dest = (void**)&sheets->Map.rows,
            .member_size = sizeof(struct Map),
            .count = &sheets->Map.count,
            .descr = Map_descr,
            .descr_count = countof(Map_descr),
        },
        {
            .name = struct_string("TerritoryType"),
            .dest = (void**)&sheets->TerritoryType.rows,
            .member_size = sizeof(struct TerritoryType),
            .count = &sheets->TerritoryType.count,
            .descr = TerritoryType_descr,
            .descr_count = countof(TerritoryType_descr),
        },
        {
            .name = struct_string("Aetheryte"),
            .dest = (void**)&sheets->Aetheryte.rows,
            .member_size = sizeof(struct Aetheryte),
            .count = &sheets->Aetheryte.count,
            .descr = Aetheryte_descr,
            .descr_count = countof(Aetheryte_descr),
        },
        {
            .name = struct_string("SpecialShop"),
            .dest = (void**)&sheets->SpecialShop.rows,
            .member_size = sizeof(struct SpecialShop),
            .count = &sheets->SpecialShop.count,
            .descr = SpecialShop_descr,
            .descr_count = countof(SpecialShop_descr),
        },
        {
            .name = struct_string("FateShop"),
            .dest = (void**)&sheets->FateShop.rows,
            .member_size = sizeof(struct FateShop),
            .count = &sheets->FateShop.count,
            .descr = FateShop_descr,
            .descr_count = countof(FateShop_descr),
        },
        {
            .name = struct_string("CustomTalk"),
            .dest = (void**)&sheets->CustomTalk.rows,
            .member_size = sizeof(struct CustomTalk),
            .count = &sheets->CustomTalk.count,
            .descr = CustomTalk_descr,
            .descr_count = countof(CustomTalk_descr),
        },
    };

    int valid_section_count = 0;
    for (;;) {
        struct datfile_section_header section_head = datfile_read_section_header(ios, &scratch);
        if (!section_head.valid) break;

        for (int i = 0; i < countof(sheet_refs); i++) {
            if (string_equals(section_head.name, sheet_refs[i].name)) {
                *(sheet_refs[i].count) = section_head.member_count;
                ssize_t ret = datfile_read_section_descriptors(ios, section_head, sheet_refs[i].dest, sheet_refs[i].descr, sheet_refs[i].descr_count, &sheets->arena);
                if (ret != -1) {
                    valid_section_count++;
                } else {
                    break;
                }
            }
        }
    }

    bool result = false;
    if (valid_section_count == countof(sheet_refs)) {
        result = true;
    }

    iostream_close(ios);
    return result;
}

