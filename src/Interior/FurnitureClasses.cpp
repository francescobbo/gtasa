// Boundary: the furniture classes (FurnitureGroup_c, FurnitureItem, FurnitureSubGroup_c, Furniture_c, FurnitureManager_c; FurnitureMgr.h), address run 0x5a6240-0x5a67e0

#include "Common.h"
#include "Vector.h"
#include "RdataConsts.h"
#include <windows.h>
#include "Placeable.h"
#include "Pool.h"
#include <stdio.h>
#include <new>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "List_4b0300.h"
#include "FurnGroup.h"
#include "FurnitureTypes.h"
#include "FurnitureMgr.h"
#include "InteriorMgr.h"
#include "Interior.h"
#include "Ped.h"
#include "Timer.h"
#include "Object.h"
#include "ControllerCameraDrafts.h"
#include "rw_api.h"
#include "DataGlobals.h"
#include "DraftArg.h"
#include "Entity.h"
#include "Pickups.h"
#include "PedPopulation.h"
#include "Crime.h"
#include "Clock.h"
#include "Building.h"
#include "Task.h"
#include "tasks/TaskComplexClasses.h"
#include "BaseModelInfo.h"
#include "ColModel.h"
#include "PedModelInfo.h"
#include "EntryExit.h"
#include "Brains.h"
#include "TaskManager.h"
#include "PedIntelligence.h"
#include "PathFind.h"
#include "Camera.h"
#include "Zone.h"
#include "ZoneInfo.h"
#include "AnimManager.h"
#include "DataGlobalsC.h"

void WorldRemove(class CEntity* e); // 0x57c480
extern float g_9433dc;
extern float g_9433f0;
extern unsigned int gLastSpawnTime_c40edc;
void RemovePed_62e8f0(CEntity* e); // 0x62e8f0
int RandomRange(int lo, int hi);   // 0x407320
extern unsigned char gFlag_c40ee0;
extern int g_c40ee8;
static int FloatBits(float f) {
    union {
        float f;
        int i;
    } u;
    u.f = f;
    return u.i;
}
static float BitsFloat(int i) {
    union {
        float f;
        int i;
    } u;
    u.i = i;
    return u.f;
}
void StreamSpecialPeds(int a0);                        // 0x40cc20
void LoadAllRequestedModels_40fc00(bool onlyPriority); // 0x40fc00
extern "C" __declspec(noreturn) void __cdecl gta_missing_at(unsigned addr, const char* what);
extern char gPedFlags[16];
static inline void EnsureMatrix_5a74b0(CPlaceable* obj) {
    obj->AllocateMatrix();                                  // 0x560570
    obj->m_placement.UpdateMatrix((CMatrix*)obj->m_matrix); // 0x5600f0
}
int Func_62d160();                // 0x62d160
int Func_62ef20(short type);      // 0x62ef20 (Entity/Ped/PedPopulation.cpp)
int GetLoadedPedModel(int start); // 0x4082b0
extern unsigned char gBranchDraft_c40eda;
extern unsigned int gBranchDraft_9433f8;
static inline float Bits2F_5a74b0(unsigned int v) {
    float f;
    memcpy(&f, &v, sizeof f);
    return f;
}
static inline unsigned int F2Bits_5a74b0(float f) {
    unsigned int v;
    memcpy(&v, &f, sizeof v);
    return v;
}
static int BranchKind_5b04a0() {
    int r = (int)((float)((rand() & 0xffff) * 3.0517578125e-5) * 100.0);
    if (r >= 0x33) return 0;
    if (r >= 0x1a) return 3;
    return r < 0xb ? 9 : 6;
}
int GetLoadedPedModel(int start); // 0x4082b0
int RandomRange(int lo, int hi);  // 0x407320
void WorldAdd(void* ent);         // 0x57c410
static inline void DestroyMatrix_5a74b0(void* m) { ((CMatrix*)m)->~CMatrix(); }
class CBuilding;
void WorldRemove(void* ent);                                                                                                                                                         // 0x57c480
void RequestModel_408b00(int id, int flags);                                                                                                                                         // 0x408b00
extern char gPedFlags[16];                                                                                                                                                           // 0xc40eb4
void FindObjectsInRange_57dc80(CVector* pos, float radius, bool flat, short* count, short max, CEntity** out, bool buildings, bool vehicles, bool peds, bool objects, bool dummies); // 0x57dc80
static float* Draft_PedBoxPos_5ae680(CPlaceable* ped) {
    return ped->m_matrix ? &ped->m_matrix->pos.x : &ped->m_placement.x;
}
static bool Draft_OutsideBox_5ae680(const float* mn, const float* mx, const float* v) {
    return mn[0] > v[0] || mx[0] < v[0] || mn[1] > v[1] || mx[1] < v[1] || mn[2] > v[2] || mx[2] < v[2];
}
extern float g_945314; // 0x945314
extern int gDraft_c40a2c;
extern int gDraft_c40a30[64];
extern void* gDraft_c40ec4;
static float BitsF_5a9920(unsigned int b) {
    union {
        unsigned int u;
        float f;
    } x;
    x.u = b;
    return x.f;
}

// 0x5a6240
FurnitureGroup_c::FurnitureGroup_c() {}

// 0x5a6250 target: ??1FurnitureGroup_c@@QAE@XZ

// 0x5a6260
FurnitureItem::FurnitureItem() {}

// 0x5a6270 target: ??1FurnitureItem@@QAE@XZ

// 0x5a6280
FurnitureSubGroup_c::FurnitureSubGroup_c() {}

// 0x5a6320
Furniture_c::Furniture_c() {}

// 0x5a6330 target: ??1Furniture_c@@QAE@XZ

// takes the next free record (false when all 0x80 are used), fills it, puts it at the list's front;
// a1..a4 are unused

// 0x5a6560
bool FurnitureGroup_c::AddSubGroup(int a0, int a1, int a2, int a3, int a4, unsigned char a5, unsigned char a6, unsigned char a7) {
    if (g_currSubGroupId < 0x80) {
        FurnitureSubGroup_c* r = &g_subGroupStore[g_currSubGroupId++];
        r->m_SubGroupId = a0;
        r->m_canPlaceInFrontOfWindow = a5;
        r->m_isTall = a6;
        r->m_canSteal = a7;
        m_list.AddToFront((CListLink*)r);
        return true;
    }
    return false;
}

// 0x5a6440
int FurnitureSubGroup_c::GetRandomId(unsigned char c) {
    Furniture_c* head = (Furniture_c*)m_list.head;
    if (c == 0xff) {
        int n = m_list.Func_4b03d0();
        float t = (float)(rand() & 0xffff) * (1.0 / 32768.0);
        int k = (int)((float)n * t);
        Furniture_c* node = (Furniture_c*)m_list.GetAt(true, k);
        return (int)node->Id();
    }
    int total = 0;
    for (Furniture_c* node = head; node; node = (Furniture_c*)node->m_pair.next) {
        if (c >= (unsigned char)node->m_nWealthMin && c <= (unsigned char)node->m_nWealthMax) total++;
    }
    float t = (float)(rand() & 0xffff) * (1.0 / 32768.0);
    int k = (int)((float)total * t);
    int i = 0;
    for (Furniture_c* node = head; node; node = (Furniture_c*)node->m_pair.next) {
        if (c >= (unsigned char)node->m_nWealthMin && c <= (unsigned char)node->m_nWealthMax) {
            if (i == k) return node->Id();
            i++;
        }
    }
    return -1;
}

// Picks random cells until one holds `want`; returns its x/y through outX/outY.
// Out-of-grid picks read as 1.

// 0x5a65c0
Furniture_c* FurnitureGroup_c::GetFurniture(int param_2, unsigned int param_3, unsigned int param_4) {
    FurnitureSubGroup_c* iVar1;
    Furniture_c* uVar2;

    iVar1 = (FurnitureSubGroup_c*)m_list.head;
    while (true) {
        if (iVar1 == 0) {
            return 0;
        }
        if (iVar1->m_SubGroupId == param_2) break;
        iVar1 = (FurnitureSubGroup_c*)iVar1->m_pair.next;
    }
    uVar2 = iVar1->GetFurniture((short)((short)param_3), (unsigned char)((unsigned char)param_4));
    return uVar2;
}

// 0x5a6600
unsigned int FurnitureGroup_c::GetRandomId(int param_2, unsigned int param_3) {
    FurnitureSubGroup_c* iVar1;
    unsigned int uVar2;

    iVar1 = (FurnitureSubGroup_c*)m_list.head;
    while (true) {
        if (iVar1 == 0) {
            return 0xffffffff;
        }
        if (iVar1->m_SubGroupId == param_2) break;
        iVar1 = (FurnitureSubGroup_c*)iVar1->m_pair.next;
    }
    uVar2 = iVar1->GetRandomId((unsigned char)((unsigned char)param_3));
    return uVar2;
}

// 0x5a6670
Furniture_c* FurnitureManager_c::GetFurniture(int param_2, int param_3, unsigned int param_4, unsigned int param_5) {
    FurnitureSubGroup_c* iVar1;
    Furniture_c* uVar2;

    iVar1 = (FurnitureSubGroup_c*)m_groups[param_2].m_list.head;
    while (true) {
        if (iVar1 == 0) {
            return 0;
        }
        if (iVar1->m_SubGroupId == param_3) break;
        iVar1 = (FurnitureSubGroup_c*)iVar1->m_pair.next;
    }
    uVar2 = iVar1->GetFurniture((short)((short)param_4), (unsigned char)((unsigned char)param_5));
    return uVar2;
}

// 0x5a66b0
unsigned int FurnitureManager_c::GetRandomId(int param_2, int param_3, unsigned int param_4) {
    FurnitureManager_c* param_1 = this;
    FurnitureSubGroup_c* iVar1;
    unsigned int uVar2;

    iVar1 = (FurnitureSubGroup_c*)(intptr_t)param_1->m_groups[param_2].m_list.head;
    while (true) {
        if (iVar1 == 0) {
            return 0xffffffff;
        }
        if (iVar1->m_SubGroupId == param_3) break;
        iVar1 = (FurnitureSubGroup_c*)iVar1->m_pair.next;
    }
    uVar2 = ((FurnitureSubGroup_c*)(intptr_t)((intptr_t)iVar1))->GetRandomId((unsigned char)((unsigned char)param_4));
    return uVar2;
}

// 0x5a62d0
FurnitureSubGroup_c::~FurnitureSubGroup_c() {}

// 0x5a6520
int FurnitureGroup_c::Init() { return 1; }

// 0x5a6530
void FurnitureGroup_c::Exit() {
    FurnitureSubGroup_c* iVar1;

    for (iVar1 = (FurnitureSubGroup_c*)m_list.head; iVar1 != 0; iVar1 = (FurnitureSubGroup_c*)iVar1->m_pair.next) {
        iVar1->m_list.Func_4b03c0();
    }
    m_list.Func_4b03c0();
    return;
}

// 0x5a6340
// Partial reconstruction. Unwritten call paths stop at their original addresses.
Furniture_c* FurnitureSubGroup_c::GetFurniture(short param_2, unsigned char param_3) {
    Furniture_c* iVar1;
    int iVar0;
    CListLink* pvVar2;
    int iVar3;
    int iVar4;

    if (param_2 < 0) {
        if (param_3 == 0xffffffff) {
            int nCount = m_list.Func_4b03d0();
            float fRand = (float)(rand() & 0xffff) * 0.000030517578125;
            iVar0 = (int)((float)nCount * fRand); // 0x853e30 = _ftol
            pvVar2 = m_list.GetAt((bool)(true), (int)(iVar0));
            return (Furniture_c*)pvVar2;
        }
        int nCount = 0;
        for (iVar1 = (Furniture_c*)m_list.head; iVar1 != 0; iVar1 = (Furniture_c*)iVar1->m_pair.next) {
            if (((unsigned char)param_3 >= (unsigned char)iVar1->m_nWealthMin) && (param_3 <= (unsigned char)iVar1->m_nWealthMax)) {
                nCount++;
            }
        }
        float fRand = (float)(rand() & 0xffff) * 0.000030517578125;
        iVar3 = (int)(fRand * (float)nCount); // 0x853e30 = _ftol
        iVar4 = 0;
        for (iVar1 = (Furniture_c*)m_list.head; iVar1 != 0; iVar1 = (Furniture_c*)iVar1->m_pair.next) {
            if (((unsigned char)param_3 >= (unsigned char)iVar1->m_nWealthMin) && (param_3 <= (unsigned char)iVar1->m_nWealthMax)) {
                if (iVar4 == iVar3) {
                    return iVar1;
                }
                iVar4 = iVar4 + 1;
            }
        }
    } else {
        iVar1 = (Furniture_c*)m_list.head;
        if (iVar1 != 0) {
            do {
                if (iVar1->Id() == param_2) {
                    return iVar1;
                }
                iVar1 = (Furniture_c*)iVar1->m_pair.next;
            } while (iVar1 != 0);
            return 0;
        }
    }
    return 0;
}

// 0x5a66f0
FurnitureManager_c::FurnitureManager_c() {}

// clears the list at +0x206c, then for each of the 9 entries walks its node list (payload +0xc) and clears the entry

// 0x5a6630
void FurnitureManager_c::Exit() {
    FurnitureGroup_c* param_1 = m_groups;
    int iVar2 = 9;
    m_freeList.Func_4b03c0();
    do {
        for (FurnitureSubGroup_c* iVar1 = (FurnitureSubGroup_c*)param_1->m_list.head; iVar1 != 0; iVar1 = (FurnitureSubGroup_c*)iVar1->m_pair.next) {
            iVar1->m_list.Func_4b03c0();
        }
        param_1->m_list.Func_4b03c0();
        param_1++;
        iVar2--;
    } while (iVar2 != 0);
}

// 0x5a6770
// implicit member destruction (m_freeList, then m_nodes, then m_groups); the original's element dtors are thunks to 0x4b02f0 / 0x4b02d0
FurnitureManager_c::~FurnitureManager_c() {}

// 0x89b350 target: ??__Eg_furnitureMan@@YAXXZ

// 0x89d910 target: ??__Fg_furnitureMan@@YAXXZ
FurnitureManager_c g_furnitureMan; // 0xc384f8 (its m_freeList is the list at 0xc3a564)

// 0x89b3d0 target: ??__Eg_subGroupStore@@YAXXZ

// 0x89d8d0 target: ??__Fg_subGroupStore@@YAXXZ
FurnitureSubGroup_c g_subGroupStore[0x80]; // 0xc3a570

// 0x89b400 target: ??__EgFurnItems_c3b370@@YAXXZ

// 0x89d8f0 target: ??__FgFurnItems_c3b370@@YAXXZ
Furniture_c gFurnItems_c3b370[0x100]; // 0xc3b370

// walks the list at +0x5c: a node whose entity the player still holds (type 4, flag 0x2000) is kept and
// reset to 3 with a timer; any other entity is removed from the world and deleted; each node goes to the free list
