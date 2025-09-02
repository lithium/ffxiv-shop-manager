#pragma once

#include <stdint.h>

#include "../struct_string.h"
#include "../struct_array.h"
#include "../strhashmap.h"

struct ItemUICategory {
    int_fast32_t id;
    struct string name;
    struct string icon;
    int_fast8_t orderMinor;
    int_fast8_t orderMajor;
};

struct ItemSearchCategory {
    int_fast32_t id;
    struct string name;
    struct string icon;
    int_fast8_t order;
    int_fast8_t category;
};

struct Item {
    int_fast32_t id;
    struct string name;
    struct string namePlural;
    struct string description;
    struct string icon;
    int_fast32_t uiCategoryId;
    int_fast32_t searchCategoryId;
    unsigned priceMid;
    unsigned priceLow;
};

struct ENpc {
    int_fast32_t id;
    struct string name;
    struct string title;
    int_fast32_t mapId;
    int_fast32_t enpcData[32];
};

struct Level {
    int_fast32_t id;
    float x,y,z;
    float yaw;
    float radius;
    int_fast8_t type;
    int_fast32_t object;
    int_fast32_t mapId;
};

struct PlaceName {
    int_fast32_t id;
    struct string name;
};

struct Map {
    int_fast32_t id;
    struct string filename;
    int_fast32_t territoryTypeId;
    int_fast16_t offsetX;
    int_fast16_t offsetY;
    uint_fast16_t sizeFactor;
};

struct TerritoryType {
    int_fast32_t id;
    int_fast32_t placeNameId;
    int_fast32_t placeNameRegionId;
    int_fast32_t placeNameZoneId;
    int_fast32_t exVersionId;
};

struct ExVersion {
    int_fast32_t id;
    struct string name;
};

struct SpecialShop {
    int_fast32_t id;
    struct string name;
    int_fast32_t itemIds[60][2];           //Item{Receive}
    uint_fast32_t itemCounts[60][2];	   //Count{Receive}
    int_fast32_t currencyItemIds[60][3];   //Item{Cost}
    uint_fast32_t currencyCost[60][3];     //Count{Cost}
    int_fast32_t questIds[60];			   //Quest{Item}
    int_fast32_t achievementIds[60];	   //AchievementUnlock
    int_fast32_t unlockQuestId; 		   //Quest{Unlock}
};

struct FateShop {
    int_fast32_t id;
    int_fast32_t specialShopIds[3];
};



struct SheetManager {
    struct array ItemUiCategory;
    struct array ItemSearchCategory;
    struct array Item;
    struct array ENpc;
    struct array Level;
    struct array PlaceName;
    struct array Map;
    struct array TerritoryType;
    struct array ExVersion;
    struct array SpecialShop;
    struct array FateShop;
};

/*

struct DenormNpc {
    int_fast32_t id;
    struct string name;
    struct string title;
    struct string mapName;
    struct string readableCoords;
    struct string aetheryteName;
};

struct DenormSpecialShop {
    int_fast32_t id;
    struct Npc **npcs;
    unsigned npcs_count;
};

struct DenormShopItem {
    struct SpecialShop *specialShop;
    struct Item *item;
    struct Item *currency;
    unsigned cost;
    signed requiredRank;
    // struct Quest *quest;
};

*/
