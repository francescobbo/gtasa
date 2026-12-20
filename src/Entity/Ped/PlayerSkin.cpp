#include "RwTexture.h"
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
#include "Timer.h"
#include "TxdPool.h"
#include "RpAtomic.h"
#include "rw_api.h"
int gSkinTxdSlot; // 0xcd9f78
void RemoveTxdSlot(int); // 0x766310

// Boundary: unproven: objmap high confidence at the start (0x73e810); the player skin texture dictionary and the skin preview.
void PushCurrentTxd();                                   // 0x765cd0
void SetCurrentTxd(int slot);                            // 0x766020
void PopCurrentTxd();                                    // 0x765ce0

int AddTxdSlot(const char* name); // 0x7662c0 (below)
void CreateEmptyTxd(int slot);    // 0x765fe0 (below)
void AddTxdRef(int slot);         // 0x766060 (below)
extern int gSkinTxdSlot;          // 0xcd9f78

extern int gSkinTxdSlot; // 0xcd9f78
extern char gStatNameBuf[356];                                                                // 0xbfe9b0
RpClump* gSkinClump_cd9f7c; // 0xcd9f7c the player skin preview clump
float gSkinAngle_cd9f80; // 0xcd9f80 degrees
unsigned gSkinTime_cd9f84; // 0xcd9f84
void SetAmbientColour(const float* rgba);                                            // 0x762c00

// An empty "skin" texture dictionary slot, referenced.
// 0x73e810
void CreateSkinTxd() {
    gSkinTxdSlot = AddTxdSlot("skin");
    CreateEmptyTxd(gSkinTxdSlot);
    AddTxdRef(gSkinTxdSlot);
}

// the skin texture from the player dictionary, else skins\<name>.bmp (or the default player.bmp for
// "$$\"\"" / an empty name) read and added to the player dictionary
// 0x73e840
void Func_73e840() { RemoveTxdSlot(gSkinTxdSlot); }

// the skin preview: the clump in front of the camera, turned 2 degrees every 8 ms (wrapping past 360),
// lit grey
// 0x73e870
void Func_73e870() {
    float axis[3] = {0.0f, 1.0f, 0.0f};
    float offset[3];
    float ambient[4];
    RwFrame* frame = gSkinClump_cd9f7c->object.parent;
    offset[0] = 1.35f;
    offset[1] = 0.1f;
    offset[2] = 7.725f;
    ambient[0] = ambient[1] = ambient[2] = 0.65f;
    ambient[3] = 1.0f;
    if (gTime2 - gSkinTime_cd9f84 > 7) {
        gSkinAngle_cd9f80 = gSkinAngle_cd9f80 + 2.0;
        if (gSkinAngle_cd9f80 > 360.0f)
            gSkinAngle_cd9f80 = gSkinAngle_cd9f80 - 360.0;
        gSkinTime_cd9f84 = gTime2;
    }
    RwFrameTransform(frame, &gRwCamera->object.object.parent->modelling, (RwOpCombineType)0);
    RwFrameTranslate(frame, (const RwV3d *)offset, (RwOpCombineType)1);
    RwFrameRotate(frame, (const RwV3d *)axis, gSkinAngle_cd9f80, (RwOpCombineType)1);
    RwFrameUpdateObjects(frame);
    SetAmbientColour(ambient);
    RpClumpRender(gSkinClump_cd9f7c);
}

// 0x73e970
RwTexture* GetPlayerSkinTexture(const char* name) {
    PushCurrentTxd();
    SetCurrentTxd(gSkinTxdSlot);
    RwTexture* t = RwTextureRead(name, 0);
    PopCurrentTxd();
    if (t)
        return t;
    if (strcmp(name, "$$\"\"") && *name)
        sprintf(gStatNameBuf, "skins\\%s.bmp", name);
    else
        sprintf(gStatNameBuf, "models\\generic\\player.bmp", name);
    void* img = RtBMPImageRead(gStatNameBuf);
    t = 0;
    if (img) {
        int w, h, d, f;
        RwImageFindRasterFormat((RwImage *)img, 4, &w, &h, &d, &f);
        RwRaster* r = RwRasterCreate(w, h, d, f);
        RwRasterSetFromImage(r, (RwImage *)img);
        t = RwTextureCreate(r);
        RwTextureSetName(t, name);
        t->filter = 2; // sic: a byte store into the low byte of filterAddressing (+0x50)
        CTxdDef* slot = gTxdPool->flags[gSkinTxdSlot].free ? 0 : &gTxdPool->objects[gSkinTxdSlot];
        RwTexDictionaryAddTexture((RwTexDictionary *)slot->txd, t);
        RwImageDestroy((RwImage *)img);
    }
    return t;
}

// Separate retail leaf entries return incoming ECX without accessing storage.
// The fastcall adapters preserve observed ABI; original class ownership is unestablished.
// 0x73eaa0
void* __fastcall Func_73eaa0(void* self) { return self; }
