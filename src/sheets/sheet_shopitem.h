#pragma once

#include <stdint.h>

#include "../struct_string.h"
#include "../struct_array.h"
#include "../hashmap.h"

struct ExVersion {
    int_fast32_t id;
    struct string name;
};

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
    bool unique;
    bool untradeable;
    bool indisposable;
};

struct ENpc {
    int_fast32_t id;
    struct string name;
    struct string title;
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



struct SpecialShopInventory {
    int_fast32_t itemIds[2];           //Item{Receive}
    uint_fast32_t itemCounts[2];	   //Count{Receive}
    int_fast32_t currencyItemIds[3];   //Item{Cost}
    uint_fast32_t currencyCounts[3];   //Count{Cost}
    int_fast32_t questId;			   //Quest{Item}
    int_fast32_t achievementId;	       //AchievementUnlock
};

struct SpecialShop {
    int_fast32_t id;
    struct string name;
    int_fast32_t unlockQuestId; 	   //Quest{Unlock}
    struct SpecialShopInventory inventory[60];
};

struct FateShop {
    int_fast32_t id;
    int_fast32_t specialShopIds[3];
};

struct CustomTalk {
    int_fast32_t id;
    struct string scriptInstruction[30];
    int_fast32_t scriptArg[30];
};


struct Aetheryte {
    int_fast32_t id;
    int_fast32_t placeNameId;
    int_fast32_t aethernetPlaceNameId;  //AethernetName
    int_fast32_t territoryTypeId;
    bool isAetheryte;
    int_fast32_t aethernetGroup;
    int_fast32_t mapId;
    int_fast16_t aetherstreamX;
    int_fast16_t aetherstreamY;
    int_fast32_t order;
    int_fast32_t levelId[4];
};





struct NpcDetails {
    struct Level *level;
    struct TerritoryType *territoryType;
    struct Map *map;

    struct string mapName;
    struct string readableCoords;
    struct string aetheryteName;
};




struct ShopRowNpc {
    struct ENpc *npc;
    struct string mapName;
    struct string readableCoords;
    struct string aetheryteName;
};
struct ShopRowItem {
    struct SpecialShopInventory *inventory;
    struct SpecialShop *shop;
    struct Item *items[2];
    struct Item *currencyItems[3];
    struct ShopRowNpc *shopNpcs;
    int rank;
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
