#include "Entity.h"
#include "PathFind.h"
#include "DraftArg.h"
#include "AudioZones.h"
#include "HandlingMgr.h"
#include "ModelInfoSlot.h"
#include "Fx.h"
#include "StreamedScripts.h"
#include "IdList.h"
#include "ModelInfo.h"
#include "BaseModelInfo.h"
#include "Vector.h"
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "Pool.h"
#include <new>
#include <stdlib.h>
int Func_821700(int, int, int);      // 0x821700
int Func_821ae0(int, int, int, int); // 0x821ae0
int Func_77fc10(int);                // 0x77fc10
void Func_77e360(int, int, int);     // 0x77e360
void Func_77eb00(int);               // 0x77eb00
bool Func_821630(int, int);          // 0x821630

// Unit 0x5cddb0-0x5d4090 (split from unit_5cd0de.cpp; start: low objmap boundary, behaviour agrees): data file
// loading (loading screen file, IDE/IPL sections, car mods / colours, cd directory, LoadLevel).
extern int g_c510cc;                      // 0xc510cc
void RwTexDictionaryAddTexture(int, int); // 0x8281c0
int Func_827f70(int, int, int);           // 0x827f70

FILE* FileOpen(const char* name, const char* mode); // 0x5488a0
int FileRead(FILE* f, void* buf, int size);         // 0x5488f0
int FileClose(FILE* f);                             // 0x548970
char* LoadLine(FILE* f);                            // 0x547000

int AddTxdSlot(const char* name);         // 0x7662c0
bool LoadTxd(int slot, const char* path); // 0x7666f0
void AddTxdRef(int slot);                 // 0x766060
bool ColAccelIsCached();                  // (ColAccel.cpp)

extern char g_bfe9b0[];                                              // 0xbfe9b0
void LoadingScreen_5cd(const char* a, const char* b, const char* c); // 0x54e240
// "Loading <file name>" on the loading screen
// 0x5cddb0
void LoadingScreenFile_5cddb0(const char* path) {
    const char* base = strrchr(path, '\\');
    sprintf(g_bfe9b0, "Loading %s", base ? base + 1 : path);
    LoadingScreen_5cd("Loading the Game", g_bfe9b0, 0);
}

// 0x5cdf50
int Func_5cdf50(int a0, int a1) {
    RwTexDictionaryAddTexture(a1, a0);
    return a0;
}

void Fn_lit_5cdf50(); // 0x5cdf50
// 0x5cdf70
int Func_5cdf70(int a0, int a1) { return Func_827f70(a1, (intptr_t)Fn_lit_5cdf50, a0); }

const char* GetFrameNodeName_763c00(void* frame);                          // 0x763c00
void GetNameAndDamage_547130(const char* node, char* name, bool* damaged); // 0x547130
void* GetModelInfoByName_4cf9a0(const char* name, int* id);                // 0x4cf9a0
void SetAtomicRenderCB_766fb0(void* atomic, int cb);                       // 0x766fb0
void RpClumpRemoveAtomic_77ecb0(void* clump, void* atomic);                // 0x77ecb0
void* RwFrameCreate_824c20();                                              // 0x824c20
void RpAtomicSetFrame_780710(void* atomic, void* frame);                   // 0x780710
void SetAtomicModelId_7668b0(void* atomic, int id);                        // 0x7668b0

struct CDamageAtomic_5cd {
    void SetDamagedAtomic(void* atomic); // 0x4ce870
};

// clump atomic callback (RpClumpForAllAtomics): sets the atomic's model info, frame and id
// 0x5cdf90
void* Func_5cdf90(void* atomic, void* clump) {
    char name[24];
    int id;
    bool damaged;
    GetNameAndDamage_547130(GetFrameNodeName_763c00(*(void**)((char*)atomic + 4)), name, &damaged);
    void* mi = GetModelInfoByName_4cf9a0(name, &id);
    if (mi) {
        void* obj = ((void*(__thiscall*)(void*))(*(void***)mi)[1])(mi);
        SetAtomicRenderCB_766fb0(atomic, 0);
        if (damaged) {
            void* dmg = ((void*(__thiscall*)(void*))(*(void***)obj)[2])(obj);
            ((CDamageAtomic_5cd*)dmg)->SetDamagedAtomic(atomic);
        } else {
            ((void(__thiscall*)(void*, void*))(*(void***)obj)[15])(obj, atomic);
        }
        RpClumpRemoveAtomic_77ecb0(clump, atomic);
        RpAtomicSetFrame_780710(atomic, RwFrameCreate_824c20());
        SetAtomicModelId_7668b0(atomic, id);
    }
    return atomic;
}
void* RwTexDictionaryGetCurrent();                                          // 0x8282d0 (RenderWare)
void* RwTexDictionaryCreate();                                              // 0x827e40 (RenderWare)
void RwTexDictionarySetCurrent(void* txd);                                  // 0x8282b0 (RenderWare)
void* RwStreamOpen(int type, int access, const void* data);                 // 0x821700 (RenderWare)
int RwStreamFindChunk_821ae0(void* s, int type, void* size, void* version); // 0x821ae0 (RenderWare)
int RwStreamClose(void* s, void* data);                                     // 0x821630 (RenderWare)
void RwTexDictionaryForAllTextures_827f70(void* txd, void* cb, void* data); // 0x827f70 (RenderWare)
void RwTexDictionaryDestroy(void* txd);                                     // 0x827ee0 (RenderWare)
void* ReadTxdFromStream(void* stream);                                      // 0x765230
void LoadingScreen_54e240(const char* a, const char* b, const char* c);     // 0x54e240
void AddImageToList(const char* name, bool notPlayer);                      // 0x4077f0
void LoadingScreenFile_5cddb0(const char* name);                            // 0x5cddb0
void LoadCollisionFile_5cf4d0(const char* name, int slot);                  // 0x5cf4d0
void LoadAtomicFile_5ce030(const char* name);                               // 0x5ce030
void LoadClumpFile_5ce090(const char* name);                                // 0x5ce090
void LoadObjectTypes_5d3070(const char* name);                              // 0x5d3070
void Func_5cfec0();                                                         // 0x5cfec0
void LoadObjectData_5cfa50(const char* name, int a);                        // 0x5cfa50
void Func_5d3b60();                                                         // 0x5d3b60: vehicle info
void Func_5d3740();                                                         // 0x5d3740: streaming init
void LoadingScreenStep();                                                   // 0x59d660
void Func_41c160();                                                         // 0x41c160: collision
void LoadScene_5d3370(const char* name);                                    // 0x5d3370: IPL
void LoadMissingIplBounds();                                                // 0x405870
void SetupColBounds();                                                      // 0x41bc70
void InitTrains();                                                          // 0x7077a0
void RemoveUnusedCollision();                                               // 0x41bbb0
extern char g_bfe9b0[];                                                     // 0xbfe9b0
struct CModelVirt_5d3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void ConvertAnimFileIndex();
}; // slot 13 (+0x34) of the model info vtable
extern CModelVirt_5d3* gModelInfos_5d3[20000];                         // 0xb12818
int LoadObject_5ce340(const char* l);                                  // 0x5ce340: objs
int LoadTimeObject_5ce4a0(const char* l);                              // 0x5ce4a0: tobj
int LoadWeaponObject_5ce640(const char* l);                            // 0x5ce640: weap
int LoadClumpObject_5ce6c0(const char* l);                             // 0x5ce6c0: hier
int LoadAnimatedClump_5ce740(const char* l);                           // 0x5ce740: anim
int LoadVehicleObject_5d1570(const char* l);                           // 0x5d1570: cars
int LoadPedObject_5d1e20(const char* l);                               // 0x5d1e20: peds
int LoadPathHeader_5ce850(const char* l, int* type);                   // 0x5ce850: path
void LoadPedPathNode_5ce880(const char* l, int id, int i);             // 0x5ce880
void LoadCarPathNode_5cea20(const char* l, int id, int i, bool water); // 0x5cea20
void Load2dEffect_5d2050(const char* l);                               // 0x5d2050: 2dfx
void LoadTxdParent_5d1fc0(const char* l);                              // 0x5d1fc0: txdp
// base model info flags (+0x12) from the IDE flags
// 0x5ce030
int Func_5ce030(int a0) {
    int r0 = Func_821700(2, 1, a0);
    if (Func_821ae0(r0, 16, 0, 0)) {
        if (Func_77fc10(r0)) {
            Func_77e360(Func_77fc10(r0), 0x5cdf90, Func_77fc10(r0));
            Func_77eb00(Func_77fc10(r0));
        }
    }
    return Func_821630(r0, 0);
}

void* RpClumpStreamRead_77fc10(void* stream); // 0x77fc10
void RpClumpDestroy_77eb00(void* clump);      // 0x77eb00

// 0x5ce090
void LoadClumpFile_5ce090(const char* name) {
    void* s = RwStreamOpen(2, 1, name);
    if (RwStreamFindChunk_821ae0(s, 0x10, 0, 0)) {
        do {
            void* clump = RpClumpStreamRead_77fc10(s);
            if (clump) {
                void* mi = GetModelInfoByName_4cf9a0(GetFrameNodeName_763c00(*(void**)((char*)clump + 4)), 0);
                if (mi) {
                    ((void(__thiscall*)(void*, void*))(*(void***)mi)[16])(mi, clump);
                } else {
                    RpClumpDestroy_77eb00(clump);
                }
            }
        } while (RwStreamFindChunk_821ae0(s, 0x10, 0, 0));
    }
    RwStreamClose(s, 0);
}

// 0x5ce130
void SetBaseModelInfoFlags_5ce130(char* m, unsigned f) {
    unsigned short* p = (unsigned short*)(m + 0x12);
    if (f & 0xc) *p |= 2;
    else *p &= 0xfffd;
    if (f & 8) *p |= 4;
    else *p &= 0xfffb;
    if (f & 0x40) *p |= 8;
    else *p &= 0xfff7;
    if ((char)f < 0) *p |= 0x10;
    else *p &= 0xffef;
    if (~(f >> 0x15) & 1) {
        *p |= 0x40;
        return;
    }
    *p &= 0xffbf;
}

// atomic model info flags (+0x12) from the IDE flags
// 0x5ce1b0
void SetAtomicModelInfoFlags_5ce1b0(char* m, unsigned f) {
    SetBaseModelInfoFlags_5ce130(m, f);
    unsigned short* p = (unsigned short*)(m + 0x12);
    if (f & 1) *p |= 0x100;
    else *p &= 0xfeff;
    if (f & 0x200) *p = (*p & 0xa7ff) | 0x2000;
    if (f & 0x400) *p = (*p & 0xafff) | 0x2800;
    if (f & 0x800) *p = (*p & 0xbfff) | 0x3800;
    if (f & 0x2000) *p = (*p & 0x8fff) | 0x800;
    if (f & 0x4000) *p = (*p & 0x97ff) | 0x1000;
    if (f & 0x8000) *p |= 0x400;
    else *p &= 0xfbff;
    if (f & 0x100000) *p = (*p & 0xb7ff) | 0x3000;
    if (f & 0x400000) *p = (*p & 0xdfff) | 0x5800;
    if (f & 0x80000) *p = (*p & 0xd7ff) | 0x5000;
}

char* AddAtomicModel_4d0810(int id);       // 0x4d0810
char* AddDamageAtomicModel_4d0850(int id); // 0x4d0850
unsigned HashKeyUpper(const char* s);      // 0x54d090
// objs line: "id model txd [count] dist.. flags"; 0x1000 = damage atomic
// 0x5ce340
int LoadObject_5ce340(const char* l) {
    char model[24], txd[24];
    int id, count;
    float dist, d2, d3;
    unsigned flags;
    if (sscanf(l, "%d %s %s %f %d", &id, model, txd, &dist, &flags) != 5 || dist < 4.0f) {
        if (sscanf(l, "%d %s %s %d", &id, model, txd, &count) != 4)
            return -1;
        if (count == 1)
            sscanf(l, "%d %s %s %d %f %d", &id, model, txd, &count, &dist, &flags);
        else if (count == 2)
            sscanf(l, "%d %s %s %d %f %f %d", &id, model, txd, &count, &dist, &d2, &flags);
        else if (count == 3)
            sscanf(l, "%d %s %s %d %f %f %f %d", &id, model, txd, &count, &dist, &d2, &d3, &flags);
    }
    char* m = (flags & 0x1000) ? AddDamageAtomicModel_4d0850(id) : AddAtomicModel_4d0810(id);
    *(float*)(m + 0x18) = dist;
    *(unsigned*)(m + 4) = HashKeyUpper(model);
    ((CModelInfoSlot*)m)->SetTexDictionary(txd);
    SetAtomicModelInfoFlags_5ce1b0(m, flags);
    return id;
}

char* AddWeaponModel_4d0950(int id); // 0x4d0950
extern char gColModel_9e0b50[0x30];  // 0x9e0b50
struct CClumpVirt_5ce {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void* v5_GetTimeInfo();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void SetAnimFile(const char* name);
}; // slot 12 (+0x30)
char* AddTimeModel_4d08d0(int id); // 0x4d08d0
struct CTimeInfo_5ce {
    unsigned char on, off;
    short otherModel;
    CTimeInfo_5ce* FindOtherTimeModel(const char* name); // 0x4ce780
};
// tobj line: like objs plus the on / off hours; links the _nt / _dy twin
// 0x5ce4a0
int LoadTimeObject_5ce4a0(const char* l) {
    char model[24], txd[24];
    int id, count, on, off;
    float dist, d2, d3;
    unsigned flags;
    if (sscanf(l, "%d %s %s %f %d %d %d", &id, model, txd, &dist, &flags, &on, &off) != 7 || dist < 4.0f) {
        if (sscanf(l, "%d %s %s %d", &id, model, txd, &count) != 4)
            return -1;
        if (count == 1)
            sscanf(l, "%d %s %s %d %f %d %d %d", &id, model, txd, &count, &dist, &flags, &on, &off);
        else if (count == 2)
            sscanf(l, "%d %s %s %d %f %f %d %d %d", &id, model, txd, &count, &dist, &d2, &flags, &on, &off);
        else if (count == 3)
            sscanf(l, "%d %s %s %d %f %f %f %d %d %d", &id, model, txd, &count, &dist, &d2, &d3, &flags, &on,
                   &off);
    }
    char* m = AddTimeModel_4d08d0(id);
    CTimeInfo_5ce* t = (CTimeInfo_5ce*)((CClumpVirt_5ce*)m)->v5_GetTimeInfo();
    *(float*)(m + 0x18) = dist;
    *(unsigned*)(m + 4) = HashKeyUpper(model);
    ((CModelInfoSlot*)m)->SetTexDictionary(txd);
    t->on = (unsigned char)on;
    t->off = (unsigned char)off;
    SetAtomicModelInfoFlags_5ce1b0(m, flags);
    CTimeInfo_5ce* other = t->FindOtherTimeModel(model);
    if (other)
        other->otherModel = (short)id;
    return id;
}

// weap line: "id model txd anim count dist"
// 0x5ce640
int LoadWeaponObject_5ce640(const char* l) {
    char model[24], txd[24], anim[16];
    int id, count;
    float dist;
    sscanf(l, "%d %s %s %s %d %f", &id, model, txd, anim, &count, &dist);
    char* m = AddWeaponModel_4d0950(id);
    *(unsigned*)(m + 4) = HashKeyUpper(model);
    *(float*)(m + 0x18) = dist;
    ((CModelInfoSlot*)m)->SetTexDictionary(txd);
    ((CClumpVirt_5ce*)m)->SetAnimFile(anim);
    ((CModelInfoSlot*)m)->SetColModel(gColModel_9e0b50, false);
    return id;
}

char* AddClumpModel_4d0990(int id); // 0x4d0990
extern char gColModel_9e057c[0x30]; // 0x9e057c
// hier line: "id model txd"
// 0x5ce6c0
int LoadClumpObject_5ce6c0(const char* l) {
    char model[24], txd[24];
    int id = -1;
    if (sscanf(l, "%d %s %s", &id, model, txd) != 3)
        return -1;
    char* m = AddClumpModel_4d0990(id);
    *(unsigned*)(m + 4) = HashKeyUpper(model);
    ((CModelInfoSlot*)m)->SetTexDictionary(txd);
    ((CModelInfoSlot*)m)->SetColModel(gColModel_9e057c, false);
    return id;
}

// anim line: "id model txd anim dist flags" (an animated clump); flag 0x20, and an anim file
// other than "null" sets 0x100
// 0x5ce740
int LoadAnimatedClump_5ce740(const char* l) {
    char model[24], txd[24];
    char anim[13] = "null";
    float dist = 2000.0f;
    unsigned flags;
    int id = -1;
    if (sscanf(l, "%d %s %s %s %f %d", &id, model, txd, anim, &dist, &flags) != 6)
        return -1;
    char* m = AddClumpModel_4d0990(id);
    *(unsigned*)(m + 4) = HashKeyUpper(model);
    ((CModelInfoSlot*)m)->SetTexDictionary(txd);
    *(float*)(m + 0x18) = dist;
    ((CClumpVirt_5ce*)m)->SetAnimFile(anim);
    SetBaseModelInfoFlags_5ce130(m, flags);
    unsigned short* f = (unsigned short*)(m + 0x12);
    if (flags & 0x20)
        *f |= 0x400;
    else
        *f &= 0xfbff;
    if (strcmp(anim, "null"))
        *f |= 0x100;
    return id;
}

char* AddVehicleModel_4d09d0(int id); // 0x4d09d0
int FindTxdSlot(const char* name);    // 0x765ea0
extern CHandlingMgr gHandlingMgr;     // 0xcaca10
struct CTxdDef_5d1 {
    void* txd;
    short refs;
    short parent;
    unsigned hash;
};
struct CTxdPool_5d1 {
    CTxdDef_5d1* objects;
    unsigned char* flags;
};
extern CTxdPool_5d1* gTxdPool; // 0xd14018
static bool StrEq_5d1(const char* a, const char* b) { return !strcmp(a, b); }
struct CColModel_5cf {
    CColModel_5cf(); // 0x41a8c0
    char b[0x30];
};
void* ColModelNew(size_t);                                                                     // 0x41a9b0
char* GetModelInfoByName(const char* name, int* id);                                           // 0x4cf9a0
void LoadCollisionModel_547620(char* buf, CColModel_5cf* col, const char* name);               // 0x547620: COLL
void LoadCollisionModelVer2_547e90(char* buf, int size, CColModel_5cf* col, const char* name); // 0x547e90
void LoadCollisionModelVer3_547ca0(char* buf, int size, CColModel_5cf* col, const char* name); // 0x547ca0
void LoadCollisionModelVer4_547ab0(char* buf, int size, CColModel_5cf* col, const char* name); // 0x547ab0
extern char gColBuffer_c510f0[];                                                               // 0xc510f0
void CreateZone_5864d0(char* name, int type, float x1, float y1, float z1, float x2, float y2, float z2,
                       char level, char* text); // 0x5864d0
unsigned short AddGarage_44a0c0(float x1, float y1, float z1, float x2, float y2, float x3, float y3, float ztop,
                                char type, int, const char* name, unsigned char flags); // 0x44a0c0
// grge line: "x1 y1 z1 x2 y2 x3 y3 ztop flags type name"
// 0x450ba0..0x450bd0 are empty functions (`ret N`) of the object at 0x9e6a90: the path node storers of the
// original's debug build; the loaders still compute and push their arguments (thiscall, ecx = 0x9e6a90).
void __fastcall Func_450ba0_5ce(void* paths, int, int id, int i, int a0, int a1, unsigned x, unsigned y, unsigned z,
                                float r, int a3, int a4, int b0, int b2, int a5, int b1, int water, int q, int flag); // 0x450ba0 ret 0x44
void __fastcall Func_450bb0_5ce(void* paths, int, int id, int i, int a0, int a1, unsigned x, unsigned y, unsigned z,
                                float r, int a2nz, int q, int flagnz, int zero); // 0x450bb0 ret 0x30
void __fastcall Func_450bc0_5ce(void* paths, int, int i, int a0, int a1, float x, float y, float z, float r, int a2nz,
                                int b0, int b2, int q, int b11, int flag, int zero); // 0x450bc0 ret 0x38
void __fastcall Func_450bd0_5ce(void* paths, int, int i, int a0, int a1, float x, float y, float z, float r, int a3,
                                int a4, int b0, int b2, int a5, int b1, int water, int q, int zero, int flag); // 0x450bd0 ret 0x44
extern CPathFind gPaths_5ce;                                                                                   // 0x9e6a90
extern double g_8a1d60;                                                                                        // 0x8a1d60

// ped path node line: "a b c x y z r f f f f rad flag" (the 4 ints after r are flags/ids)
// 0x5ce880
void LoadPedPathNode_5ce880(const char* l, int id, int i) {
    int a0, a1, a2, a3, a4, a5, a6, flag = 0;
    float x, y, z, r, rad = 1.0f;
    sscanf(l, "%d %d %d %f %f %f %f %d %d %d %d %f %d",
           &a0, &a1, &a2, &x, &y, &z, &r, &a3, &a4, &a5, &a6, &rad, &flag);
    unsigned char q = (unsigned char)(int)(rad * g_8a1d60);
    if (id == -1) {
        Func_450bc0_5ce(&gPaths_5ce, 0, i, a0, a1, (float)(short)x, (float)(short)y, (float)(short)z, r, a2 != 0,
                        a6 & 1, (a6 >> 2) & 1, q, (a6 >> 11) & 1, flag, 0);
        return;
    }
    Func_450bb0_5ce(&gPaths_5ce, 0, id, i, a0, a1, (unsigned short)x, (unsigned short)y, (unsigned short)z, r,
                    a2 != 0, q, flag != 0, 0);
}

// car path node line: same layout; the water flag comes from the caller
// 0x5cea20
void LoadCarPathNode_5cea20(const char* l, int id, int i, bool water) {
    int a0, a1, a2, a3, a4, a5, a6, flag = 0;
    float x, y, z, r, rad = 1.0f;
    sscanf(l, "%d %d %d %f %f %f %f %d %d %d %d %f %d",
           &a0, &a1, &a2, &x, &y, &z, &r, &a3, &a4, &a5, &a6, &rad, &flag);
    unsigned char q = (unsigned char)(int)(rad * g_8a1d60);
    int b0 = a6 & 1, b1 = (a6 >> 1) & 1, b2 = (a6 >> 2) & 1;
    if (id == -1) {
        Func_450bd0_5ce(&gPaths_5ce, 0, i, a0, a1, (float)(short)x, (float)(short)y, (float)(short)z, r, a3, a4, b0,
                        b2, a5, b1, water, q, 0, flag);
        return;
    }
    Func_450ba0_5ce(&gPaths_5ce, 0, id, i, a0, a1, (unsigned short)x, (unsigned short)y, (unsigned short)z, r, a3, a4,
                    b0, b2, a5, b1, water, q, flag);
}

// 0x5cebe0
void LoadGarage_5cebe0(const char* l) {
    float x1, y1, z1, x2, y2, x3, y3, zt;
    int flags, type;
    char name[8];
    if (sscanf(l, "%f %f %f %f %f %f %f %f %d %d %s", &x1, &y1, &z1, &x2, &y2, &x3, &y3, &zt, &flags, &type,
               name) == 11)
        AddGarage_44a0c0(x1, y1, z1, x2, y2, x3, y3, zt, (char)type, 0, name, (unsigned char)flags);
}

// stunt jump line: 15 floats then a flag (16 fields); they fill three blocks of the 0x4a2f50 pool
// (block copies of the unit_4756df.cpp layouts, so the mangled names match)
struct CBlock18_477 {
    int v[6];
};
struct CBlockC_477 {
    int v[3];
};
int Func_4a2f50(CBlock18_477* a, CBlock18_477* b, CBlockC_477* c, int d); // 0x4a2f50
static int Bits_5cec(float f) {
    int i;
    memcpy(&i, &f, 4);
    return i;
}
// 0x5cec80
void LoadStuntJump_5cec80(const char* l) {
    float v[15];
    int flag = 0;
    int n = sscanf(l, "%f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %d",
                   &v[0], &v[1], &v[2], &v[3], &v[4], &v[5], &v[6], &v[7], &v[8], &v[9], &v[10], &v[11],
                   &v[12], &v[13], &v[14], &flag);
    if (n != 16)
        return;
    CBlock18_477 a = {{Bits_5cec(v[0]), Bits_5cec(v[1]), Bits_5cec(v[2]), Bits_5cec(v[3]), Bits_5cec(v[4]),
                       Bits_5cec(v[5])}};
    CBlock18_477 b = {{Bits_5cec(v[6]), Bits_5cec(v[7]), Bits_5cec(v[8]), Bits_5cec(v[9]), Bits_5cec(v[10]),
                       Bits_5cec(v[11])}};
    CBlockC_477 c = {{Bits_5cec(v[12]), Bits_5cec(v[13]), Bits_5cec(v[14])}};
    Func_4a2f50(&a, &b, &c, flag);
}

int GenerateNewPickup(CVector pos, short model, unsigned char type, int ammo, short money,
                      bool forced, const char* name); // 0x45b650
// pickup line: "weapon x y z" (weapon ids to their pickup models; type 2: on a timer)
// 0x5cee20
void LoadPickup_5cee20(const char* l) {
    int w;
    float x, y, z;
    if (sscanf(l, "%d %f %f %f", &w, &x, &y, &z) != 4)
        return;
    int m;
    switch (w) {
        case 4: m = 0x14b; break;
        case 5: m = 0x14e; break;
        case 6: m = 0x14f; break;
        case 9: m = 0x14d; break;
        case 10: m = 0x150; break;
        case 0xb: m = 0x151; break;
        case 0xc: m = 0x152; break;
        case 0xd: m = 0x153; break;
        case 0xe: m = 0x155; break;
        case 0xf: m = 0x158; break;
        case 0x10: m = 0x156; break;
        case 0x11: m = 0x16b; break;
        case 0x12: m = 0x15a; break;
        case 0x13: m = 0x15b; break;
        case 0x14: m = 0x15c; break;
        case 0x15: m = 0x15d; break;
        case 0x16:
        case 0x2d: m = 0x15f; break;
        case 0x17: m = 0x174; break;
        case 0x18: m = 0x160; break;
        case 0x19: m = 0x161; break;
        case 0x1a: m = 0x163; break;
        case 0x1b: m = 0x164; break;
        case 0x1c: m = 0x165; break;
        case 0x1d: m = 0x166; break;
        case 0x1f: m = 0x169; break;
        case 0x20:
        case 0x2c: m = 0x16a; break;
        case 0x21: m = 0x141; break;
        case 0x22: m = 0x142; break;
        case 0x23: m = 0x143; break;
        case 0x24: m = 0x144; break;
        case 0x25: m = 0x145; break;
        case 0x26: m = 0x146; break;
        case 0x27: m = 0x147; break;
        case 0x28: m = 0x148; break;
        case 0x29: m = 0x14a; break;
        case 0x2b: m = 0x157; break;
        case 0x2e: m = 0x167; break;
        case 0x2f: m = 0x168; break;
        case 0x30: m = 0x16c; break;
        case 0x31: m = 0x16d; break;
        case 0x32: m = 0x16e; break;
        case 0x33: m = 0x16f; break;
        case 0x34: m = 0x170; break;
        case 0x35: m = 0x171; break;
        case 0x36: m = 0x172; break;
        case 0x37: m = 0x173; break;
        default: return;
    }
    CVector pos = {x, y, z};
    GenerateNewPickup(pos, (short)m, 2, 0, 0, false, 0);
}

// zone line: "name type x1 y1 z1 x2 y2 z2 level text"
// 0x5cf110
void LoadZone_5cf110(const char* l) {
    struct {
        char name[24];
        float x1, y1, z1, x2, y2, z2;
        char text[12];
        int type, level;
    } data;
    if (sscanf(l, "%s %d %f %f %f %f %f %f %d %s", data.name, &data.type, &data.x1, &data.y1, &data.z1, &data.x2, &data.y2, &data.z2, &data.level, data.text) == 10)
        CreateZone_5864d0(data.name, data.type, data.x1, data.y1, data.z1, data.x2, data.y2, data.z2, (char)data.level, data.text);
}

void AddMirrorZone(const CVector* c, float ax, float ay, float zb, float bx, float by, float zt,
                   unsigned char flags, float mirrorV, float nx, float ny, float nz); // 0x760730
void AddCullZone(const CVector* c, float ax, float ay, float zb, float bx, float by, float zt,
                 unsigned flags); // 0x760aa0
// cull line: "cx cy cz ax ay zb bx by zt flags [nx ny nz mirrorV]" (14 values: a mirror zone)
// 0x5cf1a0
void LoadCullZone_5cf1a0(const char* l) {
    CVector c;
    float ax, ay, zb, bx, by, zt, nx, ny, nz, mv;
    int flags, unused = 0;
    if (sscanf(l, "%f %f %f %f %f %f %f %f %f %d %f %f %f %f", &c.x, &c.y, &c.z, &ax, &ay, &zb, &bx, &by, &zt,
               &flags, &nx, &ny, &nz, &mv) == 14) {
        AddMirrorZone(&c, ax, ay, zb, bx, by, zt, (unsigned char)flags, mv, nx, ny, nz);
        return;
    }
    sscanf(l, "%f %f %f %f %f %f %f %f %f %d %d", &c.x, &c.y, &c.z, &ax, &ay, &zb, &bx, &by, &zt, &flags, &unused);
    AddCullZone(&c, ax, ay, zb, bx, by, zt, flags);
}

void AddOccluder(float x, float y, float z, float w, float l, float h, float rz, float ry, float rx,
                 int flags, bool interior); // 0x73be40
// occl line: "x y z w l h rotZ [rotY rotX flags]" (z given at the bottom); interior IPLs ("...int?.ipl")
// get interior occluders
// 0x5cf2e0
void LoadOcclusionVolume_5cf2e0(const char* l, const char* file) {
    float x, y, z, w, len, h, rz, ry = 0.0f, rx = 0.0f;
    int flags = 0;
    sscanf(l, "%f %f %f %f %f %f %f %f %f %d ", &x, &y, &z, &w, &len, &h, &rz, &ry, &rx, &flags);
    bool interior = false;
    z = 0.5f * h + z;
    int n = (int)strlen(file);
    if (file[n - 7] == 'i' && file[n - 6] == 'n' && file[n - 5] == 't')
        interior = true;
    AddOccluder(x, y, z, w, len, h, rz, ry, rx, flags, interior);
}

// auzo line: "name id on x1 y1 z1 x2 y2 z2" (box) or "name id on x y z radius" (sphere)
// 0x5cf3d0
void LoadAudioZone_5cf3d0(const char* l) {
    char name[16];
    int id, on;
    float a, b, c, d, e, f;
    if (sscanf(l, "%s %d %d %f %f %f %f %f %f", name, &id, &on, &a, &b, &c, &d, &e, &f) == 9) {
        CAudioZones::RegisterAudioBox(name, (short)id, on != 0, a, b, c, d, e, f);
        return;
    }
    float radius;
    sscanf(l, "%s %d %d %f %f %f %f", name, &id, &on, &a, &b, &c, &radius);
    CAudioZones::RegisterAudioSphere(name, (short)id, on != 0, a, b, c, radius);
}

// a .col file: entries "COLL"/"COL2"/"COL3"/"COL4", size, name; each goes to the named model's own col
// model (created when missing; the new one is not used for this entry, sic: the previous one is)
// 0x5cf4d0
void LoadCollisionFile_5cf4d0(const char* file, int slot) {
    struct {
        unsigned fourcc;
        int size;
    } h;
    char name[0x18];
    int ver = 0;
    CColModel_5cf* col = 0;
    FILE* f = FileOpen(file, "rb");
    while (FileRead(f, &h, 8)) {
        if (h.fourcc == 0x4c4c4f43) ver = 0;
        else if (h.fourcc == 0x324c4f43) ver = 1;
        else if (h.fourcc == 0x334c4f43) ver = 2;
        else if (h.fourcc == 0x344c4f43) ver = 3;
        FileRead(f, name, 0x18);
        FileRead(f, gColBuffer_c510f0, h.size - 0x18);
        char* m = GetModelInfoByName(name, 0);
        if (m && (m[0x12] & 0x80)) {
            if (*(CColModel_5cf**)(m + 0x14))
                col = *(CColModel_5cf**)(m + 0x14);
            else {
                CColModel_5cf* n = (CColModel_5cf*)ColModelNew(0x30);
                if (n)
                    n->CColModel_5cf::CColModel_5cf();
                ((CModelInfoSlot*)m)->SetColModel(n, true);
            }
            switch (ver) {
                case 0: LoadCollisionModel_547620(gColBuffer_c510f0, col, name); break;
                case 1: LoadCollisionModelVer2_547e90(gColBuffer_c510f0, h.size - 0x18, col, name); break;
                case 2: LoadCollisionModelVer3_547ca0(gColBuffer_c510f0, h.size - 0x18, col, name); break;
                case 3: LoadCollisionModelVer4_547ab0(gColBuffer_c510f0, h.size - 0x18, col, name); break;
            }
            col->b[0x28] = (char)slot;
        }
    }
    FileClose(f);
}

void GetModelId_4cfa50(const char* name, short* id); // 0x4cfa50
extern short g_93fd7c;                               // 0x93fd7c
extern short g_93fd80;                               // 0x93fd80
extern short g_93fd84;                               // 0x93fd84
extern short g_93fd88;                               // 0x93fd88
extern short g_93fd8c;                               // 0x93fd8c
extern short g_93fd90;                               // 0x93fd90
extern short g_93fd94;                               // 0x93fd94
extern short g_93fd98;                               // 0x93fd98
extern short g_93fd9c;                               // 0x93fd9c
extern short g_93fda0;                               // 0x93fda0
extern short g_93fda4;                               // 0x93fda4
extern short g_93fda8;                               // 0x93fda8
extern short g_93fdac;                               // 0x93fdac
extern short g_93fdb0;                               // 0x93fdb0
extern short g_93fdb4;                               // 0x93fdb4
extern short g_93fdb8;                               // 0x93fdb8
extern short gModelId_93fdbc;                        // 0x93fdbc
extern short gModelId_93fdc0;                        // 0x93fdc0
extern short gModelId_93fdc4;                        // 0x93fdc4
extern short gModelId_93fdc8;                        // 0x93fdc8
extern short g_93fdcc;                               // 0x93fdcc
extern short gModel_93fdd0;                          // 0x93fdd0
extern short gModel_93fdd4;                          // 0x93fdd4
extern short gModelId_93fdd8;                        // 0x93fdd8
extern short gModelId_93fddc;                        // 0x93fddc
extern short g_93fde0;                               // 0x93fde0
extern short g_93fde4;                               // 0x93fde4
extern short g_93fde8;                               // 0x93fde8
extern short g_93fdec;                               // 0x93fdec
extern short gModelId_93fdf0;                        // 0x93fdf0
extern short g_93fdf4;                               // 0x93fdf4
extern short g_93fdf8;                               // 0x93fdf8
extern short g_93fdfc;                               // 0x93fdfc
extern short g_93fe00;                               // 0x93fe00
extern short g_93fe04;                               // 0x93fe04
extern short g_93fe08;                               // 0x93fe08
extern short g_93fe0c;                               // 0x93fe0c
extern short gModelId_93fe10;                        // 0x93fe10
extern short g_93fe14;                               // 0x93fe14
extern short g_93fe18;                               // 0x93fe18
extern short g_93fe1c;                               // 0x93fe1c
extern short g_93fe20;                               // 0x93fe20
extern short g_93fe24;                               // 0x93fe24
extern short g_93fe28;                               // 0x93fe28
extern short g_93fe2c;                               // 0x93fe2c
extern short g_93fe30;                               // 0x93fe30
extern short g_93fe34;                               // 0x93fe34
extern short gModelId_93fe38;                        // 0x93fe38
extern short gModelId_93fe3c;                        // 0x93fe3c
extern short gModel_93fe44;                          // 0x93fe44
extern short gModel_93fe48;                          // 0x93fe48
extern short g_93fe4c;                               // 0x93fe4c
extern short gModel_93fe50;                          // 0x93fe50
extern short gModel_93fe54;                          // 0x93fe54
extern short gModelId_93fe58;                        // 0x93fe58
extern short gModel_93fe5c;                          // 0x93fe5c
extern short gModelId_93fe60;                        // 0x93fe60
extern short gModelId_93fe64;                        // 0x93fe64
extern short gPickupModel_93fe68;                    // 0x93fe68
extern short g_93fe6c;                               // 0x93fe6c
extern short gModelId_93fe70;                        // 0x93fe70
extern short gPickupModel;                           // 0x93fe74
extern short gModel_93fe78;                          // 0x93fe78
extern short gModel_93fe7c;                          // 0x93fe7c
extern short g_93fe80;                               // 0x93fe80
extern short g_93fe84;                               // 0x93fe84
extern short gModelId_93fe88;                        // 0x93fe88
extern short gModelId_93fe8c;                        // 0x93fe8c
extern short g_93fe90;                               // 0x93fe90
extern short gModelId_93fe94;                        // 0x93fe94
extern short g_93fe98;                               // 0x93fe98
extern short g_93fe9c;                               // 0x93fe9c
extern short gModelId_93fea0;                        // 0x93fea0
extern short gModelId_93fea4;                        // 0x93fea4
extern short g_93fea8;                               // 0x93fea8
extern short g_93feac;                               // 0x93feac
extern short gModelId_93feb0;                        // 0x93feb0
extern short gModelId_93feb4;                        // 0x93feb4
extern short g_93feb8;                               // 0x93feb8
extern short g_93febc;                               // 0x93febc
extern short g_93fec0;                               // 0x93fec0
extern short gModelId_93fec4;                        // 0x93fec4
extern short gModelId_93fec8;                        // 0x93fec8
extern short gModelId_93fecc;                        // 0x93fecc
extern short gModelId_93fed0;                        // 0x93fed0
extern short gModelId_93fed4;                        // 0x93fed4
extern short g_93fed8;                               // 0x93fed8
extern short g_93fedc;                               // 0x93fedc
extern short g_93fee0;                               // 0x93fee0
extern short g_93fee4;                               // 0x93fee4
extern short gModelId_93fee8;                        // 0x93fee8
extern short gModelId_93feec;                        // 0x93feec
extern short gModelId_93fef0;                        // 0x93fef0
extern short g_93fef4;                               // 0x93fef4
extern short g_93fef8;                               // 0x93fef8
extern short gModelId_93fefc;                        // 0x93fefc
extern short gModelId_93ff00;                        // 0x93ff00
extern short gModelId_93ff04;                        // 0x93ff04
extern short gModelId_93ff08;                        // 0x93ff08
extern short gModelId_93ff0c;                        // 0x93ff0c
extern short gModelId_93ff10;                        // 0x93ff10
extern short g_93ff14;                               // 0x93ff14
extern short gModelId_93ff18;                        // 0x93ff18
extern short g_93ff1c;                               // 0x93ff1c
extern short g_93ff20;                               // 0x93ff20
extern short g_93ff24;                               // 0x93ff24
extern short gModelId_93ff28;                        // 0x93ff28
extern short g_93ff2c;                               // 0x93ff2c
extern short gModelId_93ff30;                        // 0x93ff30
extern short g_93ff34;                               // 0x93ff34
extern short g_93ff38;                               // 0x93ff38
extern short gModelId_93ff3c;                        // 0x93ff3c
extern short g_93ff40;                               // 0x93ff40
extern short g_93ff44;                               // 0x93ff44
extern short g_93ff48;                               // 0x93ff48
extern short g_93ff4c;                               // 0x93ff4c
extern short gModel_93ff50;                          // 0x93ff50
extern short gModel_93ff54;                          // 0x93ff54
extern short gModel_93ff58;                          // 0x93ff58
extern short gModel_93ff5c;                          // 0x93ff5c
extern short gModel_93ff60;                          // 0x93ff60
extern short gModel_93ff64;                          // 0x93ff64
extern short g_93ff68;                               // 0x93ff68
extern short g_93ff6c;                               // 0x93ff6c
extern short gModelId_93ff70;                        // 0x93ff70
extern short gModelId_93ff74;                        // 0x93ff74
extern short gModelId_93ff78;                        // 0x93ff78
extern short gModelC;                                // 0x93ff7c
extern short gModelId_93ff80;                        // 0x93ff80
extern short g_93ff84;                               // 0x93ff84
extern short g_93ff88;                               // 0x93ff88
extern short gModel_93ff8c;                          // 0x93ff8c
extern short gModel_93ff90;                          // 0x93ff90
extern short gModel_93ff94;                          // 0x93ff94
extern short gModelId_93ff98;                        // 0x93ff98
extern short gModel_93ff9c;                          // 0x93ff9c
extern short g_93ffa0;                               // 0x93ffa0
extern short g_93ffa4;                               // 0x93ffa4
extern short gModelId_93ffa8;                        // 0x93ffa8
extern short gModel_93ffac;                          // 0x93ffac
extern short gModelId_93ffb0;                        // 0x93ffb0
extern short gModelId;                               // 0x93ffb4
extern short g_93ffc8;                               // 0x93ffc8
extern short gModelId_93ffcc;                        // 0x93ffcc
extern short g_93ffd0;                               // 0x93ffd0
extern short gModelId_93ffd4;                        // 0x93ffd4
extern short gModelId_93ffd8;                        // 0x93ffd8
extern short gModel_93ffdc;                          // 0x93ffdc
extern short g_93ffe0;                               // 0x93ffe0
extern short gModelId_93ffe4;                        // 0x93ffe4
extern short g_93ffe8;                               // 0x93ffe8
extern short gModel_93ffec;                          // 0x93ffec
extern short gModel_93fff0;                          // 0x93fff0
extern short gModel_93fff4;                          // 0x93fff4
extern short gModel;                                 // 0x93fff8
extern short gModel_93fffc;                          // 0x93fffc
extern short gModelA;                                // 0x940000
extern short g_940004;                               // 0x940004
extern short gModelB;                                // 0x940008
extern short gModelD;                                // 0x94000c
// Object data (OBJECT.DAT), 0x50 bytes each at 0xc41b18; entries 0..4 are the defaults.
struct CObjectData_5cf {
    float mass, turnMass, airResistance, elasticity, buoyancy, uprootLimit, colDamageMultiplier; // +0x0
    unsigned char colDamageEffect, specialColResponse, cameraAvoid, causesExplosion;             // +0x1c
    unsigned char fxType;                                                                        // +0x20
    char pad_21[3];
    float fxOffset[3];       // +0x24
    void* fxSystem;          // +0x30
    float smashMultiplier;   // +0x34
    float breakVelocity[3];  // +0x38
    float breakVelocityRand; // +0x44
    int gunBreakMode;        // +0x48
    int sparksOnImpact;      // +0x4c (compared as a byte, sic)
};
extern CObjectData_5cf gObjectData[]; // 0xc41b18
void SetWorkDir(const char* dir);     // 0x548760
extern CFxManager gFxManager;         // 0xb12650
static bool SameObjectData_5cf(const CObjectData_5cf& a, const CObjectData_5cf& b) {
    return a.mass == b.mass && a.turnMass == b.turnMass && a.airResistance == b.airResistance &&
           a.elasticity == b.elasticity && a.buoyancy == b.buoyancy && a.uprootLimit == b.uprootLimit &&
           a.colDamageMultiplier == b.colDamageMultiplier && a.colDamageEffect == b.colDamageEffect &&
           a.specialColResponse == b.specialColResponse && a.cameraAvoid == b.cameraAvoid &&
           a.causesExplosion == b.causesExplosion && a.fxType == b.fxType && a.fxOffset[0] == b.fxOffset[0] &&
           a.fxOffset[1] == b.fxOffset[1] && a.fxOffset[2] == b.fxOffset[2] &&
           *(const float*)&a.fxSystem == *(const float*)&b.fxSystem && a.smashMultiplier == b.smashMultiplier &&
           a.breakVelocity[0] == b.breakVelocity[0] && a.breakVelocity[1] == b.breakVelocity[1] &&
           a.breakVelocity[2] == b.breakVelocity[2] && a.breakVelocityRand == b.breakVelocityRand &&
           *(const float*)&a.gunBreakMode == *(const float*)&b.gunBreakMode &&
           (char)a.sparksOnImpact == (char)b.sparksOnImpact;
}
void IncludeModelIndex_41b5b0(int slot, int id);                                                  // 0x41b5b0
void ColAccelAdd_5cd260(int colSlot, int* col);                                                   // 0x5cd260
void LoadCollisionModel_5cf(const char* buf, CColModel_5cf* col, const char* name);               // 0x547620
void LoadCollisionModelVer2_5cf(const char* buf, int size, CColModel_5cf* col, const char* name); // 0x547e90
void LoadCollisionModelVer3_5cf(const char* buf, int size, CColModel_5cf* col, const char* name); // 0x547ca0
void LoadCollisionModelVer4_5cf(const char* buf, int size, CColModel_5cf* col, const char* name); // 0x547ab0
// first load of a streamed .col: every entry gets a new col model for its model (by id, else by
// name) and the slot's id range grows; the col models are kept for the cache
// 0x5cf6a0
bool LoadColFirstTime_5cf6a0(const char* buf, int size, unsigned char slot) {
    char* mi = 0;
    while (size > 8) {
        const int* h = (const int*)buf;
        int ver;
        if (h[0] == 0x4c4c4f43) ver = 0;
        else if (h[0] == 0x324c4f43) ver = 1;
        else if (h[0] == 0x334c4f43) ver = 2;
        else if (h[0] == 0x344c4f43) ver = 3;
        else break;
        int len = h[1];
        char name[0x18];
        memcpy(name, buf + 8, 0x18);
        int id = *(const unsigned short*)(buf + 0x1e);
        const char* body = buf + 0x20;
        if ((unsigned)id < 20000)
            mi = (char*)gModelInfos_5d3[id];
        if (!mi || *(unsigned*)(mi + 4) != HashKeyUpper(name))
            mi = GetModelInfoByName(name, &id);
        if (mi) {
            IncludeModelIndex_41b5b0(slot, id);
            if (mi[0x12] & 0x80) {
                CColModel_5cf* col = (CColModel_5cf*)ColModelNew(0x30);
                if (col)
                    col->CColModel_5cf::CColModel_5cf();
                switch (ver) {
                    case 0: LoadCollisionModel_5cf(body, col, name); break;
                    case 1: LoadCollisionModelVer2_5cf(body, len - 0x18, col, name); break;
                    case 2: LoadCollisionModelVer3_5cf(body, len - 0x18, col, name); break;
                    case 3: LoadCollisionModelVer4_5cf(body, len - 0x18, col, name); break;
                }
                col->b[0x28] = (char)slot;
                ((CModelInfoSlot*)mi)->SetColModel(col, true);
                ColAccelAdd_5cd260(id, (int*)col);
            }
        }
        buf += len + 8;
        size -= len + 8;
    }
    return true;
}

void ColAccelAddIplEntities_5cd680(void** ents, int n, int i); // 0x5cd680
void ColAccelFinish_5cd550(void** ents, int n);                // 0x5cd550
void WorldAdd(void* entity);                                   // 0x57c410
extern float g_bfc538;                                         // 0xbfc538
extern int gNumInstances;                                      // 0xc590f0
extern void* gInstances[];                                     // 0xc590f8
extern char* gModelInfos_5cf[20000];                           // 0xb12818
// links the text IPL's entities to their lods (+0x30 index -> pointer, lod child count +0x34), makes
// far / lod entities big buildings, shares col models with single-child lods, adds them to the world
// 0x5cf8a0
void Func_5cf8a0(void* extra) {
    int n = gNumInstances;
    for (int i = 0; i < n; i++) {
        char* e = (char*)gInstances[i];
        int lod = *(int*)(e + 0x30);
        if (lod == -1)
            *(int*)(e + 0x30) = 0;
        else {
            char* l = (char*)gInstances[lod];
            *(char**)(e + 0x30) = l;
            l[0x34]++;
        }
    }
    int total = n + (intptr_t)extra;
    for (unsigned i = 0; total && i < (unsigned)total; i++) {
        if (!ColAccelIsCached()) {
            if ((int)i >= gNumInstances)
                ColAccelAddIplEntities_5cd680(gInstances, gNumInstances, i);
        } else if ((int)i >= gNumInstances) {
            n = gNumInstances;
            continue;
        }
        CEntity* e = (CEntity*)(gInstances[i]);
        if (((char*)e)[0x34] || *(float*)((char*)gModelInfos_5cf[e->m_modelIndex] + 0x18) * g_bfc538 > 300.0f)
            ((CEntity*)e)->MarkAsLodEntity(); // sets flags 0x10100 (clears bit 0) and a model flag
        n = gNumInstances;
        char* l = (*(char**)&e->m_lod);
        if (l) {
            char* mi = (char*)gModelInfos_5cf[e->m_modelIndex];
            CModelInfo* lmi = (CModelInfo*)((char*)gModelInfos_5cf[*(short*)(l + 0x22)]);
            if (l[0x34] == 1) {
                if (e->m_flags & 0x100000)
                    *(unsigned*)(l + 0x1c) |= 0x100000;
                if ((*(void**)&lmi->field_14) != *(void**)(mi + 0x14) && *(void**)(mi + 0x14)) {
                    ((CModelInfo*)((char*)lmi))->DeleteCollision();
                    ((CModelInfo*)((char*)lmi))->SetColModel(*(void**)(mi + 0x14), false);
                    n = gNumInstances;
                }
            } else if (!(mi[0x12] & 0x20)) {
                l[0x34]--;
                (*(int*)&e->m_lod) = 0;
            } else
                *(float*)(mi + 0x18) = 400.0f;
        }
        total = n + (intptr_t)extra;
    }
    ColAccelFinish_5cd550(gInstances, n);
    for (int i = 0; i < gNumInstances; i++)
        WorldAdd(gInstances[i]);
}

// object data: five defaults, then OBJECT.DAT lines (identical records shared); each named model gets
// its record index (+0x10)
// 0x5cfa50
void LoadObjectData_5cfa50(const char* file, int) {
    CObjectData_5cf& d = gObjectData[0];
    d.mass = d.turnMass = 99999.0f;
    d.colDamageEffect = 0;
    d.specialColResponse = 0;
    d.airResistance = 0.99f;
    d.cameraAvoid = 2;
    d.elasticity = 0.1f;
    d.buoyancy = 1599.984130859375f;
    d.uprootLimit = 0.0f;
    d.colDamageMultiplier = 1.0f;
    gObjectData[1] = d;
    gObjectData[1].cameraAvoid = 0;
    gObjectData[2] = d;
    gObjectData[2].specialColResponse = 4;
    gObjectData[3] = d;
    gObjectData[3].specialColResponse = 4;
    gObjectData[3].cameraAvoid = 0;
    gObjectData[4] = d;
    gObjectData[4].specialColResponse = 5;
    SetWorkDir("");
    FILE* f = FileOpen(file, "rb");
    unsigned count = 5;
    CObjectData_5cf* dst = &gObjectData[5];
    for (char* l = LoadLine(f); l; l = LoadLine(f)) {
        if (*l == ';' || !*l)
            continue;
        if (*l == '*')
            break;
        memset(dst, 0, 0x50);
        char name[256], fx[256];
        float percentSubmerged;
        int b1c, b1d, b1e, b1f, fxType;
        sscanf(l, "%s %f %f %f %f %f %f %f %d %d %d %d %d %f %f %f %s %f %f %f %f %f %d %d", name, &dst->mass,
               &dst->turnMass, &dst->airResistance, &dst->elasticity, &percentSubmerged, &dst->uprootLimit,
               &dst->colDamageMultiplier, &b1c, &b1d, &b1e, &b1f, &fxType, &dst->fxOffset[0], &dst->fxOffset[1],
               &dst->fxOffset[2], fx, &dst->smashMultiplier, &dst->breakVelocity[0], &dst->breakVelocity[1],
               &dst->breakVelocity[2], &dst->breakVelocityRand, &dst->gunBreakMode, &dst->sparksOnImpact);
        dst->fxSystem = 0;
        dst->fxType = (unsigned char)fxType;
        if (fxType > 0)
            dst->fxSystem = gFxManager.FindFxSystemBP(fx);
        dst->colDamageEffect = (unsigned char)b1c;
        dst->specialColResponse = (unsigned char)b1d;
        dst->cameraAvoid = (unsigned char)b1e;
        dst->causesExplosion = (unsigned char)b1f;
        dst->buoyancy = dst->mass * (float)0.00800000037997961 * ((float)100.0 / percentSubmerged);
        char* mi = GetModelInfoByName(name, 0);
        if (!mi)
            continue;
        short* idx = (short*)(mi + 0x10);
        if (d.mass == dst->mass && d.colDamageMultiplier == dst->colDamageMultiplier &&
            dst->colDamageEffect == d.colDamageEffect) {
            unsigned char c = dst->specialColResponse;
            if (c == d.specialColResponse) {
                *idx = dst->cameraAvoid ? 0 : 1;
                continue;
            }
            if (c == gObjectData[2].specialColResponse) {
                *idx = dst->cameraAvoid ? 2 : 3;
                continue;
            }
        }
        bool found = false;
        for (unsigned i = 0; i < count; i++)
            if (SameObjectData_5cf(gObjectData[i], *dst)) {
                *idx = (short)i;
                found = true;
                break;
            }
        if (found)
            continue;
        *idx = (short)count++;
        dst++;
    }
    FileClose(f);
}

// ids of the models the game refers to by name (special objects, pickups, ...)
// 0x5cfec0
void Func_5cfec0() {
    GetModelId_4cfa50("fire_hydrant", &g_93fe1c);
    GetModelId_4cfa50("phonesign", &g_93fe18);
    GetModelId_4cfa50("noparkingsign1", &g_93fe14);
    GetModelId_4cfa50("bussign1", &gModelId_93fe10);
    GetModelId_4cfa50("DYN_ROADBARRIER_6", &g_93fe04);
    GetModelId_4cfa50("la_fuckcar1", &g_93fe08);
    GetModelId_4cfa50("la_fuckcar2", &g_93fe0c);
    GetModelId_4cfa50("dump1", &g_93fe00);
    GetModelId_4cfa50("trafficcone", &g_93fdfc);
    GetModelId_4cfa50("newsstand1", &g_93fdf8);
    GetModelId_4cfa50("postbox1", &g_93fdf4);
    GetModelId_4cfa50("bin1", &gModelId_93fdf0);
    GetModelId_4cfa50("wastebin", &g_93fdec);
    GetModelId_4cfa50("phonebooth1", &g_93fde8);
    GetModelId_4cfa50("parkingmeter", &gModel_93fdd0);
    GetModelId_4cfa50("parkingmeterg", &gModel_93fdd4);
    GetModelId_4cfa50("mall_fans", &gModelId_93fdd8);
    GetModelId_4cfa50("htl_fan_rotate_nt", &gModelId_93fddc);
    GetModelId_4cfa50("htl_fan_rotate_dy", &g_93fde0);
    GetModelId_4cfa50("hotroomfan", &g_93fde4);
    GetModelId_4cfa50("trafficlight1", &g_93fd7c);
    GetModelId_4cfa50("MTraffic4", &g_93fd80);
    GetModelId_4cfa50("MTraffic1", &g_93fd84);
    GetModelId_4cfa50("vgsstriptlights1", &g_93fd88);
    GetModelId_4cfa50("MTraffic2", &g_93fd8c);
    GetModelId_4cfa50("lamppost1", &g_93fda0);
    GetModelId_4cfa50("lamppost2", &g_93fda4);
    GetModelId_4cfa50("lamppost3", &g_93fda8);
    GetModelId_4cfa50("doublestreetlght1", &g_93fdac);
    GetModelId_4cfa50("Streetlamp1", &g_93fdb0);
    GetModelId_4cfa50("Streetlamp2", &g_93fdb4);
    GetModelId_4cfa50("doc_crane_cab0", &g_93fdb8);
    GetModelId_4cfa50("doc_crane_cab01", &gModelId_93fdbc);
    GetModelId_4cfa50("doc_crane_cab02", &gModelId_93fdc0);
    GetModelId_4cfa50("doc_crane_cab03", &gModelId_93fdc4);
    GetModelId_4cfa50("boatcranelg0", &gModelId_93fdc8);
    GetModelId_4cfa50("LODnetopa0", &g_93fdcc);
    GetModelId_4cfa50("package1", &g_93fe20);
    GetModelId_4cfa50("Money", &g_93fe24);
    GetModelId_4cfa50("barrel1", &g_93fe28);
    GetModelId_4cfa50("barrel2", &g_93fe2c);
    GetModelId_4cfa50("DYN_TV_2", &g_93fe30);
    GetModelId_4cfa50("briefcase", &g_93fe34);
    GetModelId_4cfa50("wglasssmash", &gModelId_93fe38);
    GetModelId_4cfa50("glassfx_composh", &gModelId_93fe3c);
    GetModelId_4cfa50("adrenaline", &gModel_93fe44);
    GetModelId_4cfa50("bodyarmour", &gModel_93fe48);
    GetModelId_4cfa50("info", &g_93fe4c);
    GetModelId_4cfa50("health", &gModel_93fe50);
    GetModelId_4cfa50("bonus", &gModel_93fe54);
    GetModelId_4cfa50("bribe", &gModelId_93fe58);
    GetModelId_4cfa50("killfrenzy", &gModel_93fe5c);
    GetModelId_4cfa50("camerapickup", &gModelId_93fe60);
    GetModelId_4cfa50("gun_para", &gModelId_93fe64);
    GetModelId_4cfa50("para_pack", &gModelId_93ffd4);
    GetModelId_4cfa50("PARACHUTE", &gModelId_93ffd8);
    GetModelId_4cfa50("bigdollar", &gPickupModel_93fe68);
    GetModelId_4cfa50("pickupsave", &g_93fe6c);
    GetModelId_4cfa50("property_locked", &gModelId_93fe70);
    GetModelId_4cfa50("property_fsale", &gPickupModel);
    GetModelId_4cfa50("clothesp", &gModel_93fe78);
    GetModelId_4cfa50("killfrenzy2plyr", &gModel_93fe7c);
    GetModelId_4cfa50("2player", &g_93fe80);
    GetModelId_4cfa50("bollardlight", &g_93fe84);
    GetModelId_4cfa50("bar_barrier10", &gModelId_93fe88);
    GetModelId_4cfa50("bar_barrier12", &gModelId_93fe8c);
    GetModelId_4cfa50("bouy", &g_93fe90);
    GetModelId_4cfa50("parktable1", &gModelId_93fe94);
    GetModelId_4cfa50("CJ_OYSTER", &gModel_93ffdc);
    GetModelId_4cfa50("cj_horse_Shoe", &g_93ffe0);
    GetModelId_4cfa50("wheel_or1", &gModelId_93ffe4);
    GetModelId_4cfa50("nto_b_s", &gModel_93ffec);
    GetModelId_4cfa50("nto_b_l", &gModel_93fff0);
    GetModelId_4cfa50("nto_b_tw", &gModel_93fff4);
    GetModelId_4cfa50("lamppost1", &g_93fe98);
    GetModelId_4cfa50("mlamppost", &g_93fe9c);
    GetModelId_4cfa50("roadworkbarrier1", &gModelId_93fea0);
    GetModelId_4cfa50("littleha_police", &gModelId_93fea4);
    GetModelId_4cfa50("telgrphpole02", &g_93fea8);
    GetModelId_4cfa50("trafficlight1", &g_93feac);
    GetModelId_4cfa50("parkbench1", &gModelId_93feb0);
    GetModelId_4cfa50("Money", &g_93fe24);
    GetModelId_4cfa50("od_lightbeam", &gModelId_93feb4);
    GetModelId_4cfa50("ap_radar1_01", &g_93feb8);
    GetModelId_4cfa50("rcbomb", &g_93febc);
    GetModelId_4cfa50("beachball", &g_93fec0);
    GetModelId_4cfa50("sandcastle1", &gModelId_93fec4);
    GetModelId_4cfa50("sandcastle2", &gModelId_93fec8);
    GetModelId_4cfa50("jellyfish", &gModelId_93fecc);
    GetModelId_4cfa50("jellyfish01", &gModelId_93fed0);
    GetModelId_4cfa50("fish1single", &gModelId_93fed4);
    GetModelId_4cfa50("fish1s", &g_93fed8);
    GetModelId_4cfa50("fish2single", &g_93fedc);
    GetModelId_4cfa50("fish2s", &g_93fee0);
    GetModelId_4cfa50("fish3single", &g_93fee4);
    GetModelId_4cfa50("fish3s", &gModelId_93fee8);
    GetModelId_4cfa50("turtle", &gModelId_93feec);
    GetModelId_4cfa50("dolphin", &gModelId_93fef0);
    GetModelId_4cfa50("shark", &g_93fef4);
    GetModelId_4cfa50("submarine", &g_93fef8);
    GetModelId_4cfa50("Esc_step", &gModelId_93fefc);
    GetModelId_4cfa50("Esc_step8", &gModelId_93ff00);
    GetModelId_4cfa50("lounge_wood_up", &gModelId_93ff04);
    GetModelId_4cfa50("lounge_towel_up", &gModelId_93ff08);
    GetModelId_4cfa50("lounge_wood_dn", &gModelId_93ff0c);
    GetModelId_4cfa50("lotion", &gModelId_93ff10);
    GetModelId_4cfa50("beachtowel01", &g_93ff14);
    GetModelId_4cfa50("beachtowel02", &gModelId_93ff18);
    GetModelId_4cfa50("beachtowel03", &g_93ff1c);
    GetModelId_4cfa50("beachtowel04", &g_93ff20);
    GetModelId_4cfa50("blimp_night", &g_93ff24);
    GetModelId_4cfa50("blimp_day", &gModelId_93ff28);
    GetModelId_4cfa50("yt_main_body", &g_93ff2c);
    GetModelId_4cfa50("yt_main_body2", &gModelId_93ff30);
    GetModelId_4cfa50("mil_samsite", &g_93ff34);
    GetModelId_4cfa50("samsite_SFXRF", &g_93ff38);
    GetModelId_4cfa50("traincross2", &gModelId_93ff3c);
    GetModelId_4cfa50("traincross1", &g_93ff40);
    GetModelId_4cfa50("MagnoCrane_03", &g_93ff44);
    GetModelId_4cfa50("TwrCrane_M_02", &g_93ff48);
    GetModelId_4cfa50("quarry_cranearm", &g_93ff4c);
    GetModelId_4cfa50("kmb_container_red", &gModel_93ff50);
    GetModelId_4cfa50("kmb_container_yel", &gModel_93ff54);
    GetModelId_4cfa50("kmb_container_blue", &gModel_93ff58);
    GetModelId_4cfa50("barrel4", &gModel_93ff5c);
    GetModelId_4cfa50("kmb_container_open", &gModel_93ff60);
    GetModelId_4cfa50("blockpallet", &gModel_93ff64);
    GetModelId_4cfa50("magnocrane5_SFS", &g_93ff68);
    GetModelId_4cfa50("kmb_deadarm", &g_93ff6c);
    GetModelId_4cfa50("kmb_deadleg", &gModelId_93ff70);
    GetModelId_4cfa50("kmb_deadhead", &gModelId_93ff74);
    GetModelId_4cfa50("kmb_deadtorso", &gModelId_93ff78);
    GetModelId_4cfa50("grasshouse", &gModelC);
    GetModelId_4cfa50("grassplant", &gModelId_93ff80);
    GetModelId_4cfa50("INDUS_MAGNET", &g_93ff88);
    GetModelId_4cfa50("CJ_PLAYER_HARNESS", &g_93ff84);
    GetModelId_4cfa50("dyn_quarryrock01", &gModel_93ff8c);
    GetModelId_4cfa50("dyn_quarryrock02", &gModel_93ff90);
    GetModelId_4cfa50("dyn_quarryrock03", &gModel_93ff94);
    GetModelId_4cfa50("KMB_ATM3", &gModelId_93ff98);
    GetModelId_4cfa50("dead_tied_cop", &gModel_93ff9c);
    GetModelId_4cfa50("bonyrd_windsock", &g_93ffa0);
    GetModelId_4cfa50("DYN_WREKING_BALL", &g_93ffa4);
    GetModelId_4cfa50("bomb", &gModelId_93ffa8);
    GetModelId_4cfa50("mini_magnet", &g_93ffc8);
    GetModelId_4cfa50("ab_carcass", &gModelId_93ffcc);
    GetModelId_4cfa50("wong_dish", &gModel_93ffac);
    GetModelId_4cfa50("CJ_BEAR_BOTTLE", &gModelId_93ffb0);
    GetModelId_4cfa50("CJ_CIGGY", &gModelId);
    GetModelId_4cfa50("CJ_TRAFFIC_LIGHT3", &g_93fd90);
    GetModelId_4cfa50("CJ_TRAFFIC_LIGHT4", &g_93fd94);
    GetModelId_4cfa50("CJ_TRAFFIC_LIGHT5", &g_93fd98);
    GetModelId_4cfa50("GAY_TRAFFIC_LIGHT", &g_93fd9c);
    GetModelId_4cfa50("imy_shash_wall", &g_93ffd0);
    GetModelId_4cfa50("flare", &g_93ffe8);
    GetModelId_4cfa50("hydralics", &gModel);
    GetModelId_4cfa50("stereo", &gModel_93fffc);
    GetModelId_4cfa50("BBALL_COL", &gModelA);
    GetModelId_4cfa50("k_poolballcue", &g_940004);
    GetModelId_4cfa50("punchbagnu", &gModelB);
    GetModelId_4cfa50("imy_bbox", &gModelD);
}

bool FileReadLine(FILE* f, char* buf, int size); // 0x548950
extern unsigned char gCarColours[][4];           // 0xbc5bc0: palette (r g b 255)
struct CUpgradeLinks_5d0 {
    void Add(short a, short b); // 0x4d16d0
};
extern CUpgradeLinks_5d0 gUpgradeLinks;            // 0xbc5e00
void AddWheelUpgrade_4d29e0(int cls, short model); // 0x4d29e0
extern int gWheelUpgradeCount[2];                  // 0xbc5bb0: 4 shorts, cleared as 2 ints (declcheck-ok)
static CModelInfoSlot* ModelByName_5d0(const char* name, int* id) {
    return (CModelInfoSlot*)GetModelInfoByName(name, id);
}

void* RwMalloc(size_t size, int hint);                                                    // 0x778660
void* RwImageCreate_836f30(int w, int h, int depth);                                      // 0x836f30
void RwImageFindRasterFormat_838b10(void* img, int type, int* w, int* h, int* d, int* f); // 0x838b10
void* RwRasterCreate_82fa80(int w, int h, int depth, int flags);                          // 0x82fa80
void RwRasterSetFromImage_838ae0(void* raster, void* img);                                // 0x838ae0
void RwImageDestroy_836f90(void* img);                                                    // 0x836f90
void RwFree_778680(void* p);                                                              // 0x778680
void* RwTextureCreate_828000(void* raster);                                               // 0x828000

// 2x2 RGBA texture of one colour (alpha 255), 4 bytes per pixel
// 0x5d0bb0
void Func_5d0bb0(unsigned char r, unsigned char g, unsigned char b) {
    void* img = RwImageCreate_836f30(2, 2, 0x20);
    unsigned char* px = (unsigned char*)RwMalloc(0x10, 0);
    unsigned char gv = g, bv = b, av = 0xff;
    px[0] = r;
    px[4] = r;
    px[8] = r;
    px[12] = r;
    px[1] = gv;
    px[5] = gv;
    px[9] = gv;
    px[13] = gv;
    px[2] = bv;
    px[6] = bv;
    px[10] = bv;
    px[14] = bv;
    px[3] = av;
    px[7] = av;
    px[11] = av;
    px[15] = av;
    *(unsigned char**)((char*)img + 0x14) = px;
    *(int*)((char*)img + 0x10) = 8;
    int w, h, d, f;
    RwImageFindRasterFormat_838b10(img, 4, &w, &h, &d, &f);
    void* raster = RwRasterCreate_82fa80(w, h, d, f);
    RwRasterSetFromImage_838ae0(raster, img);
    RwImageDestroy_836f90(img);
    RwFree_778680(px);
    unsigned char* tex = (unsigned char*)RwTextureCreate_828000(raster);
    tex[0x10] = 0x40;
}
// DATA\CARMODS.DAT: "link" pairs of linked upgrades, "mods" per vehicle (then hydraulics and stereo),
// "wheel" classes
// 0x5d0c70
void LoadCarMods_5d0c70() {
    int section = 0;
    char delims[4] = {' ', '\t', ',', 0};
    FILE* f = FileOpen("DATA\\CARMODS.DAT", "r");
    gWheelUpgradeCount[0] = 0;
    gWheelUpgradeCount[1] = 0;
    for (char* l = LoadLine(f); l; l = LoadLine(f)) {
        if (*l == '#' || !*l)
            continue;
        if (!section) {
            if (!strncmp("link", l, 4)) section = 1;
            else if (!strncmp("mods", l, 4)) section = 2;
            else if (!strncmp("wheel", l, 5)) section = 3;
            continue;
        }
        if (!strncmp("end", l, 3))
            section = 0;
        if (section == 1) {
            int a = -1, b = -1;
            char* t = strtok(l, delims);
            if (t) {
                ModelByName_5d0(t, &a)->SetupVehicleUpgradeFlags(t);
                t = strtok(0, delims);
                ModelByName_5d0(t, &b)->SetupVehicleUpgradeFlags(t);
                gUpgradeLinks.Add((short)a, (short)b);
            }
        } else if (section == 2) {
            char* t = strtok(l, delims);
            if (t) {
                int id = -1, n = 0;
                char* veh = (char*)ModelByName_5d0(t, &id);
                t = strtok(0, delims);
                while (t) {
                    ModelByName_5d0(t, &id)->SetupVehicleUpgradeFlags(t);
                    *(short*)(veh + 0x2d6 + n * 2) = (short)id;
                    n++;
                    t = strtok(0, delims);
                }
                ModelByName_5d0("hydralics", &id)->SetupVehicleUpgradeFlags("hydralics");
                *(short*)(veh + 0x2d6 + n * 2) = (short)id;
                ModelByName_5d0("stereo", &id)->SetupVehicleUpgradeFlags("stereo");
                *(short*)(veh + 0x2d8 + n * 2) = (short)id;
            }
        } else if (section == 3) {
            int cls, id = -1;
            sscanf(l, "%d", &cls);
            strtok(l, delims);
            for (char* t = strtok(0, delims); t; t = strtok(0, delims)) {
                ModelByName_5d0(t, &id)->SetupVehicleUpgradeFlags(t);
                AddWheelUpgrade_4d29e0(cls, (short)id);
            }
        }
    }
    FileClose(f);
}

// DATA\CARCOLS.DAT: "col" palette, "car" pairs and "car4" quads of colour indices per model
// 0x5d0f40
void LoadCarColours_5d0f40() {
    char line[0x400], name[64];
    int section = 0, n = 0;
    FILE* f = FileOpen("DATA\\CARCOLS.DAT", "r");
    while (FileReadLine(f, line, 0x400)) {
        int i = 0;
        while ((unsigned char)line[i] < 0x21 && line[i] && line[i] != '\n')
            i++;
        char* p = line + i;
        int k = i;
        while (line[k] != '\n' && line[k]) {
            if (line[k] == ',' || line[k] == '\r')
                line[k] = ' ';
            k++;
        }
        line[k] = 0;
        if (*p == '#' || !*p)
            continue;
        if (!section) {
            if (p[0] == 'c') {
                if (p[1] == 'o' && p[2] == 'l')
                    section = 1;
                else if (p[1] == 'a' && p[2] == 'r' && p[3] == '4')
                    section = 3;
                else if (p[1] == 'a' && p[2] == 'r')
                    section = 2;
            }
        } else if (p[0] == 'e' && p[1] == 'n' && p[2] == 'd')
            section = 0;
        else if (section == 1) {
            int r, g, b;
            sscanf(line, "%d %d %d", &r, &g, &b);
            gCarColours[n][0] = (unsigned char)r;
            gCarColours[n][1] = (unsigned char)g;
            gCarColours[n][2] = (unsigned char)b;
            gCarColours[n][3] = 0xff;
            n++;
        } else {
            int v[32];
            int got = section == 2
                          ? sscanf(line, "%s %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d", name, &v[0], &v[1], &v[2],
                                   &v[3], &v[4], &v[5], &v[6], &v[7], &v[8], &v[9], &v[10], &v[11], &v[12], &v[13], &v[14],
                                   &v[15])
                          : sscanf(line, "%s %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d "
                                         "%d %d %d %d %d %d",
                                   name, &v[0], &v[1], &v[2], &v[3], &v[4], &v[5], &v[6], &v[7], &v[8], &v[9], &v[10], &v[11],
                                   &v[12], &v[13], &v[14], &v[15], &v[16], &v[17], &v[18], &v[19], &v[20], &v[21], &v[22],
                                   &v[23], &v[24], &v[25], &v[26], &v[27], &v[28], &v[29], &v[30], &v[31]);
            char* mi = GetModelInfoByName(name, 0);
            int per = section == 2 ? 2 : 4;
            unsigned char cnt = (unsigned char)((got - 1) / per);
            mi[0x2d0] = cnt;
            for (int j = 0; j < cnt; j++) {
                mi[0x2b0 + j] = (char)v[j * per];
                mi[0x2b8 + j] = (char)v[j * per + 1];
                mi[0x2c0 + j] = per == 4 ? (char)v[j * per + 2] : 0;
                mi[0x2c8 + j] = per == 4 ? (char)v[j * per + 3] : 0;
            }
        }
    }
    FileClose(f);
}

// ped radio / prop class from the first two letters of the model name (B 1, W 2, I/O 3, H 4)
// 0x5d1360
char PedClassFromName_5d1360(const char* name) {
    for (int i = 0; i < 2; i++) {
        char c = name[i];
        if ((unsigned char)(c - 'a') < 0x1a)
            c -= 0x20;
        switch (c) {
            case 'B': return 1;
            case 'H': return 4;
            case 'I':
            case 'O': return 3;
            case 'W': return 2;
        }
    }
    return 0;
}

extern const char g_lit_8a3e08[]; // 0x8a3e08: mode string of FileOpen
void Func_450b90();               // 0x450b90

// path file: "path" opens a block of nodes ended by "end"; a header line "type id name" is followed
// by up to 12 node lines (type 0 ped, 1 car, 2 car in water) and then the next header
// 0x5d1440
void Func_5d1440(const char* path) {
    bool inPath = false;
    int idx = -1; // node index in the current path, -1 = expecting a header
    int type = 0;
    int id = 0;
    char buf[84];
    FILE* f = FileOpen(path, g_lit_8a3e08);
    char* line = LoadLine(f);
    while (line) {
        char c = line[0];
        if (c != 0 && c != '#') {
            if (inPath) {
                if (c == 'e' && line[1] == 'n' && line[2] == 'd') {
                    inPath = false;
                } else if (idx == -1) {
                    sscanf(line, "%d %d %s", &type, &id, buf);
                    idx = 0;
                } else {
                    if (type == 0)
                        LoadPedPathNode_5ce880(line, id, idx);
                    else if (type == 1 || type == 2)
                        LoadCarPathNode_5cea20(line, id, idx, type == 2);
                    if (++idx == 12)
                        idx = -1;
                }
            } else if (c == 'p' && line[1] == 'a' && line[2] == 't' && line[3] == 'h') {
                inPath = true;
                Func_450b90();
            }
        }
        line = LoadLine(f);
    }
    FileClose(f);
}

// cars line (vehicles.ide): "id model txd type handling gamename anims class frq flags comprules
// wheelid wheelfront wheelrear upgradeclass"; the txd's parent is "vehicle"
// 0x5d1570
int LoadVehicleObject_5d1570(const char* l) {
    float front = 1.0f, rear = 1.0f;
    int id = -1, upgrade = -1, frq, flags, comprules, wheel;
    char model[24], txd[24], type[8], handling[16], name[32], anims[16], cls[16];
    int vehTxd = FindTxdSlot("vehicle");
    if (vehTxd == -1)
        vehTxd = AddTxdSlot("vehicle");
    sscanf(l, "%d %s %s %s %s %s %s %s %d %d %x %d %f %f %d", &id, model, txd, type, handling, name, anims, cls,
           &frq, &flags, &comprules, &wheel, &front, &rear, &upgrade);
    char* m = AddVehicleModel_4d09d0(id);
    *(unsigned*)(m + 4) = HashKeyUpper(model);
    ((CModelInfoSlot*)m)->SetTexDictionary(txd);
    short slot = *(short*)(m + 0xa);
    CTxdDef_5d1* d = (gTxdPool->flags[slot] & 0x80) ? 0 : &gTxdPool->objects[slot];
    d->parent = (short)vehTxd;
    ((CClumpVirt_5ce*)m)->SetAnimFile(anims);
    for (char* p = name; *p;) { // the first character is left alone (sic)
        p++;
        if (*p == '_')
            *p = ' ';
    }
    strncpy(m + 0x32, name, 8);
    m[0x4e] = (char)flags;
    *(int*)(m + 0x54) = comprules;
    int* vtype = (int*)(m + 0x3c);
    float* wf = (float*)(m + 0x40);
    float* wr = (float*)(m + 0x44);
    short* wid = (short*)(m + 0x48);
    if (StrEq_5d1(type, "car")) {
        *vtype = 0;
        *wf = front;
        *wid = (short)wheel;
        *wr = rear;
    } else if (StrEq_5d1(type, "mtruck")) {
        *wid = (short)wheel;
        *vtype = 1;
        *wf = front;
        *wr = rear;
    } else if (StrEq_5d1(type, "quad")) {
        *wid = (short)wheel;
        *vtype = 2;
        *wf = front;
        *wr = rear;
    } else if (StrEq_5d1(type, "heli")) {
        *vtype = 3;
        *wf = front;
        *wid = (short)wheel;
        *wr = rear;
    } else if (StrEq_5d1(type, "plane")) {
        *wid = (short)wheel;
        *vtype = 4;
        *wf = front;
        *wr = rear;
    } else if (StrEq_5d1(type, "boat")) *vtype = 5;
    else if (StrEq_5d1(type, "train")) *vtype = 6;
    else if (StrEq_5d1(type, "f_heli")) *vtype = 3;
    else if (StrEq_5d1(type, "f_plane")) {
        *wf = 1.0f;
        *wid = (short)wheel;
        *vtype = 8;
        *wr = 1.0f;
    } else if (StrEq_5d1(type, "bike")) {
        *vtype = 9;
        *(float*)(m + 0x58) = (float)wheel;
        *wf = front;
        *wr = rear;
    } else if (StrEq_5d1(type, "bmx")) {
        *vtype = 10;
        *(float*)(m + 0x58) = (float)wheel;
        *wf = front;
        *wr = rear;
    } else if (StrEq_5d1(type, "trailer")) {
        *vtype = 0xb;
        *wf = front;
        *wid = (short)wheel;
        *wr = rear;
    }
    *(short*)(m + 0x4a) = gHandlingMgr.GetHandlingId(handling);
    m[0x4f] = (char)upgrade;
    static const char* const classes[] = {"normal", "poorfamily", "richfamily", "executive", "worker", "big",
                                          "taxi", "moped", "motorbike", "leisureboat", "workerboat", "bicycle"};
    for (int i = 0; i < 12; i++)
        if (StrEq_5d1(cls, classes[i])) {
            m[0x4d] = (char)i;
            *(short*)(m + 0x52) = (short)frq;
            return id;
        }
    if (StrEq_5d1(cls, "ignore")) {
        m[0x4d] = (char)0xff;
        return id;
    }
    *(short*)(m + 0x52) = (short)frq;
    return id;
}

char* AddPedModel_4d0a10(int id);                    // 0x4d0a10
extern int g_bc6120;                                 // 0xbc6120: anim groups in use
const char* AnimGroupName(int i);                    // 0x4ddb70
extern char gColModel_9e0970[0x30];                  // 0x9e0970
int FindPedType_6250f0(const char* name);            // 0x6250f0
unsigned short FindPedStat_625270(const char* name); // 0x625270
char PedClassFromName_5d1360(const char* name);      // 0x5d1360
int FindVoiceType_4eeb20(const char* name);          // 0x4eeb20
int FindVoice_4eeb80(const char* name, short type);  // 0x4eeb80
// peds line: "id model txd pedtype stat animgroup cars1 cars2 anims radio1 radio2 voicetype voice1 voice2"
// 0x5d1e20
int LoadPedObject_5d1e20(const char* l) {
    char model[24], txd[24], type[24], stat[24], group[24], anims[16], voiceType[20], voice1[60], voice2[60];
    int id = -1, cars1, cars2, radio1, radio2;
    int groups = g_bc6120;
    sscanf(l, "%d %s %s %s %s %s %x %x %s %d %d %s %s %s", &id, model, txd, type, stat, group, &cars1, &cars2,
           anims, &radio1, &radio2, voiceType, voice1, voice2);
    char* m = AddPedModel_4d0a10(id);
    *(unsigned*)(m + 4) = HashKeyUpper(model);
    ((CModelInfoSlot*)m)->SetTexDictionary(txd);
    ((CClumpVirt_5ce*)m)->SetAnimFile(anims);
    ((CModelInfoSlot*)m)->SetColModel(gColModel_9e0970, false);
    *(int*)(m + 0x28) = FindPedType_6250f0(type);
    *(int*)(m + 0x2c) = FindPedStat_625270(stat);
    int g = groups;
    for (int i = 0; i < g_bc6120; i++)
        if (!strcmp(group, AnimGroupName(i))) {
            g = i;
            break;
        }
    *(int*)(m + 0x24) = g;
    *(short*)(m + 0x30) = (short)cars1;
    *(short*)(m + 0x32) = (short)cars2;
    m[0x38] = (char)(radio1 + 1);
    m[0x39] = (char)(radio2 + 1);
    m[0x3a] = PedClassFromName_5d1360(model);
    short vt = (short)FindVoiceType_4eeb20(voiceType);
    *(short*)(m + 0x3c) = vt;
    *(short*)(m + 0x3e) = (short)FindVoice_4eeb80(voice1, vt);
    *(short*)(m + 0x40) = (short)FindVoice_4eeb80(voice2, vt);
    *(short*)(m + 0x42) = *(short*)(m + 0x3e);
    return id;
}

struct C2dEffectStore_5d2 {
    int count;
    char effects[1][0x40];
};
C2dEffectStore_5d2* Get2dEffectStore();                  // 0x4cfac0
void* RwTextureRead(const char* name, const char* mask); // 0x828300 (RenderWare)
void* RwMalloc(size_t size, int hint);                   // 0x778660
extern char* gModelInfoPtrs_5d2[20000];                  // 0xb12818
void PushCurrentTxd();                                   // 0x765cd0
void PopCurrentTxd();                                    // 0x765ce0
void SetCurrentTxd(int slot);                            // 0x766020
static const char* CopyQuoted_5d2(const char* p, char* out) {
    while (*p++ != '"');
    while (*p != '"')
        *out++ = *p++;
    *out = 0;
    return p + 1;
}
// txdp line: "child parent" (both slots created when missing)
// 0x5d1fc0
void LoadTxdParent_5d1fc0(const char* l) {
    char child[32], parent[32];
    sscanf(l, "%s %s", child, parent);
    int c = FindTxdSlot(child);
    if (c == -1)
        c = AddTxdSlot(child);
    int p = FindTxdSlot(parent);
    if (p == -1)
        p = AddTxdSlot(parent);
    CTxdDef_5d1* d = (gTxdPool->flags[c] & 0x80) ? 0 : &gTxdPool->objects[c];
    d->parent = (short)p;
}

// 2dfx line: "id x y z type ..." appends a 0x40-byte 2d effect to the model (lights, particles,
// ped attractors, enter/exits, road signs, triggers, cover points, escalators)
// 0x5d2050
void Load2dEffect_5d2050(const char* l) {
    int id, type;
    float x, y, z;
    sscanf(l, "%d %f %f %f %d", &id, &x, &y, &z, &type);
    PushCurrentTxd();
    SetCurrentTxd(FindTxdSlot("particle"));
    char* mi = gModelInfoPtrs_5d2[id];
    C2dEffectStore_5d2* st = Get2dEffectStore();
    char* fx = st->effects[st->count++];
    ((CModelInfoSlot*)mi)->Add2dEffect(fx);
    *(float*)(fx + 0) = x;
    *(float*)(fx + 4) = y;
    *(float*)(fx + 8) = z;
    fx[0xc] = (char)type;
    int a, b, c, d, e, g, h, k, m, n, o, q;
    switch (type) {
        case 0: { // light
            int t;
            char corona[0x80], shadow[0x80];
            sscanf(l, "%d %f %f %f %d %d %d %d %d", &id, &x, &y, &z, &t, &a, &b, &c, &d);
            const char* p = CopyQuoted_5d2(l, corona);
            p = CopyQuoted_5d2(p, shadow);
            int flags;
            sscanf(p, "%f %f %f %f %d %d %d %d %d %d %d %d %d", (float*)(fx + 0x14), (float*)(fx + 0x18),
                   (float*)(fx + 0x1c), (float*)(fx + 0x20), &e, &g, &h, &k, &flags, &m, &n, &o, &q);
            fx[0x10] = (char)a;
            fx[0x11] = (char)b;
            fx[0x13] = (char)d;
            fx[0x29] = (char)e;
            fx[0x12] = (char)c;
            fx[0x27] = (char)h;
            fx[0x28] = (char)k;
            fx[0x26] = (char)g;
            *(short*)(fx + 0x24) = (short)flags;
            fx[0x2a] = (char)m;
            fx[0x2b] = (char)n;
            fx[0x2c] = (char)o;
            fx[0x2d] = (char)q;
            *(void**)(fx + 0x30) = RwTextureRead(corona, 0);
            *(void**)(fx + 0x34) = RwTextureRead(shadow, 0);
            if (flags & 4)
                *(unsigned short*)(fx + 0x24) &= 0xfffd;
            break;
        }
        case 1: // particle
            sscanf(l, "%d %f %f %f %d %s", &id, &x, &y, &z, &type, fx + 0x10);
            break;
        case 3: { // ped attractor
            char script[0x80];
            sscanf(l, "%d %f %f %f %d %d %f %f %f %f %f %f %f %f %f %d %d %s", &id, &x, &y, &z, &type, &a,
                   (float*)(fx + 0x10), (float*)(fx + 0x14), (float*)(fx + 0x18), (float*)(fx + 0x1c),
                   (float*)(fx + 0x20), (float*)(fx + 0x24), (float*)(fx + 0x28), (float*)(fx + 0x2c),
                   (float*)(fx + 0x30), &b, &c, script);
            fx[0x34] = (char)a;
            strcpy(fx + 0x38, script);
            fx[0x35] = (char)b;
            fx[0x36] = (char)c;
            break;
        }
        case 5: { // sun glare / road sign? (0x40 of small ints)
            float f8, f3c, f2c;
            int v[28];
            int s5c, s60, a4 = -1, i94 = 0x32;
            for (int i = 0; i < 28; i++)
                v[i] = -1;
            sscanf(l, "%d %f %f %f %d %d %f %f %f %f %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d  %d %d %d %d  %d "
                      "%d %d %d  %d %d %d %d",
                   &id, &x, &y, &z, &type, (int*)(fx + 0x10), &f8, &f3c, &f2c, (int*)(fx + 0x30), &s5c, &s60, &a4,
                   &i94, &v[0], &v[1], &v[2], &v[3], &v[4], &v[5], &v[6], &v[7], &v[8], &v[9], &v[10], &v[11],
                   &v[12], &v[13], &v[14], &v[15], &v[16], &v[17], &v[18], &v[19], &v[20], &v[21], &v[22], &v[23]);
            fx[0x12] = (char)(int)f8;
            fx[0x13] = (char)(int)f3c;
            fx[0x2e] = (char)s60;
            fx[0x16] = (char)v[0];
            fx[0x15] = (char)s5c;
            fx[0x14] = (char)(int)f2c;
            fx[0x11] = (char)a4;
            fx[0x2f] = (char)i94;
            static const unsigned char off[23] = {0x17, 0x1a, 0x1b, 0x18, 0x19, 0x1c, 0x1d, 0x20, 0x21, 0x1e, 0x1f,
                                                  0x22, 0x25, 0x28, 0x2b, 0x23, 0x26, 0x29, 0x2c, 0x24, 0x27, 0x2a, 0x2d};
            for (int i = 0; i < 23; i++)
                fx[off[i]] = (char)v[i + 1];
            break;
        }
        case 6: { // enter / exit
            int s60, c5c, i2c;
            char name[20]; // the original has 0x14 bytes (ebp-0x70..-0x5c) for this %s
            sscanf(l, "%d %f %f %f %d %f %f %f %f %f %f %f %d %d %s %d", &id, &x, &y, &z, &type, (float*)(fx + 0x10),
                   (float*)(fx + 0x14), (float*)(fx + 0x18), (float*)(fx + 0x1c), (float*)(fx + 0x20),
                   (float*)(fx + 0x24), (float*)(fx + 0x28), &s60, &c5c, name, &i2c);
            *(short*)(fx + 0x2c) = (short)s60;
            fx[0x2e] = (char)c5c;
            fx[0x2f] = (char)i2c;
            strncpy(fx + 0x30, name, 8);
            break;
        }
        case 7: { // road sign: four 16-character lines
            float f[5];
            int fl;
            char t[4][0x24];
            for (int i = 0; i < 4; i++) {
                memset(t[i], 0, sizeof t[i]);
                t[i][0] = ' ';
            }
            sscanf(l, "%d %f %f %f %d %f %f %f %f %f %d %s %s %s %s", &id, &x, &y, &z, &type, &f[0], &f[1], &f[2],
                   &f[3], &f[4], &fl, t[0], t[1], t[2], t[3]);
            for (int i = 0; i < 5; i++)
                ((float*)(fx + 0x10))[i] = f[i];
            *(short*)(fx + 0x24) = (short)fl;
            char* txt = (char*)RwMalloc(0x40, 0);
            *(char**)(fx + 0x28) = txt;
            for (int i = 0; i < 4; i++)
                memcpy(txt + i * 0x10, t[i], 0x10);
            *(int*)(fx + 0x2c) = 0;
            break;
        }
        case 8: // trigger
            sscanf(l, "%d %f %f %f %d %d", &id, &x, &y, &z, &type, &a);
            *(int*)(fx + 0x10) = a;
            break;
        case 9: { // cover point
            float f1, f2;
            int ch;
            sscanf(l, "%d %f %f %f %d %f %f %d", &id, &x, &y, &z, &type, &f1, &f2, &ch);
            *(float*)(fx + 0x10) = f1;
            *(float*)(fx + 0x14) = f2;
            fx[0x18] = (char)ch;
            break;
        }
        case 10: { // escalator
            float f[9];
            int dir;
            sscanf(l, "%d %f %f %f %d %f %f %f %f %f %f %f %f %f %d", &id, &x, &y, &z, &type, &f[0], &f[1], &f[2],
                   &f[3], &f[4], &f[5], &f[6], &f[7], &f[8], &dir);
            for (int i = 0; i < 9; i++)
                ((float*)(fx + 0x10))[i] = f[i];
            fx[0x34] = dir != 0;
            break;
        }
    }
    PopCurrentTxd();
}

struct CStreamingInfo_5d2 {
    bool GetCdPosnAndSize(int* pos, int* size); // 0x407780
    void SetCdPosnAndSize(int pos, int size);   // 0x4077c0
    short next, prev, nextOnCd;
    unsigned char flags, img;
    int cdOffset, cdSize;
    unsigned char loadState;
    char pad[3];
};
extern CStreamingInfo_5d2 gStreamingInfo[26316]; // 0x95c8a0
struct CImgSlot_5d2 {
    char name[0x28];
    char notPlayer;
    char pad[3];
    int handle;
};
extern CImgSlot_5d2 gImgs[8]; // 0x95c4d0
struct CDirEntry_5d2 {
    unsigned offset;
    unsigned short streamingSize, sizeInArchive;
    char name[24];
};
struct CArray32b_5d2 {
    void Add(const CDirEntry_5d2* e); // 0x541c30
};
extern CArray32b_5d2* gUnknownDffs_95c4c8;                 // 0x95c4c8: directory entries without a model
extern CStreamedScripts gStreamedScripts_abf4d0;           // 0xabf4d0
extern int g_95c874_5d2;                                   // 0x95c874
extern int g_95c878_5d2[5];                                // 0x95c878
extern unsigned g_95c850_5d2;                              // 0x95c850: size of GTA3.IMG (bytes, then sectors)
extern int g_95c84c_5d2;                                   // 0x95c84c
extern int gMaxEntrySize;                                  // 0x95c88c: largest entry (sectors)
DWORD GetFileSizeSlot0();                                  // 0x4063e0
void AddVehicleRemapTxd_4d36b0(const char* txd, int slot); // 0x4d36b0
int FindColSlot_41b0e0(const char*);                       // 0x41b0e0
int AddColSlot_41bed0(const char* name);                   // 0x41bed0
int FindIplSlot(const char* name);                         // 0x404ba0
int AddIplSlot_405b90(const char* name);                   // 0x405b90
int RegisterAnimBlock(const char* name);                   // 0x4ddfe0
int RegisterCarRecording_45e5b0(const char* name);         // 0x45e5b0
int AddEntryExit(float x, float y, float z, float angle, float w, float h, float, float ex, float ey,
                 float ez, float eangle, char area, unsigned flags, char c1, char c2, int c3, char c4,
                 const char* name); // 0x442610
struct CEntryExitPool_5d2 {
    char* objects;
    unsigned char* flags;
};
extern CEntryExitPool_5d2* gEntryExits; // 0x9e22b0
// enex line: "x y z angle w h unused ex ey ez eangle area flags "name" c1 c2 c3 c4"
// 0x5d2980
void LoadEntryExit_5d2980(const char* l) {
    float x, y, z, angle, w, h, unused, ex, ey, ez, eangle;
    int area, c1, c2 = 0, c3 = 0x18, c4 = 2;
    unsigned flags;
    char name[80];
    sscanf(l, "%f %f %f %f %f %f %f %f %f %f %f %d %d %s %d %d %d %d", &x, &y, &z, &angle, &w, &h, &unused, &ex,
           &ey, &ez, &eangle, &area, &flags, name, &c1, &c4, &c2, &c3);
    char* q = strrchr(name, '"');
    const char* n = 0;
    if (q) {
        *q = 0;
        n = name + 1;
    }
    int i = AddEntryExit(x, y, z, angle, w, h, unused, ex, ey, ez, eangle, (char)area, flags, (char)c1,
                         (char)c2, c3, (char)c4, n);
    char* e = (gEntryExits->flags[i] & 0x80) ? 0 : gEntryExits->objects + i * 0x3c;
    for (unsigned bit = 1; bit <= 0x80; bit <<= 1)
        if (flags & bit)
            *(unsigned short*)(e + 0x30) |= bit;
}

struct CBox_5d2b {
    void Set(const CVector& mn, const CVector& mx); // 0x40ffa0
    CVector min, max;
};
void AddTimeCycleBox(const CBox_5d2b* box, short farClip, int extraColour, float strength, float falloff,
                     float lodDistMult); // 0x578960
// tcyc line: "x1 y1 z1 x2 y2 z2 farclip extracolour strength falloff [unused lodmult]"
// 0x5d2b10
void LoadTimeCycleModifier_5d2b10(const char* l) {
    CVector a, b;
    int farClip, extra;
    float strength, falloff = 100.0f, unused = 1.0f, lodMult = 1.0f;
    CBox_5d2b box;
    if (sscanf(l, "%f %f %f %f %f %f %d %d %f %f %f %f", &a.x, &a.y, &a.z, &b.x, &b.y, &b.z, &farClip, &extra,
               &strength, &falloff, &unused, &lodMult) < 12)
        lodMult = unused;
    CVector mx = b, mn = a;
    box.Set(mn, mx);
    AddTimeCycleBox(&box, (short)farClip, extra, strength, falloff, lodMult);
}

// reads the directories of the not-player images: each entry becomes the streaming info of its
// model / txd / col / ipl / dat / ifp / rrr / scm id (entries of unknown dffs are kept apart)
// 0x5d2be0
void LoadCdDirectory_5d2be0() {
    g_95c874_5d2 = 0;
    for (int i = 0; i < 5; i++)
        g_95c878_5d2[i] = -1;
    g_95c850_5d2 = GetFileSizeSlot0();
    for (int img = 0; img < 8 && gImgs[img].name[0]; img++) {
        if (!gImgs[img].notPlayer)
            continue;
        FILE* f = FileOpen(gImgs[img].name, "rb");
        if ((intptr_t)f <= 0)
            continue;
        char ver[5] = {0};
        int count;
        FileRead(f, ver, 4);
        FileRead(f, &count, 4);
        int prev = -1;
        while (count) {
            count--;
            CDirEntry_5d2 e;
            FileRead(f, &e, 0x20);
            if (gMaxEntrySize < (int)e.streamingSize)
                gMaxEntrySize = e.streamingSize;
            e.name[23] = 0;
            char* dot = strchr(e.name, '.');
            int id;
            if (!dot || dot - e.name > 0x14) {
                prev = -1;
                continue;
            }
            char* ext = dot + 1;
            *dot = 0;
            if (!_strnicmp(ext, "DFF", 3)) {
                if (!GetModelInfoByName(e.name, &id)) {
                    e.offset |= img << 0x18;
                    gUnknownDffs_95c4c8->Add(&e);
                    prev = -1;
                    continue;
                }
            } else if (!_strnicmp(ext, "TXD", 3)) {
                id = FindTxdSlot(e.name);
                if (id == -1) {
                    id = AddTxdSlot(e.name);
                    AddVehicleRemapTxd_4d36b0(e.name, id);
                }
                id += 20000;
            } else if (!_strnicmp(ext, "COL", 3)) {
                id = FindColSlot_41b0e0(e.name);
                if (id == -1)
                    id = AddColSlot_41bed0(e.name);
                id += 25000;
            } else if (!_strnicmp(ext, "IPL", 3)) {
                id = FindIplSlot(e.name);
                if (id == -1)
                    id = AddIplSlot_405b90(e.name);
                id += 0x62a7;
            } else if (!_strnicmp(ext, "DAT", 3)) {
                sscanf(e.name + 5, "%d", &id);
                id += 0x63a7;
            } else if (!_strnicmp(ext, "IFP", 3))
                id = RegisterAnimBlock(e.name) + 0x63e7;
            else if (!_strnicmp(ext, "RRR", 3))
                id = RegisterCarRecording_45e5b0(e.name) + 0x649b;
            else if (!_strnicmp(ext, "SCM", 3))
                id = gStreamedScripts_abf4d0.RegisterScript(e.name) + 0x6676;
            else {
                *dot = '.';
                prev = -1;
                continue;
            }
            int pos, size;
            if (gStreamingInfo[id].GetCdPosnAndSize(&pos, &size)) {
                prev = -1; // already in another image
                continue;
            }
            gStreamingInfo[id].img = (unsigned char)img;
            if (e.sizeInArchive)
                e.streamingSize = e.sizeInArchive;
            gStreamingInfo[id].SetCdPosnAndSize(e.offset, e.streamingSize);
            gStreamingInfo[id].flags = 0;
            if (prev != -1)
                gStreamingInfo[prev].nextOnCd = (short)id;
            prev = id;
        }
        FileClose(f);
    }
    g_95c850_5d2 >>= 0xb;
    g_95c84c_5d2 = 0;
}

// an IDE file: objs, tobj, weap, hier, anim, cars, peds, path, 2dfx, txdp sections ("end" closes)
// 0x5d3070
void LoadObjectTypes_5d3070(const char* file) {
    int node = -1, section = 0, pathType, pathId = 0;
    int maxId = -1, minId = 0x7ffffff;
    FILE* f = FileOpen(file, "rb");
    for (char* l = LoadLine(f); l; l = LoadLine(f)) {
        if (!*l || *l == '#')
            continue;
        if (!section) {
            if (!strncmp(l, "objs", 4)) section = 1;
            else if (!strncmp(l, "tobj", 4)) section = 3;
            else if (!strncmp(l, "weap", 4)) section = 4;
            else if (!strncmp(l, "hier", 4)) section = 5;
            else if (!strncmp(l, "anim", 4)) section = 6;
            else if (!strncmp(l, "cars", 4)) section = 7;
            else if (!strncmp(l, "peds", 4)) section = 8;
            else if (!strncmp(l, "path", 4)) section = 9;
            else if (!strncmp(l, "2dfx", 4)) section = 10;
            else if (!strncmp(l, "txdp", 4)) section = 11;
            continue;
        }
        if (l[0] == 'e' && l[1] == 'n' && l[2] == 'd') {
            section = 0;
            continue;
        }
        int id;
        switch (section) {
            case 1: id = LoadObject_5ce340(l); break;
            case 3: id = LoadTimeObject_5ce4a0(l); break;
            case 4: id = LoadWeaponObject_5ce640(l); break;
            case 5: id = LoadClumpObject_5ce6c0(l); break;
            case 6: id = LoadAnimatedClump_5ce740(l); break;
            case 7: id = LoadVehicleObject_5d1570(l); break;
            case 8: id = LoadPedObject_5d1e20(l); break;
            case 9:
                if (node == -1) {
                    pathId = LoadPathHeader_5ce850(l, &pathType);
                    node = 0;
                } else {
                    if (pathType == 0)
                        LoadPedPathNode_5ce880(l, pathId, node);
                    else if (pathType == 1 || pathType == 2)
                        LoadCarPathNode_5cea20(l, pathId, node, pathType == 2);
                    if (++node == 0xc)
                        node = -1;
                }
                continue;
            case 10: Load2dEffect_5d2050(l); continue;
            case 11: LoadTxdParent_5d1fc0(l); continue;
            default: continue;
        }
        if (id != -1) {
            if (maxId < id)
                maxId = id;
            if (id < minId)
                minId = id;
        }
    }
    FileClose(f);
}

void LoadCarColours_5d0f40();                                       // 0x5d0f40: carcols.dat
void LoadCarMods_5d0c70();                                          // 0x5d0c70: carmods.dat
void LoadVehicleExtras();                                           // 0x4d2a60
void LoadingScreenStep();                                           // 0x59d660
void* RwTexDictionaryFindNamedTexture(void* txd, const char* name); // 0x828230 (RenderWare)
void Func_5f1950();                                                 // 0x5f1950
extern void* gVehicleTxd_bc5dc4;                                    // 0xbc5dc4
extern void* g_bc5dc8;                                              // 0xbc5dc8
extern void* g_bc5dcc;                                              // 0xbc5dcc
struct CPoolRaw_5d3 {
    void* objects;
    unsigned char* flags;
    int size;
    int firstFree;
    bool ownsArrays;
};
extern CPoolRaw_5d3* gVehicleStructPool; // 0xbc5bbc: 50 x 0x314
struct CStreamingInfo2_5d3 {
    void Init(); // 0x407630
    char b[0x14];
};
struct CArray32_5d3 {
    CArray32_5d3(int capacity); // 0x541bb0
    char b[0x10];
};
extern CStreamedScripts gStreamedScripts2_abf4d0; // 0xabf4d0
extern CIdList gLoadedVehicles;                   // 0x95c80c
struct CStreamListNode_5d3 {
    short ids[2];
    char pad[0x10];
}; // 0x14, list sentinels
// the four list sentinels at 0x9dd040 are gStreamingInfo[26312..26315]: one name (no alias assumption)
extern void* gStreamingInfoBase;   // 0x9dd090
extern void* gLoadedList;          // 0x95c848
extern void* g_95c844;             // 0x95c844
extern void* gRequestedListHead;   // 0x95c840
extern void* gRequestedListTail;   // 0x95c83c
extern int g_95c788_5d3;           // 0x95c788
extern int g_95c784_5d3;           // 0x95c784
extern char gIplLoadingDisabled;   // 0x95c796
extern int gMemoryUsed;            // 0x95c898
extern int gChannelError;          // 0x95c780
extern char gLoadingBigModel[4];   // 0x95c4cc
extern int g_95c6d0_5d3;           // 0x95c6d0
extern int g_95c768_5d3;           // 0x95c768
extern int gChannels[16];          // 0x95c650
extern int g_95c6e8[16];           // 0x95c6e8
extern int gNumPedModels;          // 0x95c79c
extern int gPedModelSlots[8];      // 0x95c7e8
extern int gGroupCursor[18];       // 0x95c7a0
extern CArray32_5d3* g_95c4c8_5d3; // 0x95c4c8
extern int g_95c808;               // 0x95c808
extern short gGangPedsLoaded;      // 0x95c798
extern int g_95c790_5d3;           // 0x95c790
extern int gNumPriorityRequests;   // 0x95c78c
extern char* gStreamingBuffers;    // 0x95c890: two streaming buffers
extern char* g_95c894_5d3;         // 0x95c894
extern int g_914074;               // 0x914074
extern int g_914078;               // 0x914078
extern int g_9dd094_5d3;           // 0x9dd094
struct CLinkNode_5d3 {
    void* item;
    CLinkNode_5d3* prev;
    CLinkNode_5d3* next;
};
struct CLinkList_5d3 {
    CLinkNode_5d3 usedHead, usedTail, freeHead, freeTail;
    CLinkNode_5d3* nodes;
};
extern CLinkList_5d3 gRwObjectList;                   // 0x9dd0b8
void* RwMallocAlign(int size, int align, int unused); // 0x778710
void LoadCdDirectory_5d2be0();                        // 0x5d2be0
struct CModelVirt2_5d3 {
    virtual void v0();
    virtual char* AsAtomic();
};
void* LoadObjectInstance(const char* line);                       // 0x548620: inst line -> entity
void LoadZone_5cf110(const char* l);                              // 0x5cf110
void LoadCullZone_5cf1a0(const char* l);                          // 0x5cf1a0
void LoadOcclusionVolume_5cf2e0(const char* l, const char* file); // 0x5cf2e0
void LoadGarage_5cebe0(const char* l);                            // 0x5cebe0
void LoadEntryExit_5d2980(const char* l);                         // 0x5d2980
void LoadPickup_5cee20(const char* l);                            // 0x5cee20
void LoadCarGenerator_5cedc0(const char* l, int ipl);             // 0x5cedc0
void LoadStuntJump_5cec80(const char* l);                         // 0x5cec80
void LoadTimeCycleModifier_5d2b10(const char* l);                 // 0x5d2b10
void LoadAudioZone_5cf3d0(const char* l);                         // 0x5cf3d0
int NewLodArray_404810(int count);                                // 0x404810
void** GetLodArray_404850(int slot);                              // 0x404850
void* SetupIplEntities(const char* file, int lod, void** end);    // 0x404f00
void Func_5cf8a0(void* p);                                        // 0x5cf8a0
void RemoveRelatedIpls(int lod);                                  // 0x405210
extern int gNumInstances;                                         // 0xc590f0
extern void* gInstances[];                                        // 0xc590f8
// a text IPL: inst (entities), zone, cull, occl, path, grge, enex, pick, cars, jump, tcyc, auzo
// sections; the entities are linked to their lods afterwards
// 0x5d3370
void LoadScene_5d3370(const char* file) {
    int section = 0, node = -1, pathType;
    gNumInstances = 0;
    FILE* f = FileOpen(file, "rb");
    for (char* l = LoadLine(f); l; l = LoadLine(f)) {
        char c = *l;
        if (!c || c == '#')
            continue;
        if (!section) {
            if (c == 'i' && l[1] == 'n' && l[2] == 's' && l[3] == 't')
                section = 2;
            if (c == 'm' && l[1] == 'u' && l[2] == 'l' && l[3] == 't') section = 3;
            else if (c == 'z' && l[1] == 'o' && l[2] == 'n' && l[3] == 'e') section = 4;
            else if (c == 'c' && l[1] == 'u' && l[2] == 'l' && l[3] == 'l') section = 5;
            else if (c == 'p' && l[1] == 'a' && l[2] == 't' && l[3] == 'h') section = 1;
            else if (c == 'o' && l[1] == 'c' && l[2] == 'c' && l[3] == 'l') section = 6;
            else if (c == 'g' && l[1] == 'r' && l[2] == 'g' && l[3] == 'e') section = 8;
            else if (c == 'e' && l[1] == 'n' && l[2] == 'e' && l[3] == 'x') section = 9;
            else if (c == 'p' && l[1] == 'i' && l[2] == 'c' && l[3] == 'k') section = 10;
            else if (c == 'c' && l[1] == 'a' && l[2] == 'r' && l[3] == 's') section = 0xb;
            else if (c == 'j' && l[1] == 'u' && l[2] == 'm' && l[3] == 'p') section = 0xc;
            else if (c == 't' && l[1] == 'c' && l[2] == 'y' && l[3] == 'c') section = 0xd;
            else if (c == 'a' && l[1] == 'u' && l[2] == 'z' && l[3] == 'o') section = 0xe;
            continue;
        }
        if (c == 'e' && l[1] == 'n' && l[2] == 'd') {
            section = 0;
            continue;
        }
        switch (section) {
            case 2: gInstances[gNumInstances++] = LoadObjectInstance(l); break;
            case 4: LoadZone_5cf110(l); break;
            case 5: LoadCullZone_5cf1a0(l); break;
            case 6: LoadOcclusionVolume_5cf2e0(l, file); break;
            case 7:
                if (node == -1) {
                    LoadPathHeader_5ce850(l, &pathType);
                    node = 0;
                } else {
                    if (pathType == 0)
                        LoadPedPathNode_5ce880(l, -1, node);
                    else if (pathType == 1 || pathType == 2)
                        LoadCarPathNode_5cea20(l, -1, node, pathType == 2);
                    if (++node == 0xc)
                        node = -1;
                }
                break;
            case 8: LoadGarage_5cebe0(l); break;
            case 9: LoadEntryExit_5d2980(l); break;
            case 10: LoadPickup_5cee20(l); break;
            case 0xb: LoadCarGenerator_5cedc0(l, 0); break;
            case 0xc: LoadStuntJump_5cec80(l); break;
            case 0xd: LoadTimeCycleModifier_5d2b10(l); break;
            case 0xe: LoadAudioZone_5cf3d0(l); break;
        }
        if (section == 1) // sic: a "path" section ends the file
            break;
    }
    FileClose(f);
    int lod = -1;
    int n = gNumInstances;
    if (n > 0) {
        lod = NewLodArray_404810(n);
        void** a = GetLodArray_404850(lod);
        for (int i = 0; i < gNumInstances; i++)
            a[i] = gInstances[i];
        n = gNumInstances;
    }
    Func_5cf8a0(SetupIplEntities(file, lod, &gInstances[n]));
    RemoveRelatedIpls(lod);
}

// CStreaming init: the streaming infos (models, txds, ...), loaded state of what is already in memory,
// the request lists, the cd directory, the two streaming buffers and the link list
// 0x5d3740
void Func_5d3740() {
    for (int i = 0; i < 26316; i++)
        ((CStreamingInfo2_5d3*)&gStreamingInfo[i])->Init();
    gStreamingInfo[26312 + 0].prev = -1;
    gStreamingInfo[26312 + 0].next = 0x66c9;
    gStreamingInfo[26312 + 1].prev = 0x66c8;
    gStreamingInfo[26312 + 1].next = -1;
    gStreamingInfo[26312 + 2].prev = -1;
    gStreamingInfo[26312 + 2].next = 0x66cb;
    gStreamingInfo[26312 + 3].prev = 0x66ca;
    gStreamingInfo[26312 + 3].next = -1;
    gStreamingInfoBase = gStreamingInfo;
    gLoadedList = &gStreamingInfo[26312 + 0];
    g_95c844 = &gStreamingInfo[26312 + 1];
    gRequestedListHead = &gStreamingInfo[26312 + 2];
    gRequestedListTail = &gStreamingInfo[26312 + 3];
    g_95c788_5d3 = 0;
    g_95c784_5d3 = 0;
    for (int i = 0; i < 8; i++)
        gStreamingInfo[374 + i].loadState = 1; // 0x95e5e8 + i*0x14: one name for the array (no alias assumption)
    gMaxEntrySize = 0;
    gIplLoadingDisabled = 0;
    gMemoryUsed = 0;
    gChannelError = -1;
    gLoadingBigModel[0] = 0;
    gLoadingBigModel[3] = 1;
    gLoadingBigModel[2] = 0;
    gLoadingBigModel[1] = 0;
    g_95c6d0_5d3 = 0;
    g_95c768_5d3 = 0;
    for (int i = 0; i < 16; i++) {
        gChannels[i] = -1;
        g_95c6e8[i] = -1;
    }
    for (int i = 0; i < 20000; i++) {
        CModelVirt2_5d3* m = (CModelVirt2_5d3*)gModelInfos_5d3[i];
        if (m && ((CBaseModelInfo*)m)->m_pRwObject) { // the table holds model infos; +0x1c is their rw object
            char* a = m->AsAtomic();
            gStreamingInfo[i].flags = 0;
            gStreamingInfo[i].flags |= 2;
            gStreamingInfo[i].loadState = 1;
            if (a)
                a[0xc] = (char)0xff;
        }
    }
    for (int i = 0; i < 5000; i++) {
        CTxdDef_5d1* d = (gTxdPool->flags[i] & 0x80) ? 0 : &gTxdPool->objects[i];
        if (d && d->txd)
            gStreamingInfo[20000 + i].loadState = 1;
    }
    gLoadedVehicles.Clear();
    gNumPedModels = 0;
    for (int i = 0; i < 8; i++)
        gPedModelSlots[i] = -1;
    for (int i = 0; i < 18; i++)
        gGroupCursor[i] = 0;
    g_95c4c8_5d3 = new CArray32_5d3(0x226);
    g_95c808 = -1;
    gGangPedsLoaded = 0;
    g_95c790_5d3 = -1;
    gNumPriorityRequests = 0;
    gStreamedScripts2_abf4d0.Init();
    LoadCdDirectory_5d2be0();
    if (gMaxEntrySize & 1)
        gMaxEntrySize++;
    gStreamingBuffers = (char*)RwMallocAlign(gMaxEntrySize << 0xb, 0x800, 0);
    gMaxEntrySize /= 2;
    g_95c894_5d3 = gStreamingBuffers + gMaxEntrySize * 0x800;
    g_914074 = 0x3200000;
    g_914078 = 0x16;
    CLinkList_5d3& l = gRwObjectList;
    l.nodes = new CLinkNode_5d3[1000];
    l.usedHead.next = &l.usedTail;
    l.usedTail.prev = &l.usedHead;
    l.freeHead.next = &l.freeTail;
    l.freeTail.prev = &l.freeHead;
    for (int i = 999; i >= 0; i--) {
        CLinkNode_5d3* n = &l.nodes[i];
        n->next = l.freeHead.next;
        l.freeHead.next->prev = n;
        n->prev = &l.freeHead;
        l.freeHead.next = n;
    }
    g_9dd094_5d3 = 1;
}

// vehicle data: colours, mods, extras, MODELS\GENERIC\VEHICLE.TXD and its light textures, a pool
// 0x5d3b60
void Func_5d3b60() {
    LoadCarColours_5d0f40();
    LoadingScreenStep();
    LoadCarMods_5d0c70();
    LoadingScreenStep();
    LoadVehicleExtras();
    LoadingScreenStep();
    int slot = FindTxdSlot("vehicle");
    if (slot == -1)
        slot = AddTxdSlot("vehicle");
    LoadTxd(slot, "MODELS\\GENERIC\\VEHICLE.TXD");
    AddTxdRef(slot);
    if (slot != -1) {
        CTxdDef_5d1* d = (gTxdPool->flags[slot] & 0x80) ? 0 : &gTxdPool->objects[slot];
        gVehicleTxd_bc5dc4 = d->txd;
    }
    g_bc5dc8 = RwTexDictionaryFindNamedTexture(gVehicleTxd_bc5dc4, "vehiclelights128");
    g_bc5dcc = RwTexDictionaryFindNamedTexture(gVehicleTxd_bc5dc4, "vehiclelightson128");
    LoadingScreenStep();
    CPoolRaw_5d3* p = new CPoolRaw_5d3;
    if (p) {
        p->objects = new char[0x99e8];
        p->flags = new unsigned char[0x32];
        p->ownsArrays = true;
        p->size = 0x32;
        p->firstFree = -1;
        for (int i = 0; i < 0x32; i++) {
            p->flags[i] |= 0x80;
            p->flags[i] &= 0x80;
        }
    }
    gVehicleStructPool = p;
    Func_5f1950();
}

// the level list file (DATA\DEFAULT.DAT, DATA\GTA.DAT): texture dictionaries, IMG archives, col /
// model / hier files, IDEs and IPLs (the first IPL first sets up object data, vehicles, streaming)
// 0x5d3d30
void LoadLevel_5d3d30(const char* file) {
    char name[64];
    void* txd = RwTexDictionaryGetCurrent();
    bool setup = false;
    if (!txd) {
        txd = RwTexDictionaryCreate();
        RwTexDictionarySetCurrent(txd);
    }
    FILE* f = FileOpen(file, "r");
    for (char* l = LoadLine(f); l; l = LoadLine(f)) {
        if (*l == '#')
            continue;
        if (!strncmp("EXIT", l, 4))
            break;
        if (!strncmp("TEXDICTION", l, 10)) {
            strcpy(name, l + 0xb);
            char* base = strrchr(name, '\\');
            sprintf(g_bfe9b0, "Loading %s", base ? base + 1 : name);
            LoadingScreen_54e240("Loading the Game", g_bfe9b0, 0);
            void* t = 0;
            void* s = RwStreamOpen(2, 1, name);
            if (s) {
                if (RwStreamFindChunk_821ae0(s, 0x16, 0, 0))
                    t = ReadTxdFromStream(s);
                RwStreamClose(s, 0);
            }
            if (!t)
                t = RwTexDictionaryCreate();
            RwTexDictionaryForAllTextures_827f70(t, (void*)Func_5cdf50, txd);
            RwTexDictionaryDestroy(t);
        } else if (!strncmp("IMG", l, 3)) {
            if (strcmp(l + 4, "MODELS\\GTA_INT.IMG"))
                AddImageToList(l + 4, true);
        } else if (!strncmp("COLFILE", l, 7)) {
            LoadingScreenFile_5cddb0(l + 10);
            LoadCollisionFile_5cf4d0(l + 10, 0);
        } else if (!strncmp("MODELFILE", l, 9)) {
            LoadingScreenFile_5cddb0(l + 10);
            LoadAtomicFile_5ce030(l + 10);
        } else if (!strncmp("HIERFILE", l, 8)) {
            LoadingScreenFile_5cddb0(l + 9);
            LoadClumpFile_5ce090(l + 9);
        } else if (!strncmp("IDE", l, 3)) {
            LoadingScreenFile_5cddb0(l + 4);
            LoadObjectTypes_5d3070(l + 4);
        } else if (!strncmp("IPL", l, 3)) {
            if (!setup)
                Func_5cfec0();
            strcpy(name, l + 4);
            if (!setup) {
                LoadingScreenFile_5cddb0("Object Data");
                LoadObjectData_5cfa50("DATA\\OBJECT.DAT", 0);
                LoadingScreenFile_5cddb0("Setup vehicle info data");
                Func_5d3b60();
                LoadingScreenFile_5cddb0("Streaming Init");
                Func_5d3740();
                LoadingScreenStep();
                LoadingScreenFile_5cddb0("Collision");
                Func_41c160();
                for (int i = 0; i < 20000; i++)
                    if (gModelInfos_5d3[i])
                        gModelInfos_5d3[i]->ConvertAnimFileIndex();
                setup = true;
            }
            LoadingScreenFile_5cddb0(name);
            LoadScene_5d3370(name);
        }
    }
    FileClose(f);
    RwTexDictionarySetCurrent(txd);
    if (setup) {
        LoadMissingIplBounds();
        SetupColBounds();
        InitTrains();
        RemoveUnusedCollision();
    }
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_943c1c; // 0x943c1c
// 0x89b7e0 target: ??__Eg_c510e8@@YAXXZ
float g_c510e8 = g_943c1c * 10.0; // 0xc510e8
extern float g_943c30;            // 0x943c30
// 0x89b800 target: ??__Eg_c5d0f8@@YAXXZ
float g_c5d0f8 = g_943c30 * 10.0; // 0xc5d0f8

void BulkCall_5ce130(int, unsigned int); // 0x5ce130

// 0x5ce300
void Func_5ce300(int param_1, unsigned int param_2) {
    BulkCall_5ce130((int)(param_1), (unsigned int)(param_2));
    if ((param_2 & 0x20) != 0) {
        *(unsigned short*)(param_1 + 0x12) = *(unsigned short*)(param_1 + 0x12) | 0x400;
        return;
    }
    *(unsigned short*)(param_1 + 0x12) = *(unsigned short*)(param_1 + 0x12) & 0xfbff;
    return;
}

int CastBulkCall_821630(unsigned int*, unsigned int*);               // 0x821630
unsigned int* CastBulkCall_821700(unsigned int, int, unsigned int*); // 0x821700
unsigned int CastBulkCall_839240(unsigned int, unsigned int);        // 0x839240

// 0x5cdf10
void Func_5cdf10(unsigned int param_1, unsigned int param_2) {
    int iVar1;

    iVar1 = reinterpret_cast<intptr_t>(CastBulkCall_821700((unsigned int)(2), (int)(2), (unsigned int*)(param_2)));
    if (iVar1 != 0) {
        CastBulkCall_839240((unsigned int)(param_1), (unsigned int)(iVar1));
        CastBulkCall_821630((unsigned int*)(iVar1), (unsigned int*)(0));
    }
    return;
}

class CSharedCode_414800 {
public:
    void CallShared_414800(int); // 0x414800
};

// Field offsets follow the original object layout.
class CSharedBulkView_5cddb0 {
public:
    void Func_5d2ff0(int arg0);
};

// 0x5d2ff0
void CSharedBulkView_5cddb0::Func_5d2ff0(int arg0) {
    // The original instruction stream and referenced addresses are the same at 0x414800.
    ((CSharedCode_414800*)this)->CallShared_414800(arg0);
}

// 0x5cdeb0
void* LoadTxdFromFile_5cdeb0(const char* name) {
    void* txd = 0;
    void* stream = RwStreamOpen(2, 1, name);
    if (stream) {
        if (RwStreamFindChunk_821ae0(stream, 0x16, 0, 0))
            txd = ReadTxdFromStream(stream);
        RwStreamClose(stream, 0);
    }
    if (!txd)
        return RwTexDictionaryCreate();
    return txd;
}

// path header "<type> <id> <name>" (name is scanned and dropped)
// 0x5ce850
int LoadPathHeader_5ce850(const char* l, int* type) {
    int id;
    char name[84];
    sscanf(l, "%d %d %s", type, &id, name);
    return id;
}

struct CFileCarGenerator_405;
void AddCarGenerator_547920(CFileCarGenerator_405* c, int slot); // 0x547920

// 0x5cedc0
void LoadCarGenerator_5cedc0(const char* l, int ipl) {
    int buf[12]; // 4 floats (x, y, z, angle) then 8 ints
    if (sscanf(l, "%f %f %f %f %d %d %d %d %d %d %d %d",
               (float*)&buf[0], (float*)&buf[1], (float*)&buf[2], (float*)&buf[3],
               &buf[4], &buf[5], &buf[6], &buf[7], &buf[8], &buf[9], &buf[10], &buf[11]) == 12)
        AddCarGenerator_547920((CFileCarGenerator_405*)buf, ipl);
}

// Draft (unit 5cddb0 bring-up): pool header at 0xd14018 holds the 0xc-byte slot array (+0) and its flag bytes (+4).
struct TxdPoolHdr_5cd {
    unsigned char* slots;
    unsigned char* flags;
};
struct TxdSlot_5cd {
    char pad_0[6];
    unsigned short w6;
    char pad_8[4];
};
extern TxdPoolHdr_5cd* gTxdPool_5cd; // 0xd14018

// 0x5d1400
void SetTxdSlotWord6_5d1400(int idx, unsigned short v) {
    unsigned char* flags = gTxdPool_5cd->flags;
    if (flags[idx] & 0x80) {
        // sic: the original stores through a null base in this branch
        char* nul = 0;
        *(unsigned short*)(nul + 6) = v;
        return;
    }
    TxdSlot_5cd* slots = (TxdSlot_5cd*)gTxdPool_5cd->slots;
    TxdSlot_5cd* e = &slots[idx];
    e->w6 = v;
}

void* operator_new(unsigned size); // 0x852ef2

// 0x5d2f90 target: ?Init@CPool314_5cd@@QAEPAU1@HH@Z
struct CPool314_5cd {
    void* slots;            // +0, 0x314 bytes each
    unsigned char* flags;   // +4
    int count;              // +8
    int field_c;            // +0xc, -1
    unsigned char field_10; // +0x10, 1
    CPool314_5cd* Init(int n, int unused);
};

CPool314_5cd* CPool314_5cd::Init(int n, int unused) {
    unsigned long long bytes = (unsigned long long)(unsigned)n * 0x314;
    unsigned sz = (bytes >> 32) ? 0xffffffffu : (unsigned)bytes; // saturates on overflow
    slots = operator_new(sz);
    flags = (unsigned char*)operator_new(n);
    field_10 = 1;
    count = n;
    field_c = -1;
    for (int i = 0; i < n; i++) {
        flags[i] |= 0x80;
        flags[i] &= 0x80;
    }
    return this;
}

// IMG directory loader (placed at the end: uses the streaming types defined above).
// Each 0x20-byte entry is named "<name>.<ext>"; the extension picks the id space
// (dff, txd, col, ipl, ...). Known entries are linked into gStreamingInfo's nextOnCd chain.
extern const char g_lit_8a3568[]; // 0x8a3568: mode string of FileOpen ("rb")
extern const char g_lit_8b4520[]; // 0x8b4520: extension, 3 chars
extern const char g_lit_8b451c[]; // 0x8b451c: extension, 3 chars
extern const char g_lit_8b4518[]; // 0x8b4518: extension, 3 chars
extern const char g_lit_8b4514[]; // 0x8b4514: extension, 3 chars
extern const char g_lit_8b4510[]; // 0x8b4510: extension, 3 chars
extern const char g_lit_8b450c[]; // 0x8b450c: extension, 3 chars
extern const char g_lit_8b4508[]; // 0x8b4508: extension, 3 chars
extern const char g_lit_8b4504[]; // 0x8b4504: extension, 3 chars
extern const char g_str_8a2a60[]; // 0x8a2a60: scanf format for the numeric id

// 0x5d0880
void Func_5d0880(const char* path, int img) {
    FILE* f = FileOpen(path, g_lit_8a3568);
    if ((intptr_t)f <= 0)
        return;
    int count;
    int version;
    FileRead(f, &version, 4);
    FileRead(f, &count, 4);
    int prev = -1;
    if (count != 0) {
        do {
            count--;
            CDirEntry_5d2 rec;
            FileRead(f, &rec, 0x20);
            if ((int)rec.streamingSize > gMaxEntrySize)
                gMaxEntrySize = rec.streamingSize;
            rec.name[23] = 0;
            char* dot = strchr(rec.name, '.');
            bool ok = false;
            int id = -1;
            if (dot && dot - rec.name <= 20) {
                char* ext = dot + 1;
                *dot = 0;
                ok = true;
                if (strncmp(ext, g_lit_8b4520, 3) == 0) {
                    int modelId;
                    if (GetModelInfoByName_4cf9a0(rec.name, &modelId) == 0) {
                        rec.offset |= img << 24;
                        gUnknownDffs_95c4c8->Add(&rec);
                        ok = false;
                    } else {
                        id = modelId;
                    }
                } else if (strncmp(ext, g_lit_8b451c, 3) == 0) {
                    id = FindTxdSlot(rec.name);
                    if (id == -1) {
                        id = AddTxdSlot(rec.name);
                        AddVehicleRemapTxd_4d36b0(rec.name, id);
                    }
                    id += 0x4e20;
                } else if (strncmp(ext, g_lit_8b4518, 3) == 0) {
                    id = FindColSlot_41b0e0(rec.name);
                    if (id == -1)
                        id = AddColSlot_41bed0(rec.name);
                    id += 0x61a8;
                } else if (strncmp(ext, g_lit_8b4514, 3) == 0) {
                    id = FindIplSlot(rec.name);
                    if (id == -1)
                        id = AddIplSlot_405b90(rec.name);
                    id += 0x62a7;
                } else if (strncmp(ext, g_lit_8b4510, 3) == 0) {
                    sscanf(rec.name + 5, g_str_8a2a60, &id);
                    id += 0x63a7;
                } else if (strncmp(ext, g_lit_8b450c, 3) == 0) {
                    id = RegisterAnimBlock(rec.name) + 0x63e7;
                } else if (strncmp(ext, g_lit_8b4508, 3) == 0) {
                    id = RegisterCarRecording_45e5b0(rec.name) + 0x649b;
                } else if (strncmp(ext, g_lit_8b4504, 3) == 0) {
                    id = gStreamedScripts_abf4d0.RegisterScript(rec.name) + 0x6676;
                } else {
                    *dot = '.';
                    ok = false;
                }
            } else {
                ok = false;
            }
            int pos, size;
            if (ok && gStreamingInfo[id].GetCdPosnAndSize(&pos, &size))
                ok = false;
            if (ok) {
                CStreamingInfo_5d2* info = &gStreamingInfo[id];
                info->img = (unsigned char)img;
                if (rec.sizeInArchive != 0)
                    rec.streamingSize = rec.sizeInArchive;
                info->SetCdPosnAndSize(rec.offset, rec.streamingSize);
                info->flags = 0;
                if (prev != -1)
                    gStreamingInfo[prev].nextOnCd = (short)id;
                prev = id;
            } else {
                prev = -1;
            }
        } while (count != 0);
    }
    FileClose(f);
}
