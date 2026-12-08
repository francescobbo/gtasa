// Boundary: unproven: Interior_c shop furnishing (FurnishShop, Shop_FurnishEdges, Shop_FurnishAisles, Shop_AddShelfInfo), address run 0x5b0420-0x5b0b80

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
unsigned int gBranchDraft_9433f8 = 2; // 0x9433f8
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

// 0x5b0420
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void Interior_c::Shop_AddShelfInfo(int param_2, int param_3, int param_4) {
    Interior_c* param_1 = this;
    int iVar1;

    if (1 < gBranchDraft_9433f8) {
        float fRnd = (float)(rand() & 0xffff) * 3.0517578125e-05; // 1/32768, stored as float
        iVar1 = (int)(fRnd * 100.0);
        if (0x3c < iVar1) {
            ((Interior_c*)(intptr_t)param_1)->AddInteriorInfo((unsigned char)(8), (float)((float)param_2), (float)((float)param_3), (int)(param_4), 0);
            gBranchDraft_9433f8 = 1;
            return;
        }
    }
    gBranchDraft_9433f8 = gBranchDraft_9433f8 + 1;
    return;
}

// 0x5b0ad0
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void Interior_c::FurnishShop(unsigned char param_2) {
    Interior_c* param_1 = this;
    int iVar1;

    param_1->m_furnitureGroupId = param_2; // +0x790
    iVar1 = (int)param_1->m_box->m_door;
    if ((5 < iVar1 + -1) || (5 < (int)((unsigned int)param_1->m_box->m_width - iVar1))) {
        ((Interior_c*)(intptr_t)param_1)->SetTilesStatus((int)(0), (int)(0), (int)(1), (int)(1), (int)(2), (char)('\0'));
        ((Interior_c*)(intptr_t)param_1)->SetTilesStatus((int)(0), (int)(param_1->m_box->m_depth - 1), (int)(1), (int)(1), (int)(2), (char)('\0'));
        ((Interior_c*)(intptr_t)param_1)->SetTilesStatus((int)(param_1->m_box->m_width - 1), (int)(0), (int)(1), (int)(1), (int)(2), (char)('\0'));
        ((Interior_c*)(intptr_t)param_1)->SetTilesStatus((int)(param_1->m_box->m_width - 1), (int)(param_1->m_box->m_depth - 1), (int)(1), (int)(1), (int)(2), (char)('\0'));
        param_1->Shop_PlaceFixedUnits();
        param_1->Shop_FurnishEdges();
        param_1->Shop_FurnishAisles();
    }
    return;
}

// Ghidra's ladder `((iVar2 < 0xb) - 1 & 0xfffffffd) + 9` gives 9 below 0xb, 6 below 0x1a.

// 0x5b04a0
void Interior_c::Shop_FurnishEdges() {
    Interior_c* param_1 = this;
    int iVar2, iVar4, iVar6, iVar7, local_c;
    unsigned int uVar3, uVar5;
    signed char cVar1;
    Interior_c* ba = param_1;
    Interior_c* bs = param_1;

    uVar3 = param_1->m_box->m_width;
    uVar5 = param_1->m_box->m_depth;
    iVar4 = (int)uVar3 - 1;
    iVar6 = 1;
    local_c = BranchKind_5b04a0();
    if (1 < iVar4) {
        do {
            iVar2 = this->Shop_PlaceEdgeUnits(local_c, iVar6, (int)uVar5 - 1, 0);
            iVar6 += iVar2;
        } while (iVar6 < iVar4);
    }
    iVar6 = (int)uVar5 - 2;
    iVar7 = 1;
    local_c = BranchKind_5b04a0();
    if (0 < iVar6) {
        do {
            iVar2 = this->Shop_PlaceEdgeUnits(local_c, 0, iVar7, 1);
            iVar7 += iVar2;
        } while (iVar7 <= iVar6);
    }
    iVar7 = 1;
    local_c = BranchKind_5b04a0();
    if (0 < iVar6) {
        do {
            iVar2 = this->Shop_PlaceEdgeUnits(local_c, iVar4, iVar7, 3);
            iVar7 += iVar2;
        } while (iVar7 <= iVar6);
    }
    iVar2 = (int)uVar3 - 2;
    local_c = 1;
    if (0 < iVar2) {
        do {
            cVar1 = param_1->m_box->m_tDoorStart;
            if (cVar1 == -1 || local_c < cVar1 || param_1->m_box->m_tDoorEnd < local_c) {
                if (1 < gBranchDraft_9433f8) {
                    if (0x3c < (int)((float)((rand() & 0xffff) * 3.0517578125e-5) * 100.0)) {
                        bs->AddInteriorInfo(8, (float)local_c, (float)iVar6, 2, 0);
                        gBranchDraft_9433f8 = 0;
                    }
                }
                gBranchDraft_9433f8 += 1;
            }
            if (this->GetTileStatus(local_c, 1) == 0) {
                ba->SetTilesStatus(local_c, 1, 1, 1, 2, 0);
            }
            local_c = local_c + 1;
        } while (local_c <= iVar2);
    }
    iVar6 = (int)uVar5 - 3;
    local_c = 2;
    if (1 < iVar6) {
        do {
            cVar1 = param_1->m_box->m_lDoorStart;
            if (cVar1 == -1 || local_c < cVar1 || param_1->m_box->m_lDoorEnd < local_c) {
                if (1 < gBranchDraft_9433f8) {
                    if (0x3c < (int)((float)((rand() & 0xffff) * 3.0517578125e-5) * 100.0)) {
                        bs->AddInteriorInfo(8, 1.0f, (float)local_c, 3, 0);
                        gBranchDraft_9433f8 = 0;
                    }
                }
                gBranchDraft_9433f8 += 1;
            }
            cVar1 = param_1->m_box->m_rDoorStart;
            if (cVar1 == -1 || local_c < cVar1 || param_1->m_box->m_rDoorEnd < local_c) {
                if (1 < gBranchDraft_9433f8) {
                    if (0x3c < (int)((float)((rand() & 0xffff) * 3.0517578125e-5) * 100.0)) {
                        bs->AddInteriorInfo(8, (float)iVar2, (float)local_c, 1, 0);
                        gBranchDraft_9433f8 = 0;
                    }
                }
                gBranchDraft_9433f8 += 1;
            }
            local_c = local_c + 1;
        } while (local_c <= iVar6);
    }
    iVar2 = (int)uVar3 - 3;
    iVar4 = 2;
    if (1 < iVar2) {
        do {
            if (this->GetTileStatus(iVar4, 2) == 0) {
                ba->SetTilesStatus(iVar4, 2, 1, 1, 2, 0);
            }
            ba->SetTilesStatus(iVar4, iVar6, 1, 1, 3, 0);
            iVar4 = iVar4 + 1;
        } while (iVar4 <= iVar2);
    }
    iVar4 = 3;
    if (2 < (int)(uVar5 - 4)) {
        do {
            ba->SetTilesStatus(2, iVar4, 1, 1, 3, 0);
            ba->SetTilesStatus(iVar2, iVar4, 1, 1, 3, 0);
            iVar4 = iVar4 + 1;
        } while (iVar4 <= (int)(uVar5 - 4));
    }
    ba->SetTilesStatus(3, 3, (int)uVar3 - 6, 1, 3, 0);
}

// Partial draft: the strip loops of 0x5b08a0 are not checked against the original.

// 0x5b08a0
void Interior_c::Shop_FurnishAisles() {
    Interior_c* param_1 = this;
    unsigned int uVar4 = param_1->m_box->m_width;
    unsigned int uVar7 = param_1->m_box->m_depth;
    int iVar5 = (int)uVar4 - 6;
    int iVar1 = (int)uVar7 - 7;
    if (0 < iVar5 && 0 < iVar1) {
        Interior_c* ba = param_1;
        this->AddGotoPt(2, 3, -0.5f, -0.5f);
        int iVar8 = (int)uVar7 - 3;
        this->AddGotoPt(2, iVar8, -0.5f, 0.5f);
        uVar7 = 0;
        if (0 < iVar5) {
            do {
                int iVar6 = 4;
                int local_c = BranchKind_5b04a0();
                unsigned int uVar3 = uVar7 & 3;
                int local_10 = iVar1;
                if (uVar3 == 0) {
                    if (uVar7 != uVar4 - 7 && 0 < iVar1) {
                        do {
                            int iVar2 = this->Shop_PlaceEdgeUnits(local_c, (int)uVar7 + 3, iVar6, 3);
                            iVar6 += iVar2;
                            local_10 = local_10 - 1;
                        } while (local_10 != 0);
                    }
                } else if (uVar3 == 1) {
                    if (0 < iVar1) {
                        do {
                            int iVar2 = this->Shop_PlaceEdgeUnits(local_c, (int)uVar7 + 3, iVar6, 1);
                            iVar6 += iVar2;
                            local_10 = local_10 - 1;
                        } while (local_10 != 0);
                    }
                } else if (uVar3 == 2) {
                    int iVar2 = 0;
                    if (0 < iVar1) {
                        do {
                            param_1->Shop_AddShelfInfo((int)uVar7 + 3, iVar2 + 4, 3);
                            iVar2 = iVar2 + 1;
                        } while (iVar2 < iVar1);
                    }
                } else if (uVar3 == 3) {
                    int iVar2 = (int)uVar7 + 3;
                    ba->SetTilesStatus(iVar2, 4, 1, iVar1, 3, 0);
                    this->AddGotoPt(iVar2, 3, -0.5f, -0.5f);
                    this->AddGotoPt(iVar2, iVar8, -0.5f, 0.5f);
                }
                uVar7 = uVar7 + 1;
            } while ((int)uVar7 < iVar5);
        }
        this->AddGotoPt((int)uVar7 + 3, 3, 0.5f, -0.5f);
        this->AddGotoPt((int)uVar7 + 3, iVar8, 0.5f, 0.5f);
    }
}
