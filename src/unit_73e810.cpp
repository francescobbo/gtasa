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
#include "RwCamera.h"
extern int gSkinTxdSlot; // 0xcd9f78
void RemoveTxdSlot(int); // 0x766310

// Unit 0x73e810-0x73eab0 (split from platform/unit_70a21d.cpp; start: high objmap boundary): player skin txd.
void PushCurrentTxd();                                   // 0x765cd0
void SetCurrentTxd(int slot);                            // 0x766020
void PopCurrentTxd();                                    // 0x765ce0
char* RwTextureRead(const char* name, const char* mask); // 0x828300

int AddTxdSlot(const char* name); // 0x7662c0 (below)
void CreateEmptyTxd(int slot);    // 0x765fe0 (below)
void AddTxdRef(int slot);         // 0x766060 (below)
extern int gSkinTxdSlot;          // 0xcd9f78

// An empty "skin" texture dictionary slot, referenced.
// 0x73e810
void CreateSkinTxd() {
    gSkinTxdSlot = AddTxdSlot("skin");
    CreateEmptyTxd(gSkinTxdSlot);
    AddTxdRef(gSkinTxdSlot);
}

extern int gSkinTxdSlot; // 0xcd9f78
struct CTxdPool_73e {
    char* objects;
    unsigned char* flags;
};
extern CTxdPool_73e* gTxdPool;                                                         // 0xd14018 (0xc-byte slots, dictionary +0)
extern char g_bfe9b0[];                                                                // 0xbfe9b0
void* RtBMPImageRead_73e(const char* name);                                            // 0x802770
void RwImageFindRasterFormat_73e(void* img, int type, int* w, int* h, int* d, int* f); // 0x838b10
void* RwRasterCreate(int w, int h, int d, int f);                                      // 0x82fa80
void* RwRasterSetFromImage_73e(void* raster, void* img);                               // 0x838ae0
char* RwTextureCreate(void* raster);                                                   // 0x828000
void RwTextureSetName(void* tex, const char* name);                                    // 0x8280e0
void RwTexDictionaryAddTexture(void* dict, void* tex);                                 // 0x8281c0
void RwImageDestroy(void* img);                                                        // 0x836f90
// the skin texture from the player dictionary, else skins\<name>.bmp (or the default player.bmp for
// "$$\"\"" / an empty name) read and added to the player dictionary
// 0x73e840
void Func_73e840() { RemoveTxdSlot(gSkinTxdSlot); }

extern char* gSkinClump_cd9f7c;                                                      // 0xcd9f7c the player skin preview clump
extern float gSkinAngle_cd9f80;                                                      // 0xcd9f80 degrees
extern unsigned gSkinTime_cd9f84;                                                    // 0xcd9f84
extern unsigned gTime2_c0fd78;                                                       // 0xc0fd78
extern RwCamera* gRwCamera_73e;                                                      // 0xca3da8 main camera
void* RwFrameTransform(void* frame, void* m, int combine);                           // 0x825780
void* RwFrameTranslate(void* frame, const float* v, int combine);                    // 0x825640
void RwFrameRotate_825820(void* frame, const float* axis, float angle, int combine); // 0x825820
void* RwFrameUpdateObjects(void* f);                                                 // 0x825120
void SetAmbientColour(const float* rgba);                                            // 0x762c00
void* RpClumpRender(void* clump);                                                    // 0x77e310
// the skin preview: the clump in front of the camera, turned 2 degrees every 8 ms (wrapping past 360),
// lit grey
// 0x73e870
void Func_73e870() {
    float axis[3] = {0.0f, 1.0f, 0.0f};
    float offset[3];
    float ambient[4];
    char* frame = *(char**)(gSkinClump_cd9f7c + 4);
    offset[0] = 1.35f;
    offset[1] = 0.1f;
    offset[2] = 7.725f;
    ambient[0] = ambient[1] = ambient[2] = 0.65f;
    ambient[3] = 1.0f;
    if (gTime2_c0fd78 - gSkinTime_cd9f84 > 7) {
        gSkinAngle_cd9f80 = gSkinAngle_cd9f80 + 2.0;
        if (gSkinAngle_cd9f80 > 360.0f)
            gSkinAngle_cd9f80 = gSkinAngle_cd9f80 - 360.0;
        gSkinTime_cd9f84 = gTime2_c0fd78;
    }
    RwFrameTransform(frame, (*(char**)&gRwCamera_73e->object.object.parent) + 0x10, 0);
    RwFrameTranslate(frame, offset, 1);
    RwFrameRotate_825820(frame, axis, gSkinAngle_cd9f80, 1);
    RwFrameUpdateObjects(frame);
    SetAmbientColour(ambient);
    RpClumpRender(gSkinClump_cd9f7c);
}

// 0x73e970
char* GetPlayerSkinTexture(const char* name) {
    PushCurrentTxd();
    SetCurrentTxd(gSkinTxdSlot);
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
        char* slot = (gTxdPool->flags[gSkinTxdSlot] & 0x80) ? 0
                                                            : gTxdPool->objects + gSkinTxdSlot * 0xc;
        RwTexDictionaryAddTexture(*(void**)slot, t);
        RwImageDestroy(img);
    }
    return t;
}
