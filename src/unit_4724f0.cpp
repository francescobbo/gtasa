#include "tasks/TaskSimpleClasses.h"
#include "ScriptsForBrains.h"
#include "RunningScript.h"
#include "DecisionMakers.h"
#include "ObjectPool.h"
#include "TaskMgr.h"
#include "PedPool.h"
#include "tasks/TaskComplexClasses.h"
#include "Vector.h"
#include "Vehicle.h"
#include "Task.h"
#include "MissionEntities.h"
#include "Unk_unit_46f3a0.h"
#include <string.h>
// units.txt row 0x4724f0-0x4747b0 (exe bring-up). Placeholder names; fields by offset.

struct CVec_472 {
    float x, y, z;
};
// script brains (0xb08648, 0x14 per brain: model / streamed script index +0, type +2, ...)
extern CScriptsForBrains_472 gBrains_b08648;  // 0xb08648
extern char gBrainData_b08648[][0x14];        // 0xb08648
extern char gStreamedScriptLoaded[][0x14];    // 0x9dc9e8: streaming info of the script models
extern char gPlayers[2][0x190];               // 0xc100d0
extern unsigned char gPlayerIndex;            // 0xc100bc
extern char gWaitingEntities[0x96][8];        // 0xabf020: entity, short brain index
CVec_472* FindPlayerCoors_560f20(int player); // 0x560f20
void RequestModel(int id, int flags);         // 0x408b00

// starts the brain script of an entity once its streamed script is in (else requests it); flag
// 0x100000 -> 0x200000 at +0x140 for type-1 brains
static __forceinline void StartBrain_472(char type, char* e, unsigned char brain, unsigned flags) {
    if (type == 1)
        *(unsigned*)(e + 0x140) = (flags & 0xffefffff) | 0x200000;
    int script = *(short*)gBrainData_b08648[brain];
    if (gStreamedScriptLoaded[script][0] == 1)
        gBrains_b08648.StartNewStreamedScriptBrain(brain, e, false);
    else
        RequestModel(script + 0x6676, 4);
}
void AddToWaitingForBrain(char* e, short brain); // 0x46fbc0
// starts (or, when its script is not loaded yet, requests and queues) brain `brain` for the entity; with
// check, only active brains and entities without a running / pending brain (peds +0x474 bits 23-24,
// objects +0x140 bits 20-21)
// 0x4724f0
void CScriptsForBrains_472::StartBrain(unsigned char brain, char* e, char type, char check) {
    char (*data)[0x14] = (char (*)[0x14])this; // the brain array is the object's own storage (0xb08648)
    if (check) {
        if (!data[brain][4])
            return;
        switch (type) {
            case 0:
            case 3: {
                if (*(unsigned*)(e + 0x474) & 0x800000)
                    return;
                if (*(unsigned*)(e + 0x474) & 0x1000000)
                    return;
                break;
            }
            case 1:
            case 4:
                if (*(unsigned*)(e + 0x140) & 0x300000)
                    return;
                break;
        }
    }
    if (type == 1) {
        if (check) {
            *(short*)(e + 0x168) = brain;
            *(unsigned*)(e + 0x140) = (*(unsigned*)(e + 0x140) & 0xffdfffff) | 0x100000;
            AddToWaitingForBrain(e, brain);
        } else
            *(unsigned*)(e + 0x140) = (*(unsigned*)(e + 0x140) & 0xffefffff) | 0x200000;
    }
    int script = *(short*)data[brain];
    if (gStreamedScriptLoaded[script][0] != 1) {
        RequestModel(script + 0x6676, 4);
        if ((type == 0 || (type > 2 && type < 5)) && check) {
            *(unsigned*)(e + 0x474) |= 0x1000000;
            *(short*)(e + 0x794) = brain;
            AddToWaitingForBrain(e, brain);
        }
        return;
    }
    StartNewStreamedScriptBrain(brain, e, false);
}

// entities waiting for their script brain (peds: brain +0x794; objects: brain +0x168, mode in bits
// 20-21 of +0x140: 1 = when the player is in range, 2 = always)
// 0x472630
void CScriptsForBrains_472::StartBrainByName(const char* name, char* entity, char type) {
    short index = FindBrainByName(name, type);
    if (index >= 0)
        StartBrain(index, entity, type, 1);
}

// 0x472670
void ProcessWaitingForScriptBrain() {
    if (!*(int*)gPlayers[gPlayerIndex])
        return;
    CVec_472 player = *FindPlayerCoors_560f20(gPlayerIndex);
    char (*w)[8] = gWaitingEntities;
    int n = 0x96;
    do {
        char* e = *(char**)w;
        if (e) {
            char type = gBrainData_b08648[*(short*)(*w + 4)][2];
            switch (type) {
                case 0:
                case 3:
                    StartBrain_472(type, e, (unsigned char)e[0x794], *(unsigned*)(e + 0x140));
                    break;
                case 1:
                case 4: {
                    unsigned flags = *(unsigned*)(e + 0x140);
                    unsigned mode = flags >> 20 & 3;
                    switch (mode) {
                        case 2:
                            StartBrain_472(type, e, (unsigned char)e[0x168], flags);
                            break;
                        case 1:
                            if (gBrains_b08648.IsWithinActivationRange(e, &player))
                                StartBrain_472(type, e, (unsigned char)e[0x168], flags);
                            break;
                    }
                    break;
                }
            }
        }
        w++;
    } while (--n);
}

int GetPedTypeBit(int pedType);                              // 0x6251d0
void SetPedRelationship(int how, int pedType, int otherBit); // 0x625890
void Func_5bc1d0(int ped, char keepFatMuscle);               // 0x5bc1d0 rebuilds the player clump from its clothes
void Func_462c70();                                          // 0x462c70
int Func_586840(const char* name, int type);                 // 0x586840 navigation zone index by name (type 2), -1
extern char gNavZones[][0x20];                               // 0xc309a0: zone info index (u16) at +0x1c
extern char gZoneInfos[][0x11];                              // 0xc2eff8
extern CPedPool* gPedPool;                                   // 0xc018a8
extern CObjectPool* gObjectPool;                             // 0xc018b4
struct CPedIntelligence_d18 {
    bool Func_61d150(int type); // 0x61d150
};
int Func_59f940(int handle);                             // 0x59f940 blip index of a handle, -1 when stale
int GetScriptThingIndex(int handle, unsigned char type); // 0x488d00
CDecisionMakers* GetDecisionMakers();                    // 0x46d320
void* TaskNew(unsigned size);                            // 0x639c00
struct CUnk_c019a8_lb8 {
    bool Func_567bf0(int a0, int a1, int a2); // 0x567bf0 (always false)
};
extern CUnk_c019a8_lb8 g_c019a8_lb8;          // 0xc019a8
extern const char gUsedInScript_8a3808_lb8[]; // 0x8a3808 "Used in script..."
struct CVehPool_lb8 {
    char* GetAt(int i); // 0x41dae0 (0 when the slot is free)
    char* objects;
    signed char* flags;
    int size;
};
extern CVehPool_lb8* gVehPool_lb8;                 // 0xc018ac
void Func_43cde0_lb8(char* ped);                   // 0x43cde0
void Func_43d3e0(int a);                           // 0x43d3e0
bool Func_43d630_lb8(const char* name, char* ped); // 0x43d630
struct CUnk_c019a8b_lb8 {
    bool Func_567c00(int a0, int a1, int a2); // 0x567c00 (always false)
};
extern CUnk_c019a8b_lb8 g_c019a8b_lb8; // 0xc019a8
struct CVehPoolH_lb8 {
    char* AtHandle(int h); // 0x4049b0
};
extern CVehPoolH_lb8* gVehPoolH_lb8;    // 0xc018ac
void Func_4a1850_lb8(const char* name); // 0x4a1850
void Func_4a1b80_lb8(const char* name); // 0x4a1b80
extern int g_b12038_lb8;                // 0xb12038
extern int g_b11b60[];                  // 0xb11b60
int Func_4a0cd0_lb8(int a);             // 0x4a0cd0
struct CTask6c16e0_lb8 {
    void Func_6c16e0(char* ped, char flag);
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x8];
    int field_8; // +0x8
}; // 0x6c16e0
struct CPedIntel_lb8 {
    CTask6c16e0_lb8* Func_61d390(char a); // 0x61d390
};
struct CVeh_41cc90_472 {
    void Func_41cc90(int a); // 0x41cc90
};
void Func_45f2b0(void* vehicle);               // 0x45f2b0
float FindGroundZFor2DCoord(float x, float y); // 0x5829f0
char* Func_582770(int model, CVector* pos, float radius, bool flat, bool buildings, bool vehicles, bool peds,
                  bool objects, bool dummies);                              // 0x582770
extern char gUsedObjects_46e2[][0x1c];                                      // 0xabc4e0: name (0x18), model id
bool IsGlassModel_46f6c0(char* e);                                          // 0x46f6c0
void Func_739910(CEntity* e, float f, CVector speed, CVector point, int a); // 0x739910
extern float g_8a2488_472;                                                  // 0x8a2488
extern float g_8bcd04_472;                                                  // 0x8bcd04
struct CBreakMgr_472 {
    bool Func_5b58a0(char* o, CVector* v, float f, int a); // 0x5b58a0
};
extern CBreakMgr_472 gBreakMgr_472;       // 0xc41308
int Func_6758b0_472(char* veh, int seat); // 0x6758b0
struct CTaskCtor_472 {
    void* Func_66c1a0(char* veh, int a);           // 0x66c1a0
    void* Func_66c0b0(char* veh, int seat, int a); // 0x66c0b0
};
void Func_407fb0(char a0); // 0x407fb0
struct CCarCheck_472 {
    void Func_46aad0(int a, float b, int c, int d, int e, int f, int g, int h); // 0x46aad0
};
extern CCarCheck_472 gCarCheck_b08408; // 0xb08408
struct CVehDmg_472 {
    void Func_6f57d0(char* v, int component, float imp, float mult); // 0x6f57d0
};
void AddToListA_4705e0(int value); // 0x4705e0
void Func_46f800(int a0);          // 0x46f800
int Func_46f730_472();             // 0x46f730
// commands 1800-1899; written lazily: a command not written yet stops at its original case label
// part 2 of commands 1800-1899 (0x734 .. 0x76b)
struct CPedPoolGetAt_b2 {
    char* GetAt(int i); // 0x4085d0 (0 when the slot is free)
};
struct CScrPed_b2 {
    bool Func_469e00(char* ped); // 0x469e00 (ped +0x530 is 54..56)
};
bool __stdcall Func_48edb0(int type, int a, int b, int c); // 0x48edb0
char* FindPedGroupOf(char* ped);                           // 0x6139f0 the ped's group (0 when none)
struct CPedCreated_b2 {
    void Func_600a80(char by); // 0x600a80 SetCharCreatedBy
};
extern CMissionEntities gMissionEntities_b2; // 0xb081a8
extern float g_8a3804_b2;                    // 0x8a3804 start of the nearest-distance search
struct CVeh_6cff90_b2 {
    void Func_6cff90(float a, float b, float c, float d, float e); // 0x6cff90
};
struct CVeh_6ff930_b2 {
    void Func_6ff930(); // 0x6ff930
};
void Func_6253b0(int a, int b, int c); // 0x6253b0
extern char gScrI[0x1e00];             // 0xb0a6c0 (0x3c each)
extern int gScreenW, gScreenH;         // 0xca3db0, 0xca3db4
extern double g_8a1dd0_b2;             // 0x8a1dd0
extern double g_8a2a88_b2;             // 0x8a2a88
extern double g_8a2a90_b2;             // 0x8a2a90
extern double g_8a1fa8_b2;             // 0x8a1fa8
extern double g_8a2b68_b2;             // 0x8a2b68
struct CRGBA_72f340_b2 {
    unsigned char r, g, b, a;
    CRGBA_72f340_b2* Set(unsigned char r, unsigned char g, unsigned char b, unsigned char a); // 0x72f340
};
extern char gFx_cc69d8[][0x40];  // 0xcc69d8
extern int g_8ba7a8;             // 0x8ba7a8
extern float g_9484d4;           // 0x9484d4
extern const char g_8a37fc_b2[]; // 0x8a37fc
struct CNames_b2 {
    char name[0x18];
    char name2[0x10];
    void Func_46f270(const char* first, const char* second); // 0x46f270
};
extern CAnimPosList_470290 g_ca6508_b2;                                       // 0xca6508
void* FindAnimBlock(const char* name);                                        // 0x4dda70
void* GetAnimation_4d8(const char* name, void* block);                        // 0x4de4f0
bool Func_4e0670(void* clump);                                                // 0x4e0670
void InitClumpAnimData(void* clump);                                          // 0x4e0da0
void* BlendAnimation_4de620(char* clump, void* hier, int flags, float delta); // 0x4de620
extern char g_abbe23;                                                         // 0xabbe23
struct CVehicle_70ffe0 {
    void Func_70ffe0(int a0); // 0x70ffe0
};
extern unsigned int g_c9bf7c_b2[];        // 0xc9bf7c
extern unsigned short gNumScriptRects_b2; // 0xabc4cc
// 0x472860
char CRunningScript::ProcessCommands1800To1899(int command) {
    static const unsigned kCases_472860[100] = {
        // original case label of commands 1800.. (default 0x474606)
        0x47289c,
        0x4728e1,
        0x47296c,
        0x472987,
        0x4729f2,
        0x472a37,
        0x472a75,
        0x472acb,
        0x472b58,
        0x4728cc,
        0x4728cc,
        0x472c06,
        0x472d4d,
        0x472da6,
        0x472ddd,
        0x472ee8,
        0x4728cc,
        0x472f1f,
        0x472f3e,
        0x4728cc,
        0x4728cc,
        0x4728cc,
        0x472f9f,
        0x472fe5,
        0x4728cc,
        0x4728cc,
        0x4728cc,
        0x473025,
        0x473169,
        0x4728cc,
        0x4731c7,
        0x473273,
        0x4728cc,
        0x4732e6,
        0x473388,
        0x4733ec,
        0x47346d,
        0x47349b,
        0x47349b,
        0x4734a6,
        0x47351c,
        0x473562,
        0x4735ea,
        0x473605,
        0x47361f,
        0x473629,
        0x473652,
        0x473687,
        0x4728cc,
        0x4728cc,
        0x4728cc,
        0x4737d0,
        0x47380a,
        0x4728cc,
        0x47384f,
        0x4739cf,
        0x4728cc,
        0x473ba9,
        0x473bdf,
        0x473c09,
        0x4728cc,
        0x473c80,
        0x473cbf,
        0x473ced,
        0x4728cc,
        0x473d1b,
        0x473d30,
        0x473daf,
        0x473f15,
        0x473f86,
        0x473ff8,
        0x474034,
        0x474072,
        0x4740ac,
        0x474174,
        0x474606,
        0x474180,
        0x47418f,
        0x474606,
        0x474606,
        0x4728cc,
        0x4728cc,
        0x474264,
        0x47434b,
        0x474363,
        0x474391,
        0x4743ad,
        0x4743c9,
        0x4743e3,
        0x47440a,
        0x474432,
        0x474498,
        0x4728cc,
        0x4728cc,
        0x4728cc,
        0x47450f,
        0x474606,
        0x474606,
        0x47456c,
        0x4745bd,
    };
    switch (command) {
        case 0x734: // (0x46f730)
            Func_46f730_472();
            return 0;
        case 0x737: { // condition: ped (handle or <0: any ped) is doing the script task whose target is the object (handle or <0: any)
            CollectParameters(2);
            char* ped = 0;
            if (gScriptParams[0] >= 0)
                ped = gPedPool->AtHandle(gScriptParams[0]);
            char* obj = 0;
            if (gScriptParams[1] >= 0)
                obj = gObjectPool->AtHandle(gScriptParams[1]);
            char r = 0;
            if (ped) {
                int target = 0;
                if (((CPedIntel_lb8*)*(char**)(ped + 0x47c))->Func_61d390(0)) {
                    CTask6c16e0_lb8* t = ((CPedIntel_lb8*)*(char**)(ped + 0x47c))->Func_61d390(0);
                    if (((bool(__thiscall*)(void*, char*))(*(void***)t)[0x20 / 4])(t, ped))
                        target = (((CPedIntel_lb8*)*(char**)(ped + 0x47c))->Func_61d390(0))->field_8;
                }
                if (obj) {
                    if ((intptr_t)obj == target)
                        r = 1;
                } else if (target)
                    r = 1;
            } else {
                for (int n = gPedPool->size; n && !r;) {
                    n--;
                    char* p = ((CPedPoolGetAt_b2*)gPedPool)->GetAt(n);
                    if (!p)
                        continue;
                    int target = 0;
                    if (((CPedIntel_lb8*)*(char**)(p + 0x47c))->Func_61d390(0)) {
                        CTask6c16e0_lb8* t = ((CPedIntel_lb8*)*(char**)(p + 0x47c))->Func_61d390(0);
                        if (((bool(__thiscall*)(void*, char*))(*(void***)t)[0x20 / 4])(t, p))
                            target = (((CPedIntel_lb8*)*(char**)(p + 0x47c))->Func_61d390(0))->field_8;
                    }
                    if (obj) {
                        if ((intptr_t)obj == target)
                            r = 1;
                    } else if (target)
                        r = 1;
                }
            }
            UpdateCompareFlag(r);
            return 0;
        }
        case 0x73c: { // vehicle (handle, component): 0x6f57d0 on its +0x5a0 (component + 5, constant, 1.0)
            CollectParameters(2);
            char* v = gVehPoolH_lb8->AtHandle(gScriptParams[0]);
            ((CVehDmg_472*)(v + 0x5a0))->Func_6f57d0(v, gScriptParams[1] + 5, g_8bcd04_472, 1.0f);
            return 0;
        }
        case 0x73f: { // random free ped in sphere (x, y, z, radius, 3 flags for 0x48edb0) -> nearest handle or -1; marks it as created by the script
            CollectParameters(7);
            float px = *(float*)&gScriptParams[0], py = *(float*)&gScriptParams[1], pz = *(float*)&gScriptParams[2];
            float r = *(float*)&gScriptParams[3];
            int found = -1;
            float best = g_8a3804_b2;
            for (int n = gPedPool->size; n;) {
                n--;
                char* p = ((CPedPoolGetAt_b2*)gPedPool)->GetAt(n);
                if (!p || (unsigned char)p[0x484] != 1 || (*(unsigned*)(p + 0x1c) & 0x800) || (p[0x470] & 8))
                    continue;
                if (((CScrPed_b2*)this)->Func_469e00(p))
                    continue;
                if (!Func_48edb0(*(int*)(p + 0x598), gScriptParams[4], gScriptParams[5], gScriptParams[6]))
                    continue;
                if (FindPedGroupOf(p))
                    continue;
                float* q = *(float**)(p + 0x14) ? *(float**)(p + 0x14) + 12 : (float*)(p + 4);
                CVector d = {q[0] - px, q[1] - py, q[2] - pz};
                float dist = d.Magnitude();
                if (r > dist && best > dist) {
                    best = dist;
                    found = ((p - gPedPool->objects) / 0x7c4 << 8) + gPedPool->flags[(p - gPedPool->objects) / 0x7c4];
                }
            }
            if (found >= 0) {
                ((CPedCreated_b2*)gPedPool->AtHandle(found))->Func_600a80(2);
                g_c9bf7c_b2[0]++;
                if (missionCleanup)
                    gMissionEntities_b2.Add(found, 2);
            }
            gScriptParams[0] = found;
            StoreParameters(1);
            return 0;
        }
        case 0x741: // condition: ped (handle) +0x530 == 0x3f
            CollectParameters(1);
            UpdateCompareFlag(*(int*)(gPedPool->AtHandle(gScriptParams[0]) + 0x530) == 0x3f);
            return 0;
        case 0x742: { // vehicle (handle) +0x998 = float
            CollectParameters(2);
            *(float*)(gVehPoolH_lb8->AtHandle(gScriptParams[0]) + 0x998) = *(float*)&gScriptParams[1];
            return 0;
        }
        case 0x743: { // vehicle (handle, 5 floats): 0x6cff90, then status 0x2f (unless 0x39 / 0x3a)
            CollectParameters(6);
            char* v = gVehPoolH_lb8->AtHandle(gScriptParams[0]);
            ((CVeh_6cff90_b2*)v)->Func_6cff90(*(float*)&gScriptParams[1], *(float*)&gScriptParams[2], *(float*)&gScriptParams[3], *(float*)&gScriptParams[4], *(float*)&gScriptParams[5]);
            if ((unsigned char)v[0x3ba] != 0x39 && (unsigned char)v[0x3ba] != 0x3a)
                v[0x3ba] = 0x2f;
            return 0;
        }
        case 0x745: { // vehicle (handle): 0x6ff930; model 0x208 -> +0x86c = 0
            CollectParameters(1);
            char* v = gVehPoolH_lb8->AtHandle(gScriptParams[0]);
            ((CVeh_6ff930_b2*)v)->Func_6ff930();
            if (*(short*)(v + 0x22) == 0x208)
                *(short*)(v + 0x86c) = 0;
            return 0;
        }
        case 0x747: // as 0x746, 0x6253b0
            CollectParameters(3);
            Func_6253b0(gScriptParams[0], gScriptParams[1], GetPedTypeBit(gScriptParams[2]));
            return 0;
        case 0x74a: { // as 0x709 (decision maker event response), unsigned range check
            CollectParameters(9);
            unsigned i = GetScriptThingIndex(gScriptParams[0], 7);
            float* f = (float*)gScriptParams;
            float chances[4] = {f[6], f[5], f[3], f[4]};
            int tasks[2] = {gScriptParams[8], gScriptParams[7]};
            if (i <= 0x13)
                GetDecisionMakers()->Func_620a10(i, gScriptParams[1], gScriptParams[2], chances, tasks);
            return 0;
        }
        case 0x74b: { // add a screen rectangle (type 5) to the script list at 0xb0a6c0: handle - 1, centre / half size scaled by the screen, 0x18 float, colour
            CollectParameters(10);
            float a = *(float*)&gScriptParams[1];
            float b = *(float*)&gScriptParams[2];
            unsigned short n = gNumScriptRects_b2;
            char* e = &gScrI[n * 0x3c];
            float ca = (float)(*(float*)&gScriptParams[3] * g_8a1dd0_b2);
            float da = (float)(g_8a1dd0_b2 * *(float*)&gScriptParams[4]);
            *(int*)(e + 0) = 5;
            *(short*)(e + 6) = (short)(gScriptParams[0] - 1);
            double t0 = gScreenW / g_8a2a88_b2;
            float lx = a - ca;
            *(float*)(e + 8) = (float)(lx * t0);
            double t1 = gScreenH / g_8a2a90_b2;
            float ly = b - da;
            *(float*)(e + 0xc) = (float)(ly * t1);
            float rx = a + ca;
            *(float*)(e + 0x10) = (float)(t0 * rx);
            float ry = b + da;
            *(float*)(e + 0x14) = (float)(t1 * ry);
            *(float*)(e + 0x18) = (float)(*(float*)&gScriptParams[5] * g_8a1fa8_b2 / g_8a2b68_b2);
            CRGBA_72f340_b2 tmp;
            CRGBA_72f340_b2* c = tmp.Set((unsigned char)gScriptParams[6], (unsigned char)gScriptParams[7],
                                         (unsigned char)gScriptParams[8], (unsigned char)gScriptParams[9]);
            unsigned short k = gNumScriptRects_b2;
            char* e2 = &gScrI[k * 0x3c];
            e2[0x1c] = c->r;
            e2[0x1d] = c->g;
            e2[0x1e] = c->b;
            e2[0x1f] = c->a;
            e2[0x20] = 0;
            gNumScriptRects_b2 = k + 1;
            return 0;
        }
        case 0x74c: { // task use effect (ped or -1, effect index)
            CollectParameters(2);
            int h = gScriptParams[0];
            unsigned i = GetScriptThingIndex(gScriptParams[1], 6);
            if (i > 0x3f)
                return 0;
            void* t = TaskNew(0x24);
            if (t)
                ((CTaskComplexUseEffect*)t)->Ctor_654510(gFx_cc69d8[i], 0);
            Func_46ad60(h, t, command);
            return 0;
        }
        case 0x74d: { // task 0x63eff0 (ped or -1, target ped, time)
            CollectParameters(3);
            int h = gScriptParams[0];
            char* target = gPedPool->AtHandle(gScriptParams[1]);
            int time = gScriptParams[2];
            void* t = TaskNew(0x3c);
            if (t)
                ((CTaskSimpleGunControl*)t)->Ctor_63eff0(target, 0, 0, 3, 1, time);
            Func_46ad60(h, t, command);
            return 0;
        }
        case 0x74e: { // ped (handle, float, int): intelligence +0xc8 = float, +0xc4 = int
            CollectParameters(3);
            int v = gScriptParams[2];
            char* intel = *(char**)(gPedPool->AtHandle(gScriptParams[0]) + 0x47c);
            *(float*)(intel + 0xc8) = *(float*)&gScriptParams[1];
            *(int*)(intel + 0xc4) = v;
            return 0;
        }
        case 0x751: { // task 0x684b40 (ped or -1, target ped, float, int, bool, int, int, float)
            CollectParameters(8);
            float f2 = *(float*)&gScriptParams[2];
            float f7 = *(float*)&gScriptParams[7];
            int h = gScriptParams[0];
            int p6 = gScriptParams[6];
            int p3 = gScriptParams[3];
            int p4 = gScriptParams[4];
            int p5 = gScriptParams[5];
            char* target = gPedPool->AtHandle(gScriptParams[1]);
            void* t = TaskNew(0x54);
            if (t)
                ((CTaskComplexFleeAnyMeans*)t)->Ctor_684b40(target, p4 != 0, f2, p3, p5, p6, f7, g_8ba7a8, g_9484d4);
            Func_46ad60(h, t, command);
            return 0;
        }
        case 0x752: // one parameter, ignored
            CollectParameters(1);
            return 0;
        case 0x754: // patrol route 0xca6508: count = 0
            g_ca6508_b2.count = 0;
            return 0;
        case 0x755: { // add a patrol point (x, y, z, anim, anim block) to 0xca6508 (an empty anim name clears both names)
            CollectParameters(3);
            CVector pos = {*(float*)&gScriptParams[0], *(float*)&gScriptParams[1], *(float*)&gScriptParams[2]};
            char name[0x18];
            char block[0x10];
            ReadTextLabel(name, 0x18);
            ReadTextLabel(block, 0x10);
            CNames_b2 names;
            if (strcmp(name, g_8a37fc_b2) != 0) {
                names.Func_46f270(name, block);
            } else {
                names.name[0] = 0;
                names.name2[0] = 0;
            }
            g_ca6508_b2.Add(&pos, (const CNamePairEntry_470290*)&names);
            return 0;
        }
        case 0x75a: { // condition: play anim (anim name, anim block name) on an object (handle; float speed, flag, flag)
            CollectParameters(1);
            char* o = gObjectPool->AtHandle(gScriptParams[0]);
            char name[0x18];
            char block[0x10];
            ReadTextLabel(name, 0x18);
            ReadTextLabel(block, 0x10);
            CollectParameters(3);
            float speed = *(float*)&gScriptParams[0];
            void* hier = GetAnimation_4d8(name, FindAnimBlock(block));
            int flags = 0;
            if (gScriptParams[1])
                flags = 2;
            if (!gScriptParams[2])
                flags |= 8;
            if (*(char**)(o + 0x18)) {
                if (!Func_4e0670(*(char**)(o + 0x18)))
                    InitClumpAnimData(*(char**)(o + 0x18));
                BlendAnimation_4de620(*(char**)(o + 0x18), hier, flags, speed);
                UpdateCompareFlag(1);
            } else
                UpdateCompareFlag(0);
            return 0;
        }
        case 0x75b: // 0xabbe23 = (byte)param
            CollectParameters(1);
            g_abbe23 = (char)gScriptParams[0];
            return 0;
        case 0x763: { // vehicle (handle): created by script (+0x4a4 1 or 3) -> 0x70ffe0(2) and added to the mission entities
            CollectParameters(1);
            char* v = gVehPoolH_lb8->AtHandle(gScriptParams[0]);
            CVehPool_lb8* pool = gVehPool_lb8;
            int idx = (v - pool->objects) / 0xa18;
            int handle = ((unsigned char)pool->flags[idx]) + (idx << 8);
            if (missionCleanup) {
                unsigned char c = (unsigned char)v[0x4a4];
                if (c == 1 || c == 3) {
                    ((CVehicle_70ffe0*)v)->Func_70ffe0(2);
                    gMissionEntities_b2.Add(handle, 1);
                }
            }
            return 0;
        }
        case 0x76b: { // zone info byte +0xa of a navigation zone (name) -> value
            char name[8];
            ReadTextLabel(name, 8);
            short z = (short)Func_586840(name, 2);
            char* info = gZoneInfos[*(unsigned short*)(gNavZones[z] + 0x1c)];
            gScriptParams[0] = (unsigned char)info[0xa];
            StoreParameters(1);
            return 0;
        }
        case 0x70c: { // vehicle (handle): +0x42a bit 5, virtual slot 41 (0, 1)
            CollectParameters(1);
            char* v = gVehPoolH_lb8->AtHandle(gScriptParams[0]);
            v[0x42a] |= 0x20;
            ((void(__thiscall*)(char*, int, int))(*(void***)v)[0xa4 / 4])(v, 0, 1);
            return 0;
        }
        case 0x70e: { // vehicle (handle): status 0x23 (unless 0x39 / 0x3a), +0x9b0 = param 2
            CollectParameters(3);
            char* v = gVehPoolH_lb8->AtHandle(gScriptParams[0]);
            float f = *(float*)&gScriptParams[2];
            if ((unsigned char)v[0x3ba] != 0x39 && (unsigned char)v[0x3ba] != 0x3a)
                v[0x3ba] = 0x23;
            *(float*)(v + 0x9b0) = f;
            return 0;
        }
        case 0x70f: { // vehicle (handle): status 0x24, +0x9b4 / +0x9b8 = param 1 (degrees -> radians), +0x9b0 = p2, +0x9a8 = p3
            CollectParameters(4);
            char* v = gVehPoolH_lb8->AtHandle(gScriptParams[0]);
            float a = (float)(*(float*)&gScriptParams[1] * 3.1415927410125732 / 180.0);
            float b = *(float*)&gScriptParams[2];
            float c = *(float*)&gScriptParams[3];
            if ((unsigned char)v[0x3ba] != 0x39 && (unsigned char)v[0x3ba] != 0x3a)
                v[0x3ba] = 0x24;
            *(float*)(v + 0x9b4) = a;
            *(float*)(v + 0x9b8) = a;
            *(float*)(v + 0x9b0) = b;
            *(float*)(v + 0x9a8) = c;
            return 0;
        }
        case 0x710:
        case 0x726:
        case 0x727: { // vehicle (handle), ped (handle or -1), vehicle (handle or -1; wins), float:
            // status (0x25 / 0x27 / 0x28 unless 0x39 / 0x3a), reference +0x41c to the target, +0x9b0 = float
            CollectParameters(4);
            char* v = gVehPoolH_lb8->AtHandle(gScriptParams[0]);
            char* ent = 0;
            if (gScriptParams[1] >= 0)
                ent = gPedPool->AtHandle(gScriptParams[1]);
            if (gScriptParams[2] >= 0)
                ent = gVehPoolH_lb8->AtHandle(gScriptParams[2]);
            float f = *(float*)&gScriptParams[3];
            if ((unsigned char)v[0x3ba] != 0x39 && (unsigned char)v[0x3ba] != 0x3a)
                v[0x3ba] = command == 0x710 ? 0x25 : command == 0x726 ? 0x27
                                                                      : 0x28;
            void** slot = (void**)(v + 0x41c);
            if (*slot)
                ((CEntity*)*slot)->CleanUpOldReference(slot);
            *slot = ent;
            ((CEntity*)ent)->RegisterReference(slot);
            if (command == 0x710)
                ((CVeh_41cc90_472*)v)->Func_41cc90(1);
            *(float*)(v + 0x9b0) = f;
            if (command != 0x710)
                v[0x3d0] = 0x64;
            return 0;
        }
        case 0x713: { // task 0x3fe (ped or -1, target ped or -1, target vehicle or -1, x, y, z, float, char, bool, int)
            CollectParameters(10);
            CVector pos = {*(float*)&gScriptParams[3], *(float*)&gScriptParams[4], *(float*)&gScriptParams[5]};
            float rad = *(float*)&gScriptParams[6];
            char c7 = (char)gScriptParams[7];
            bool c8 = gScriptParams[8] != 0;
            int p9 = gScriptParams[9];
            int h = gScriptParams[0];
            char* ped = 0;
            char* ent = 0;
            if (gScriptParams[1] >= 0)
                ent = ped = gPedPool->AtHandle(gScriptParams[1]);
            if (gScriptParams[2] >= 0)
                ent = gVehPoolH_lb8->AtHandle(gScriptParams[2]);
            if (h != -1) {
                char* me = gPedPool->AtHandle(h);
                CTask* cur = *(CTask**)(*(char**)(me + 0x47c) + 0x10);
                if (cur && cur->GetTaskType() == 0x3fe && (char*)((CTaskSimpleGangDriveBy*)cur)->field_34 == ped)
                    return 0; // already doing it
            }
            void* t = TaskNew(0x44);
            if (t)
                ((CTaskSimpleGangDriveBy*)t)->Ctor_641740(ent, (intptr_t)&pos, rad, p9, c7, c8);
            *((char*)t + 0xe) = 1;
            Func_46ad60(h, t, command);
            return 0;
        }
        case 0x714: // vehicle (handle) +0x3db bit 4 = param
            CollectParameters(2);
            {
                char* v = gVehPoolH_lb8->AtHandle(gScriptParams[0]);
                if (gScriptParams[1])
                    v[0x3db] |= 0x10;
                else
                    v[0x3db] &= 0xef;
            }
            return 0;
        case 0x715: // 0x45f2b0 (vehicle handle = param 1)
            CollectParameters(2);
            Func_45f2b0(gVehPoolH_lb8->AtHandle(gScriptParams[1]));
            return 0;
        case 0x716: { // condition: object (model, or a used-object index < 0) within radius of (x, y, z; z == -100 -> ground): flags
            CollectParameters(7);
            CVector pos = {*(float*)&gScriptParams[0], *(float*)&gScriptParams[1], *(float*)&gScriptParams[2]};
            if (pos.z == -100.0)
                pos.z = FindGroundZFor2DCoord(pos.x, pos.y);
            float rad = *(float*)&gScriptParams[3];
            int model = gScriptParams[4];
            if (model < 0)
                model = *(int*)(gUsedObjects_46e2[-model] + 0x18);
            char* e = Func_582770(model, &pos, rad, false, false, false, false, true, true);
            char r = 0;
            if (e && (e[0x36] & 7) == 4) {
                if ((*(unsigned*)(e + 0x140) & 0x400) && gScriptParams[5])
                    r = 1;
                if (((CEntity*)e)->Func_46f220() && gScriptParams[6])
                    r = 1;
            }
            UpdateCompareFlag(r);
            return 0;
        }
        case 0x71e: // object (handle) +0x154 (float) -> int
            CollectParameters(1);
            gScriptParams[0] = (int)*(float*)(gObjectPool->AtHandle(gScriptParams[0]) + 0x154);
            StoreParameters(1);
            return 0;
        case 0x71f: { // object (handle) +0x154 = (float)param 1
            CollectParameters(2);
            float f = (float)gScriptParams[1];
            *(float*)(gObjectPool->AtHandle(gScriptParams[0]) + 0x154) = f;
            return 0;
        }
        case 0x723: { // object (handle, flag): glass -> impulse; else 0x5b58a0 break + stop it
            CollectParameters(2);
            char* e = gObjectPool->AtHandle(gScriptParams[0]);
            if (IsGlassModel_46f6c0(e)) {
                float* p = *(float**)(e + 0x14) ? *(float**)(e + 0x14) + 12 : (float*)(e + 4);
                CVector zero = {0.0f, 0.0f, 0.0f};
                CVector pos = {p[0], p[1], p[2]};
                Func_739910((CEntity*)e, g_8a2488_472, zero, pos, 0);
                *(unsigned*)(e + 0x140) |= 0x400;
                return 0;
            }
            char* m = *(char**)(e + 0x160);
            CVector v = {*(float*)(m + 0x38), *(float*)(m + 0x3c), *(float*)(m + 0x40)};
            float f = *(float*)(m + 0x44);
            gBreakMgr_472.Func_5b58a0(e, &v, f, gScriptParams[1] != 0 ? 1 : 0);
            *(unsigned*)(e + 0x1c) &= 0xffffff7e;
            if (!((CEntity*)e)->IsStaticOrWaitingForCollision())
                ((CPhysical*)e)->RemoveFromMovingList();
            *(float*)(e + 0x44) = 0.0f;
            *(unsigned*)(e + 0x1c) |= 4;
            *(float*)(e + 0x48) = 0.0f;
            *(unsigned*)(e + 0x40) |= 0x800000;
            *(float*)(e + 0x4c) = 0.0f;
            *(unsigned*)(e + 0x140) |= 0x400;
            *(float*)(e + 0x50) = 0.0f;
            *(float*)(e + 0x54) = 0.0f;
            *(float*)(e + 0x58) = 0.0f;
            ((void(__thiscall*)(char*))(*(void***)e)[0x20 / 4])(e);
            return 0;
        }
        case 0x724: { // vehicle (handle): status 0x17 (unless 0x39 / 0x3a), +0x3d0 = 100, +0x9b0 = param 2
            CollectParameters(3);
            char* v = gVehPoolH_lb8->AtHandle(gScriptParams[0]);
            float f = *(float*)&gScriptParams[2];
            if ((unsigned char)v[0x3ba] != 0x39 && (unsigned char)v[0x3ba] != 0x3a)
                v[0x3ba] = 0x17;
            v[0x3d0] = 0x64;
            *(float*)(v + 0x9b0) = f;
            return 0;
        }
        case 0x72a: { // task 0x66c1a0 (ped or -1, vehicle handle), flag +0x18
            CollectParameters(2);
            int h = gScriptParams[0];
            char* v = gVehPoolH_lb8->AtHandle(gScriptParams[1]);
            void* t = TaskNew(0x1c);
            if (t)
                t = ((CTaskCtor_472*)t)->Func_66c1a0(v, 0);
            *((char*)t + 0x18) = 1;
            Func_46ad60(h, t, command);
            return 0;
        }
        case 0x72b: { // task 0x66c0b0 (ped or -1, vehicle handle, seat or -1), flag +0x1c
            CollectParameters(3);
            int h = gScriptParams[0];
            char* v = gVehPoolH_lb8->AtHandle(gScriptParams[1]);
            int door = 0;
            if (gScriptParams[2] >= 0)
                door = Func_6758b0_472(v, gScriptParams[2]);
            void* t = TaskNew(0x20);
            if (t)
                t = ((CTaskCtor_472*)t)->Func_66c0b0(v, door, 0);
            *((char*)t + 0x1c) = 1;
            Func_46ad60(h, t, command);
            return 0;
        }
        case 0x72c: // 0x407fb0 (param == 0)
            CollectParameters(1);
            Func_407fb0(gScriptParams[0] == 0);
            return 0;
        case 0x72f: { // 0xb08408 0x46aad0 (handle, float, int, 1, 3 flags, byte)
            CollectParameters(7);
            char c3 = gScriptParams[3] != 0;
            char c4 = gScriptParams[4] != 0;
            char c5 = gScriptParams[5] != 0;
            gCarCheck_b08408.Func_46aad0(gScriptParams[0], *(float*)&gScriptParams[1], gScriptParams[2], 1, c3, c4, c5,
                                         (unsigned char)gScriptParams[6]);
            return 0;
        }
        case 0x730: { // vehicle (handle, component): 0x6f57d0 on its +0x5a0 (component + 11, constant, 1.0)
            CollectParameters(2);
            char* v = gVehPoolH_lb8->AtHandle(gScriptParams[0]);
            ((CVehDmg_472*)(v + 0x5a0))->Func_6f57d0(v, gScriptParams[1] + 0xb, g_8bcd04_472, 1.0f);
            return 0;
        }
        case 0x731: { // vehicle (handle, heading degrees): rebuild its matrix rotation about Z, keep the position
            CollectParameters(2);
            CVehicle* v = (CVehicle*)gVehPoolH_lb8->AtHandle(gScriptParams[0]);
            float deg = *(float*)&gScriptParams[1];
            float* p = (*(float**)&v->m_matrix) ? (*(float**)&v->m_matrix) + 12 : (float*)((char*)v + 4);
            CVector pos = {p[0], p[1], p[2]};
            CMatrix* m = (*(CMatrix**)&v->m_matrix);
            m->SetRotateZ(v->GetHeading());
            m->Func_5b14e0((float)(deg * 3.1415927410125732 / 180.0));
            m->Func_470200(pos);
            return 0;
        }
        case 0x732: // 0x4705e0 (param 0)
            CollectParameters(1);
            AddToListA_4705e0(gScriptParams[0]);
            return 0;
        case 0x733: // 0x46f800 (param 0)
            CollectParameters(1);
            Func_46f800(gScriptParams[0]);
            return 0;
        case 0x736: // IS_PS2_KEYBOARD_KEY_JUST_PRESSED (name: gta-reversed); condition: 0x567bf0 (key, 1, "Used in script") -- always false
            CollectParameters(1);
            UpdateCompareFlag(g_c019a8_lb8.Func_567bf0((unsigned short)gScriptParams[0], 1, (intptr_t)gUsedInScript_8a3808_lb8));
            return 0;
        case 0x73e: { // random car in sphere, no save (x, y, z, radius, model; <0 any deletable) -> nearest handle or -1
            CollectParameters(5);
            float px = *(float*)&gScriptParams[0], py = *(float*)&gScriptParams[1], pz = *(float*)&gScriptParams[2];
            float r = *(float*)&gScriptParams[3];
            float best = 9999.900390625f;
            int found = -1;
            CVehPool_lb8* pool = gVehPool_lb8;
            for (int i = pool->size; i;) {
                i--;
                CVehicle* v = (CVehicle*)pool->GetAt(i);
                if (!v)
                    continue;
                int k = v->Func_70b040();
                if (k != 1 && k != 2)
                    continue;
                if ((*(unsigned char*)&v->m_nVehicleUpperFlags) & 1)
                    continue;
                if (v->m_modelIndex != gScriptParams[4] && (gScriptParams[4] >= 0 || !v->CanBeDeleted()))
                    continue;
                float* p = (*(float**)&v->m_matrix) ? (*(float**)&v->m_matrix) + 12 : (float*)((char*)v + 4);
                CVector d = {p[0] - px, p[1] - py, p[2] - pz};
                float dist = d.Magnitude();
                if (r > dist && best > dist) {
                    best = dist;
                    found = (((char*)v - pool->objects) / 0xa18 << 8) + (unsigned char)pool->flags[((char*)v - pool->objects) / 0xa18];
                }
            }
            gScriptParams[0] = found;
            StoreParameters(1);
            return 0;
        }
        case 0x70a: // (0x470360)
            Func_470360(command);
            return 0;
        case 0x70b: { // ped (handle): its 0x61d390(0) task gets 0x6c16e0(ped, param 1 != 0)
            CollectParameters(2);
            char* ped = gPedPool->AtHandle(gScriptParams[0]);
            char f = gScriptParams[1] != 0;
            if (((CPedIntel_lb8*)*(char**)(ped + 0x47c))->Func_61d390(0))
                ((CPedIntel_lb8*)*(char**)(ped + 0x47c))->Func_61d390(0)->Func_6c16e0(ped, f);
            return 0;
        }
        case 0x717: // 0x43cde0 (ped handle)
            CollectParameters(1);
            Func_43cde0_lb8(gPedPool->AtHandle(gScriptParams[0]));
            return 0;
        case 0x719: // 0x43d3e0 (0)
            Func_43d3e0(0);
            return 0;
        case 0x71a: { // condition: 0x43d630 (label, ped handle)
            CollectParameters(1);
            char* ped = gPedPool->AtHandle(gScriptParams[0]);
            char s[8];
            ReadTextLabel(s, 8);
            UpdateCompareFlag(Func_43d630_lb8(s, ped));
            return 0;
        }
        case 0x72d: // (0x48df60)
            Func_48df60(command);
            return 0;
        case 0x735: // IS_PS2_KEYBOARD_KEY_PRESSED (name: gta-reversed); condition: 0x567c00 (key, 1, "Used in script") -- always false
            CollectParameters(1);
            UpdateCompareFlag(g_c019a8b_lb8.Func_567c00((unsigned short)gScriptParams[0], 1, (intptr_t)gUsedInScript_8a3808_lb8));
            return 0;
        case 0x73b: { // vehicle (handle) +0x3db bit 6 = !param
            CollectParameters(2);
            char* v = gVehPoolH_lb8->AtHandle(gScriptParams[0]);
            if (gScriptParams[1])
                v[0x3db] &= 0xbf;
            else
                v[0x3db] |= 0x40;
            return 0;
        }
        case 0x75d:
        case 0x75e: { // 0x4a1850 / 0x4a1b80 (16-char label)
            char s[0x10];
            ReadTextLabel(s, 0x10);
            if (command == 0x75d)
                Func_4a1850_lb8(s);
            else
                Func_4a1b80_lb8(s);
            return 0;
        }
        case 0x75f: // -> 0xb12038
            gScriptParams[0] = g_b12038_lb8;
            StoreParameters(1);
            return 0;
        case 0x760: // 0xb11b60[param]
            CollectParameters(1);
            gScriptParams[0] = g_b11b60[gScriptParams[0]];
            StoreParameters(1);
            return 0;
        case 0x761: // 0x4a0cd0 (param) -> value
            CollectParameters(1);
            gScriptParams[0] = Func_4a0cd0_lb8(gScriptParams[0]);
            StoreParameters(1);
            return 0;
        case 0x749:   // as 0x708
        case 0x708: { // (decision maker, a): 0x6209c0
            CollectParameters(2);
            int i = GetScriptThingIndex(gScriptParams[0], 7);
            if (i <= 0x13)
                GetDecisionMakers()->Func_6209c0(i, gScriptParams[1]);
            return 0;
        }
        case 0x709: { // add decision maker event response (decision maker, event, task, 4 chances, 2 flags)
            CollectParameters(9);
            int i = GetScriptThingIndex(gScriptParams[0], 7);
            float* f = (float*)gScriptParams;
            float chances[4] = {f[6], f[5], f[3], f[4]}; // the original's stack order
            int tasks[2] = {gScriptParams[8], gScriptParams[7]};
            if (i <= 0x13)
                GetDecisionMakers()->Func_620a10(i, gScriptParams[1], gScriptParams[2], chances, tasks);
            return 0;
        }
        case 0x729: { // (ped, on): on gives task 0x640, off ends a running one (0x656ee0)
            CollectParameters(2);
            int h = gScriptParams[0];
            if (gScriptParams[1] > 0) {
                void* t = TaskNew(0x20);
                if (t)
                    t = ((CTaskComplexUseMobilePhone*)t)->Func_656d50(-1);
                Func_46ad60(h, t, command);
            } else {
                char* ped = gPedPool->AtHandle(h);
                CTask* t = ((CTaskMgr*)(*(char**)(ped + 0x47c) + 4))->FindTaskByTypeInSlot(3, 0x640);
                if (t && t->GetTaskType() == 0x640)
                    ((CTaskComplexUseMobilePhone*)t)->Func_656ee0(ped);
            }
            return 0;
        }
        case 0x74f: // (ped, type): intelligence 0x61d150
            CollectParameters(2);
            UpdateCompareFlag((*(CPedIntelligence_d18**)(gPedPool->AtHandle(gScriptParams[0]) + 0x47c))->Func_61d150(gScriptParams[1]));
            return 0;
        case 0x750: { // (object flag 0x80 at +0x1c) (object, on)
            CollectParameters(2);
            char* o = gObjectPool->AtHandle(gScriptParams[0]);
            if (gScriptParams[1])
                *(unsigned*)(o + 0x1c) |= 0x80;
            else
                *(unsigned*)(o + 0x1c) &= ~0x80u;
            return 0;
        }
        case 0x75c: // does blip exist (handle)
            CollectParameters(1);
            UpdateCompareFlag(Func_59f940(gScriptParams[0]) != -1);
            return 0;
        case 0x762: { // task die (ped)
            CollectParameters(1);
            void* t = TaskNew(0x28);
            if (t)
                t = ((CTaskComplexDie*)t)->Func_652310(0, 0, 0xf, 4.0f, 0.0f, 0, 0, 0, 0);
            Func_46ad60(gScriptParams[0], t, command);
            return 0;
        }
        case 0x70d: // rebuild player (player): clump from its clothes description
            CollectParameters(1);
            Func_5bc1d0(*(int*)gPlayers[gScriptParams[0]], 0);
            Func_462c70();
            return 0;
        case 0x767:
        case 0x76a: { // zone info of a navigation zone (name, value): 0x767 flags +0xf low 5 bits, 0x76a byte +0xa
            char name[8];
            ReadTextLabel(name, 8);
            CollectParameters(1);
            short z = (short)Func_586840(name, 2);
            if (z < 0)
                return 0;
            char* info = gZoneInfos[*(unsigned short*)(gNavZones[z] + 0x1c)];
            if (command == 0x767)
                info[0xf] ^= (info[0xf] ^ (char)gScriptParams[0]) & 0x1f;
            else
                info[0xa] = (char)gScriptParams[0];
            return 0;
        }
        case 0x746: // set relationship (how, of ped type, to ped type)
            CollectParameters(3);
            SetPedRelationship(gScriptParams[0], gScriptParams[1], GetPedTypeBit(gScriptParams[2]));
            return 0;
    }
    unsigned label = kCases_472860[command - 1800];
    if (label == 0x4728cc) // commands that do nothing
        return 0;
    if (label != 0x474606)
        gta_missing_at(label, "ProcessCommands1800To1899 case");
    return -1;
}
