#pragma once

// declared for the units that call them (tools/declhome.py --move)
extern int gSkinTxdSlot;          // 0xcd9f78
void CreateSkinTxd();                                                   // 0x73e810
void Func_73e840();                                     // 0x73e840
struct RwTexture* GetPlayerSkinTexture(const char* name); // 0x73e970
