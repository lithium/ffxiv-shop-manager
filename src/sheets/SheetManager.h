#pragma once

#include "../struct_array.h"
#include "../struct_string.h"
#include "../hashmap.h"
#include "../arena.h"

#include "sheet_shopitem.h"

struct SheetManager {
    bool loaded;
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


    struct array Level;
    struct array PlaceName;
    struct array Map;
    struct array TerritoryType;


    struct array SpecialShop;
    struct array FateShop;
    struct arena arena;
    struct allocator *allocator;
};

void SheetManager_init(struct SheetManager *manager, struct allocator *allocator);
bool SheetManager_loadFromCsv(struct SheetManager *manager, struct string csv_directory_path);
