// Boundary: unproven (objmap low confidence; neighbour CVehicleModelInfo at 0x4d1810 is another unit). Named by
// content: the vehicle texture lookup (0x4d1740, 0x4d17d0, 0x4d17f0) and the texture globals; also CUpgradeLinks
// (0x4d16d0, 0x4d1700), the CVehicleStructure dtor (0x4d1620) and 0x4d1690 in the same address run.
#include <string.h>
#include "UpgradeLinks.h"
#include "VehicleModelInfo.h"
#include "rw_api.h"
#include "RwTexture.h"
#include "RpAtomic.h"
#include "FileLoader.h"
#include "VehicleTextures.h"
// 0x4d159c-0x4d1810: trivial functions
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
RwTexture* gVehicleLightsTexture; // 0xbc5dc8
RwTexture* gVehicleLightsOnTexture; // 0xbc5dcc
RwTextureCallBackFind gTextureFindCallback; // 0xbc5ddc the texture find callback before UseVehicleTextures


// 0x4d1690
void ShutdownLightTexture() {
    if (gVehicleLightsTexture) {
        RwTextureDestroy(gVehicleLightsTexture);
        gVehicleLightsTexture = 0;
    }
    if (gVehicleLightsOnTexture) {
        RwTextureDestroy(gVehicleLightsOnTexture);
        gVehicleLightsOnTexture = 0;
        return;
    }
}

// 0x4d16d0
void CUpgradeLinks::Add(short a0, short a1) {
    field_0[field_78] = a0;
    field_3c[field_78] = a1;
    field_78++;
}

// 0x4d1700
short CUpgradeLinks::FindOtherUpgrade(short id) {
    int i = field_78;
    while (i) {
        --i;
        if (field_0[i] == id)
            return field_3c[i];
        if (field_3c[i] == id)
            return field_0[i];
    }
    return -1;
}

// texture-read callback while vehicles load: the common vehicle dictionary first, then the current
// one; "remap*" textures fall back to "#..." and are flagged '#' (+0x10)
// 0x4d1740
RwTexture* FindVehicleTexture_4d1740(const char* name) {
    RwTexture* t = RwTexDictionaryFindNamedTexture((RwTexDictionary *)gVehicleTxd_bc5dc4, name);
    if (t)
        return t;
    t = RwTexDictionaryFindNamedTexture(RwTexDictionaryGetCurrent(), name);
    if (!strncmp(name, "remap", 5)) {
        if (!t) {
            char buf[32];
            strcpy(buf, name);
            buf[0] = '#';
            return RwTexDictionaryFindNamedTexture(RwTexDictionaryGetCurrent(), buf);
        }
        t->name[0] = '#';
    }
    return t;
}

// installs the vehicle texture lookup (the previous one kept in 0xbc5ddc)
// 0x4d17d0
void UseVehicleTextures() {
    gTextureFindCallback = RwTextureGetFindCallBack();
    RwTextureSetFindCallBack(FindVehicleTexture_4d1740);
}

// 0x4d17f0
void StopVehicleTextures() {
    RwTextureSetFindCallBack(gTextureFindCallback);
    gTextureFindCallback = 0;
}


// 0x4d1620
CVehicleStructure::~CVehicleStructure() { // releases the extra atomics and their frames
    for (int i = 0; i < numExtras; ++i) {
        RwFrame* frame = ((RpAtomic*)extras[i])->parent;
        RpAtomicDestroy((RpAtomic *)extras[i]);
        RwFrameDestroy(frame);
    }
    // The upgrade slots' destructor at 0x4d1610 is empty.
}

// Retail leaf entries return incoming ECX without accessing storage. The owning
// types are unestablished; fastcall adapters preserve the observed x86 ABI.
// 0x4d15a0
void* __fastcall Func_4d15a0(void* self) { return self; }
