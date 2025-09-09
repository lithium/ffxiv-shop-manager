#pragma once

#include "struct_array.h"
#include "struct_string.h"
#include "hashmap.h"
#include "arena.h"

#include "sheets_models.h"

struct sheets {
    bool loaded;
    struct arena arena;
    struct allocator *allocator;

    struct ExVersion *ExVersion;
    struct ItemUICategory *ItemUICategory;
    struct ItemSearchCategory *ItemSearchCategory;
    struct Item *Item;
    struct ENpc *ENpc;
    struct Level *Level;
    struct PlaceName *PlaceName;
    struct Map *Map;
    struct TerritoryType *TerritoryType;
    struct SpecialShop *SpecialShop;
    struct FateShop *FateShop;
    struct Aetheryte *Aetheryte;
    struct CustomTalk *CustomTalk;

    struct hashmap ExVersionIndex;
    struct hashmap ItemUICategoryIndex;
    struct hashmap ItemSearchCategoryIndex;
    struct hashmap ItemIndex;
    struct hashmap ENpcIndex;
    struct hashmap LevelIndex;
    struct hashmap PlaceNameIndex;
    struct hashmap MapIndex;
    struct hashmap TerritoryTypeIndex;
    struct hashmap SpecialShopIndex;
    struct hashmap FateShopIndex;
    struct hashmap AetheryteIndex;
    struct hashmap CustomTalkIndex;

    size_t ExVersion_count;
    size_t ItemUICategory_count;
    size_t ItemSearchCategory_count;
    size_t Item_count;
    size_t ENpc_count;
    size_t Level_count;
    size_t PlaceName_count;
    size_t Map_count;
    size_t TerritoryType_count;
    size_t SpecialShop_count;
    size_t FateShop_count;
    size_t Aetheryte_count;
    size_t CustomTalk_count;
};


void sheets_init(struct sheets *sheets, struct allocator *allocator);
void sheets_cleanup(struct sheets *sheets);
bool sheets_build_from_csvs(struct sheets *sheets, struct string csv_directory_path);

bool sheets_save_datfile(struct sheets *sheets, struct string datfile_path);
bool sheets_load_datfile(struct sheets *sheets, struct string datfile_path, struct arena scratch);
