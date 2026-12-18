#pragma once
// The shopping system: data\shopping.dat (prices per item type, the shops' item lists, the stat modifiers of the
// items) and what a purchase does. Fx/CFx.cpp holds the code (0x4a0900-0x4a2350, one address run with CFx).
// Names from Android CShopping (ms_ fields, Init, LoadStats, LoadPrices, LoadShop, Buy, ...); the data is ours,
// the functions are still free functions (their callers declare them as such).
#include <stdio.h>
#include "ShopLayoutEntry.h"

class CVehicle;

class CShopping {
public:
    static int ms_priceSectionLoaded; // 0xb12010 the item type whose prices are loaded (0 = none)
    static int ms_numPrices;                   // 0xb12014 entries of ms_prices
    static int ms_numPriceModifiers;  // 0xb12018 entries of ms_priceModifiers
    static unsigned int ms_numBuyableItems;             // 0xb11b58 entries of ms_keys / ms_statModifiers / ms_bHasBought
    // layout table, 0x18-byte entries (id first, value at +4); 300 entries: gap to the next global 0xb11b58 = 7200 bytes
    static ShopLayoutEntry ms_prices[300];     // 0xb0ff38
    // 8-byte entries (id, value); 20 entries: gap to the next global 0xb0ff38 = 160 bytes
    static int ms_priceModifiers[20][2];       // 0xb0fe98
    static unsigned int ms_keys[0x230];                 // 0xb0f5d8 560 item keys (hash, weapon type or model id)
    static signed char ms_statModifiers[0x230][4]; // 0xb0ed18 stat, change, stat, change
    static bool ms_bHasBought[0x230];          // 0xb0eae8
    static char ms_shopLoaded[24];             // 0xb12020 the name of the shop whose items are loaded (24: the next global is ms_numItemsInShop)
    static int ms_numItemsInShop;              // 0xb12038 entries written to ms_shopContents
    static unsigned int ms_shopContents[300];           // 0xb11b60 the items of the loaded shop
    static const char* ms_sectionNames[11];    // 0x9151f0 None, CarMods, ... Property
    // file statics of Android's shopping.cpp (gClothesHaveBeenStored, gpCurrentProperty, gStoredVehicleMods,
    // gComponentDamageState; the clothes copy is gSavedClothes, Clothes.h)
    static char ms_clothesHaveBeenStored;      // 0xb0eac1
    static int ms_pCurrentProperty;            // 0xb0eae4 (a CMultiBuilding* in Android)
    static short ms_storedVehicleMods[15];     // 0xb0eac4 15 model slots (-1 = none)
    static signed char ms_componentDamageState[25]; // 0xb0eaa8 25 flags (> 0 = set)
};

// Android CShopping, as free functions
void InitShopping();                                    // 0x4a2350 (Init, with LoadStats inlined)
void LoadShopStats();                                   // 0x4a1630 (LoadStats)
void LoadShopPrices(const char* sectionName);           // 0x4a1850 (LoadPrices)
void LoadShop(char* shopName);                          // 0x4a1b80
void BuyShopItem(int key, int extraInfo);               // 0x4a1fe0 (Buy; the script caller pushes a second argument, 0)
void ShutdownShoppingForRestart();                      // 0x4a15d0
void RemoveLoadedShopPrices();                          // 0x4a0db0 (RemoveLoadedPrices)
int GetShopItemIndex(int key);                          // 0x4a09a0 (GetItemIndex)
int FindShopPrice(int key);                             // 0x4a0ca0 (FindItem)
int GetShopPrice(int key);                              // 0x4a0cd0 (GetPrice)
unsigned char* GetShopNameTag(int key);                 // 0x4a0d20 (GetNameTag)
unsigned int GetShopExtraInfo(int key, int index);      // 0x4a0d60 (GetExtraInfo)
const char* GetPriceSectionName(int section);           // 0x4a0900
int GetPriceSectionFromName(const char* sectionName);   // 0x4a0960
void SetAnimBlockDeletable(int animBlock);              // 0x4a0910 (SetModelIsDeletable of the block's model id)
void RemoveShopPriceModifier(int key);                  // 0x4a0c50 (RemovePriceModifier(key))
void AddShopPriceModifier(int key, unsigned int price); // 0x4a1dc0 (AddPriceModifier(key, price))
void RemoveShopPriceModifierByName(const char* itemName, char* sectionName);                    // 0x4a1e40
void AddShopPriceModifierByName(const char* itemName, char* sectionName, unsigned int price);  // 0x4a25b0
void IncrementShopStat(int statIndex, int change);      // 0x4a1ef0 (IncrementStat)
void IncrementShopStat2(int stat, int change);          // 0x4a0f50 (IncrementStat2)
void UpdateShopStats(int index, char increment);        // 0x4a1f60 (UpdateStats)
int GetChangingStatIndex(const char* statName);         // 0x4a0a70
unsigned int GetStatFromChangingStatIndex(int index);   // 0x4a0a30
bool FindShopSection(FILE* file, const char* sectionName);                              // 0x4a0df0 (FindSection)
char* GetNextShopSection(FILE* file);                                                   // 0x4a0e90 (GetNextSection)
bool FindShopSectionInSection(FILE* file, const char* parentSectionName, const char* sectionName); // 0x4a0f10 (FindSectionInSection)
bool IsValidModForVehicle(int modelId, CVehicle* vehicle); // 0x4a0f90
char HasShopItemBeenBought(int key);                    // 0x4a1570 (HasPlayerBought)
void SetShopItemBought(int key);                        // 0x4a15a0 (SetPlayerHasBought)
void SetCurrentShopProperty(int property);              // 0x4a1180 (SetCurrentProperty)
void StoreShopClothesState();                           // 0x4a1190 (StoreClothesState)
void RestoreShopClothesState();                         // 0x4a11d0 (RestoreClothesState)
void StoreShopVehicleMods();                            // 0x4a1210 (StoreVehicleMods)
void RestoreShopVehicleMods();                          // 0x4a1350 (RestoreVehicleMods)
