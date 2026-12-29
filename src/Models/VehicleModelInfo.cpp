#include "NodeNamePlugin.h"
#include "VisibilityPlugins.h"
#include "Common.h"
#include <stdlib.h>
#include <windows.h> // DWORD
#include "AnimManager.h"
#include "DataGlobals.h"
#include <math.h>
#include "Vector.h"
#include "Quaternion.h"
#include "Vehicle.h"
#include "BaseModelInfo.h"
#include "VehicleModelInfo.h"
#include "Pool.h"
#include "RpAtomic.h"
#include "rw_min.h"
#include "RpMaterialList.h"
#include "tRestoreEntry.h"
#include "RpMaterial.h"
#include "RwTexture.h"
#include "RwObjectNameIdAssocation.h"
#include <string.h>
#include <ctype.h>
#include <new>
#include "DataGlobalsC.h"
#include "rw_api.h"
#include "FrameSearch.h"
#include "HandlingMgr.h"
char g_916448 = -2; // 0x916448
char g_916449 = -2; // 0x916449
// 0x4d1810-0x4d3c7e: trivial functions.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
char gDeadCode_bc5dc1; // 0xbc5dc1
RwFrame* gMirrorFrame; // 0xbc5df4 (the mirror frame)
void AddUpgradeAtomicFlags(int, int);             // 0x766940
void ClearAtomicFlags(RpAtomic* atomic, unsigned flags);        // 0x7669a0


RpAtomic* Func_768720(RpAtomic* atomic);                            // 0x768720
RpAtomic* Func_7687e0(RpAtomic* atomic);                            // 0x7687e0
RpAtomic* RenderVehicleLoDetail_766f30(RpAtomic* atomic);                                                   // 0x766f30
RpAtomic* RenderVehicleLoDetailAlpha_767980(RpAtomic* atomic);                                              // 0x767980
RpAtomic* Func_768720(RpAtomic* atomic);                                                      // 0x768720
RpAtomic* Func_7687e0(RpAtomic* atomic);                                                      // 0x7687e0
RpAtomic* RenderVehicleTrainHi_767c00(RpAtomic* atomic);                                                    // 0x767c00
RpAtomic* RenderVehicleTrainHiAlpha_7689f0(RpAtomic* atomic);                                               // 0x7689f0
RpAtomic* RenderVehicleBigHi_767af0(RpAtomic* atomic);                                                      // 0x767af0
RpAtomic* RenderVehicleBigHiAlpha_7688c0(RpAtomic* atomic);                                                 // 0x7688c0
RpAtomic* RenderBoatLo(RpAtomic* atomic);                                                                   // 0x767ce0
RpAtomic* RenderBoatHiAlpha(RpAtomic* atomic);                                                       // 0x768b30
RpAtomic* RenderBoatHi_767d40(RpAtomic* atomic);                                                            // 0x767d40
short gWheelUpgradeCount_bc5bb0[4]; // 0xbc5bb0
short gWheelUpgrades_bc5b38[4][15]; // 0xbc5b38
RwFrame* GetFrameById(void* clump, int id);               // 0x4cf420
int gComponentIds_917760[7] = {5, 7, 2, 4, 0x39a3d70a, 0x3ca3d70a, 0x41de38e4}; // 0x917760 frame ids by component
int Func_4d22d0(unsigned rule, unsigned extras);          // 0x4d22d0
int Func_4d2170(unsigned rules, int numExtras, int* out); // 0x4d2170
int RandomRange(int lo, int hi);                          // 0x407320 random int
tRestoreEntry gMaterialRestores_bc5328[256]; // 0xbc5328 256 entries: gap to next global 0xbc5b28 = 2048 = 256 * 8
RwTexture* gCurrentVehicleTexture; // 0xbc5bb8
extern RwTexture* gVehicleLightsTexture;                                                                       // 0xbc5dc8
extern RwTexture* gVehicleLightsOnTexture;                                                                       // 0xbc5dcc
RwSurfaceProperties gLitMaterialProperties_91644c = {16.0f, 0.0f, 0.0f}; // 0x91644c
unsigned char gVehicleColour1_bc5b30; // 0xbc5b30
unsigned char gVehicleColour2_bc5b31; // 0xbc5b31
unsigned char gVehicleColour3_bc5b32; // 0xbc5b32
unsigned char gVehicleColour4_bc5b33; // 0xbc5b33
unsigned char gEditableMaterialLights_bc5b28[4]; // 0xbc5b28
extern unsigned gCarColours[128];                                                                // 0xbc5bc0 (RGBA, one unsigned per colour)
int FindTxdSlot(const char* name);                       // 0x765ea0
void PushCurrentTxd();                                   // 0x765cd0
void PopCurrentTxd();                                    // 0x765ce0
void SetCurrentTxd(int slot);                            // 0x766020
RwTexture* gWhiteTexture; // 0xbc5b2c the "white" texture
float g_9177a4_4d2 = 0.25f; // 0x9177a4
RpClump* SetVehicleAtomicRender(RpClump* clump);                                   // 0x5f18d0
void Func_7786f0();                                                            // 0x7786f0
void Func_7786d0();                                                            // 0x7786d0
void Func_778700();                                                            // 0x778700
DWORD TimerRead();                                                             // 0x57a890 (Timer.cpp)
unsigned TimerFreq();                                                          // 0x57a840
void ClearClumpAtomicFlag(void* clump, int flag);                              // 0x7669e0
class CVehicle;
// the vehicle structure pool (0xbc5bbc, 50 x 0x314). The four flag accessors below are dead code in
// the original (no reference in the exe).
ObjectPool<CVehicleStructure>* gVehicleStructPool; // 0xbc5bbc
RwFrame* FindFrameByNameCB(RwFrame* frame, void* data);                                    // 0x4cf350
RwFrame* FindFrameByIdCB(RwFrame* frame, void* data);                                      // 0x4cf3b0
void* GetFirstObject(void* frame);                                                   // 0x761730
void* GetFirstChild(void* frame);                                                    // 0x761770
RpAtomic* VehicleAtomicRenderCB_766a70(RpAtomic* atomic);                                                 // 0x766a70
float gWheelMirrorOffset_9177a8 = 1.15f; // 0x9177a8
CBaseModelInfo* GetModelInfoInRange(const char* name, int minId, int maxId); // 0x4cfa80
int __cdecl isdigit(int); // 0x855493
bool GeneratePlateText(char* s, int len);                                  // 0x7322a0
void* SetupClumpPlates(void* clump, const char* text, unsigned char type); // 0x732e60
unsigned char gChosenExtras[2]; // 0xbc5b34 the two chosen extras
RwFrame* Func_4d31a0(RwFrame* a0, void* a1);                                         // 0x4d31a0
// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; the header is handlingMgr.h: static const GAME_ACCELERATION_CONST).
float gGameAccelerationConst_VehicleModelInfo = 0.0004f; // 0x91777c
// 0x899d00 target: ??__EgGameAccelerationConstX10_VehicleModelInfo@@YAXXZ
float gGameAccelerationConstX10_VehicleModelInfo = gGameAccelerationConst_VehicleModelInfo * 10.0; // 0xbc5df8
// ---- bulk pass (slice 3)

// 0x4d1810
CVehicleModelInfo::CVehicleModelInfo() {
    m_pVehicleStruct = 0;
    m_nNumColorVariations = 0;
    field_4e = 0;
    field_304 = -1;
    for (int i = 0; i < 18; i++)
        m_anUpgrades[i] = -1;
    for (int i = 0; i < 4; i++)
        m_anRemapTxds[i] = -1;
}

// 0x4d18a0
void CVehicleModelInfo::Init() {
    CClumpModelInfo::Init(); // 0x4cee70
    m_fBikeSteerAngle = 999.99f;
    m_nVehicleType = -1;
    m_nWheelModelIndex = -1;
}

// 0x4d18d0
char CVehicleModelInfo::GetModelType() { return 6; }

// 0x4d18e0
int CVehicleModelInfo::GetAnimFileIndex() { return field_304; }

// CVehicleModelInfo::SetAnimFile: the anim block name (+0x304), -1 for "null"
// 0x4d18f0
void CVehicleModelInfo::SetAnimFile(const char* name) {
    if (!_stricmp(name, "null")) {
        field_304 = -1;
        return;
    }
    m_animFileName = new char[strlen(name) + 1];
    strcpy(m_animFileName, name);
}

// 0x4d1950
void CVehicleModelInfo::ConvertAnimFileIndex() {
    if (field_304 != -1) {
        int r0 = CAnimManager::GetAnimationBlockIndex(m_animFileName);
        operator delete[](m_animFileName);
        field_304 = r0;
        return;
    }
}

// 0x4d1980
RwObject* Func_4d1980(RwObject* a0, void* a1) {
    RpAtomicSetFrame((RpAtomic *)a0, (RwFrame *)a1);
    return a0;
}

// "_dam" atomics start hidden (flag 2), "_ok" ones get flag 1
// 0x4d19a0
RpAtomic* SetDamageFlagsCB_4d19a0(RpAtomic* atomic, void*) {
    RwFrame* frame = atomic->parent;
    if (strstr(GetFrameNodeName(frame), "_dam")) {
        atomic->object.flags = 0;
        AddUpgradeAtomicFlags(atomic, 2);
        return atomic;
    }
    if (strstr(GetFrameNodeName(frame), "_ok"))
        AddUpgradeAtomicFlags(atomic, 1);
    return atomic;
}
// any material with alpha < 255
// 0x4d1a40
RpMaterial* HasAlphaMaterialCB(RpMaterial* mat, void* found) {
    if (mat->color.alpha != 0xff) {
        *(bool*)found = true;
        return 0;
    }
    return mat;
}
static bool HasAlpha_4d1(RpGeometry* geometry) {
    bool a = false;
    RpGeometryForAllMaterials(geometry, HasAlphaMaterialCB, &a);
    return a;
}
// car atomics: "_vlo" low detail, else alpha or windscreen ones the alpha pipeline
// 0x4d1a60
RpAtomic* SetCarRenderCB_4d1a60(RpAtomic* atomic, void*) {
    RwFrame* parent = atomic->parent;
    const char* n = GetFrameNodeName(parent);
    if (strstr(n, "_vlo"))
        SetAtomicRenderCB(atomic, RenderVehicleLoDetailAlpha_767980);
    else if (HasAlpha_4d1(atomic->geometry))
        SetAtomicRenderCB(atomic, RenderVehicleHiDetailAlpha);
    else if (!strncmp(n, "windscreen", 10))
        SetAtomicRenderCB(atomic, RenderVehicleHiDetailAlpha);
    else
        SetAtomicRenderCB(atomic, RenderVehicleHiDetail);
    SetDamageFlagsCB_4d19a0(atomic, 0);
    return atomic;
}
// helicopters: rotors, then as cars
// 0x4d1af0
RpAtomic* SetHeliRenderCB_4d1af0(RpAtomic* atomic, void*) {
    RwFrame* parent = atomic->parent;
    const char* n = GetFrameNodeName(parent);
    if (!strcmp(n, "moving_rotor"))
        SetAtomicRenderCB(atomic, Func_768720);
    else if (!strcmp(n, "moving_rotor2"))
        SetAtomicRenderCB(atomic, Func_7687e0);
    else if (strstr(n, "_vlo"))
        SetAtomicRenderCB(atomic, RenderVehicleLoDetailAlpha_767980);
    else if (HasAlpha_4d1(atomic->geometry))
        SetAtomicRenderCB(atomic, RenderVehicleHiDetailAlpha);
    else if (!strncmp(n, "windscreen", 10))
        SetAtomicRenderCB(atomic, RenderVehicleHiDetailAlpha);
    else
        SetAtomicRenderCB(atomic, RenderVehicleHiDetail);
    SetDamageFlagsCB_4d19a0(atomic, 0);
    return atomic;
}
// trains
// 0x4d1c00
RpAtomic* SetTrainRenderCB_4d1c00(RpAtomic* atomic, void*) {
    RpAtomicCallBackRender cb;
    if (strstr(GetFrameNodeName(atomic->parent), "_vlo"))
        cb = RenderVehicleLoDetail_766f30;
    else
        cb = HasAlpha_4d1(atomic->geometry) ? RenderVehicleTrainHiAlpha_7689f0 : RenderVehicleTrainHi_767c00;
    SetAtomicRenderCB(atomic, cb);
    SetDamageFlagsCB_4d19a0(atomic, 0);
    return atomic;
}
// boats ("boat_hi" never alpha)
// 0x4d1c70
RpAtomic* SetBoatRenderCB_4d1c70(RpAtomic* atomic, void*) {
    const char* n = GetFrameNodeName(atomic->parent);
    bool alpha = HasAlpha_4d1(atomic->geometry);
    RpAtomicCallBackRender cb = RenderBoatHi_767d40;
    if (strcmp(n, "boat_hi")) {
        if (strstr(n, "_vlo"))
            cb = RenderBoatLo;
        else if (alpha)
            cb = RenderBoatHiAlpha;
    }
    SetAtomicRenderCB(atomic, cb);
    SetDamageFlagsCB_4d19a0(atomic, 0);
    return atomic;
}
// big vehicles (planes etc.)
// 0x4d1da0
RpAtomic* SetBigRenderCB_4d1da0(RpAtomic* atomic, void*) {
    RpAtomicCallBackRender cb;
    if (strstr(GetFrameNodeName(atomic->parent), "_vlo"))
        cb = RenderVehicleLoDetail_766f30;
    else
        cb = HasAlpha_4d1(atomic->geometry) ? RenderVehicleBigHiAlpha_7688c0 : RenderVehicleBigHi_767af0;
    SetAtomicRenderCB(atomic, cb);
    SetDamageFlagsCB_4d19a0(atomic, 0);
    return atomic;
}

// 0x4d1d20
RpAtomic* Func_4d1d20(RpAtomic* p0) {
    const char* r0 = GetFrameNodeName(p0->parent);
    if (!strncmp(r0, "toprotor", 8)) {
        SetAtomicRenderCB(p0, Func_768720);
        return p0;
    }
    if (!strncmp(r0, "rearrotor", 9)) {
        SetAtomicRenderCB(p0, Func_7687e0);
    } else {
        SetAtomicRenderCB(p0, 0);
    }
    return p0;
}

// 0x4d1e10
RpClump* CVehicleModelInfo::Func_4d1e10() {
    if (m_nVehicleType == 6) {
        return RpClumpForAllAtomics((RpClump *)m_pRwObject, SetBigRenderCB_4d1da0, 0);
    }
    if (m_nVehicleType != 8 && m_nVehicleType != 4) {
        if (m_nVehicleType == 5) {
            return RpClumpForAllAtomics((RpClump *)m_pRwObject, SetBoatRenderCB_4d1c70, (void *)m_pRwObject);
        }
        if (m_nVehicleType == 3) {
            return RpClumpForAllAtomics((RpClump *)m_pRwObject, SetHeliRenderCB_4d1af0, (void *)m_pRwObject);
        }
        return RpClumpForAllAtomics((RpClump *)m_pRwObject, SetCarRenderCB_4d1a60, (void *)m_pRwObject);
    } else {
        return RpClumpForAllAtomics((RpClump *)m_pRwObject, SetTrainRenderCB_4d1c00, 0);
    }
}

// 0x4d1e90
RwObject* SetAtomicFlagCB(RwObject* a0, void* a1) {
    uintptr_t flags = (uintptr_t)a1; // the flag word, passed as the data pointer
    AddUpgradeAtomicFlags((RpAtomic*)a0, flags);
    return a0;
}

// 0x4d1eb0
RwObject* ClearAtomicFlagCB(RwObject* a0, void* a1) {
    uintptr_t flags = (uintptr_t)a1; // the flag word, passed as the data pointer
    ClearAtomicFlags((RpAtomic*)a0, flags);
    return a0;
}

// 0x4d1ed0
RwObject* Func_4d1ed0(RwObject* a0, void* p1) { // p1: the damage atomics, [0] the one with flag 1, [1] the one with flag 2 (as the caller's pair[2])
    RpAtomic** pair = (RpAtomic**)p1;
    if ((GetAtomicFlags((RpAtomic*)a0) & 1)) {
        pair[0] = (RpAtomic*)a0;
    } else {
        if ((GetAtomicFlags((RpAtomic*)a0) & 2)) {
            pair[1] = (RpAtomic*)a0;
        }
    }
    return a0;
}

// atomic flags of a vehicle component from its frame-table flags (and the handling model flags)
// 0x4d1f10
void CVehicleModelInfo::SetComponentFlags_4d1f10(void* frame, unsigned f) {
    tHandlingData* handling = &gHandlingMgr.m_aVehicleHandling[(unsigned char)m_nHandlingId];
    if (f & 0x1000)
        RwFrameForAllObjects((RwFrame *)frame, SetAtomicFlagCB, (void *)(intptr_t)0x80);
    if (f & 0x400000)
        RwFrameForAllObjects((RwFrame *)frame, SetAtomicFlagCB, (void *)(intptr_t)0x400);
    if (f & 0x40000)
        RwFrameForAllObjects((RwFrame *)frame, SetAtomicFlagCB, (void *)(intptr_t)0x2000);
    if ((signed char)f < 0)
        RwFrameForAllObjects((RwFrame *)frame, SetAtomicFlagCB, (void *)(intptr_t)0x10);
    else if ((f & 0x100) && ((handling->m_nModelFlags & 1) || !(f & 0x60)))
        RwFrameForAllObjects((RwFrame *)frame, SetAtomicFlagCB, (void *)(intptr_t)0x20);
    else if (f & 0x20)
        RwFrameForAllObjects((RwFrame *)frame, SetAtomicFlagCB, (void *)(intptr_t)4);
    else if (f & 0x40)
        RwFrameForAllObjects((RwFrame *)frame, SetAtomicFlagCB, (void *)(intptr_t)8);
    if ((f & 0x8000) && ((handling->m_nModelFlags & 0x80000000) || (f & 0x6000)))
        RwFrameForAllObjects((RwFrame *)frame, SetAtomicFlagCB, (void *)(intptr_t)0x8000);
    if (f & 0x2000)
        RwFrameForAllObjects((RwFrame *)frame, SetAtomicFlagCB, (void *)(intptr_t)0x100);
    else if (f & 0x4000)
        RwFrameForAllObjects((RwFrame *)frame, SetAtomicFlagCB, (void *)(intptr_t)0x200);
    if (f & 0x400)
        RwFrameForAllObjects((RwFrame *)frame, SetAtomicFlagCB, (void *)(intptr_t)0x40);
}

// the position of component i's frame: its modelling translation, or (vehicle class 4 unless
// local) the full transform up the frame hierarchy
// 0x4d2040
void CVehicleModelInfo::GetWheelPosn(int i, CVector* out, bool local) {
    RwFrame* frame = GetFrameById(m_pRwObject, gComponentIds_917760[i]);
    if (m_nVehicleType == 4 && !local) {
        RwMatrix* m = RwMatrixCreate();
        memcpy(m, &frame->modelling, 0x40);
        for (RwFrame* p = (RwFrame*)frame->object[1]; p; p = (RwFrame*)p->object[1])
            RwMatrixTransform(m, &p->modelling, (RwOpCombineType)2);
        CVector position = m->pos;
        *out = position;
        RwMatrixDestroy(m);
        return;
    }
    out->x = frame->modelling.pos.x;
    out->y = frame->modelling.pos.y;
    out->z = frame->modelling.pos.z;
}

// 0x4d22a0
int CountVehicleExtraSlots_4d22a0(int extras) {
    int count = 0;
    while (extras) {
        if ((extras & 0xf) != 0xf)
            ++count;
        extras >>= 4;
    }
    return count;
}

// 0x4d22d0
int Func_4d22d0(unsigned rule, unsigned extras) {
    int extraBits = (int)extras;
    switch (rule) {
        case 1:
        case 2: {
            int index = RandomRange(0, CountVehicleExtraSlots_4d22a0(extras));
            // sic: the inclusive slot count can produce an x86 shift count of 32.
            return (extraBits >> (index * 4)) & 0xf;
        }
        case 3: {
            int index = RandomRange(-1, CountVehicleExtraSlots_4d22a0(extras));
            if (index != -1)
                // sic: the inclusive slot count can produce an x86 shift count of 32.
                return (extraBits >> (index * 4)) & 0xf;
            return -1;
        }
        case 4:
            return RandomRange(0, 5);
        default:
            return -1;
    }
}

// the rule fields of +0x54 (extras chooser): rule 2 needs weather 8 or 16
static bool RuleApplies_4d2(unsigned rule) {
    return rule != 0 && (rule != 2 || gOldWeather == 0x10 || gNewWeather == 0x10 || gOldWeather == 8 || gNewWeather == 8);
}
// the extras (of numExtras, max 6) both rules of the +0x54 word leave allowed, into out; rule 4 (low
// half) allows none
// 0x4d2170
int Func_4d2170(unsigned rules, int numExtras, int* out) {
    int n = 0;
    int ok[6] = {0, 1, 2, 3, 4, 5};
    unsigned r = rules >> 12 & 0xf;
    if (RuleApplies_4d2(r)) {
        if (r == 4)
            return 0;
        if ((rules & 0xf) != 0xf)
            ok[rules & 0xf] = 0xf;
        if ((rules >> 4 & 0xf) != 0xf)
            ok[rules >> 4 & 0xf] = 0xf;
        if ((rules >> 8 & 0xf) != 0xf)
            ok[rules >> 8 & 0xf] = 0xf;
    }
    if (RuleApplies_4d2(rules >> 28)) {
        if ((rules >> 16 & 0xf) != 0xf)
            ok[rules >> 16 & 0xf] = 0xf;
        if ((rules >> 20 & 0xf) != 0xf)
            ok[rules >> 20 & 0xf] = 0xf;
        if ((rules >> 24 & 0xf) != 0xf)
            ok[rules >> 24 & 0xf] = 0xf;
    }
    for (int i = 0; i < numExtras; i++)
        if (ok[i] != 0xf)
            *out++ = i, n++;
    return n;
}

// the first extra for a new instance (forced by 0x916448 once, else by the rules in +0x54)
// 0x4d2360
int CVehicleModelInfo::ChooseComponent() {
    int r = -1;
    if (g_916448 != -2) {
        r = g_916448;
        g_916448 = -2;
        return r;
    }
    unsigned rules = field_54;
    if (RuleApplies_4d2(rules >> 12 & 0xf))
        return Func_4d22d0(rules >> 12 & 0xf, rules & 0xfff);
    float f = (float)((rand() & 0xffff) * 3.0517578125e-05);
    if ((int)(f * 3.0) < 2) {
        int list[6];
        int n = Func_4d2170(rules, this->m_pVehicleStruct->numExtras, list);
        if (n)
            r = list[RandomRange(0, n)];
    }
    return r;
}

// the second extra (forced by 0x916449 once, else by the second rule, else the first rule's set)
// 0x4d2440
int CVehicleModelInfo::ChooseSecondComponent() {
    int r = -1;
    if (g_916449 != -2) {
        r = g_916449;
        g_916449 = -2;
        return r;
    }
    unsigned rules = field_54;
    if (RuleApplies_4d2(rules >> 28))
        return Func_4d22d0(rules >> 28, rules >> 16 & 0xfff);
    if (RuleApplies_4d2(rules >> 12 & 0xf) && RandomRange(0, 3) < 2) {
        int list[6];
        int n = Func_4d2170(rules, this->m_pVehicleStruct->numExtras, list);
        if (n)
            r = list[RandomRange(0, n)];
    }
    return r;
}

// The colour and surface properties are reached through their fields. The restore cursor (at *data) is a raw
// dword pointer: each saved value is two dwords, the address and the old word (tRestoreEntry).
#ifdef GTA_PORT
// A texture pointer is wider than the colour and surface words: bit 0 of its address marks it for 0x4d2780.
#define RESTORE_POINTER_AT(field) ((uintptr_t)(field) | 1)
#else
#define RESTORE_POINTER_AT(field) ((uintptr_t)(field))
#endif
// 0x4d2550
RpMaterial* SetEditableMaterial_4d2550(RpMaterial* material, void* data) {
    RpMaterial* mat = material;
    unsigned rgb = *(unsigned*)&mat->color & 0xffffff;
    uintptr_t** cursor = (uintptr_t**)data;
    if (gCurrentVehicleTexture && mat->texture && mat->texture->name[0] == '#') {
        *(*cursor)++ = RESTORE_POINTER_AT(&mat->texture);
        *(*cursor)++ = (uintptr_t)mat->texture;
        mat->texture = gCurrentVehicleTexture;
    }
    if (mat->texture == gVehicleLightsTexture) {
        int light = -1;
        if (rgb == 0x00afff) light = 0;
        else if (rgb == 0xc8ff00) light = 1;
        else if (rgb == 0x00ffb9) light = 2;
        else if (rgb == 0x003cff) light = 3;
        *(*cursor)++ = (uintptr_t)&mat->color;
        *(*cursor)++ = *(unsigned*)&mat->color;
        *(unsigned*)&mat->color |= 0xffffff;
        if (light != -1 && gEditableMaterialLights_bc5b28[light]) {
            *(*cursor)++ = RESTORE_POINTER_AT(&mat->texture);
            *(*cursor)++ = (uintptr_t)mat->texture;
            *(*cursor)++ = (uintptr_t)&mat->surfaceProps;
            *(*cursor)++ = *(unsigned*)&mat->surfaceProps;
            mat->texture = gVehicleLightsOnTexture;
            mat->surfaceProps = gLitMaterialProperties_91644c;
        }
    } else {
        unsigned colour;
        if (rgb == 0x00ff3c) colour = gVehicleColour1_bc5b30;
        else if (rgb == 0xaf00ff) colour = gVehicleColour2_bc5b31;
        else if (rgb == 0xffff00) colour = gVehicleColour3_bc5b32;
        else if (rgb == 0xff00ff) colour = gVehicleColour4_bc5b33;
        else return material;
        *(*cursor)++ = (uintptr_t)&mat->color;
        *(*cursor)++ = *(unsigned*)&mat->color;
        unsigned char* palette = (unsigned char*)&gCarColours[colour];
        mat->color.red = palette[0];
        mat->color.green = palette[1];
        mat->color.blue = palette[2];
    }
    return material;
}

// 0x4d26d0
RpMaterial* ClearTranslucentMaterial_4d26d0(RpMaterial* material, void* data) {
    if (material->color.alpha < 255) {
        unsigned rgba;
        // The restore cursor advances separately for the address and the saved value.
        uintptr_t*& cursor = *(uintptr_t**)data;
        *cursor++ = (uintptr_t)&material->color;
        memcpy(&rgba, &material->color, sizeof(rgba));
        *cursor++ = rgba;
        memset(&material->color, 0, sizeof(material->color));
    }
    return material;
}

// 0x4d2700
RpAtomic* SetAtomicEditableMaterials_4d2700(RpAtomic* atomic, void* data) {
    RpAtomic* bytes = atomic;
    if (bytes->object.flags & 4) {
        if (GetAtomicFlags(atomic) & 0x1000)
            RpGeometryForAllMaterials(bytes->geometry, ClearTranslucentMaterial_4d26d0, data);
        RpGeometryForAllMaterials(bytes->geometry, SetEditableMaterial_4d2550, data);
    }
    return atomic;
}

// 0x4d2750
void SetupVehicleClumpMaterials(RwObject* clump) {
    tRestoreEntry* next = gMaterialRestores_bc5328;
    RpClumpForAllAtomics((RpClump *)clump, SetAtomicEditableMaterials_4d2700, &next);
    next->m_pAddress = 0;
}

// 0x4d2780
void RestoreVehicleMaterials(RwObject*) {
#ifdef GTA_PORT
    for (tRestoreEntry* restore = gMaterialRestores_bc5328; restore->m_pAddress; ++restore) {
        uintptr_t address = (uintptr_t)restore->m_pAddress;
        if (address & 1) *(void**)(address - 1) = restore->m_pValue;
        else *(unsigned*)address = restore->m_nValue;
    }
#else
    for (tRestoreEntry* restore = gMaterialRestores_bc5328; restore->m_pAddress; ++restore)
        *(unsigned*)restore->m_pAddress = restore->m_nValue;
#endif
}

// 0x4d27b0
void CVehicleModelInfo::SetColours(unsigned char a, unsigned char b, unsigned char c, unsigned char d) {
    gVehicleColour1_bc5b30 = a;
    gVehicleColour2_bc5b31 = b;
    gVehicleColour3_bc5b32 = c;
    gVehicleColour4_bc5b33 = d;
    m_nPrimaryColor = a;
    m_nSecondaryColor = b;
    m_nTertiaryColor = c;
    m_nQuaternaryColor = d;
}

// the next of the model's colour sets (count +0x2d0, last +0x2d1, colours +0x2b0/+0x2b8/+0x2c0/
// +0x2c8), stepping by inc; skips the player's vehicle colours when there is a choice
// 0x4d2800
void CVehicleModelInfo::ChooseVehicleColour(char* c1, char* c2, char* c3, char* c4, int inc) {
    if (!m_nNumColorVariations || gCheatActive[33]) {
        *c1 = 0;
        *c2 = 0;
        *c3 = 0;
        *c4 = 0;
        return;
    }
    if (gCheatActive[32]) {
        *c1 = '~';
        *c2 = '~';
        *c3 = '~';
        *c4 = '~';
        return;
    }
    m_nLastColorVariation = (unsigned char)((m_nLastColorVariation + inc) % (int)m_nNumColorVariations);
    *c1 = m_anPrimaryColours[m_nLastColorVariation];
    *c2 = m_anSecondaryColours[m_nLastColorVariation];
    *c3 = m_anTertiaryColours[m_nLastColorVariation];
    *c4 = m_anQuaternaryColours[m_nLastColorVariation];
    if (m_nNumColorVariations > 1) {
        CVehicle* v = FindPlayerVehicle(-1, false);
        if (v && gModelInfos[v->m_modelIndex] == (CBaseModelInfo*)this &&(char)v->m_nPrimaryColor == *c1 && (char)v->m_nSecondaryColor == *c2 && (char)v->m_nTertiaryColor == *c3 && (char)v->m_nQuaternaryColor == *c4) {
            m_nLastColorVariation = (unsigned char)((m_nLastColorVariation + inc) % (int)m_nNumColorVariations);
            *c1 = m_anPrimaryColours[m_nLastColorVariation];
            *c2 = m_anSecondaryColours[m_nLastColorVariation];
            *c3 = m_anTertiaryColours[m_nLastColorVariation];
            *c4 = m_anQuaternaryColours[m_nLastColorVariation];
        }
    }
}

// one of four remap txd slots (+0x2fa) of a vehicle model
// 0x4d29b0
void CVehicleModelInfo::AddRemap(short txd) {
    int i = 0;
    while (m_anRemapTxds[i] != -1 && i < 4)
        i++;
    m_anRemapTxds[i] = txd;
}

// adds a wheel model to an upgrade class
// 0x4d29e0
void AddWheelUpgrade_4d29e0(int cls, short model) {
    short n = gWheelUpgradeCount_bc5bb0[cls];
    gWheelUpgrades_bc5b38[cls][n] = model;
    gWheelUpgradeCount_bc5bb0[cls] = n + 1;
}

// 0x4d2a20
int Func_4d2a20(int a0) { return gWheelUpgradeCount_bc5bb0[a0]; }

// 0x4d2a30
int Func_4d2a30(int a0, int a1) { return gWheelUpgrades_bc5b38[a0][a1]; }

// (empty; called just before ShutdownEnvironmentMaps in CGame::Shutdown)
// 0x4d2a50
void DeleteVehicleColourTextures() {}

// the "white" texture from the particle txd (vehicle rendering)
// 0x4d2a60
void LoadVehicleExtras() {
    int slot = FindTxdSlot("particle");
    PushCurrentTxd();
    SetCurrentTxd(slot);
    if (!gWhiteTexture) {
        gWhiteTexture = RwTextureRead("white", 0);
        gWhiteTexture->name[0] = 0x40;
        gWhiteTexture->filterAddressing = (gWhiteTexture->filterAddressing & ~0xffu) | 2; // the filter byte
    }
    PopCurrentTxd();
}

// 0x4d2ab0
void ShutdownEnvironmentMaps() {
    gDeadCode_bc5dc1 = 0;
    RwTextureDestroy(gWhiteTexture);
    gWhiteTexture = 0;
    if (gMirrorFrame) {
        RwFrameDestroy(gMirrorFrame);
    }
    gMirrorFrame = 0;
}

// 0x4d2af0
RpMaterial* Func_4d2af0(RpMaterial* a0, int* p1) {
    if (RpMatFXMaterialGetEffects(a0)) {
        *p1 = RpMatFXMaterialGetEffects(a0);
        return 0;
    }
    return a0;
}

// material callback (data 0xffff: 0x8464b0(mat, 0)); env-mapped materials (0x846970 == 2) get the
// mirror frame 0xbc5df4, the "white" texture when untextured, and the coefficient 0x9177a4
// 0x4d2b20
RpMaterial* Func_4d2b20(RpMaterial* mat, void* data) {
    if ((uintptr_t)data == 0xffff) {
        RpMatFXMaterialSetEffects(mat, 0);
        return mat;
    }
    if (RpMatFXMaterialGetEffects(mat) == 2) {
        RpMatFXMaterialSetEnvMapFrame(mat, gMirrorFrame);
        if (!mat->texture)
            RpMaterialSetTexture(mat, gWhiteTexture);
        RpMatFXMaterialSetEnvMapCoefficient(mat, g_9177a4_4d2);
    }
    return mat;
}

// 0x4d2b90
RpMaterial* Func_4d2b90(RpMaterial* mat, void* data) {
    uintptr_t brightness = (uintptr_t)data; // the brightness word, passed as the data pointer
    if (RpMatFXMaterialGetEffects(mat) == 2)
        RpMatFXMaterialSetEnvMapCoefficient(mat, (float)((float)brightness / 1000.0));
    return mat;
}

// 0x4d2be0
RpAtomic* VehicleAtomicNoOp(RpAtomic* a0, int) { return a0; }

// vehicle pipeline atomics; the shared wheel-mirror frame (60 degrees about x) is made once
// 0x4d2bf0
void CVehicleModelInfo::SetupPipelinesAndMirror() {
    SetVehicleAtomicRender((RpClump*)m_pRwObject);
    if (gMirrorFrame)
        return;
    float axis[3] = {1.0f, 0.0f, 0.0f};
    gMirrorFrame = RwFrameCreate();
    RwMatrixRotate(&gMirrorFrame->modelling, (const RwV3d *)axis, 60.0f, (RwOpCombineType)0);
    RwFrameUpdateObjects(gMirrorFrame);
    RwFrameGetLTM(gMirrorFrame);
}

// the 8-char name at +0x28 (0 when empty)
// 0x4d2c60
char* CVehicleModelInfo::GetCustomCarPlateText() {
    char* n = m_szPlateText;
    return (unsigned char)*n ? n : 0;
}

// 0x4d2c70
void CVehicleModelInfo::SetCustomCarPlateText(const char* name) {
    if (name)
        strncpy(m_szPlateText, name, 8);
    else
        m_szPlateText[0] = 0;
}

// the number of wheels-ish class count of model id (vehicle class +0x3c, handling +0x4a)
// 0x4d2ca0
int GetMaxPassengersForModel(int id) {
    CVehicleModelInfo* mi = (CVehicleModelInfo*)gModelInfos[id];
    int cls = mi->m_nVehicleType;
    unsigned flags = gHandlingMgr.m_aVehicleHandling[(unsigned char)mi->m_nHandlingId].m_nModelFlags;
    if (cls == 5 || cls == 0xb)
        return 0;
    int n;
    if (id == -1)
        n = 3;
    else if (id == 0x197 || id == 0x1fc)
        n = 2;
    else if (id == 0x1a9)
        n = 1;
    else {
        n = (unsigned char)mi->m_nNumDoors;
        if (n == 0) {
            if (cls == 9 || cls == 10 || cls == 2 || (flags & 0x200)) {
                CVector* v = &mi->m_pVehicleStruct->m_avDummyPos[5];
                if (v->x == 0.0f && v->y == 0.0f && v->z == 0.0f)
                    return 0;
                return 1;
            }
            if (id == 0x1b9 || id == 0x234)
                return 0;
            return 1;
        }
    }
    if (flags & 0x200) {
        int r = (n - 2) / 2;
        return r < 0 ? 0 : r;
    }
    if (id != 0x1b5 && id != 0x1af)
        return n - 1;
    return 8;
}

// The original keeps the counting loop of a list search whose result changes
// nothing (the compare and its load are gone, the pointer and counter stay): a search that re-assigns the same
// material reproduces it. Every material is appended. The exact original statement is unknown.
static inline void AddUniqueMaterialToList(RpMaterialList* list, RpMaterial* material) {
    RpMaterial* add = material;
    for (int i = 0; i < list->numMaterials; i++) {
        if (list->materials[i] == material)
            add = material; // sic: no effect
    }
    _rpMaterialListAppendMaterial(list, add);
}

// appends the materials of the atomic's meshes (atomics with flag 0x2000 excluded)
// 0x4d2e50
RpAtomic* CollectMaterialsCB_4d2e50(RpAtomic* atomic, void* data) {
    RpMaterialList* list = (RpMaterialList*)data;
    RpGeometry* geo = atomic->geometry;
    RpMesh* m = geo->mesh->meshes;
    if (GetAtomicFlags(atomic) & 0x2000)
        return atomic;
    for (int i = 0; i < geo->mesh->numMeshes; i++) {
        RpMaterial* material = m->material;
        AddUniqueMaterialToList(list, material);
        m++;
    }
    return atomic;
}

// gathers the materials of the clump and of its extras into a temporary list (the original only
// times it), then clears flag 0x2000 on the clump's atomics
// 0x4d2ed0
void CVehicleModelInfo::SetupMaterials_4d2ed0() {
    void* clump = m_pRwObject;
    Func_7786f0();
    Func_7786d0();
    RpMaterialList list;
    list.space = 0x14;
    list.materials = (RpMaterial**)RwMalloc(0x14 * sizeof(RpMaterial*), 0); // list.space entries
    list.numMaterials = 0;
    TimerRead();
    RpClumpForAllAtomics((RpClump *)clump, CollectMaterialsCB_4d2e50, &list);
    CVehicleStructure* vs = this->m_pVehicleStruct;
    for (int i = 0; i < vs->numExtras; i++) {
        RpAtomic* a = (RpAtomic*)vs->extras[i];
        RpGeometry* geo = a->geometry;
        RpMeshHeader* mesh = geo->mesh;
        if (!(GetAtomicFlags(a) & 0x2000)) {
            RpMesh* m = mesh->meshes;
            for (int k = 0; k < geo->mesh->numMeshes; k++, m++)
                _rpMaterialListAppendMaterial(&list, m->material);
        }
        vs = this->m_pVehicleStruct;
    }
    TimerRead();
    TimerFreq();
    _rpMaterialListDeinitialize(&list);
    Func_778700();
    ClearClumpAtomicFlag(clump, 0x2000);
}

// 0x4d2fe0
void SetupEditableMaterials(CVehicle* vehicle) {
    CVehicle* bytes = vehicle;
    gEditableMaterialLights_bc5b28[1] = bytes->m_nRenderLightsFlags & 1;
    gEditableMaterialLights_bc5b28[0] = bytes->m_nRenderLightsFlags >> 1 & 1;
    gEditableMaterialLights_bc5b28[3] = bytes->m_nRenderLightsFlags >> 2 & 1;
    gEditableMaterialLights_bc5b28[2] = bytes->m_nRenderLightsFlags >> 3 & 1;
}

// 0x4d1600
CVehicleStructure::Upgrade::Upgrade() {}

// 0x4d1610
CVehicleStructure::Upgrade::~Upgrade() {}

// 0x4d30c0
CVehicleStructure::CVehicleStructure() {
    for (int i = 0; i < 15; i++)
        m_avDummyPos[i].x = m_avDummyPos[i].y = m_avDummyPos[i].z = 0.0f;
    for (int i = 0; i < 18; i++)
        upgrades[i].parent = -1;
    for (int i = 0; i < 6; i++)
        extras[i] = 0;
    numExtras = 0;
    field_310 = 0;
}

// 0x4d3030 target: ?IsFreeAt@?$ObjectPool@UCVehicleStructure@@@@QAE_NH@Z
template bool ObjectPool<CVehicleStructure>::IsFreeAt(int i);

// 0x4d3050 target: ?GetId@?$ObjectPool@UCVehicleStructure@@@@QAEHH@Z
template int ObjectPool<CVehicleStructure>::GetId(int i);

// 0x4d3070 target: ?SetFreeAt@?$ObjectPool@UCVehicleStructure@@@@QAEXH_N@Z
template void ObjectPool<CVehicleStructure>::SetFreeAt(int i, bool v);

// 0x4d30a0 target: ?SetIdAt@?$ObjectPool@UCVehicleStructure@@@@QAEXHE@Z
template void ObjectPool<CVehicleStructure>::SetIdAt(int i, unsigned char id);

#include "VehicleModelInfoFrameIds.inc" // gVehicleFrameIds_917730 and the tables it points to (0x916458-0x917730)
// splits the clump by the frame table: extras taken out, upgrade and dummy positions recorded, doors
// counted, damage atomics paired, wheels cloned onto the wheel frames (mirrored ones for some)
// 0x4d31e0
void CVehicleModelInfo::SetupComponents_4d31e0() {
    unsigned hflags =gHandlingMgr.m_aVehicleHandling[(unsigned char)m_nHandlingId].m_nModelFlags;
    RwObjectNameIdAssocation* t = gVehicleFrameIds_917730[m_nVehicleType];
    CVehicleStructure* vs = this->m_pVehicleStruct;
    RpClump* clump = (RpClump*)m_pRwObject;
    RwFrame* clumpFrame = clump->object.parent;
    m_nNumDoors = 0;
    RpAtomic* wheel = 0;
    void* other = 0;
    for (int i = 0; t[i].m_pName; i++) {
        unsigned f = t[i].m_dwFlags;
        if (f & 0x20208) {
            void* d[2] = {(void*)t[i].m_pName, 0};
            RwFrameForAllChildren(clumpFrame, FindFrameByNameCB, d);
            RwFrame* fr = (RwFrame*)d[1];
            RwFrame* rf = fr;
            if (fr) {
                if (!(f & 8)) {
                    if (!(f & 0x20000)) {
                        void* a = GetFirstObject(fr);
                        RpClumpRemoveAtomic(clump, (RpAtomic *)a);
                        RwFrameRemoveChild(fr);
                        SetComponentFlags_4d1f10(fr, f);
                        vs->extras[vs->numExtras] = a;
                        vs->numExtras++;
                    } else {
                        int idx = t[i].m_dwHierarchyId;
                        int parent = GetFrameHierarchyId((RwFrame*)rf->object[1]);
                        CVehicleStructure::Upgrade* up = &vs->upgrades[idx];
                        up->position.x = rf->modelling.pos.x;
                        up->position.y = rf->modelling.pos.y;
                        up->position.z = rf->modelling.pos.z;
                        up->rotation.Func_5b2b10(&rf->modelling.right.x);
                        vs->upgrades[idx].parent = parent;
                    }
                } else {
                    float* p = &vs->m_avDummyPos[t[i].m_dwHierarchyId].x;
                    p[0] = rf->modelling.pos.x;
                    p[1] = rf->modelling.pos.y;
                    p[2] = rf->modelling.pos.z;
                    for (RwFrame* q = (RwFrame*)fr->object[1]; q && q->object[1]; q = (RwFrame*)q->object[1])
                        RwV3dTransformPoints((RwV3d *)(&vs->m_avDummyPos[t[i].m_dwHierarchyId].x), (const RwV3d *)(&vs->m_avDummyPos[t[i].m_dwHierarchyId].x), 1, &q->modelling);
                    RwFrameDestroy(fr);
                }
            }
        }
        if (t[i].m_dwFlags & 0x110000) {
            FrameSearch d = {t[i].m_dwHierarchyId, 0};
            RwFrameForAllChildren(clumpFrame, FindFrameByIdCB, &d);
            for (void* fr = d.found; fr; fr = GetFirstChild(fr))
                if (GetFirstObject(fr)) {
                    if (t[i].m_dwFlags & 0x10000)
                        wheel = (RpAtomic*)GetFirstObject(fr);
                    else
                        other = GetFirstObject(fr);
                    break;
                }
        }
    }
    for (int i = 0; t[i].m_pName; i++) {
        unsigned f = t[i].m_dwFlags;
        if (f & 0x20208)
            continue;
        FrameSearch d = {t[i].m_dwHierarchyId, 0};
        RwFrameForAllChildren(clumpFrame, FindFrameByIdCB, &d);
        char* fr = (char*)d.found;
        if (!fr)
            continue;
        if (f & 0x10)
            m_nNumDoors++;
        if (f & 2) {
            RpAtomic* pair[2] = {0, 0};
            RwFrameForAllChildren((RwFrame *)fr, Func_4d31a0, fr);
            RwFrameUpdateObjects((RwFrame *)fr);
            RwFrameForAllObjects((RwFrame *)fr, Func_4d1ed0, pair);
            if (pair[0] && pair[1]) {
                pair[1]->renderCallBack = pair[0]->renderCallBack;
                if (!pair[1]->renderCallBack)
                    pair[1]->renderCallBack = AtomicDefaultRenderCallBack;
                vs->field_310 |= 1 << (t[i].m_dwHierarchyId & 0x1f);
            }
        }
        SetComponentFlags_4d1f10(fr, t[i].m_dwFlags);
        f = t[i].m_dwFlags;
        if (!(f & 0x10004)) {
            if ((f & 0x200000) && other) {
                RpAtomic* a = RpAtomicClone((RpAtomic *)other);
                RpAtomicSetFrame(a, (RwFrame *)fr);
                RpClumpAddAtomic(clump, a);
                SetAtomicRenderCB(a, VehicleAtomicRenderCB_766a70);
            }
        } else if (wheel) {
            if (!(f & 0x10000)) {
                RpAtomic* a = RpAtomicClone(wheel);
                RpAtomicSetFrame(a, (RwFrame *)fr);
                RpClumpAddAtomic(clump, a);
                SetAtomicRenderCB(a, VehicleAtomicRenderCB_766a70);
                if (t[i].m_dwHierarchyId != 2 && t[i].m_dwHierarchyId != 5 && (hflags & 0x20000000)) {
                    RpAtomic* b = RpAtomicClone(wheel);
                    RwFrame* nf = RwFrameCreate();
                    RpAtomicSetFrame(b, nf);
                    RwFrameAddChild((RwFrame *)fr, nf);
                    RwMatrix* m = &nf->modelling;
                    m->at.z = 1.0f;
                    m->flags |= 0x20003;
                    m->up.y = 1.0f;
                    m->right.x = 1.0f;
                    m->up.x = 0.0f;
                    m->right.z = 0.0f;
                    m->right.y = 0.0f;
                    m->at.y = 0.0f;
                    m->at.x = 0.0f;
                    m->up.z = 0.0f;
                    m->pos.z = 0.0f;
                    m->pos.y = 0.0f;
                    m->pos.x = (float)(0.0 - gWheelMirrorOffset_9177a8 * 0.25);
                    RpClumpAddAtomic(clump, b);
                    SetAtomicRenderCB(b, VehicleAtomicRenderCB_766a70);
                }
            } else {
                RwFrameForAllChildren((RwFrame *)fr, Func_4d31a0, fr);
                RwFrameUpdateObjects((RwFrame *)fr);
                SetAtomicRenderCB(wheel, VehicleAtomicRenderCB_766a70);
            }
        }
    }
}

// 0x4d3810 target: ?New@?$ObjectPool@UCVehicleStructure@@@@QAEPAUCVehicleStructure@@XZ
template CVehicleStructure* ObjectPool<CVehicleStructure>::New();

// 0x4d31a0
RwFrame* Func_4d31a0(RwFrame* a0, void* a1) {
    RwFrameForAllChildren(a0, Func_4d31a0, a1);
    RwFrameForAllObjects(a0, Func_4d1980, a1);
    RwFrameDestroy(a0);
    return a0;
}

// a vehicle remap txd ("<vehicle><digits>"): registered with the vehicle model of that name
// 0x4d36b0
void AddVehicleRemapTxd_4d36b0(const char* txdName, int slot) {
    int n = (int)strlen(txdName);
    if (!isdigit((unsigned char)txdName[n - 1]))
        return;
    int i = n - 2;
    while (isdigit((unsigned char)txdName[i]))
        i--;
    i++;
    char base[24];
    strncpy(base, txdName, i);
    base[i] = 0;
    CBaseModelInfo* m = GetModelInfoInRange(base, 400, 0x276);
    if (m && m->GetModelType() == 6)
        ((CVehicleModelInfo*)m)->AddRemap((short)slot);
}

// 0x4d3750
RpAtomic* Func_4d3750(RpAtomic* p0, void* a1) {
    RpGeometryForAllMaterials(p0->geometry, Func_4d2b20, a1);
    return p0;
}

// 0x4d3780
RpAtomic* Func_4d3780(RpAtomic* p0, void* a1) {
    RpGeometryForAllMaterials(p0->geometry, Func_4d2b90, a1);
    return p0;
}

// 0x4d3b80
void CVehicleModelInfo::SetEnvMapCoeff(float light) {
    RpClump* clump = (RpClump*)m_pRwObject;
    if (clump) {
        float scaled = (float)(light * 1000.0);
        float rounded = floor(scaled);
        RpClumpForAllAtomics(clump, Func_4d3780, (void *)(intptr_t)((unsigned)rounded));
    }
}

// vehicle SetClump: a vehicle structure, the clump, frame ids by type, pipelines, the component
// hierarchy and materials, a random plate
// 0x4d38f0
void CVehicleModelInfo::SetClump(RpClump* clump) {
    AddRef();
    CVehicleStructure* vs = gVehicleStructPool->New();
    if (vs)
        vs->CVehicleStructure::CVehicleStructure();
    this->m_pVehicleStruct = vs;
    CClumpModelInfo::SetClump(clump);
    Func_4d1e10();
    SetFrameIds(gVehicleFrameIds_917730[m_nVehicleType]);
    SetupPipelinesAndMirror();
    SetupComponents_4d31e0();
    SetupMaterials_4d2ed0();
    memset(&m_nPrimaryColor, 0xff, 4);
    m_pPlateMaterial = 0;
    m_szPlateText[0] = 0;
    m_nPlateType = 0xff;
    char plate[9];
    strcpy(plate, "DEFAULT");
    plate[8] = 0;
    GeneratePlateText(plate, 8);
    void* m = SetupClumpPlates(m_pRwObject, plate, m_nPlateType);
    if (m)
        m_pPlateMaterial = m;
    RemoveRef();
}

// one extra (component e, -1 for none) cloned into the clump under parent; inlined twice into CreateInstance
static __forceinline void AddChosenExtra_4d39f0(RpClump* clump, RwFrame* parent, CVehicleStructure* st, int e) {
    void* src = e != -1 ? st->extras[e] : 0;
    if (src) {
        void* a = RpAtomicClone((RpAtomic *)src);
        void* f = RwFrameCreate();
        RwFrameTransform((RwFrame *)f, &((RpAtomic*)src)->parent->modelling, (RwOpCombineType)0);
        RpAtomicSetFrame((RpAtomic *)a, (RwFrame *)f);
        RpClumpAddAtomic(clump, (RpAtomic *)a);
        RwFrameAddChild(parent, (RwFrame *)f);
    }
}
// a new clump instance with the chosen extras (+0x5c structure +0x2f4 atomics) added under the
// chassis frame (id 1 for cars / bikes, else the root)
// 0x4d39f0
RwObject* CVehicleModelInfo::CreateInstance() {
    RpClump* clump = (RpClump*)CClumpModelInfo::CreateInstance();
    CVehicleStructure* st = m_pVehicleStruct;
    if (!st->numExtras) {
        gChosenExtras[0] = 0xff;
        gChosenExtras[1] = 0xff;
    } else {
        RwFrame* parent = 0;
        int cls = m_nVehicleType;
        if (cls == 9 || cls == 10 || cls < 5)
            parent = GetFrameById(clump, 1);
        if (!parent)
            parent = clump->object.parent;
        // the original runs this body twice in a row (the first component, then the second: two copies,
        // each with its own choose call), so it is written as a force-inlined helper called twice
        int e = ChooseComponent();
        AddChosenExtra_4d39f0(clump, parent, st, e);
        gChosenExtras[0] = (unsigned char)e;
        e = ChooseSecondComponent();
        AddChosenExtra_4d39f0(clump, parent, st, e);
        gChosenExtras[1] = (unsigned char)e;
    }
    RpClumpForAllAtomics(clump, Func_4d3750, 0);
    return (RwObject*)clump;
}

// 0x4d3c30
void CVehicleModelInfo::DeleteRwObject() {
    CVehicleStructure*& structure = m_pVehicleStruct;
    if (structure) {
        delete structure;
        structure = 0;
    }
    CClumpModelInfo::DeleteRwObject();
}

// rw atomic callback: rendered (4) unless the atomic's flags have one of the mask bits
// 0x4d1a10
RpAtomic* SetAtomicRenderByFlags(RpAtomic* atomic, void* data) {
    uintptr_t mask = (uintptr_t)data; // the mask, passed as the callback data
    atomic->object.flags = (GetAtomicFlags(atomic) & mask) ? 0 : 4;
    return atomic;
}

// the modelling position of the clump's frame with this id
// 0x4d20f0
bool CVehicleModelInfo::GetFramePos(CVector* out, int id) {
    RwFrame* f = GetFrameById(m_pRwObject, id);
    if (f) {
        out->x = f->modelling.pos.x;
        out->y = f->modelling.pos.y;
        out->z = f->modelling.pos.z;
        return true;
    }
    return false;
}

// false for 2 unless the old or new weather is 16 or 8
// 0x4d2130
bool IsWeatherAllowedForVariant(int a) {
    if (a - 2 == 0) {
        short o = gOldWeather;
        if (o != 16) {
            short n = gNewWeather;
            if (n != 16 && o != 8 && n != 8)
                return false;
        }
    }
    return true;
}

// 0x4d2530
bool CVehicleModelInfo::IsUpgradeAvailable_4d2530(int i) {
    return m_pVehicleStruct->upgrades[i].parent >= 0;
}

// the number of the shorts at +0x2fa before the first -1 (at most 4)
// 0x4d2990
int CVehicleModelInfo::GetNumRemaps() {
    short* s = m_anRemapTxds;
    int n;
    for (n = 0; *s != -1 && n < 4; n++)
        s++;
    return n;
}

// appends the material to the list (the walk to its end is unused)
// 0x4d2e20
int AppendMaterial_4d2e20(RpMaterialList* list, RpMaterial* material) {
    RpMaterial** end = list->materials;
    for (int i = list->numMaterials; i > 0; i--)
        end++;
    _rpMaterialListAppendMaterial(list, material);
    return 0;
}

// the scalar deleting dtor (vtable slot 0); the dtor (inline, header) only leaves CBaseModelInfo's vtable
// 0x4d3170 target: ??_GCVehicleModelInfo@@UAEPAXI@Z

// a new random plate on the clump (+0x24 its material, +0x31 plate type)
// 0x4d37b0
void CVehicleModelInfo::SetupPlate_4d37b0() {
    m_pPlateMaterial = 0;
    m_szPlateText[0] = 0;
    m_nPlateType = 0xff;
    char plate[9];
    strcpy(plate, "DEFAULT");
    plate[8] = 0;
    GeneratePlateText(plate, 8);
    void* m = SetupClumpPlates(m_pRwObject, plate, m_nPlateType);
    if (m)
        m_pPlateMaterial = m;
}

// 0x4d3870 target: ?Delete@?$ObjectPool@UCVehicleStructure@@@@QAEXPAUCVehicleStructure@@@Z
template void ObjectPool<CVehicleStructure>::Delete(CVehicleStructure* p);

// 0x4d38b0 target: ??3CVehicleStructure@@SAXPAX@Z
void CVehicleStructure::operator delete(void* p) { gVehicleStructPool->Delete((CVehicleStructure*)p); }

// 0x4d3be0 target: ??_GCVehicleStructure@@QAEPAXI@Z
