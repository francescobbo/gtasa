#pragma once
#include "RwGlobals.h"
// Declarations of TxdStore.cpp's functions that other units call.

bool StartLoadTxd(int slot, char* stream);  // 0x765f80
bool FinishLoadTxd(int slot, char* stream); // 0x766480

// Defined in TxdStore.cpp
int FindTxdSlot(const char* name); // 0x765ea0
void PushCurrentTxd(); // 0x765cd0
void SetCurrentTxd(int slot); // 0x766020
void PopCurrentTxd(); // 0x765ce0
void AddTxdRef(int slot); // 0x766060
void ReleaseTxdAndRemoveIfUnused(int slot); // 0x766090
void RemoveTxd(int slot); // 0x7664d0
void RemoveTxdRef(int slot); // 0x7660d0
int GetTxdNumRefs(int slot); // 0x766100
bool LoadTxdFromStream(int slot, void* stream); // 0x766410
int GetTxdParent(int slot); // 0x4086d0 (TxdParentLookup.cpp)

// declared for the units that call them (tools/declhome.py --move)
struct RwTexture;
int AddTxdSlot(const char* name); // 0x7662c0 (below)
void CreateEmptyTxd(int slot);    // 0x765fe0 (below)
RwTexture* FindTextureInTxdChain(const char* name); // 0x765d60
void FreeTextureDictionaryPool();           // 0x766640
void FreeUnreferencedTxdSlots();                   // 0x7666a0
void* Func_765c20(void*, int, int);                                                  // 0x765c20
void* Func_765c40(void*, int, int);                                                  // 0x765c40
bool Func_765c70(); // 0x765c70
void Func_766560();                                                     // 0x766560
int GetClothesTxdSlot(int i);                                       // 0x765d00
bool LoadTxd(int slot, const char* path);                // 0x7666f0
void RemoveTxdSlot(int slot);                                                                                                                                                // 0x766310
extern int gTxdPluginOffset; // 0xd14024: texture dictionary parent pointer plugin

// declared for the units that call them (tools/declhome.py --move)
void* Func_765c50(void* dst, const void* src, RwInt32, RwInt32);                    // 0x765c50
