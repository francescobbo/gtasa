// Boundary: unproven: Interior_c office furnishing (FurnishOffice and the desk and edge placers), address run 0x5af210-0x5b0410, with the free function Func_5b03b0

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
unsigned char gFlag_c40ee0;        // 0xc40ee0
int g_c40ee8;                      // 0xc40ee8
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

// 0x5af210
unsigned int Interior_c::Office_PlaceEdgeFillers(int p1, int p2, int p3, int p4, int p5) {
    (void)p1;
    (void)p4;
    float rnd = (float)(rand() & 0xffff) * (float)0.000030517578125;
    int local_c = (int)(rnd * (float)100.0);
    int dir = (p5 == 2 || p5 == 0) ? 1 : 2;
    int count = this->GetNumEmptyTiles(p3, p4, dir, 1);
    if (count < 1) return 1;
    float x = (float)p3;
    int y = p4;
    if (p5 == 2) y = p4 + 1;
    else if (p5 == 0) y = p4 - 1;
    else if (p5 == 3) x = (float)(p3 - 1);
    else if (p5 == 1) x = (float)(p3 + 1);
    unsigned char kind = this->m_box->m_status;
    Furniture_c* obj;
    int sel = p5;
    if (p2 == -1) {
        if (local_c > 0x5a && gFlag_c40ee0 == 0) {
            obj = g_furnitureMan.GetFurniture(1, 2, -1, kind);
            if (obj != 0) (this)->AddInteriorInfo(7, (float)(int)x, (float)y, ((p5 - 2) & 3), 0);
            gFlag_c40ee0 = 1;
        } else if (local_c < 0x4c) {
            if (local_c < 0x1a) return 1;
            obj = g_furnitureMan.GetFurniture(1, 3, -1, kind);
            if (obj != 0) (this)->AddInteriorInfo(7, (float)(int)x, (float)y, ((p5 - 2) & 3), 0);
        } else {
            sel = RandomRange(0, 5);
            kind = this->m_box->m_status;
            obj = g_furnitureMan.GetFurniture(8, 0, -1, kind);
        }
    } else {
        obj = g_furnitureMan.GetFurniture(1, p2, -1, kind);
    }
    int out = 0;
    float dummy = 0.0f;
    Func_5a82c0(obj, p3, p4, 0.0f, 1, (float)sel, (float*)&out, &dummy, 0);
    return (unsigned int)out;
}

// 0x5af3d0
unsigned int Interior_c::Office_PlaceDesk(int p1, float p2, float p3, unsigned int p4, unsigned int p5, int p6) {
    int x = p1;
    int y = FloatBits(p2);
    int mode = FloatBits(p3);
    int lx = x;
    int ly = y;
    int m = (int)p4;
    (void)p5;
    if (mode == 2) ly = y + 1;
    else if (mode == 0) {
        ly = y;
    } else if (mode == 1) lx = x + 1;
    if (mode == 2) {
        // y bumped above
    } else if (mode == 1) {
        // x bumped above
    }
    Furniture_c* obj = g_furnitureMan.GetFurniture(1, 0, p6, this->m_box->m_status);
    float fa = 0.0f, fb = 0.0f;
    if (Func_5a82c0(obj, lx, ly, 0.0f, 0, 0.0f, &fa, &fb, 0) == 0) return 1;
    int nx = (int)FloatBits(p2), ny = (int)FloatBits(p3);
    (void)nx;
    (void)ny;
    (void)m;
    this->AddInteriorInfo(6, (float)ly, (float)lx, (((int)p4 - 2) & 3), 0);
    this->SetTilesStatus(x, y, 1, 1, 2, 1);
    return 2;
}

// 0x5af580
unsigned int Interior_c::Office_PlaceEdgeDesks(int p1, int p2, int p3, int p4, int p5) {
    (void)p1;
    (void)p2;
    int r1 = (int)((float)((rand() & 0xffff) * 3.0517578125e-5) * 100.0);
    int r2 = (int)((float)((rand() & 0xffff) * 3.0517578125e-5) * -40.0);
    int dir = (p5 == 2 || p5 == 0) ? 1 : 2;
    int count = this->GetNumEmptyTiles(p3, p4, dir, 1);
    if (count < 2) return 1;
    int half = count / 2;
    int r3 = (int)((float)((rand() & 0xffff) * 3.0517578125e-5) * -2.0);
    if (2 - r3 <= half) {
        half = 2 - (int)((float)((rand() & 0xffff) * 3.0517578125e-5) * -2.0);
    }
    int total = 0;
    if (0x1e - r2 < r1) return 1;
    for (int i = 0; i < half; ++i) {
        (void)i;
        total += this->Office_PlaceDesk(p3 + total, BitsFloat(p4 - 1), BitsFloat(p5 - 2), 0x46, 0, p3);
    }
    return (unsigned int)(total + 1);
}

// 0x5af740
// draft: loop bodies and the 0x5a82c0 out-slots are Ghidra's reading; not matched.
void Interior_c::Office_FurnishEdges() {
    int iVar2, iVar3, iVar4, uVar5, local_8, local_c, local_14, n;
    float local_10, local_1c;
    int iOut;

    iVar4 = this->m_box->m_width - 3;
    iVar3 = this->m_box->m_depth - 3;
    local_8 = 2;
    if (1 < iVar4) {
        do {
            this->SetTilesStatus(local_8, iVar3, 1, 1, 3, 0);
            this->SetTilesStatus(local_8, 2, 1, 1, 3, 0);
            local_8 = local_8 + 1;
        } while (local_8 <= iVar4);
    }
    local_8 = 2;
    if (1 < iVar3) {
        do {
            this->SetTilesStatus(2, local_8, 1, 1, 3, 0);
            this->SetTilesStatus(iVar4, local_8, 1, 1, 3, 0);
            local_8 = local_8 + 1;
        } while (local_8 <= iVar3);
    }
    this->AddGotoPt(2, 2, 0.5f, 0.5f);
    this->AddGotoPt(2, iVar3, 0.5f, -0.5f);
    this->AddGotoPt(iVar4, 2, -0.5f, 0.5f);
    this->AddGotoPt(iVar4, iVar3, -0.5f, -0.5f);
    tEffectInterior* box = this->m_box;
    uVar5 = (unsigned int)box->m_depth;
    iVar4 = box->m_width - 1;
    this->SetTilesStatus(box->m_door - 2, 0, 4, 2, 7, 0);
    local_8 = 1;
    if (1 < iVar4) {
        do {
            iVar3 = (int)Office_PlaceEdgeDesks(-1, local_8, 0, 2, 2);
            local_8 = local_8 + iVar3;
        } while (local_8 < iVar4);
    }
    local_8 = 1;
    if (1 < iVar4) {
        do {
            iVar3 = (int)Office_PlaceEdgeDesks(-1, local_8, uVar5 - 1, 0, 0);
            local_8 = local_8 + iVar3;
        } while (local_8 < iVar4);
    }
    iVar3 = uVar5 - 2;
    local_8 = 1;
    if (0 < iVar3) {
        do {
            iVar2 = (int)Office_PlaceEdgeDesks(-1, 0, local_8, 1, 1);
            local_8 = local_8 + iVar2;
        } while (local_8 <= iVar3);
    }
    local_8 = 1;
    if (0 < iVar3) {
        do {
            iVar2 = (int)Office_PlaceEdgeDesks(-1, iVar4, local_8, 3, 3);
            local_8 = local_8 + iVar2;
        } while (local_8 <= iVar3);
    }
    local_8 = 1;
    if (1 < iVar4) {
        do {
            iVar3 = (int)Office_PlaceEdgeFillers(-1, local_8, 0, 2, 2);
            local_8 = local_8 + iVar3;
        } while (local_8 < iVar4);
    }
    local_8 = 1;
    if (1 < iVar4) {
        do {
            iVar3 = (int)Office_PlaceEdgeFillers(-1, local_8, uVar5 - 1, 0, 0);
            local_8 = local_8 + iVar3;
        } while (local_8 < iVar4);
    }
    n = uVar5 - 2;
    local_8 = 1;
    if (0 < n) {
        do {
            local_c = 1;
            local_10 = (float)(int)((float)((rand() & 0xffff) * 3.0517578125e-5) * 100.0);
            iVar2 = this->GetNumEmptyTiles(0, local_8, 2, 1);
            if (iVar2 < 1) {
                iVar2 = 1;
            } else {
                bool place = true;
                Furniture_c* obj = 0;
                if ((int)local_10 < 0x5b || gFlag_c40ee0 != 0) {
                    if ((int)local_10 < 0x4c) {
                        if ((int)local_10 < 0x1a) {
                            place = false;
                        } else {
                            obj = g_furnitureMan.GetFurniture(1, 3, -1, this->m_box->m_status);
                            if (obj != 0) (this)->AddInteriorInfo(7, 1.0f, (float)local_8, 3, 0);
                        }
                    } else {
                        local_c = (int)((float)((rand() & 0xffff) * 3.0517578125e-5) * 5.0);
                        obj = g_furnitureMan.GetFurniture(8, 0, -1, this->m_box->m_status);
                    }
                } else {
                    obj = g_furnitureMan.GetFurniture(1, 2, -1, this->m_box->m_status);
                    if (obj != 0) (this)->AddInteriorInfo(7, 1.0f, (float)local_8, 3, 0);
                    gFlag_c40ee0 = 1;
                }
                if (place) {
                    Func_5a82c0(obj, 0, local_8, 0.0f, 1, (float)local_c, (float*)&iOut, &local_1c, 0);
                    iVar2 = iOut;
                }
            }
            local_8 = local_8 + iVar2;
        } while (local_8 <= n);
    }
    local_8 = 1;
    if (0 < n) {
        do {
            iVar2 = (int)Office_PlaceEdgeFillers(-1, iVar4, local_8, 3, 3);
            local_8 = local_8 + iVar2;
        } while (local_8 <= n);
    }
}

// 0x5afb50
unsigned int Interior_c::Office_PlaceDeskQuad(unsigned int param_2, int param_3, float param_4, int param_5) {
    Interior_c* param_1 = this;
    float fVar1;

    fVar1 = (float)((int)param_4 + -2);
    ((Interior_c*)(intptr_t)param_1)->Office_PlaceDesk((int)(param_3), (float)(fVar1), (float)(2.8026e-45), (unsigned int)(0x46), (unsigned int)(0), (int)(param_5));
    ((Interior_c*)(intptr_t)param_1)->Office_PlaceDesk((int)(param_3), (float)(param_4), (float)(0.0), (unsigned int)(0x46), (unsigned int)(0), (int)(param_5));
    ((Interior_c*)(intptr_t)param_1)->Office_PlaceDesk((int)(param_3 + -2), (float)(param_4), (float)(0.0), (unsigned int)(0x46), (unsigned int)(0), (int)(param_5));
    ((Interior_c*)(intptr_t)param_1)->Office_PlaceDesk((int)(param_3 + -2), (float)(fVar1), (float)(2.8026e-45), (unsigned int)(0x46), (unsigned int)(0), (int)(param_5));
    ((Interior_c*)(intptr_t)param_1)->SetTilesStatus((int)(param_3 + -3), (int)((int)param_4 + -3), (int)(6), (int)(1), (int)(3), (char)('\0'));
    ((Interior_c*)(intptr_t)param_1)->SetTilesStatus((int)(param_3 + -3), (int)((int)param_4 + 2), (int)(6), (int)(1), (int)(3), (char)('\0'));
    ((Interior_c*)(intptr_t)param_1)->SetTilesStatus((int)(param_3 + -3), (int)((int)fVar1), (int)(1), (int)(4), (int)(3), (char)('\0'));
    ((Interior_c*)(intptr_t)param_1)->SetTilesStatus((int)(param_3 + 2), (int)((int)fVar1), (int)(1), (int)(4), (int)(3), (char)('\0'));
    return 6;
}

// 0x5afc30
void Interior_c::Office_FurnishCenter() {
    Interior_c* param_1 = this;
    int iVar1;
    int iVar2;
    float fVar3;
    int local_10;
    int local_c;
    int local_8;

    iVar2 = this->m_box->m_width - 6;
    local_10 = iVar2 / 6;
    iVar1 = this->m_box->m_depth - 6;
    if (((0 < iVar2) && (0 < iVar1)) && (0 < local_10)) {
        local_8 = (iVar2 % 6) / 2 + 3;
        do {
            if (0 < iVar1 / 6) {
                fVar3 = (float)((iVar1 % 6) / 2 + 4);
                local_c = iVar1 / 6;
                do {
                    iVar2 = (int)this->m_furnitureId;
                    ((Interior_c*)(intptr_t)param_1)->Office_PlaceDesk((int)(local_8 + 3), (float)(fVar3), (float)(2.8026e-45), (unsigned int)(0x46), (unsigned int)(0), (int)(iVar2));
                    ((Interior_c*)(intptr_t)param_1)->Office_PlaceDesk((int)(local_8 + 3), (float)((float)((int)fVar3 + 2)), (float)(0.0), (unsigned int)(0x46), (unsigned int)(0), (int)(iVar2));
                    ((Interior_c*)(intptr_t)param_1)->Office_PlaceDesk((int)(local_8 + 1), (float)((float)((int)fVar3 + 2)), (float)(0.0), (unsigned int)(0x46), (unsigned int)(0), (int)(iVar2));
                    ((Interior_c*)(intptr_t)param_1)->Office_PlaceDesk((int)(local_8 + 1), (float)(fVar3), (float)(2.8026e-45), (unsigned int)(0x46), (unsigned int)(0), (int)(iVar2));
                    ((Interior_c*)(intptr_t)param_1)->SetTilesStatus((int)(local_8), (int)((int)fVar3 + -1), (int)(6), (int)(1), (int)(3), (char)('\0'));
                    ((Interior_c*)(intptr_t)param_1)->SetTilesStatus((int)(local_8), (int)((int)fVar3 + 4), (int)(6), (int)(1), (int)(3), (char)('\0'));
                    ((Interior_c*)(intptr_t)param_1)->SetTilesStatus((int)(local_8), (int)((int)fVar3), (int)(1), (int)(4), (int)(3), (char)('\0'));
                    ((Interior_c*)(intptr_t)param_1)->SetTilesStatus((int)(local_8 + 5), (int)((int)fVar3), (int)(1), (int)(4), (int)(3), (char)('\0'));
                    fVar3 = (float)((int)fVar3 + 6);
                    local_c = local_c + -1;
                } while (local_c != 0);
            }
            local_8 = local_8 + 6;
            local_10 = local_10 + -1;
        } while (local_10 != 0);
    }
    return;
}

// 0x5afe70
// draft: Ghidra's 6-param shape (this + 5 stack args); the caller at 0x5b0050 passes only 4 and
// the object pointer for some branches is a small integer. Unresolved, not matched.
unsigned int Interior_c::Shop_Place3PieceUnit(int param_2, int param_3, int param_4, int param_5, int param_6) {
    int iVar8, iVar9, iVar4, iVar5;
    Furniture_c *local_8, *uVar6, *uVar7;
    unsigned char uVar1;
    char cVar2;
    unsigned short uVar3;
    int out1 = 0, out2 = 0;

    iVar4 = param_5;
    iVar9 = param_2;
    if (param_5 == 2 || param_5 == 3) {
        local_8 = g_furnitureMan.GetFurniture((int)this->m_furnitureGroupId, param_2 + 1, -1, this->m_box->m_status);
        uVar1 = this->m_box->m_status;
        cVar2 = this->m_furnitureGroupId;
        uVar3 = (unsigned short)local_8->Id();
        iVar8 = iVar9;
    } else {
        local_8 = g_furnitureMan.GetFurniture((int)this->m_furnitureGroupId, param_2, -1, this->m_box->m_status);
        uVar1 = this->m_box->m_status;
        uVar3 = (unsigned short)local_8->Id();
        cVar2 = this->m_furnitureGroupId;
        iVar8 = iVar9 + 1;
    }
    uVar6 = g_furnitureMan.GetFurniture((int)cVar2, iVar8, (int)uVar3, uVar1);
    uVar7 = g_furnitureMan.GetFurniture((int)this->m_furnitureGroupId, iVar9 + 2, (int)(unsigned short)local_8->Id(), this->m_box->m_status);
    iVar8 = param_4;
    iVar9 = param_3;
    if (iVar4 == 2 || iVar4 == 0) {
        Func_5a82c0(local_8, param_3, param_4, 0.0f, 1, (float)iVar4, (float*)&out1, (float*)&out2, 0);
        iVar9 = iVar9 + out1;
        iVar5 = param_6 - 2;
        while (iVar5 > 0) {
            Func_5a82c0(uVar7, iVar9, param_4, 0.0f, 1, (float)iVar4, (float*)&out1, (float*)&out2, 0);
            iVar9 = iVar9 + out1;
            iVar5--;
        }
    } else {
        Func_5a82c0(local_8, param_3, param_4, 0.0f, 1, (float)iVar4, (float*)&out1, (float*)&out2, 0);
        iVar8 = iVar8 + out2;
        iVar5 = param_6 - 2;
        while (iVar5 > 0) {
            Func_5a82c0(uVar7, param_3, iVar8, 0.0f, 1, (float)iVar4, (float*)&out1, (float*)&out2, 0);
            iVar8 = iVar8 + out2;
            iVar5--;
        }
    }
    Func_5a82c0(uVar6, iVar9, iVar8, 0.0f, 1, (float)iVar4, (float*)&out1, (float*)&out2, 0);
    return 1;
}

// 0x5b0050
// ecx = the record (this); the first stack argument is the kind passed on to 0x5afe70, or -1 to pick it from g_c40ee8.
// (The draft took that argument for `this` and passed small integers as the object: stopped at runtime.)
int Interior_c::Shop_PlaceEdgeUnits(int param_1, int param_2, int param_3, int param_4) {
    Interior_c* self = this;
    int uVar1 = (param_4 == 2 || param_4 == 0) ? 1 : 2;
    int iVar2 = GetNumEmptyTiles(param_2, param_3, uVar1, 1);
    int iVar3, iVar4, iVar5;

    if (iVar2 < 2) return 1;
    iVar3 = (int)((float)((rand() & 0xffff) * 3.0517578125e-5) * -3.0);
    iVar5 = -iVar3 + 2;
    if (iVar2 != 3 && (iVar4 = iVar2 - iVar5, iVar4 >= 0) && (iVar2 = iVar5, iVar4 == 1)) {
        iVar2 = -iVar3 + 1;
    }
    int kind = param_1;
    if (param_1 == -1) {
        if (g_c40ee8 > 0x32) kind = 0;
        else if (g_c40ee8 < 0x1a) kind = (g_c40ee8 < 0xb) ? 9 : 6;
        else kind = 3;
    }
    self->Shop_Place3PieceUnit(kind, param_2, param_3, param_4, iVar2);
    return iVar2;
}

// 0x5b02f0 target: ?Shop_PlaceFixedUnits@Interior_c@@QAEXXZ
// Partial reconstruction. Unwritten call paths stop at their original addresses.

// 0x5b0190
// Draft: Ghidra's char flag is passed as int (callers pass 0 or 1). Not matched.
int Interior_c::Shop_PlaceCounter(int param_2) {
    Interior_c* param_1 = this;
    Furniture_c *uVar1, *uVar2;
    int uVar3;
    int iVar4, iVar5;
    int local_8;
    char local_c[4];

    uVar1 = g_furnitureMan.GetFurniture(0, 0xc, -1, param_1->m_box->m_status);
    uVar2 = g_furnitureMan.GetFurniture(0, 0xd, -1, param_1->m_box->m_status);
    uVar3 = (int)((float)((rand() & 0xffff) * 3.0517578125e-5) * 4.0);
    if (param_2 != 0) {
        iVar4 = param_1->m_box->m_door;
        Func_5a82c0(uVar1, iVar4 - 5, 1, 0.0f, 1, 0.0f, (float*)&local_8, (float*)local_c, 0);
        ((Interior_c*)(intptr_t)param_1)->SetTilesStatus(iVar4 - 6, 0, local_8 + 1, 1, 2, 0);
        Func_5a82c0(uVar2, param_1->m_box->m_door + 1, 0, 0.0f, 1,
                    Bits2F_5a74b0(uVar3), (float*)&local_8, (float*)local_c, 1);
        return iVar4 - 3;
    }
    iVar4 = param_1->m_box->m_door;
    iVar5 = iVar4 + 2;
    Func_5a82c0(uVar1, iVar5, 1, 0.0f, 1, 0.0f, (float*)&local_8, (float*)local_c, 0);
    ((Interior_c*)(intptr_t)param_1)->SetTilesStatus(iVar5, 0, local_8 + 1, 1, 2, 0);
    Func_5a82c0(uVar2, param_1->m_box->m_door - 2, 0, 0.0f, 1,
                Bits2F_5a74b0(uVar3), (float*)&local_8, (float*)local_c, 1);
    return iVar4 + 4;
}
void Interior_c::Shop_PlaceFixedUnits() {
    Interior_c* param_1 = this;
    int iVar1; // shares its slot with the float draft below (sic: skip path leaves it unset)
    int a, b;

    if ((unsigned char)param_1->m_box->m_door == 0xff) {
        return;
    }
    a = param_1->m_box->m_door;
    ((Interior_c*)(intptr_t)param_1)->SetTilesStatus((int)(a - 1), (int)(0), (int)(2), (int)(1), (int)(7), (char)('\0'));
    a = param_1->m_box->m_door;
    b = param_1->m_box->m_width;
    if (b - a - 2 >= 6) {
        if (a - 2 < 6) {
            iVar1 = param_1->Shop_PlaceCounter(0);
        } else {
            iVar1 = param_1->Shop_PlaceCounter((int)rand() < 0x3fff);
        }
    } else if (a - 2 >= 6) {
        iVar1 = param_1->Shop_PlaceCounter(1);
    }
    float fVar1 = (float)iVar1;
    ((Interior_c*)(intptr_t)param_1)->AddInteriorInfo((unsigned char)(9), fVar1, 2.0f, (int)(0), 0);
    ((Interior_c*)(intptr_t)param_1)->AddInteriorInfo((unsigned char)(10), fVar1, (float)(0.0), (int)(2), 0);
}

// 0x5b03b0
int __fastcall Func_5b03b0(int) {
    int r = rand() & 0xffff;
    float f = (float)(r * 0.000030517578125);
    int v = (int)(f * 100.0);
    if (v > 0x32) return 0;
    if (v > 0x19) return 3;
    return ((v <= 10) - 1 & 0xfffffffd) + 9;
}

// 0x5afdb0
void Interior_c::FurnishOffice() {
    Interior_c* param_1 = this;
    ((Interior_c*)(intptr_t)param_1)->SetTilesStatus(0, 0, 2, 2, 2, 0);
    ((Interior_c*)(intptr_t)param_1)->SetTilesStatus(0, (int)(this->m_box->m_depth - 2), 2, 2, 2, 0);
    ((Interior_c*)(intptr_t)param_1)->SetTilesStatus((int)(this->m_box->m_width - 2), 0, 2, 2, 2, 0);
    ((Interior_c*)(intptr_t)param_1)->SetTilesStatus((int)(this->m_box->m_width - 2), (int)(this->m_box->m_depth - 2), 2, 2, 2, 0);
    this->m_furnitureId = (unsigned char)g_furnitureMan.GetRandomId(1, 0, this->m_box->m_status);
    this->field_792 = (unsigned char)g_furnitureMan.GetRandomId(1, 1, this->m_box->m_status);
    Office_FurnishEdges();
    Office_FurnishCenter();
    Shop_FurnishCeiling();
}

// ---- drafts: 0x5a93b0, 0x5a95f0, 0x5a9920 (Ghidra reading; receivers and some callees are placeholders) ----
// (redeclaration of Func_5a70f0 dropped: stubbed above)
// (redeclaration of Func_560570 dropped: stubbed above)
// (redeclaration of UpdateMatrix dropped: stubbed above)
// (redeclaration of Func_5a66b0 dropped: stubbed above)
// (redeclaration of Func_5a7330 dropped: stubbed above)
// (redeclaration of Func_5a70f0 dropped: stubbed above)
// (redeclaration of Func_5a8c20 dropped: stubbed above)
