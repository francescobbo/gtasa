#include "Placeable.h"
#include "Vector.h"
#include <windows.h>
#include <mmsystem.h>
#include <ddraw.h>
#include <dsound.h>
#include <d3d9.h>
#include "Pool.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
extern int g_cd9f78; // 0xcd9f78
void RemoveTxdSlot(int); // 0x766310

// Unit 0x73e810-0x73eab0 (split from platform/unit_70a21d.cpp; start: high objmap boundary): player skin txd.
void  PushCurrentTxd();                           // 0x765cd0
void  SetCurrentTxd(int slot);                    // 0x766020
void  PopCurrentTxd();                            // 0x765ce0
char* RwTextureRead(const char* name, const char* mask); // 0x828300

int  AddTxdSlot(const char* name); // 0x7662c0 (below)
void CreateEmptyTxd(int slot);     // 0x765fe0 (below)
void AddTxdRef(int slot);          // 0x766060 (below)
extern int gSkinTxdSlot;           // 0xcd9f78

// An empty "skin" texture dictionary slot, referenced.
// 0x73e810
void CreateSkinTxd() {
    gSkinTxdSlot = AddTxdSlot("skin");
    CreateEmptyTxd(gSkinTxdSlot);
    AddTxdRef(gSkinTxdSlot);
}

extern int gPlayerTxdSlot_cd9f78;    // 0xcd9f78
struct CTxdPool_73e {
    char* objects;
    unsigned char* flags;
};
extern CTxdPool_73e* gTxdPool;   // 0xd14018 (0xc-byte slots, dictionary +0)
extern char g_bfe9b0[];          // 0xbfe9b0
void* RtBMPImageRead_73e(const char* name);                              // 0x802770
void  RwImageFindRasterFormat_73e(void* img, int type, int* w, int* h, int* d, int* f); // 0x838b10
void* RwRasterCreate(int w, int h, int d, int f);                    // 0x82fa80
void  RwRasterSetFromImage_73e(void* raster, void* img);                 // 0x838ae0
char* RwTextureCreate(void* raster);                                 // 0x828000
void  RwTextureSetName(void* tex, const char* name);                 // 0x8280e0
void  RwTexDictionaryAddTexture(void* dict, void* tex);              // 0x8281c0
void  RwImageDestroy(void* img);                                     // 0x836f90
// the skin texture from the player dictionary, else skins\<name>.bmp (or the default player.bmp for
// "$$\"\"" / an empty name) read and added to the player dictionary
// 0x73e840
void Func_73e840() { RemoveTxdSlot(g_cd9f78); }

// 0x73e970
char* GetPlayerSkinTexture(const char* name) {
    PushCurrentTxd();
    SetCurrentTxd(gPlayerTxdSlot_cd9f78);
    char* t = RwTextureRead(name, 0);
    PopCurrentTxd();
    if (t)
        return t;
    if (strcmp(name, "$$\"\"") && *name)
        sprintf(g_bfe9b0, "skins\\%s.bmp", name);
    else
        sprintf(g_bfe9b0, "models\\generic\\player.bmp", name);
    void* img = RtBMPImageRead_73e(g_bfe9b0);
    t = 0;
    if (img) {
        int w, h, d, f;
        RwImageFindRasterFormat_73e(img, 4, &w, &h, &d, &f);
        void* r = RwRasterCreate(w, h, d, f);
        RwRasterSetFromImage_73e(r, img);
        t = RwTextureCreate(r);
        RwTextureSetName(t, name);
        t[0x50] = 2;
        char* slot = (gTxdPool->flags[gPlayerTxdSlot_cd9f78] & 0x80) ? 0
                                                                        : gTxdPool->objects + gPlayerTxdSlot_cd9f78 * 0xc;
        RwTexDictionaryAddTexture(*(void**)slot, t);
        RwImageDestroy(img);
    }
    return t;
}
