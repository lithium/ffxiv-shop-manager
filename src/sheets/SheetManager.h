#pragma once

#include "../struct_array.h"
#include "../struct_string.h"
#include "../hashmap.h"
#include "../arena.h"

#include "sheet_shopitem.h"

struct SheetManager {
    bool loaded;
    struct arena arena;
    struct allocator *allocator;

    struct ExVersion *ExVersion;
    struct hashmap ExVersionIndex;

    struct ItemUICategory *ItemUICategory;
    struct hashmap ItemUICategoryIndex;

    struct ItemSearchCategory *ItemSearchCategory;
    struct hashmap ItemSearchCategoryIndex;

    struct Item *Item;
    struct hashmap ItemIndex;

    struct ENpc *ENpc;
    struct hashmap ENpcIndex;

    struct Level *Level;
    struct hashmap LevelIndex;

    struct PlaceName *PlaceName;
    struct hashmap PlaceNameIndex;

    struct Map *Map;
    struct hashmap MapIndex;

    struct TerritoryType *TerritoryType;
    struct hashmap TerritoryTypeIndex;

    struct SpecialShop *SpecialShop;
    struct hashmap SpecialShopIndex;

    struct FateShop *FateShop;
    struct hashmap FateShopIndex;

    struct Aetheryte *Aetheryte;
    struct hashmap AetheryteIndex;

    struct CustomTalk *CustomTalk;
    struct hashmap CustomTalkIndex;
};


void SheetManager_init(struct SheetManager *manager, struct allocator *allocator);
bool SheetManager_loadFromCsv(struct SheetManager *manager, struct string csv_directory_path);

