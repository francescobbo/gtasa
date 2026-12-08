// Boundary: unproven: Interior_c kitchen and lounge furnishing (FurnishKitchen, Lounge_AddTV), address run 0x5ac600-0x5adf40 between two InteriorGroup_c runs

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

// 0x5ad370
void Interior_c::Lounge_AddChairInfo(int param_2, int param_3, CEntity* param_4) {
    Interior_c* param_1 = this;
    if (param_2 == 0) {
        param_1->AddInteriorInfo((unsigned char)(1), (float)((float)param_3 + (float)0.5), (float)((float)(int)(this->m_box->m_depth - 1) - (float)1.0), (int)(2), param_4);
        return;
    }
    if (param_2 == 2) {
        param_1->AddInteriorInfo((unsigned char)(1), (float)((float)param_3 + (float)0.5), (float)(1.0), (int)(0), param_4);
        return;
    }
    if (param_2 == 1) {
        param_1->AddInteriorInfo((unsigned char)(1), (float)(1.0), (float)((float)param_3 + (float)0.5), (int)(3), param_4);
        return;
    }
    if (param_2 == 3) {
        param_1->AddInteriorInfo((unsigned char)(1), (float)((float)(int)(this->m_box->m_width - 1) - (float)1.0), (float)((float)param_3 + (float)0.5), (int)(1), param_4);
    }
    return;
}

// 0x5ad470
void Interior_c::Lounge_AddSofaInfo(int param_2, int param_3, CEntity* param_4) {
    Interior_c* param_1 = this;
    float fVar1;
    float fVar2;

    if (param_2 == 0) {
        fVar1 = (float)0.5;
        fVar2 = (float)(int)(this->m_box->m_depth - 1) - (float)1.0;
        param_1->AddInteriorInfo((unsigned char)(1), (float)((float)param_3 + fVar1), (float)(fVar2), (int)(2), param_4);
        param_1->AddInteriorInfo((unsigned char)(1), (float)((float)param_3 + fVar1 + (float)1.0), (float)(fVar2), (int)(2), param_4);
        return;
    }
    if (param_2 == 2) {
        fVar1 = (float)0.5;
        param_1->AddInteriorInfo((unsigned char)(1), (float)((float)param_3 + fVar1), (float)(1.0), (int)(0), param_4);
        param_1->AddInteriorInfo((unsigned char)(1), (float)((float)param_3 + fVar1 + (float)1.0), (float)(1.0), (int)(0), param_4);
        return;
    }
    if (param_2 == 1) {
        fVar1 = (float)0.5;
        param_1->AddInteriorInfo((unsigned char)(1), (float)(1.0), (float)((float)param_3 + fVar1), (int)(3), param_4);
        param_1->AddInteriorInfo((unsigned char)(1), (float)(1.0), (float)((float)param_3 + fVar1 + (float)1.0), (int)(3), param_4);
        return;
    }
    if (param_2 == 3) {
        fVar1 = (float)(int)(this->m_box->m_width - 1) - (float)1.0;
        fVar2 = (float)0.5;
        param_1->AddInteriorInfo((unsigned char)(1), (float)(fVar1), (float)((float)param_3 + fVar2), (int)(1), param_4);
        param_1->AddInteriorInfo((unsigned char)(1), (float)(fVar1), (float)((float)param_3 + fVar2 + (float)1.0), (int)(1), param_4);
    }
    return;
}

// 0x5ac600
void Interior_c::Kitchen_FurnishEdges() {
    Interior_c* param_1 = this;
    tEffectInterior* cfg = param_1->m_box;
    int iVar9 = cfg->m_width - 1;
    int iVar10 = cfg->m_depth - 1;
    int local_1c = iVar10;
    bool local_12 = false, local_11 = false;
    float local_8 = (float)iVar9;
    float local_20 = 0.0f, local_28 = 0.0f;
    float afStack_22c[31];
    unsigned int auStack_1b0[32];
    float afStack_130[33];
    float local_ac[32] = {0};
    int local_18 = 0;
    int local_2c = 0, local_24 = 0;
    float local_c = 0.0f, local_10 = 0.0f;
    Furniture_c* obj;
    int iVar7, iVar9b, iVar10b;
    unsigned int uVar11;
    signed char cmax;

    obj = g_furnitureMan.GetFurniture(4, 7, (short)this->m_furnitureId, cfg->m_status);
    if (Func_5a82c0(obj, 0, iVar10, 0.0f, 1, Bits2F_5a74b0(1), &local_20, &local_28, 0) != 0) local_12 = true;
    if (Func_5a82c0(obj, iVar9, iVar10, 0.0f, 1, 0.0f, &local_20, &local_28, 0) != 0) local_11 = true;

    cmax = cfg->m_lDoorEnd > cfg->m_lWindowEnd ? cfg->m_lWindowEnd : cfg->m_lDoorEnd;
    uVar11 = cmax < 1 ? 0u : (unsigned int)cmax;
    cmax = cfg->m_rDoorEnd > cfg->m_rWindowEnd ? cfg->m_rWindowEnd : cfg->m_rDoorEnd;
    local_10 = (float)(cmax < 1 ? 0 : cmax);

    if ((int)local_10 < 1) {
        if ((int)uVar11 < 1) {
            local_c = (float)local_1c;
            local_10 = (float)rand() * (float)0.000030517578125;
            uVar11 = (unsigned int)(int)(local_10 * local_c);
            local_10 = (float)rand() * (float)0.000030517578125;
            local_10 = (float)(int)(local_10 * local_c);
        } else {
            local_10 = 0.0f;
        }
        if ((int)uVar11 < 1) goto LAB_5ac762;
    } else if ((int)uVar11 < 1) {
        uVar11 = 0;
        goto LAB_5ac762;
    }
    ((Interior_c*)(intptr_t)param_1)->SetTilesStatus(0, 0, 1, (int)uVar11, 2, 0);
LAB_5ac762:
    if (0 < (int)local_10) {
        ((Interior_c*)(intptr_t)param_1)->SetTilesStatus(iVar9, 0, 1, (int)local_10, 2, 0);
    }
    obj = g_furnitureMan.GetFurniture(4, 0, (short)this->m_furnitureId, cfg->m_status);
    Func_5a82c0(obj, 0, (int)uVar11, 0.0f, 1, Bits2F_5a74b0(1), &local_20, &local_28, 0);
    obj = g_furnitureMan.GetFurniture(4, 2, (short)this->m_furnitureId, cfg->m_status);
    Func_5a82c0(obj, iVar9, (int)local_10, 0.0f, 1, Bits2F_5a74b0(3), &local_20, &local_28, 0);

    cmax = cfg->m_tWindowStart;
    iVar7 = cmax != -1 ? (int)cmax : -1;
    CEntity* hitEnt = ((Interior_c*)(intptr_t)param_1)->PlaceFurnitureOnWall(4, 3, (int)this->m_furnitureId, 0, 1, 0, iVar7, 0, &local_2c, &local_24, 0, 0, 0, 0);
    if (hitEnt != 0) {
        local_24 = local_24 + 1;
        local_c = (float)cfg->m_depth - 1.5;
        ((Interior_c*)(intptr_t)param_1)->AddInteriorInfo(5, (float)local_24, local_c, 2, 0);
    }
    ((Interior_c*)(intptr_t)param_1)->PlaceFurnitureOnWall(4, 5, (int)this->m_furnitureId, 0, 1, -1, -1, 0, &local_2c, &local_24, 0, 0, 0, 0);
    ((Interior_c*)(intptr_t)param_1)->PlaceFurnitureOnWall(4, 4, (int)this->m_furnitureId, 0, 1, -1, -1, 0, &local_2c, &local_24, 0, 0, 0, 0);
    ((Interior_c*)(intptr_t)param_1)->PlaceFurnitureOnWall(4, 6, (int)this->m_furnitureId, 0, 1, -1, -1, 0, &local_2c, &local_24, 0, 0, 0, 0);
    obj = g_furnitureMan.GetFurniture(4, 1, (short)this->m_furnitureId, cfg->m_status);

    local_18 = 0;
    iVar7 = (int)uVar11 + 1;
    if (iVar7 < local_1c) {
        do {
            if (Func_5a82c0(obj, 0, iVar7, 0.0f, 1, Bits2F_5a74b0(1), &local_20, &local_28, 0) != 0) {
                iVar9b = local_18 + 1;
                afStack_22c[local_18] = 0.5 + 0.0;
                local_18 = iVar9b;
                afStack_130[iVar9b] = (float)0.5 + (float)iVar7;
                auStack_1b0[iVar9b] = F2Bits_5a74b0(90.0f);
            }
            iVar7 = iVar7 + 1;
        } while (iVar7 < local_1c);
    }
    {
        int ci = 1;
        if (1 < (int)local_8) {
            do {
                int fi = ci;
                if (Func_5a82c0(obj, ci, local_1c, 0.0f, 1, 0.0f, &local_20, &local_28, 0) != 0) {
                    iVar7 = local_18 + 1;
                    afStack_22c[local_18] = (float)fi + (float)0.5;
                    local_18 = iVar7;
                    afStack_130[iVar7] = (float)0.5 + (float)local_1c;
                    auStack_1b0[iVar7] = 0;
                }
                ci = fi + 1;
            } while (ci < (int)local_8);
        }
    }
    local_1c = local_1c - 1;
    iVar7 = (int)local_10 + 1;
    if (iVar7 <= local_1c) {
        do {
            if (Func_5a82c0(obj, (int)local_8, iVar7, 0.0f, 1, Bits2F_5a74b0(3), &local_20, &local_28, 0) != 0) {
                iVar9b = local_18 + 1;
                afStack_22c[local_18] = (float)(int)local_8 + (float)0.5;
                local_18 = iVar9b;
                afStack_130[iVar9b] = (float)0.5 + (float)iVar7;
                *(float*)&auStack_1b0[iVar9b] = 270.0f; // 0x8b02b8 float literal (fld/fstp of the pooled constant)
            }
            iVar7 = iVar7 + 1;
        } while (iVar7 <= local_1c);
    }
    obj = g_furnitureMan.GetFurniture(4, 10, -1, cfg->m_status);
    iVar7 = rand();
    if (iVar7 < 0x3fff && local_12) {
        local_8 = (float)cfg->m_depth - (float)0.5;
        ((Interior_c*)(intptr_t)param_1)->PlaceObject(1, obj, 0.5f, local_8, 1.05f, 45.0f);
    } else if (local_11) {
        local_8 = (float)cfg->m_width - (float)0.5;
        ((Interior_c*)(intptr_t)param_1)->PlaceObject(1, obj, local_8, (float)cfg->m_depth - (float)0.5, 1.05f, 315.0f);
    }

    if (0 < local_18) {
        // draft: the decomp's random-slot selection; the exact draw order is not matched yet
        int iSlot;
        local_8 = (float)local_18;
        local_c = (float)rand() * (float)0.000030517578125;
        iSlot = (int)(local_c * local_8);
        local_ac[iSlot] = 1.0f;
        local_10 = (float)iSlot;
        local_c = (float)rand() * (float)0.000030517578125;
        iSlot = (int)(local_c * local_8);
        iVar9b = 0;
        if (local_ac[iSlot] == 1.0f) {
            do {
                if (0x1d < iVar9b) break;
                local_c = (float)rand() * (float)0.000030517578125;
                iSlot = (int)(local_c * local_8);
                iVar9b = iVar9b + 1;
            } while (local_ac[iSlot] == 1.0f);
            if (iVar9b == 0x1e) iSlot = -1;
        }
        {
            unsigned char bVar2 = cfg->m_status;
            if (bVar2 < 0x4b) {
                if (bVar2 < 0x32) {
                    local_8 = (float)rand() * (float)0.000030517578125;
                    iVar9b = (int)(local_8 * -50.0);
                    iVar10b = 0x32;
                } else {
                    local_8 = (float)rand() * (float)0.000030517578125;
                    iVar9b = (int)(local_8 * -30.0);
                    iVar10b = 0x14;
                }
                local_8 = (float)(iVar10b - iVar9b);
            } else {
                local_8 = (float)rand() * (float)0.000030517578125;
                local_8 = (float)(int)(local_8 * 20.0);
            }
        }
        iVar9b = 0;
        do {
            if (local_ac[iVar9b] == 0.0f) {
                local_c = (float)rand() * (float)0.000030517578125;
                iVar10b = (int)(local_c * 100.0);
                if (iVar10b < (int)local_8) {
                    unsigned char kind;
                    iVar10b = rand();
                    kind = iVar10b < 0x3fff ? 3 : 4;
                    Furniture_c* fur = g_furnitureMan.GetFurniture(8, kind, -1, cfg->m_status);
                    if (fur != 0) {
                        ((Interior_c*)(intptr_t)param_1)->PlaceObject(0, fur, afStack_22c[iVar9b], afStack_130[iVar9b + 1], 1.05f, Bits2F_5a74b0(auStack_1b0[iVar9b + 1]));
                    }
                }
            }
            iVar9b = iVar9b + 1;
        } while (iVar9b < local_18);

        // sic: the decomp tests the selected slot against NaN here, which is always true
        obj = g_furnitureMan.GetFurniture(4, 8, -1, cfg->m_status);
        ((Interior_c*)(intptr_t)param_1)->PlaceObject(1, obj, afStack_22c[(int)local_10], afStack_130[(int)local_10 + 1], 1.05f, Bits2F_5a74b0(auStack_1b0[(int)local_10 + 1]));
        if (iSlot != -1) {
            obj = g_furnitureMan.GetFurniture(4, 9, -1, cfg->m_status);
            ((Interior_c*)(intptr_t)param_1)->PlaceObject(1, obj, afStack_22c[iSlot], afStack_130[iSlot + 1], 1.05f, Bits2F_5a74b0(auStack_1b0[iSlot + 1]));
        }
    }
    (void)iVar7;
}

// 0x5aceb0
void Interior_c::FurnishKitchen() {
    Interior_c* param_1 = this;
    tEffectInterior* cfg = param_1->m_box;
    int iVar5, iVar4, i;

    ((Interior_c*)(intptr_t)param_1)->SetTilesStatus(cfg->m_door - 1, 0, 2, 1, 7, 0);
    iVar5 = cfg->m_width - 2;
    iVar4 = cfg->m_depth - 2;
    if (0 < iVar5) {
        for (i = 1; i <= iVar5; i++) {
            ((Interior_c*)(intptr_t)param_1)->SetTilesStatus(i, iVar4, 1, 1, 3, 0);
            ((Interior_c*)(intptr_t)param_1)->SetTilesStatus(i, 0, 1, 1, 3, 0);
        }
    }
    if (-1 < iVar4) {
        for (i = 0; i <= iVar4; i++) {
            ((Interior_c*)(intptr_t)param_1)->SetTilesStatus(1, i, 1, 1, 3, 0);
            ((Interior_c*)(intptr_t)param_1)->SetTilesStatus(iVar5, i, 1, 1, 3, 0);
        }
    }
    ((Interior_c*)(intptr_t)param_1)->AddGotoPt(1, 1, 0, 0);
    ((Interior_c*)(intptr_t)param_1)->AddGotoPt(1, iVar4, 0, 0);
    ((Interior_c*)(intptr_t)param_1)->AddGotoPt(iVar5, 1, 0, 0);
    ((Interior_c*)(intptr_t)param_1)->AddGotoPt(iVar5, iVar4, 0, 0);
    param_1->m_furnitureId = (unsigned char)g_furnitureMan.GetRandomId(4, 0, cfg->m_status);
    Kitchen_FurnishEdges();
    {
        // decomp: the record returned by 0x5a6670(8,1,...) is read at +0xc/+0xd
        Furniture_c* rec = g_furnitureMan.GetFurniture(8, 1, -1, cfg->m_status);
        float local_8 = (float)cfg->m_depth * (float)0.5 - (float)(unsigned char)rec->m_nWidthY * (float)0.5;
        unsigned int uVar2 = (unsigned int)(int)local_8;
        local_8 = (float)cfg->m_width * (float)0.5 - (float)(unsigned char)rec->m_nWidthX * (float)0.5;
        unsigned int uVar3 = (unsigned int)(int)local_8;
        (void)local_8;
        Func_5a82c0(rec, (int)uVar3, (int)uVar2, 0.0f, 0, 0.0f, &local_8, &local_8, 0);
    }
}

// 0x5ad080
// thiscall in the original (ecx = this, four arguments on the stack, ret 0x10; the last three are not used by the draft)
void Interior_c::Lounge_AddTV(int mode, int a3, int a4, int a5) {
    tEffectInterior* cfg = m_box;
    unsigned int uVar4 = (unsigned int)mode & 3u;
    float fVar1 = 0.0f, fVar5 = 0.0f, p2f = 0.0f, local_8 = 0.0f, local_c = 0.0f, local_10 = 0.0f;
    Furniture_c* uVar2;

    if (mode == 0) {
        local_8 = 0.5f;
        fVar5 = (float)cfg->m_depth;
        p2f = fVar5 - (float)0.5;
        local_c = p2f;
        local_10 = 1.5f;
        fVar5 = fVar5 - (float)2.0;
        fVar1 = 1.0f;
    } else if (mode == 2) {
        fVar1 = (float)cfg->m_width;
        local_8 = fVar1 - (float)0.5;
        p2f = 0.5f;
        local_c = 0.5f;
        local_10 = local_8 - (float)1.0;
        fVar5 = 1.0f;
        fVar1 = fVar1 - (float)2.0;
    } else if (mode == 1) {
        local_8 = 0.5f;
        local_10 = 0.5f;
        p2f = 0.5f;
        local_c = 1.5f;
        fVar1 = 1.0f;
        fVar5 = 1.0f;
    } else if (mode == 3) {
        fVar1 = (float)cfg->m_width;
        local_10 = fVar1 - (float)0.5;
        fVar5 = (float)cfg->m_depth;
        p2f = fVar5 - (float)0.5;
        local_c = p2f - (float)1.0;
        fVar5 = fVar5 - (float)2.0;
        fVar1 = fVar1 - (float)2.0;
        local_8 = local_10;
    } else {
        goto LAB_5ad1d2;
    }
    AddInteriorInfo(0, fVar1, fVar5, -1, 0);
LAB_5ad1d2:
    uVar2 = g_furnitureMan.GetFurniture(2, 3, -1, cfg->m_status);
    fVar1 = (float)uVar4 * (float)90.0;
    PlaceObject(1, uVar2, local_8, p2f, 0.5f, fVar1 + 45.0);
    if (rand() < 0x3fff) {
        uVar2 = g_furnitureMan.GetFurniture(2, 7, -1, cfg->m_status);
    } else {
        uVar2 = g_furnitureMan.GetFurniture(2, 9, -1, cfg->m_status);
    }
    PlaceObject(1, uVar2, local_10, local_c, 0.5f, fVar1);
}

// 0x5ad2b0
void Interior_c::Lounge_AddHifi(int a0, int a1, int a2, int a3) {
    float fB = (float)a1;
    int i = a0 & 3;
    float fC = (float)a2;
    if (a0 == 0 || a0 == 2) {
        fB = (float)(0.5 + fB);
    } else if (a0 == 1 || a0 == 3) {
        fC = (float)(0.5 + fC);
    }
    Furniture_c* r = g_furnitureMan.GetFurniture(2, 8, (unsigned int)-1, m_box->m_status);
    float scale = (float)(i * 90.0);
    float arg1 = (float)(0.5 + fB);
    float arg2 = (float)(fC + 0.5);
    this->PlaceObject(1, r, arg1, arg2, 0.5f, scale);
}

// (redeclaration of Func_5a6d90 dropped: stubbed above)

// 0x5ad620
// draft: Ghidra's callee arities are kept as drawn; 0x5ad080 takes a 4th stack argument in the original.
void Interior_c::FurnishLounge() {
    Interior_c* p = this;
    tEffectInterior* d = p->m_box;
    float local_20 = (float)((d->m_depth + d->m_width) * 2);
    int local_8 = 0, local_c = 0, local_10 = 0, local_14 = -1, local_18 = 0, local_1c = 0;
    int local_24 = 0, local_28 = 0;
    unsigned int local_2c = 0, local_30 = 0;
    Interior_c* self = p;

    p->SetTilesStatus(d->m_door - 1, 0, 2, 1, 7, 0);
    p->SetTilesStatus(d->m_door - 2, 0, 1, 1, 2, 0);
    p->SetTilesStatus(d->m_door + 1, 0, 1, 1, 2, 0);
    local_14 = -1;
    if (self->PlaceFurnitureInCorner(2, 2, -1, 0.0f, 1, -1, 0, &local_8, &local_1c, &local_18, &local_30, &local_2c) != 0) {
        Lounge_AddTV(local_8, local_1c, local_18, 0);
        local_14 = local_8;
    }
    p->SetCornerTiles(local_8, 2, 2, 1);
    int iVar8 = d->m_width - 2;
    int iVar4 = d->m_depth - 2;
    local_10 = 1;
    if (0 < iVar8) {
        do {
            p->SetTilesStatus(local_10, iVar4, 1, 1, 3, 0);
            p->SetTilesStatus(local_10, 1, 1, 1, 3, 0);
            local_10 = local_10 + 1;
        } while (local_10 <= iVar8);
    }
    local_10 = 1;
    if (0 < iVar4) {
        do {
            p->SetTilesStatus(1, local_10, 1, 1, 3, 0);
            p->SetTilesStatus(iVar8, local_10, 1, 1, 3, 0);
            local_10 = local_10 + 1;
        } while (local_10 <= iVar4);
    }
    p->AddGotoPt(1, 1, 0, 0);
    p->AddGotoPt(1, iVar4, 0, 0);
    p->AddGotoPt(iVar8, 1, 0, 0);
    p->AddGotoPt(iVar8, iVar4, 0, 0);
    p->SetCornerTiles(0, 2, 2, 0);
    p->SetCornerTiles(2, 2, 2, 0);
    p->SetCornerTiles(1, 2, 2, 0);
    p->SetCornerTiles(3, 2, 2, 0);
    char cVar2 = (char)g_furnitureMan.GetRandomId(2, 0, d->m_status);
    p->m_furnitureId = cVar2;
    CEntity* r = p->PlaceFurnitureOnWall(2, 0, (int)cVar2, 0, 1, -1, -1, 0, &local_8, &local_c, 0, 0, 0, 0);
    if (r != 0) {
        self->Lounge_AddSofaInfo(local_8, local_c, r);
        r = p->PlaceFurnitureOnWall(2, 4, -1, 0, 1, local_8, local_c, 2, 0, 0, 0, 0, 0, 0);
        if (r == 0) p->PlaceFurnitureOnWall(2, 4, -1, 0, 1, local_8, local_c, 3, 0, 0, 0, 0, 0, 0);
    }
    r = p->PlaceFurnitureOnWall(2, 1, (int)p->m_furnitureId, 0, 1, -1, -1, 0, &local_8, &local_c, 0, 0, 0, 0);
    if (r != 0) self->Lounge_AddChairInfo(local_8, local_c, r);
    r = p->PlaceFurnitureOnWall(2, 1, (int)p->m_furnitureId, 0, 1, -1, -1, 0, &local_8, &local_c, 0, 0, 0, 0);
    if (r != 0) self->Lounge_AddChairInfo(local_8, local_c, r);
    if ((int)local_20 > 0x1c) {
        r = p->PlaceFurnitureOnWall(2, 1, (int)p->m_furnitureId, 0, 1, -1, -1, 0, &local_8, &local_c, 0, 0, 0, 0);
        if (r != 0) self->Lounge_AddChairInfo(local_8, local_c, r);
    }
    int iVar4b = local_14;
    if (local_14 != 0) p->SetCornerTiles(0, 2, 0, 0);
    if (iVar4b != 2) p->SetCornerTiles(2, 2, 0, 0);
    if (iVar4b != 1) p->SetCornerTiles(1, 2, 0, 0);
    if (iVar4b != 3) p->SetCornerTiles(3, 2, 0, 0);
    r = p->PlaceFurnitureOnWall(2, 6, -1, 0, 1, -1, -1, 0, &local_8, 0, &local_28, &local_24, 0, 0);
    if (r != 0) (p)->Lounge_AddHifi(local_8, local_28, local_24, 0);
    p->PlaceFurnitureOnWall(2, 5, -1, 0, 1, -1, -1, 0, 0, 0, 0, 0, 0, 0);
    p->PlaceFurnitureOnWall(8, 0, -1, 0, 1, -1, -1, 0, 0, 0, 0, 0, 0, 0);
    p->PlaceFurnitureOnWall(8, 0, -1, 0, 1, -1, -1, 0, 0, 0, 0, 0, 0, 0);

    unsigned char bVar1 = d->m_status;
    if (bVar1 < 0x4b) {
        if (bVar1 < 0x32) {
            local_20 = (float)(rand() & 0xffff) * (float)0.000030517578125;
            iVar8 = (int)(local_20 * 20.0);
            iVar4 = 0x32;
        } else {
            local_20 = (float)(rand() & 0xffff) * (float)0.000030517578125;
            iVar8 = (int)(local_20 * -30.0);
            iVar4 = 0x14;
        }
        iVar4 = iVar4 - iVar8;
    } else {
        local_20 = (float)(rand() & 0xffff) * (float)0.000030517578125;
        iVar4 = (int)(local_20 * -50.0);
    }
    local_20 = (float)(rand() & 0xffff) * (float)0.000030517578125;
    iVar8 = (int)(local_20 * 60.0);
    if (iVar8 < iVar4 && p->FindEmptyTiles(2, 2, &local_10, &local_14)) {
        Furniture_c* uVar5 = g_furnitureMan.GetFurniture(8, 2, -1, d->m_status);
        local_20 = (float)0.5 + (float)local_10;
        p->PlaceObject(0, uVar5, local_20, (float)local_14 + (float)0.5, 0.05f, 0);
        p->SetTilesStatus(local_10, local_14, 2, 2, 2, 0);
    }
    local_20 = (float)(rand() & 0xffff) * (float)0.000030517578125;
    iVar8 = (int)(local_20 * 100.0);
    if (iVar8 < iVar4 && p->FindEmptyTiles(1, 1, &local_10, &local_14)) {
        Furniture_c* uVar5 = g_furnitureMan.GetFurniture(8, 5, -1, d->m_status);
        local_20 = (float)0.5 + (float)local_10;
        p->PlaceObject(0, uVar5, local_20, (float)local_14 + (float)0.5, 0.05f, 0);
        p->SetTilesStatus(local_10, local_14, 1, 1, 2, 0);
    }
    local_20 = (float)(rand() & 0xffff) * (float)0.000030517578125;
    iVar8 = (int)(local_20 * 100.0);
    if (iVar8 < iVar4 && p->FindEmptyTiles(1, 1, &local_10, &local_14)) {
        Furniture_c* uVar5 = g_furnitureMan.GetFurniture(8, 4, -1, d->m_status);
        local_20 = (float)0.5 + (float)local_10;
        p->PlaceObject(0, uVar5, local_20, (float)local_14 + (float)0.5, 0.05f, 0);
        p->SetTilesStatus(local_10, local_14, 1, 1, 2, 0);
    }
    Furniture_c* rec = g_furnitureMan.GetFurniture(8, 1, -1, d->m_status);
    local_20 = (float)d->m_depth * (float)0.5 -
               (float)(unsigned char)rec->m_nWidthY * (float)0.5;
    int uVar5 = (int)local_20;
    local_20 = (float)d->m_width * (float)0.5 -
               (float)(unsigned char)rec->m_nWidthX * (float)0.5;
    int uVar6 = (int)local_20;
    Func_5a82c0(rec, uVar6, uVar5, 0.0f, 0, 0.0f, (float*)&local_30, (float*)&local_2c, 0);

    unsigned int uVar7 = d->m_width;
    local_10 = 0;
    if (uVar7 != 1 && (int)(uVar7 - 1) >= 0) {
        do {
            int i = local_10;
            unsigned char r1 = p->GetTileStatus(local_10, 0);
            local_20 = (float)p->GetTileStatus(i, d->m_depth - 1);
            if (r1 == 0 || r1 == 2) p->AddInteriorInfo(2, (float)local_10, 0, 2, 0);
            if (local_20 == 0.0f || *(unsigned int*)&local_20 == 1u) {
                local_20 = (float)(d->m_depth - 1);
                p->AddInteriorInfo(2, (float)local_10, (float)(int)local_20, 0, 0);
            }
            local_10 = i + 1;
        } while (local_10 < (int)(d->m_width - 1));
    }
    local_10 = 1;
    if (1 < (int)(d->m_depth - 2)) {
        do {
            int i = local_10;
            unsigned char r1 = p->GetTileStatus(0, local_10);
            local_20 = (float)p->GetTileStatus(d->m_width - 1, i);
            if (r1 == 0 || r1 == 2) p->AddInteriorInfo(2, 0, (float)local_10, 1, 0);
            if (local_20 == 0.0f || *(unsigned int*)&local_20 == 1u) {
                local_20 = (float)(d->m_width - 1);
                p->AddInteriorInfo(2, (float)(int)local_20, (float)local_10, 3, 0);
            }
            local_10 = i + 1;
        } while (local_10 < (int)(d->m_depth - 2));
    }
}
