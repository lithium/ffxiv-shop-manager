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

    struct {
        struct ExVersion *rows;
        size_t count;
        struct hashmap byId;
    } ExVersion;

    struct {
        struct ItemUICategory *rows;
        size_t count;
        struct hashmap byId;
    } ItemUICategory;

    struct {
        struct ItemSearchCategory *rows;
        size_t count;
        struct hashmap byId;
    } ItemSearchCategory;

    struct {
        struct Item *rows;
        size_t count;
        struct hashmap byId;
    } Item;

    struct {
        struct ENpc *rows;
        size_t count;
        struct hashmap byId;

        struct NpcDetails *details;
        struct hashmap detailById;
    } ENpc;

    struct {
        struct Level *rows;
        size_t count;
        struct hashmap byObject;
    } Level;

    struct {
        struct PlaceName *rows;
        size_t count;
        struct hashmap byId;
    } PlaceName;

    struct {
        struct Map *rows;
        size_t count;
        struct hashmap byId;
    } Map;

    struct {
        struct TerritoryType *rows;
        size_t count;
        struct hashmap byId;
    } TerritoryType;

    struct {
        struct Aetheryte *rows;
        size_t count;
        struct hashmap byId;
    } Aetheryte;

    struct {
        struct SpecialShop *rows;
        size_t count;
        struct hashmap byId;

        struct ShopDetails *details;
        struct hashmap detailById;
    } SpecialShop;

    struct {
        struct FateShop *rows;
        size_t count;
        struct hashmap byId;
    } FateShop;

    struct {
        struct CustomTalk *rows;
        size_t count;
        struct hashmap byId;
    } CustomTalk;


};


void sheets_init(struct sheets *sheets, struct allocator *allocator);
void sheets_cleanup(struct sheets *sheets);
bool sheets_build_from_csvs(struct sheets *sheets, struct string csv_directory_path);
void sheets_build_indices(struct sheets *sheets);
void build_details(struct sheets *sheets);

bool sheets_save_datfile(struct sheets *sheets, struct string datfile_path);
bool sheets_load_datfile(struct sheets *sheets, struct string datfile_path, struct arena scratch);
