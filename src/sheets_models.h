#pragma once

#include <stdint.h>

#include "struct_string.h"
#include "struct_array.h"
#include "hashmap.h"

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
    uint_fast32_t priceMid;
    uint_fast32_t priceLow;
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
    int_fast32_t territoryTypeId;
    int_fast32_t eventId;
};

struct PlaceName {
    int_fast32_t id;
    struct string name;
};

struct Map {
    int_fast32_t id;
    struct string filename;
    int_fast32_t territoryTypeId;
    int_fast32_t offsetX;
    int_fast32_t offsetY;
    uint_fast32_t sizeFactor;
};

struct TerritoryType {
    int_fast32_t id;
    int_fast32_t placeNameId;
    int_fast32_t placeNameRegionId;
    int_fast32_t placeNameZoneId;
    int_fast32_t exVersionId;
};

struct Aetheryte {
    int_fast32_t id;
    int_fast32_t placeNameId;
    int_fast32_t aethernetPlaceNameId;  //AethernetName
    int_fast32_t territoryTypeId;
    bool isAetheryte;
    int_fast32_t aethernetGroup;
    int_fast32_t mapId;
    int_fast32_t aetherstreamX;
    int_fast32_t aetherstreamY;
    int_fast32_t order;
    int_fast32_t levelId[4];
};

struct SpecialShopInventory {
    int_fast32_t itemIds[2];           //Item{Receive}
    int_fast32_t itemCounts[2];	   //Count{Receive}
    int_fast32_t currencyItemIds[3];   //Item{Cost}
    int_fast32_t currencyCounts[3];   //Count{Cost}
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

struct CustomTalkScript {
    struct string instruction;
    int_fast32_t arg;
};

struct CustomTalk {
    int_fast32_t id;
    struct CustomTalkScript script[30];
};

struct GilShopItem {
    int_fast32_t id;  // decimal where whole number part matches GilShop.id
    int_fast32_t itemId;
    int_fast32_t questIds[2];
    int_fast32_t achievementId;
};

struct GilShop {
    int_fast32_t id;
    struct string name;
    struct string icon;
    int_fast32_t questId;
};






struct NpcDetails {
    struct ENpc *npc;
    struct Level *level;
    struct TerritoryType *territoryType;
    struct Map *map;

    struct ShopDetails **shopDetails;
    struct CustomTalk **customTalks;

    struct GilShop **gilShops;
    struct Aetheryte *aetheryte;
};

struct ShopDetails {
    struct SpecialShop *specialShop;
    struct NpcDetails **npcDetails;
    size_t inventoryCount;
    struct Item **currencies;
};

struct ItemDetails {
    struct Item *item;
    struct ShopDetails **soldShops;   // item sold there
    struct ShopDetails **tradeShops;  // item accepted as currency
};
