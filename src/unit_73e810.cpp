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
void  PushCurrentTxd_732();                           // 0x765cd0
void  SetCurrentTxd_732(int slot);                    // 0x766020
void  PopCurrentTxd_732();                            // 0x765ce0
char* RwTextureRead_732(const char* name, const char* mask); // 0x828300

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
extern CTxdPool_73e* gTxdPool_73e;   // 0xd14018 (0xc-byte slots, dictionary +0)
extern char gLineBuf_73e[];          // 0xbfe9b0
void* RtBMPImageRead_73e(const char* name);                              // 0x802770
void  RwImageFindRasterFormat_73e(void* img, int type, int* w, int* h, int* d, int* f); // 0x838b10
void* RwRasterCreate_73e(int w, int h, int d, int f);                    // 0x82fa80
void  RwRasterSetFromImage_73e(void* raster, void* img);                 // 0x838ae0
char* RwTextureCreate_73e(void* raster);                                 // 0x828000
void  RwTextureSetName_73e(void* tex, const char* name);                 // 0x8280e0
void  RwTexDictionaryAddTexture_73e(void* dict, void* tex);              // 0x8281c0
void  RwImageDestroy_73e(void* img);                                     // 0x836f90
// the skin texture from the player dictionary, else skins\<name>.bmp (or the default player.bmp for
// "$$\"\"" / an empty name) read and added to the player dictionary
// 0x73e840
void Func_73e840() { RemoveTxdSlot(g_cd9f78); }

// 0x73e970
char* GetPlayerSkinTexture_73e970(const char* name) {
    PushCurrentTxd_732();
    SetCurrentTxd_732(gPlayerTxdSlot_cd9f78);
    char* t = RwTextureRead_732(name, 0);
    PopCurrentTxd_732();
    if (t)
        return t;
    if (strcmp(name, "$$\"\"") && *name)
        sprintf(gLineBuf_73e, "skins\\%s.bmp", name);
    else
        sprintf(gLineBuf_73e, "models\\generic\\player.bmp", name);
    void* img = RtBMPImageRead_73e(gLineBuf_73e);
    t = 0;
    if (img) {
        int w, h, d, f;
        RwImageFindRasterFormat_73e(img, 4, &w, &h, &d, &f);
        void* r = RwRasterCreate_73e(w, h, d, f);
        RwRasterSetFromImage_73e(r, img);
        t = RwTextureCreate_73e(r);
        RwTextureSetName_73e(t, name);
        t[0x50] = 2;
        char* slot = (gTxdPool_73e->flags[gPlayerTxdSlot_cd9f78] & 0x80) ? 0
                                                                        : gTxdPool_73e->objects + gPlayerTxdSlot_cd9f78 * 0xc;
        RwTexDictionaryAddTexture_73e(*(void**)slot, t);
        RwImageDestroy_73e(img);
    }
    return t;
}
