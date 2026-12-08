// Boundary: Interior_c (Interior.h, the RTTI class), address run 0x5a67e0-0x5aa1a0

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
unsigned int gLastSpawnTime_c40edc; // 0xc40edc
void RemovePed_62e8f0(CEntity* e);  // 0x62e8f0
int RandomRange(int lo, int hi);    // 0x407320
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
int gDraft_c40a2c;     // 0xc40a2c
int gDraft_c40a30[64]; // 0xc40a30
void* gDraft_c40ec4;   // 0xc40ec4
static float BitsF_5a9920(unsigned int b) {
    union {
        unsigned int u;
        float f;
    } x;
    x.u = b;
    return x.f;
}

// 0x5a67e0
Interior_c::~Interior_c() {}

// 0x5a6830
FurnitureItem* Interior_c::GetFurnitureEntity(CEntity* param_2) {
    FurnitureItem* iVar1;

    iVar1 = (FurnitureItem*)m_list.head;
    while (true) {
        if (iVar1 == 0) {
            return 0;
        }
        if (iVar1->m_pObject == param_2) break;
        iVar1 = (FurnitureItem*)iVar1->m_pair.next;
    }
    return iVar1;
}

// 0x5a6d90
unsigned char Interior_c::GetTileStatus(int param_2, int param_3) {
    if ((((param_2 < (int)(unsigned int)m_box->m_width) &&
          (param_3 < (int)(unsigned int)m_box->m_depth)) &&
         (-1 < param_2)) &&
        (-1 < param_3)) {
        return (unsigned char)m_tiles[param_3 + param_2 * 0x1e];
    }
    return 1;
}

// counts the columns (dir 1/3) or rows (dir 0/2) that the run of cells can step through before one is off the grid
// or taken; grid is info->m_width x info->m_depth with 0x1e-byte columns at +0x68; dir 0 -y, 1 +x, 2 +y, 3 -x

// 0x5a6de0
int Interior_c::GetNumEmptyTiles(int x, int y, int dir, int run) {
    const tEffectInterior* info = this->m_box;
    const char* grid = m_tiles;
    int step = (dir == 0 || dir == 3) ? -1 : 1;
    int count = 0;
    if (dir == 1 || dir == 3) {
        for (;;) {
            int cy = y;
            for (int i = 0; i < run; i++, cy++) {
                if (x >= info->m_width || cy >= info->m_depth || x < 0 || cy < 0 || grid[x * 0x1e + cy]) return count;
            }
            count++;
            x += step;
        }
    }
    for (;;) {
        int cx = x;
        for (int i = 0; i < run; i++, cx++) {
            if (cx >= info->m_width || y >= info->m_depth || cx < 0 || y < 0 || grid[cx * 0x1e + y]) return count;
        }
        count++;
        y += step;
    }
}

// 0x5a6f00
void Interior_c::Func_5a6f00(int param_2, int param_3, int param_4) {
    Interior_c* param_1 = this;
    char* pcVar1;
    int iVar2;
    int local_8;

    iVar2 = 1;
    local_8 = 1;
    if ((param_4 == 3) || (param_4 == 0)) {
        iVar2 = -1;
        local_8 = -1;
    }
    if ((param_4 == 3) || (param_4 == 1)) {
        for (pcVar1 = &m_tiles[param_3 + param_2 * 0x1e];
             ((((int)(unsigned int)m_box->m_width <= param_2 ||
                ((int)(unsigned int)m_box->m_depth <= param_3)) ||
               (param_2 < 0)) ||
              ((param_3 < 0 || (*pcVar1 != '\0'))));
             pcVar1 = pcVar1 + iVar2 * 0x1e) {
            param_2 = param_2 + local_8;
        }
    } else {
        while ((((int)(unsigned int)m_box->m_width <= param_2 ||
                 ((int)(unsigned int)m_box->m_depth <= param_3)) ||
                ((param_2 < 0 ||
                  ((param_3 < 0 || (m_tiles[param_3 + param_2 * 0x1e] != '\0'))))))) {
            param_3 = param_3 + iVar2;
        }
    }
    return;
}

// 0x5a6fc0
void Interior_c::GetRandomTile(unsigned int want, int* outX, int* outY) {
    tEffectInterior* info = m_box;
    int x, y;
    unsigned int cell;
    do {
        float t = (float)(rand() & 0xffff) * (1.0 / 32768.0);
        x = (int)(t * (float)info->m_width);
        t = (float)(rand() & 0xffff) * (1.0 / 32768.0);
        y = (int)(t * (float)info->m_depth);
        if (x < (int)info->m_width && y < (int)info->m_depth && x >= 0 && y >= 0)
            cell = (unsigned char)m_tiles[x * 0x1e + y];
        else
            cell = 1;
    } while (cell != want);
    *outX = x;
    *outY = y;
}

// 0x5a6b10
bool Interior_c::CheckTilesEmpty(int x, int y, int w, int h, char skipTab) {
    if (x >= 0 && y >= 0) {
        tEffectInterior* info = m_box;
        if (x + w <= (int)info->m_width && y + h <= (int)info->m_depth) {
            char* col = m_tiles + x * 0x1e + y;
            for (int i = 0; i < w; i++, col += 0x1e) {
                for (int j = 0; j < h; j++) {
                    if (col[j] != 0 && (skipTab == 0 || col[j] != 9)) return false;
                }
            }
            return true;
        }
    }
    return false;
}

// 0x5a6ba0
void Interior_c::SetTilesStatus(int x, int y, int w, int h, int v, char flag) {
    tEffectInterior* info = m_box;
    if (x < 0 || y < 0 || x + w > (int)info->m_width || y + h > (int)info->m_depth) return;
    char* col = m_tiles + x * 0x1e + y;
    for (int i = 0; i < w; i++, col += 0x1e) {
        for (int j = 0; j < h; j++) {
            char c = col[j];
            if (c == 9 && v == 5) col[j] = 10;
            else if (flag == 0) {
                if (c == 3) {
                    if (v == 3) return;
                    if (v == 4) col[j] = 4;
                } else if (c == 0) col[j] = (char)v;
            } else if (c != 5 && c != 7 && c != 8) col[j] = (char)v;
        }
    }
}

// 0x5a6c70
void Interior_c::SetCornerTiles(int param_2, int param_3, unsigned int param_4, unsigned int param_5) {
    char cVar1;

    cVar1 = (char)param_5;
    if (param_2 == 1) {
        SetTilesStatus((int)(0), (int)(0), (int)(param_3), (int)(1), (int)(param_4), (char)(cVar1));
        SetTilesStatus((int)(0), (int)(0), (int)(1), (int)(param_3), (int)(param_4), (char)(cVar1));
        return;
    }
    if (param_2 == 0) {
        SetTilesStatus((int)(0), (int)(m_box->m_depth - 1), (int)(param_3), (int)(1), (int)(param_4), (char)(cVar1));
        SetTilesStatus((int)(0), (int)((unsigned int)m_box->m_depth - param_3), (int)(1), (int)(param_3), (int)(param_4), (char)(cVar1));
        return;
    }
    if (param_2 == 2) {
        SetTilesStatus((int)((unsigned int)m_box->m_width - param_3), (int)(0), (int)(param_3), (int)(1), (int)(param_4), (char)(cVar1));
        SetTilesStatus((int)(m_box->m_width - 1), (int)(0), (int)(1), (int)(param_3), (int)(param_4), (char)(cVar1));
        return;
    }
    if (param_2 == 3) {
        SetTilesStatus((int)((unsigned int)m_box->m_width - param_3), (int)(m_box->m_depth - 1), (int)(param_3), (int)(1), (int)(param_4), (char)(cVar1));
        SetTilesStatus((int)(m_box->m_width - 1), (int)((unsigned int)m_box->m_depth - param_3), (int)(1), (int)(param_3), (int)(param_4), (char)(cVar1));
    }
    return;
}

// Field offsets follow the original object layout.

// point inside the box at this+0x48 with axes at +0x18/+0x28/+0x38 (+0x1c/+0x2c/+0x3c, +0x20/+0x30/+0x40);
// each slab half-width is the arg plus info byte +2/+3/+4 times the 1-unit constant; returns 1 when all three pass

// 0x5a6860
int Interior_c::IsPtInside(CVector* p, float e0, float e1, float e2) {
    const tEffectInterior* info = this->m_box;
    float dx = p->x - m_matrix.pos.x;
    float dy = p->y - m_matrix.pos.y;
    float dz = p->z - m_matrix.pos.z;
    float k = (float)0.5;
    float d0 = fabsf(dy * m_matrix.right.y + dx * m_matrix.right.x + dz * m_matrix.right.z);
    e0 = e0 + (float)info->m_width * k;
    if (!(d0 > e0)) {
        float d1 = fabsf(m_matrix.up.z * dz + m_matrix.up.x * dx + m_matrix.up.y * dy);
        e1 = e1 + (float)info->m_depth * k;
        if (e1 >= d1) {
            float d2 = fabsf(dz * m_matrix.at.z + m_matrix.at.y * dy + m_matrix.at.x * dx);
            e2 = e2 + (float)info->m_height * k;
            if (d2 <= e2) return 1;
        }
    }
    return 0;
}

// 0x5a6970
void Interior_c::CalcMatrix(CVector* translation) {
    RwMatrix* puVar1;
    CEntity* uVar2;
    float axis[3] = {0.0f, 0.0f, 1.0f}; // the z axis

    // identity, in the original's store order
    m_matrix.flags = m_matrix.flags | 0x20003;
    m_matrix.at.z = 1.0f;
    m_matrix.up.y = 1.0f;
    m_matrix.right.x = 1.0f;
    puVar1 = &m_matrix;
    m_matrix.up.x = 0.0f;
    m_matrix.right.z = 0.0f;
    m_matrix.right.y = 0.0f;
    m_matrix.at.y = 0.0f;
    m_matrix.at.x = 0.0f;
    m_matrix.up.z = 0.0f;
    m_matrix.pos.z = 0.0f;
    m_matrix.pos.y = 0.0f;
    m_matrix.pos.x = 0.0f;
    RwMatrixRotate(puVar1, (const RwV3d*)axis, this->m_box->m_rot, (RwOpCombineType)((unsigned int)(0)));
    RwMatrixTranslate(puVar1, (const RwV3d*)translation, (RwOpCombineType)((int)(2)));
    uVar2 = this->m_pGroup->GetEntity();
    RwObject* frame = uVar2->m_rwObject;
    if (frame != 0) {
        RwMatrixMultiply(puVar1, puVar1, &frame->parent->modelling);
        return;
    }
    RwMatrixMultiply(puVar1, puVar1, (const RwMatrix*)frame); // sic: frame is null here
}

// 0x5a7080
void Interior_c::GetTileCentre(float param_2, float param_3, float* param_4) {
    Interior_c* param_1 = this;
    tEffectInterior* iVar1;
    float fVar2;

    iVar1 = this->m_box;
    fVar2 = (float)0.5;
    *param_4 = param_2 + (float)(int)-(unsigned int)iVar1->m_width * fVar2 + fVar2;
    param_4[1] = (float)(int)-(unsigned int)iVar1->m_depth * fVar2 + param_3 + fVar2;
    param_4[2] = fVar2 * (float)(int)-(unsigned int)iVar1->m_height;
    RwV3dTransformPoints((RwV3d*)param_4, (RwV3d*)param_4, 1, &m_matrix);
    return;
}

// 0x5a70f0
// draft: two random offsets scaled by the box size; tries Func_5a6b10 up to 100 times
bool Interior_c::FindEmptyTiles(int param_1, int param_2, int* param_3, int* param_4) {
    int local_4 = 0;
    int local_8, local_c;
    do {
        tEffectInterior* info = m_box;
        local_c = (int)info->m_width - param_1;
        float f = (float)((rand() & 0xffff) * 0.000030517578125);
        int x = (int)((double)f * local_c);
        local_8 = (int)info->m_depth - param_2;
        f = (float)((rand() & 0xffff) * 0.000030517578125);
        int y = (int)((double)f * local_8);
        if (CheckTilesEmpty(x, y, param_1, param_2, 1)) {
            *param_3 = x;
            *param_4 = y;
            return true;
        }
        local_4++;
    } while (local_4 < 100);
    return false;
}

// 0x5a71b0
void Interior_c::AddGotoPt(int param_2, int param_3, float param_4, float param_5) {
    Interior_c* param_1 = this;
    int iVar1;
    char cVar2;
    tEffectInterior* iVar3;
    char* pcVar4;
    CVector local_10;

    if ((this->m_gotoPointCount < '\x10') &&
        (((((iVar3 = this->m_box, param_2 < (int)(unsigned int)iVar3->m_width &&
                                      (param_3 < (int)(unsigned int)iVar3->m_depth)) &&
            (-1 < param_2)) &&
           ((-1 < param_3 &&
             (iVar1 = param_3 + param_2 * 0x1e, m_tiles[iVar1] == '\x03')))) ||
          ((((param_2 < (int)(unsigned int)iVar3->m_width &&
              ((param_3 < (int)(unsigned int)iVar3->m_depth && (-1 < param_2)))) &&
             (-1 < param_3)) &&
            (iVar1 = param_3 + param_2 * 0x1e, m_tiles[iVar1] == '\a')))))) {
        pcVar4 = &m_tiles[iVar1];
        local_10.z = (float)0.5;
        local_10.x = (float)param_2 + param_4 + (float)(int)-(unsigned int)iVar3->m_width * local_10.z +
                     local_10.z;
        local_10.y = (float)(int)-(unsigned int)iVar3->m_depth * local_10.z + (float)param_3 + param_5 + local_10.z;
        local_10.z = local_10.z * (float)(int)-(unsigned int)iVar3->m_height;
        RwV3dTransformPoints(&local_10, &local_10, 1, &m_matrix);
        cVar2 = this->m_gotoPointCount;
        this->m_gotoPts[cVar2].m_pos.x = local_10.x;
        CInteriorGotoPt* gp = &this->m_gotoPts[cVar2];
        gp->m_pos.y = local_10.y;
        gp->m_pos.z = local_10.z;
        this->m_gotoPts[this->m_gotoPointCount].m_x = (char)param_2;
        this->m_gotoPts[this->m_gotoPointCount].m_y = (char)param_3;
        if (((param_2 + 1 <= (int)(unsigned int)this->m_box->m_width) &&
             (param_3 + 1 <= (int)(unsigned int)this->m_box->m_depth)) &&
            ((cVar2 = *pcVar4, cVar2 == '\x03' || (cVar2 == '\0')))) {
            *pcVar4 = '\x04';
        }
        this->m_gotoPointCount = this->m_gotoPointCount + '\x01';
    }
    return;
}

// appends one 0x20-byte entry to the table at +0x590 (type byte, position, direction, extra word) when fewer than 16;
// dir is -1 (no direction) or 0..3 and the direction is transformed by the matrix at +0x18

// 0x5a7330
unsigned int Interior_c::AddInteriorInfo(unsigned char c, float x, float y, int dir, CEntity* extra) {
    signed char n = this->m_interiorInfosCount; // +0x40d: the count of the 0x20-byte entries at +0x590
    if (n > 0x0f) return 0;
    const tEffectInterior* info = this->m_box;
    float k = (float)0.5;
    CVector pos;
    float dirv[3] = {0.0f, 0.0f, 0.0f};
    pos.x = x + (float)(-(int)info->m_width) * k + k;
    pos.y = (float)(-(int)info->m_depth) * k + y + k;
    pos.z = k * (float)(-(int)info->m_height);
    RwV3dTransformPoints(&pos, &pos, 1, &m_matrix);
    pos.z = pos.z + (float)0.800000011920929;
    if (dir != -1) {
        if (dir == 3) dirv[0] = -1.0f;
        else if (dir == 1) dirv[0] = 1.0f;
        else if (dir == 2) dirv[1] = 1.0f;
        else if (dir == 0) dirv[1] = -1.0f;
        RwV3dTransformVectors((RwV3d*)dirv, (const RwV3d*)dirv, 1, &m_matrix);
    }
    InteriorInfo_t* e = &m_aInteriorInfos[n];
    e->type = c;
    e->pos.x = pos.x;
    e->pos.y = pos.y;
    e->pos.z = pos.z;
    e->inUse = 0;
    e->dir.x = dirv[0];
    e->dir.y = dirv[1];
    e->dir.z = dirv[2];
    e->entityIgnoredCollision = extra;
    this->m_interiorInfosCount = (signed char)(n + 1);
    return 1;
}

// 0x5a6a60
void Interior_c::Unfurnish() {
    CList* list = &m_list;
    FurnitureItem* node = (FurnitureItem*)list->head;
    while (node) {
        FurnitureItem* next = (FurnitureItem*)node->m_pair.next;
        CPlayerPed* ped = FindPlayerPed(-1);
        CObject* held = 0; // the held entity is an object when its type is 4
        if (ped) held = (CObject*)((CPed*)ped)->GetHeldEntity();
        if (held && held == node->m_pObject && (held->m_typeStatus & 7) == 4 && (held->m_objectFlags & 0x2000)) {
            gNumTempObjects++;
            held->m_objectType = 3;
            held->m_removalTime = gTimeMs + 0x5f5e0ff;
        } else {
            WorldRemove((CEntity*)node->m_pObject);
            {
                CEntity* e = (CEntity*)node->m_pObject;
                if (e) delete e;
            } // vslot 0, flag 1
        }
        node->m_pObject = 0;
        list->Remove((CListLink*)node);
        g_furnitureMan.m_freeList.AddToFront((CListLink*)node);
        node = next;
    }
}

// Unit 0x5a74b0-0x5b0b80 (split from FindPlayer.cpp; start: medium objmap boundary).

// 0x5a74b0
void Interior_c::AddPickups() {
    Interior_c* param_1 = this;
    if (!(179999u < (unsigned int)(gTimeMs - gLastSpawnTime_c40edc))) return;
    tEffectInterior* cfg = param_1->m_box;
    int spawned = 0;
    for (int tries = 0; tries < 100; ++tries) {
        if (spawned > 0) return;
        int x = (int)((float)(rand() & 0xffff) * (float)0.000030517578125);
        int y = (int)((float)(rand() & 0xffff) * (float)0.000030517578125);
        signed char cell = param_1->m_tiles[y + x * 0x1e];
        if (!(x < cfg->m_width && y < cfg->m_depth && x >= 0 && y >= 0 &&
              (cell == 0 || cell == 3 || cell == 4)))
            continue;
        float d = (float)0.5;
        CVector pos;
        pos.x = (float)x + (float)(-(int)cfg->m_width) * d + d;
        pos.y = (float)(-(int)cfg->m_depth) * d + (float)y + d;
        pos.z = d * (float)(-(int)cfg->m_height);
        RwV3dTransformPoints(&pos, &pos, 1, &param_1->m_matrix);
        int h = (int)((float)(rand() & 0xffff) * (float)0.000030517578125);
        if (h < 0x4b) {
            float size = (float)(rand() & 0xffff) * (float)0.000030517578125 * (float)40.0;
            CPickups::GenerateNewOne(pos, g_93fe24, 8, (int)(size + 0.5f) + 10, 0, false, 0);
        } else {
            pos.z = pos.z + d;
            int h2 = (int)((float)(rand() & 0xffff) * (float)0.000030517578125);
            int type;
            if (h2 < 0x28) type = 5;
            else if (h2 < 0x50) type = 0x16;
            else type = (h2 > 0x59) ? 25 : 4;
            float len = (float)(rand() & 0xffff) * (float)0.000030517578125 * (float)15.0;
            CPickups::GenerateNewOne_WeaponType(pos, type, 3, (int)(len + 0.5f) + 3, 0, 0);
        }
        spawned++;
    }
}

// 0x5a7770
Interior_c::Interior_c() {
    field_3ec = -1;
} // field_3f0 = -1 (word): the CNodeAddress ctor

// 0x5a77d0
void Interior_c::Exit() {
    float fVar1;

    fVar1 = (float)50.0;
    CPickups::RemovePickUpsInArea((float)(m_matrix.pos.x - fVar1), (float)(m_matrix.pos.x + fVar1), (float)(m_matrix.pos.y - fVar1), (float)(m_matrix.pos.y + fVar1), (float)(m_matrix.pos.z - fVar1), (float)(m_matrix.pos.z + fVar1));
    this->Unfurnish();
    return;
}

// 0x5a7870
void Interior_c::FindBoundingBox(int param_2, int param_3, int* param_4, int* param_5, int* param_6, int* param_7, int* param_8) {
    Interior_c* param_1 = this;
    int iVar1;
    int iVar2;

    while (true) {
        if (0 < param_2) {
            iVar1 = param_2 + -1;
            if ((((iVar1 < (int)(unsigned int)this->m_box->m_width) &&
                  (param_3 < (int)(unsigned int)this->m_box->m_depth)) &&
                 (-1 < iVar1)) &&
                (((-1 < param_3 && (param_1->m_tiles[param_3 + iVar1 * 0x1e] == '\x05')) &&
                  (iVar2 = param_3 + param_2 * 0x1e, param_8[iVar2 - 0x1e] == 0)))) {
                param_8[iVar2 - 0x1e] = 1;
                if (iVar1 < *param_4) {
                    *param_4 = iVar1;
                }
                this->FindBoundingBox((int)(iVar1), (int)(param_3), (int*)(param_4), (int*)(param_5), (int*)(param_6), (int*)(param_7), param_8);
            }
        }
        if (((param_3 < 0x1d) && (param_2 < (int)(unsigned int)this->m_box->m_width)) &&
            ((iVar1 = param_3 + 1, iVar1 < (int)(unsigned int)this->m_box->m_depth &&
                                       ((((-1 < param_2 && (-1 < iVar1)) &&
                                          (param_1->m_tiles[iVar1 + param_2 * 0x1e] == '\x05')) &&
                                         (iVar2 = param_2 * 0x1e + param_3, param_8[iVar2 + 1] == 0)))))) {
            param_8[iVar2 + 1] = 1;
            if (*param_7 < iVar1) {
                *param_7 = iVar1;
            }
            this->FindBoundingBox((int)(param_2), (int)(iVar1), (int*)(param_4), (int*)(param_5), (int*)(param_6), (int*)(param_7), param_8);
        }
        if (param_2 < 0x1d) {
            iVar1 = param_2 + 1;
            if (((iVar1 < (int)(unsigned int)this->m_box->m_width) &&
                 (param_3 < (int)(unsigned int)this->m_box->m_depth)) &&
                (((-1 < iVar1 &&
                   ((-1 < param_3 && (param_1->m_tiles[param_3 + iVar1 * 0x1e] == '\x05')))) &&
                  (iVar2 = param_3 + (param_2 + 1) * 0x1e, param_8[iVar2] == 0)))) {
                param_8[iVar2] = 1;
                if (*param_5 < iVar1) {
                    *param_5 = iVar1;
                }
                this->FindBoundingBox((int)(iVar1), (int)(param_3), (int*)(param_4), (int*)(param_5), (int*)(param_6), (int*)(param_7), param_8);
            }
        }
        if ((((param_3 < 1) || ((int)(unsigned int)this->m_box->m_width <= param_2)) ||
             (iVar1 = param_3 + -1, (int)(unsigned int)this->m_box->m_depth <= iVar1)) ||
            (((param_2 < 0 || (iVar1 < 0)) ||
              ((param_1->m_tiles[iVar1 + param_2 * 0x1e] != '\x05' ||
                (iVar2 = param_2 * 0x1e + param_3, param_8[iVar2 - 1] != 0)))))) break;
        param_8[iVar2 - 1] = 1;
        if (iVar1 < *param_6) {
            *param_6 = iVar1;
        }
        param_3 = param_3 + -1;
    }
    return;
}

// 0x5a7a40
void Interior_c::CalcExitPts() {
    Interior_c* param_1 = this;
    char cVar1;
    unsigned char bVar2;
    unsigned char bVar3;
    float fVar4;
    int iVar5;
    tEffectInterior* iVar6;
    int iVar7; // -m_height, an int (split out of iVar6)
    CInteriorGotoPt* pcVar7;
    CVector p1; // was p1.x/18/14: one point, transformed as a vector
    CVector p2; // was p2.x/24/20
    int local_10;
    float local_c;
    float local_8;

    fVar4 = (float)0.5;
    iVar6 = this->m_box;
    if (-1 < iVar6->m_door) {
        cVar1 = this->m_gotoPointCount;
        local_8 = (float)(int)iVar6->m_door - fVar4;
        if (cVar1 < '\x03') {
            this->field_512 = (char)0xff;
            this->field_513 = (char)0xff;
            ((param_1))->GetTileCentre((float)(local_8), (float)(0.0), &p1.x);
        } else {
            iVar5 = 0;
            if (cVar1 < '\x01') {
            LAB_005a7ab2:
                this->field_512 = 0;
                this->field_513 = (char)0xff;
            } else {
                pcVar7 = &this->m_gotoPts[0];
                do {
                    if (local_8 < (float)(int)pcVar7->m_x) break;
                    iVar5 = iVar5 + 2;
                    pcVar7 = pcVar7 + 2;
                } while (iVar5 < this->m_gotoPointCount);
                if (iVar5 == 0) goto LAB_005a7ab2;
                if (iVar5 == cVar1) {
                    this->field_512 = cVar1 + -2;
                    this->field_513 = 0xff;
                } else {
                    this->field_512 = (char)iVar5;
                    this->field_513 = (char)iVar5 + -2;
                }
            }
            p1.x = (float)(int)-(unsigned int)iVar6->m_width * fVar4 + local_8 + fVar4;
            p1.y = (float)(int)-(unsigned int)iVar6->m_depth * fVar4 +
                   ((float)(int)this->m_gotoPts[0].m_y - (float)0.25) + fVar4;
            local_c = (float)-(unsigned int)iVar6->m_height;
            p1.z = fVar4 * (float)(int)local_c;
            RwV3dTransformPoints(&p1, &p1, 1, &param_1->m_matrix);
        }
        iVar6 = this->m_box;
        this->field_514 = p1.x;
        this->field_518 = p1.y;
        this->field_51c = p1.z;
        p2.z = (float)0.5;
        p2.x = local_8 + (float)(int)-(unsigned int)iVar6->m_width * p2.z + p2.z;
        p2.y = ((float)(int)-(unsigned int)iVar6->m_depth * p2.z - (float)0.25) +
               p2.z;
        local_c = (float)-(unsigned int)iVar6->m_height;
        p2.z = p2.z * (float)(int)local_c;
        RwV3dTransformPoints(&p2, &p2, 1, &param_1->m_matrix);
        this->field_524 = p2.x;
        this->field_528 = p2.y;
        this->field_52c = p2.z;
        fVar4 = (float)0.5;
    }
    iVar6 = this->m_box;
    if (-1 < iVar6->m_lDoorStart) {
        local_8 = ((float)((int)iVar6->m_lDoorEnd - (int)iVar6->m_lDoorStart) * fVar4 +
                   (float)(int)iVar6->m_lDoorStart) -
                  fVar4;
        if (this->m_gotoPointCount < '\x03') {
            this->field_532 = 0xffff;
            p1.x = (float)(int)-(unsigned int)iVar6->m_width * fVar4 + (float)0.0;
            bVar2 = iVar6->m_depth;
            bVar3 = iVar6->m_height;
        } else {
            if ((float)(int)this->m_gotoPts[0].m_y <= local_8) {
                if (local_8 <= (float)(int)this->m_gotoPts[1].m_y) {
                    this->field_532 = 0x100;
                } else {
                    this->field_532 = 0xff01;
                }
            } else {
                this->field_532 = 0xff00;
            }
            p1.x = (float)(int)-(unsigned int)iVar6->m_width * fVar4 +
                   ((float)(int)this->m_gotoPts[0].m_x - (float)0.25);
            bVar2 = iVar6->m_depth;
            bVar3 = iVar6->m_height;
        }
        local_c = (float)-(unsigned int)bVar3;
        p1.y = (float)(int)-(unsigned int)bVar2 * fVar4 + local_8 + fVar4;
        p1.x = p1.x + fVar4;
        p1.z = fVar4 * (float)(int)local_c;
        RwV3dTransformPoints(&p1, &p1, 1, &param_1->m_matrix);
        iVar6 = this->m_box;
        this->field_534 = p1.x;
        this->field_538 = p1.y;
        this->field_53c = p1.z;
        p2.z = (float)0.5;
        p2.x = ((float)(int)-(unsigned int)iVar6->m_width * p2.z - (float)0.25) +
               p2.z;
        p2.y = (float)(int)-(unsigned int)iVar6->m_depth * p2.z + local_8 + p2.z;
        local_c = (float)-(unsigned int)iVar6->m_height;
        p2.z = p2.z * (float)(int)local_c;
        RwV3dTransformPoints(&p2, &p2, 1, &param_1->m_matrix);
        this->field_544 = p2.x;
        this->field_548 = p2.y;
        this->field_54c = p2.z;
        fVar4 = (float)0.5;
    }
    iVar6 = this->m_box;
    if (iVar6->m_tDoorStart < '\0') goto LAB_005a7fe3;
    cVar1 = this->m_gotoPointCount;
    local_8 = ((float)((int)iVar6->m_tDoorEnd - (int)iVar6->m_tDoorStart) * fVar4 +
               (float)(int)iVar6->m_tDoorStart) -
              fVar4;
    if (cVar1 < '\x03') {
        this->field_552 = -1;
        this->field_553 = -1;
        bVar2 = iVar6->m_width;
        local_c = (float)-(unsigned int)iVar6->m_depth;
        p1.y = (float)(int)local_c * fVar4 + (float)(int)(iVar6->m_depth - 1);
        iVar7 = -(unsigned int)iVar6->m_height;
        local_10 = iVar7;
    } else {
        iVar5 = 1;
        if (cVar1 < '\x02') {
        LAB_005a7e4f:
            if (iVar5 == cVar1) {
                this->field_552 = cVar1 + -1;
                this->field_553 = -1;
            } else {
                this->field_552 = (char)iVar5;
                this->field_553 = (char)iVar5 + -2;
            }
        } else {
            pcVar7 = &this->m_gotoPts[1];
            do {
                if (local_8 < (float)(int)pcVar7->m_x) break;
                iVar5 = iVar5 + 2;
                pcVar7 = pcVar7 + 2;
            } while (iVar5 < this->m_gotoPointCount);
            if (iVar5 != 0) goto LAB_005a7e4f;
            this->field_552 = 1;
            this->field_553 = -1;
        }
        bVar2 = iVar6->m_width;
        p1.y = (float)(int)-(unsigned int)iVar6->m_depth * fVar4 +
               (float)(int)this->m_gotoPts[1].m_y + (float)0.25;
        iVar7 = -(unsigned int)iVar6->m_height;
        local_c = (float)iVar7;
    }
    p1.y = p1.y + fVar4;
    p1.x = (float)(int)-(unsigned int)bVar2 * fVar4 + local_8 + fVar4;
    p1.z = fVar4 * (float)iVar7;
    RwV3dTransformPoints(&p1, &p1, 1, &param_1->m_matrix);
    iVar6 = this->m_box;
    this->field_554 = p1.x;
    this->field_558 = p1.y;
    this->field_55c = p1.z;
    local_c = (float)(int)(iVar6->m_depth - 1) + (float)0.25;
    p2.z = (float)0.5;
    p2.x = local_8 + (float)(int)-(unsigned int)iVar6->m_width * p2.z + p2.z;
    p2.y = (float)(int)-(unsigned int)iVar6->m_depth * p2.z + local_c + p2.z;
    local_10 = -(unsigned int)iVar6->m_height;
    p2.z = p2.z * (float)local_10;
    RwV3dTransformPoints(&p2, &p2, 1, &param_1->m_matrix);
    this->field_564 = p2.x;
    this->field_568 = p2.y;
    this->field_56c = p2.z;
    fVar4 = (float)0.5;
LAB_005a7fe3:
    iVar6 = this->m_box;
    if (-1 < iVar6->m_rDoorStart) {
        local_c = (float)(int)iVar6->m_rDoorStart;
        cVar1 = this->m_gotoPointCount;
        local_8 = ((float)((int)iVar6->m_rDoorEnd - (int)local_c) * fVar4 + (float)(int)local_c) -
                  fVar4;
        if (cVar1 < '\x03') {
            this->field_572 = (char)0xff;
            this->field_573 = (char)0xff;
            p1.x = (float)(int)-(unsigned int)iVar6->m_width * fVar4 +
                   (float)(int)(iVar6->m_width - 1);
            bVar2 = iVar6->m_depth;
            bVar3 = iVar6->m_height;
        } else {
            iVar5 = (int)cVar1;
            if ((float)(int)this->m_gotoPts[iVar5 - 2].m_y <= local_8) {
                if (local_8 <= (float)(int)this->m_gotoPts[iVar5 - 1].m_y) {
                    this->field_572 = cVar1 + -1;
                    this->field_573 = cVar1 + -2;
                } else {
                    this->field_572 = cVar1 + -1;
                    this->field_573 = 0xff;
                }
            } else {
                this->field_572 = cVar1 + -2;
                this->field_573 = 0xff;
            }
            p1.x = (float)(int)-(unsigned int)iVar6->m_width * fVar4 +
                   (float)(int)this->m_gotoPts[iVar5 - 2].m_x + (float)0.25;
            bVar2 = iVar6->m_depth;
            bVar3 = iVar6->m_height;
        }
        local_10 = -(unsigned int)bVar3;
        p1.y = (float)(int)-(unsigned int)bVar2 * fVar4 + local_8 + fVar4;
        p1.x = p1.x + fVar4;
        p1.z = fVar4 * (float)local_10;
        RwV3dTransformPoints(&p1, &p1, 1, &param_1->m_matrix);
        iVar6 = this->m_box;
        this->field_574 = p1.x;
        this->field_578 = p1.y;
        this->field_57c = p1.z;
        p2.z = (float)0.5;
        p2.x = (float)(int)(iVar6->m_width - 1) + (float)0.25 +
               (float)(int)-(unsigned int)iVar6->m_width * p2.z + p2.z;
        p2.y = (float)(int)-(unsigned int)iVar6->m_depth * p2.z + local_8 + p2.z;
        local_10 = -(unsigned int)iVar6->m_height;
        p2.z = p2.z * (float)local_10;
        RwV3dTransformPoints(&p2, &p2, 1, &param_1->m_matrix);
        this->field_584 = p2.x;
        this->field_588 = p2.y;
        this->field_58c = p2.z;
        return;
    }
    return;
}

// 0x5a8200
unsigned int Interior_c::IsVisible() {
    Interior_c* param_1 = this;
    CVector camPos = gCamera.m_matrix == 0 ? *gCamera.m_placement.GetPos() : gCamera.m_matrix->pos;
    if (this->IsPtInside(&camPos, 5.0f, 5.0f, 0.0f) != 0) {
        return 1;
    }
    if ('\0' < param_1->m_box->m_door) {
        float d0 = camPos.x - param_1->m_position.x; // +0x400
        float d1 = camPos.y - param_1->m_position.y; // +0x404
        if (d0 * d0 + d1 * d1 + 0.0f < 100.0) {
            return 1;
        }
    }
    return 0;
}

// 0x5a82c0 (draft: matrix helpers and the object creation are placeholders named after their address;
// the stack matrices are the decompiler's local_* blocks)
// (redeclaration of Func_5a6ba0 dropped: stubbed above)
// CMatrix::~CMatrix (0x5b1130) and operator= (0x5b1e10) as the original calls them, on a raw matrix buffer

// 0x5a82c0
CEntity* Interior_c::Func_5a82c0(Furniture_c* param_1, int param_2, int param_3, float param_4, int param_5,
                                 float param_6, float* param_7, float* param_8, char param_9) { // thiscall (ecx = the interior), ret 0x24
    Furniture_c* cfg = param_1;                                                                 // the furniture record: the asm reads its +0xc / +0xd (widths), +0x10 / +0x11 / +0x13 (flags, max angle)
    tEffectInterior* box = this->m_box;
    unsigned char m1[72], m2[72], m3[72], m4[72], m5[72], m6[72], m7[72], m8[72], m9[72], m10[72]; // CMatrix is 0x48 bytes
    FurnitureItem* entry;
    int cell_x;
    CEntity* obj;
    float fVar3, fVar7, fVar8, local_18, local_1c, local_20, local_14, cell_y, px, py, pz, one;
    unsigned char b;

    // draft: the decompiler lost the object pointer behind local_24; taken to be param_1 here
    if (g_furnitureMan.m_freeList.count < 1) goto fail;
    // param_6 carries 1, 2 or 4 as float bit patterns
    if (param_6 == 1.4013e-45f || param_6 == 4.2039e-45f) {
        fVar7 = (float)(unsigned char)cfg->m_nWidthY;
        fVar8 = (float)(unsigned char)cfg->m_nWidthX;
    } else {
        fVar7 = (float)(unsigned char)cfg->m_nWidthX;
        fVar8 = (float)(unsigned char)cfg->m_nWidthY;
    }
    local_18 = (float)(unsigned char)cfg->m_nWidthX;
    local_20 = (float)(unsigned char)cfg->m_nWidthY;
    local_1c = fVar7;
    if (param_5 == 1 && param_9 == 0 && !this->CheckTilesEmpty(param_2, param_3, (int)fVar7, (int)fVar8, cfg->m_bCanPlaceInFrontOfWindow))
        goto fail;

    fVar3 = (float)0.5;
    if (cfg->m_nMaxAng == 0) {
        ((CMatrix*)m1)->SetUnity();
    } else {
        fVar7 = fVar3 - local_18 * fVar3;
        local_20 = fVar3 - local_20 * fVar3;
        ((CMatrix*)m6)->SetUnity();
        ((CMatrix*)m6)->SetTranslate(fVar7, local_20, 0.0f);
        ((CMatrix*)m5)->SetUnity();
        b = cfg->m_nMaxAng;
        local_18 = (float)(b * 2);
        local_14 = (float)(rand() & 0xffff) * (float)0.000030517578125;
        local_14 = (float)((int)((float)(b * 2) * local_14) - b) * (float)0.01745329238474369;
        ((CMatrix*)m6)->RotateZ(local_14);
        ((CMatrix*)m4)->SetUnity();
        local_14 = -fVar7;
        ((CMatrix*)m4)->SetTranslate(local_14, -local_20, -0.0f);
        *(CMatrix*)m1 = *(CMatrix*)m4 * *(CMatrix*)m5 * *(CMatrix*)m6; // 0x5b2590 twice, 0x5b1e10
        DestroyMatrix_5a74b0(m4);
        DestroyMatrix_5a74b0(m5);
        DestroyMatrix_5a74b0(m6);
        fVar7 = local_1c;
    }
    new ((void*)m8) CMatrix((RwMatrix*)&this->m_matrix.right.x, false); // the matrix at ebp-0x218 (CMatrix::CMatrix(float*, bool), wraps the rw matrix at +0x18)
    ((CMatrix*)m7)->SetUnity();
    ((CMatrix*)m7)->RotateZ((float)param_5 * (float)3.1415927410125732 * (float)0.5);

    cell_x = 0;
    cell_y = 0.0f;
    if (param_6 == 1.4013e-45f) {
        cell_x = (int)fVar7 - 1;
    } else if (param_6 == 2.8026e-45f) {
        cell_x = (int)fVar7 - 1;
        cell_y = (float)((int)fVar8 - 1);
    } else if (param_6 == 4.2039e-45f) {
        cell_y = (float)((int)fVar8 - 1);
    }

    one = (float)0.5;
    px = py = pz = 0.0f;
    if (param_5 == 1 || param_5 == 2) {
        px = (float)cell_x + (float)param_2 + (float)(-(int)box->m_width) * one + one;
        py = (float)(-(int)box->m_depth) * one + (float)param_3 + (float)(int)cell_y + one;
        pz = (float)(-(int)box->m_height) * one * fVar7 + param_4;
    } else if (param_5 == 0) {
        px = (float)cell_x + (float)param_2 + (float)(-(int)box->m_width) * one + one;
        py = (float)(-(int)box->m_depth) * one + (float)param_3 + (float)(int)cell_y + one;
        pz = (float)box->m_height * one - param_4;
    }
    // draft: px/py/pz feed the matrix chain (m7, m8, m9, m10) that is not recovered yet
    (void)m8;
    (void)m9;
    (void)m10;
    (void)px;
    (void)py;
    (void)pz;

    entry = (FurnitureItem*)g_furnitureMan.m_freeList.RemoveHead();
    if (entry == 0) goto fail;
    obj = new CBuilding;
    entry->m_pObject = (CObject*)obj;
    obj->m_areaCode = param_1->m_bCanPlaceInFrontOfWindow;
    obj->m_flags |= 0x10000u;
    obj->m_flags |= 0x400000u;
    WorldAdd(obj);
    entry->field_c = (short)(unsigned short)param_2;
    entry->field_e = (short)(unsigned short)param_3;
    m_list.AddToFront((CListLink*)entry);
    if (param_5 == 1) {
        this->SetTilesStatus(param_2, param_3, (int)local_1c, (int)fVar8, cfg->m_bIsTall == 0 ? 5 : 6, 1);
    }
    *param_7 = local_1c;
    *param_8 = fVar8;
    return obj;

fail:
    *param_7 = 0.0f;
    *param_8 = 0.0f;
    return 0;
}

// (redeclaration of Func_5a6670 dropped: stubbed above)

// 0x5a8890
CEntity* Interior_c::PlaceFurnitureOnWall(int p2, int p3, int p4, int p5, int p6, int p7, int p8, int p9,
                                          int* p10, int* p11, int* p12, int* p13,
                                          unsigned int* p14, unsigned int* p15) {
    tEffectInterior* cfg = this->m_box; // the bytes of the tEffectInterior (see C2dEffectInterior.h for the names)
    int iVar1 = p8;
    Furniture_c* obj = g_furnitureMan.GetFurniture(p2, p3, p4, cfg->m_status);
    int local_c = p7;
    int limit = 100;
    int local_8 = 0;
    int iVar4 = 0, iVar5 = 0;
    CEntity* r = (CEntity*)0;
    float f14 = 0.0f, f18 = 0.0f;

    if (p7 != -1 && p8 != -1) limit = 1;
    if (obj == 0) return 0;
    Furniture_c* ob = obj;
    while (true) {
        // draft: the original draws one value through 0x853e0c/0x853e30 here; the exact use is not recovered
        if (local_c == -1) {
            p7 = (int)((float)(rand() & 0xffff) * 3.0517578125e-05 * 4.0);
        }
        if (p7 == 1 || p7 == 3) {
            if (iVar1 == -1) {
                p8 = (int)((float)(rand() & 0xffff) * 3.0517578125e-05 * (float)((int)cfg->m_depth - (int)(unsigned char)ob->m_nWidthY));
            }
            iVar4 = p9;
            iVar5 = p8;
            if (p7 != 1) iVar4 = ((int)cfg->m_width - (int)(unsigned char)ob->m_nWidthY) - p9;
        } else {
            if (iVar1 == -1) {
                p8 = (int)((float)(rand() & 0xffff) * 3.0517578125e-05 * (float)((int)cfg->m_width - (int)(unsigned char)ob->m_nWidthY));
            }
            iVar4 = p8;
            iVar5 = p9;
            if (p7 != 2) iVar5 = ((int)cfg->m_depth - (int)(unsigned char)ob->m_nWidthY) - p9;
        }
        r = Func_5a82c0(obj, iVar4, iVar5, *(float*)&p5, p6, *(float*)&p7, &f14, &f18, 0);
        if (r != 0) break;
        local_8++;
        if (limit <= local_8) return 0;
    }
    if (p10) *p10 = p7;
    if (p11) *p11 = p8;
    if (p12) *p12 = iVar4;
    if (p13) *p13 = iVar5;
    if (p14) *p14 = *(unsigned int*)&f14;
    if (p15) *p15 = *(unsigned int*)&f18;
    return r;
}

// callees of 0x5a8c20 that no other unit in this file declares yet

// 0x5a8aa0
// draft: argument roles from the stack layout, same shape as 0x5a8890; the random draw for mode -1
// is the 853e0c/853e30 pair with the FPU scale (0x8a1cf8, 0x8a1de8) not reproduced
CEntity* Interior_c::PlaceFurnitureInCorner(int p2, int p3, int p4, float p5, int p6, int p7, int p8,
                                            int* o1, int* o2, int* o3, unsigned int* o4, unsigned int* o5) {
    tEffectInterior* cfg = this->m_box; // the bytes of the tEffectInterior (see C2dEffectInterior.h for the names)
    Furniture_c* obj = g_furnitureMan.GetFurniture(p2, p3, p4, cfg->m_status);
    int mode = p7;
    int edi = p7, esi = p7;
    const int limit = 20;
    int count = 0;
    CEntity* r = 0;
    float f14 = 0.0f, f18 = 0.0f;

    if (obj == 0) return 0;
    Furniture_c* ob = obj;
    while (count < limit) {
        if (p7 == -1) {
            mode = (int)((float)(rand() & 0xffff) * 3.0517578125e-05 * 4.0);
        }
        if (mode == 1) {
            edi = p8;
            esi = 0;
        } else if (mode == 3) {
            edi = (int)cfg->m_width - (int)(unsigned char)ob->m_nWidthY - p8;
            esi = (int)cfg->m_depth - (int)(unsigned char)ob->m_nWidthX;
        } else if (mode == 2) {
            edi = (int)cfg->m_width - (int)(unsigned char)ob->m_nWidthX;
            esi = p8;
        } else if (mode == 0) {
            esi = (int)cfg->m_depth - (int)(unsigned char)ob->m_nWidthY - p8;
            edi = 0;
        }
        r = Func_5a82c0(obj, edi, esi, p5, p6, *(float*)&mode, &f14, &f18, 0);
        if (r != 0) break;
        if (++count >= limit) return 0;
    }
    if (o1) *o1 = mode;
    if (o2) *o2 = edi;
    if (o3) *o3 = esi;
    if (o4) *o4 = *(unsigned int*)&f14;
    if (o5) *o5 = *(unsigned int*)&f18;
    return r;
}

// 0x5a8c20
// draft: the SEH frame, the Ghidra local_* blocks and the stack matrices are simplified
CObject* Interior_c::PlaceObject(char param_2, Furniture_c* param_3, float param_4, float param_5, float param_6, float param_7) {
    Interior_c* param_1 = this;
    CVector colMin = gModelInfos[(unsigned short)param_3->ModelId()]->m_pColModel->m_vecMin; // the model's box minimum, copied as three dwords
    tEffectInterior* box = param_1->m_box;
    float fVar3 = (float)0.5;
    float local_20 = param_4 + (float)(-(int)box->m_width) * fVar3;
    int local_14 = -(int)box->m_height;
    float local_1c = (float)(-(int)box->m_depth) * fVar3 + param_5;
    float local_18 = (fVar3 * (float)local_14 + param_6) - colMin.z;
    unsigned char local_14c[72], local_104[72], local_bc[72], local_74[72]; // CMatrix is 0x48 bytes
    float local_44 = 0, local_40 = 0, local_3c = 0;
    int local_34 = 0, local_30 = 0, local_7c = 0, local_78 = 0;

    if (g_furnitureMan.m_freeList.count > 0) {
        new ((void*)local_104) CMatrix((RwMatrix*)&param_1->m_matrix.right.x, false); // CMatrix::CMatrix(RwMatrix*, bool) on the matrix at ebp-0x100
        local_34 = 0;
        local_30 = 0;
        local_7c = 0;
        local_78 = 0;
        ((CMatrix*)local_bc)->SetUnity();
        ((CMatrix*)local_bc)->RotateZ((param_7 * (float)3.1415927410125732) / (float)180.0);
        local_44 = local_44 + local_20;
        local_40 = local_40 + local_1c;
        local_3c = local_3c + local_18;
        *(CMatrix*)local_bc = *(CMatrix*)local_104 * *(CMatrix*)local_74; // 0x5b2590, 0x5b1e10
        DestroyMatrix_5a74b0(local_74);
        FurnitureItem* iVar5b = (FurnitureItem*)g_furnitureMan.m_freeList.RemoveHead();
        if (iVar5b != 0) {
            CObject* obj = new CObject((unsigned short)param_3->ModelId(), false);
            iVar5b->m_pObject = obj;
            ((CPlaceable*)(intptr_t)obj)->SetMatrix_560620((CMatrix*)local_bc);
            iVar5b->m_pObject->m_areaCode = param_1->m_areaCode;
            unsigned int* puVar1 = &iVar5b->m_pObject->m_flags;
            *puVar1 = *puVar1 | 0x10000;
            iVar5b->m_pObject->m_objectType = 5;
            iVar5b->m_pObject->SetIsStatic(1); // virtual slot 4 (0x10) of CObject
            WorldAdd(iVar5b->m_pObject);
            iVar5b->field_c = (short)(int)(param_4 < 0 ? param_4 - 0.5f : param_4 + 0.5f);
            iVar5b->field_e = (short)(int)(param_5 < 0 ? param_5 - 0.5f : param_5 + 0.5f);
            (&param_1->m_list)->AddToFront((CListLink*)iVar5b);
            if (param_2 == 0) {
                CObject* uVar = iVar5b->m_pObject;
                DestroyMatrix_5a74b0(local_bc); // draft: the original runs two more cleanups on the stack matrices here
                return uVar;
            }
            unsigned int* puVar1b = &iVar5b->m_pObject->m_objectFlags;
            *puVar1b = *puVar1b | 0x2000;
            if (g_interiorMan.HasInteriorHadStealDataSetup(param_1) == 0) {
                g_interiorMan.m_Objects[g_interiorMan.m_ObjectCount].entity = (CEntity*)iVar5b->m_pObject;
                g_interiorMan.m_Objects[g_interiorMan.m_ObjectCount].modelId = (unsigned short)param_3->ModelId();
                g_interiorMan.m_Objects[g_interiorMan.m_ObjectCount].interiorId = param_1->field_8;
                InteriorObject* iVar7 = &g_interiorMan.m_Objects[g_interiorMan.m_ObjectCount];
                iVar7->pos.x = local_20;
                iVar7->pos.y = local_1c;
                iVar7->pos.z = local_18;
                g_interiorMan.m_Objects[g_interiorMan.m_ObjectCount].wasStolen = 0;
                g_interiorMan.m_ObjectCount = g_interiorMan.m_ObjectCount + 1;
                CObject* uVar = iVar5b->m_pObject;
                DestroyMatrix_5a74b0(local_bc); // draft: the original runs two more cleanups on the stack matrices here
                return uVar;
            }
            int iVar8 = g_interiorMan.FindStealableObjectIdAt(param_1->field_8, (unsigned short)param_3->ModelId(), local_20, local_1c, local_18);
            if (iVar8 < 0 || g_interiorMan.m_Objects[iVar8].wasStolen == 0) {
                iVar8 = g_interiorMan.FindStealableObjectIdAt(param_1->field_8, (unsigned short)param_3->ModelId(), local_20, local_1c, local_18);
                if (iVar8 >= 0) {
                    g_interiorMan.m_Objects[iVar8].entity = (CEntity*)iVar5b->m_pObject;
                }
                CObject* uVar = iVar5b->m_pObject;
                DestroyMatrix_5a74b0(local_bc); // draft: the original runs two more cleanups on the stack matrices here
                return uVar;
            }
            WorldRemove(iVar5b->m_pObject);
            if (iVar5b->m_pObject != 0) {
                delete iVar5b->m_pObject; // virtual slot 0 (scalar deleting dtor, flag 1)
            }
            iVar5b->m_pObject = 0;
            (&param_1->m_list)->Remove((CListLink*)iVar5b);
            g_furnitureMan.m_freeList.AddToFront((CListLink*)iVar5b);
        }
        DestroyMatrix_5a74b0(local_bc); // draft: the original runs two more cleanups on the stack matrices here
    }
    return 0;
}

// 0x5a9040
void Interior_c::ResetTiles() {
    Interior_c* param_1 = this;
    memset(param_1->m_tiles, 0, 900);
    tEffectInterior* iVar2 = param_1->m_box;
    int iVar4, iVar5, iVar7, iVar6, local_c;
    char* pcVar3;
    unsigned char cVar1;

    // rows [6],[7]: cells with x = [6]..[7] at row 0 (stride 1), value 8
    if (iVar2->m_lDoorStart != -1 && (int)iVar2->m_lDoorEnd != (int)iVar2->m_lDoorStart &&
        -1 < (int)iVar2->m_lDoorEnd - (int)iVar2->m_lDoorStart) {
        iVar4 = (int)iVar2->m_lDoorStart;
        iVar5 = iVar2->m_lDoorEnd - iVar4;
        if (-1 < iVar4 && iVar2->m_width != 0 && iVar4 + iVar5 <= (int)iVar2->m_depth && 0 < iVar5) {
            for (int i = 0; i < iVar5; i++) {
                cVar1 = param_1->m_tiles[iVar4 + i];
                if (cVar1 != 3 && cVar1 == 0) param_1->m_tiles[iVar4 + i] = 8;
            }
        }
    }
    iVar2 = param_1->m_box;
    if (iVar2->m_rDoorStart != -1 && (int)iVar2->m_rDoorEnd != (int)iVar2->m_rDoorStart &&
        -1 < (int)iVar2->m_rDoorEnd - (int)iVar2->m_rDoorStart) {
        iVar5 = (int)iVar2->m_rDoorStart;
        iVar7 = iVar2->m_rDoorEnd - iVar5;
        iVar4 = iVar2->m_width - 1;
        if (-1 < iVar4 && -1 < iVar5 && iVar7 + iVar5 <= (int)iVar2->m_depth && 0 < iVar7) {
            for (int i = 0; i < iVar7; i++) {
                char* c = &param_1->m_tiles[iVar5 + iVar4 * 0x1e + i];
                if (*c != 3 && *c == 0) *c = 8;
            }
        }
    }
    iVar2 = param_1->m_box;
    if (iVar2->m_tDoorStart != -1 && (int)iVar2->m_tDoorEnd != (int)iVar2->m_tDoorStart &&
        -1 < (int)iVar2->m_tDoorEnd - (int)iVar2->m_tDoorStart) {
        iVar4 = (int)iVar2->m_tDoorStart;
        iVar5 = iVar2->m_tDoorEnd - iVar4;
        iVar7 = iVar2->m_depth - 1;
        if (-1 < iVar4 && -1 < iVar7 && iVar4 + iVar5 <= (int)iVar2->m_width &&
            (int)iVar2->m_depth <= (int)iVar2->m_depth && 0 < iVar5) {
            pcVar3 = (char*)(param_1->m_tiles + iVar7 + iVar4 * 0x1e);
            do {
                if (*pcVar3 != 3 && *pcVar3 == 0) *pcVar3 = 8;
                pcVar3 += 0x1e;
                iVar5--;
            } while (iVar5 != 0);
        }
    }
    iVar2 = param_1->m_box;
    if (iVar2->m_lWindowStart != -1 && (int)iVar2->m_lWindowEnd != (int)iVar2->m_lWindowStart &&
        -1 < (int)iVar2->m_lWindowEnd - (int)iVar2->m_lWindowStart) {
        iVar4 = (int)iVar2->m_lWindowStart;
        iVar5 = iVar2->m_lWindowEnd - iVar4;
        if (-1 < iVar4 && iVar2->m_width != 0 && iVar4 + iVar5 <= (int)iVar2->m_depth && 0 < iVar5) {
            for (int i = 0; i < iVar5; i++) {
                cVar1 = param_1->m_tiles[iVar4 + i];
                if (cVar1 != 3 && cVar1 == 0) param_1->m_tiles[iVar4 + i] = 9;
            }
        }
    }
    iVar2 = param_1->m_box;
    if (iVar2->m_rWindowStart != -1 && (int)iVar2->m_rWindowEnd != (int)iVar2->m_rWindowStart &&
        -1 < (int)iVar2->m_rWindowEnd - (int)iVar2->m_rWindowStart) {
        iVar5 = (int)iVar2->m_rWindowStart;
        iVar7 = iVar2->m_rWindowEnd - iVar5;
        iVar4 = iVar2->m_width - 1;
        if (-1 < iVar4 && -1 < iVar5 && iVar5 + iVar7 <= (int)iVar2->m_depth && 0 < iVar7) {
            for (int i = 0; i < iVar7; i++) {
                char* c = &param_1->m_tiles[iVar5 + iVar4 * 0x1e + i];
                if (*c != 3 && *c == 0) *c = 9;
            }
        }
    }
    iVar2 = param_1->m_box;
    if (iVar2->m_tWindowStart != -1 && (int)iVar2->m_tWindowEnd != (int)iVar2->m_tWindowStart &&
        -1 < (int)iVar2->m_tWindowEnd - (int)iVar2->m_tWindowStart) {
        iVar4 = (int)iVar2->m_tWindowStart;
        iVar5 = iVar2->m_tWindowEnd - iVar4;
        iVar7 = iVar2->m_depth - 1;
        if (-1 < iVar4 && -1 < iVar7 && iVar4 + iVar5 <= (int)iVar2->m_width && 0 < iVar5) {
            pcVar3 = (char*)(param_1->m_tiles + iVar7 + iVar4 * 0x1e);
            do {
                if (*pcVar3 != 3 && *pcVar3 == 0) *pcVar3 = 9;
                pcVar3 += 0x1e;
                iVar5--;
            } while (iVar5 != 0);
        }
    }
    // the last three spans: rows of cfg[0x12+i] (x), [0x15+i] (y), [0x18+i] (w), [0x1b+i] (h), value 0xb
    for (local_c = 0; local_c < 3; local_c++) {
        iVar2 = param_1->m_box;
        if (iVar2->m_noGoLeft[local_c] != -1 && iVar2->m_noGoBottom[local_c] != -1) {
            iVar5 = (int)iVar2->m_noGoDepth[local_c];
            iVar6 = (int)iVar2->m_noGoBottom[local_c];
            iVar7 = (int)iVar2->m_noGoWidth[local_c];
            iVar4 = (int)iVar2->m_noGoLeft[local_c];
            if (-1 < iVar4 && -1 < iVar6 && iVar4 + iVar7 <= (int)iVar2->m_width &&
                iVar6 + iVar5 <= (int)iVar2->m_depth && 0 < iVar7) {
                pcVar3 = (char*)(param_1->m_tiles + iVar6 + iVar4 * 0x1e);
                do {
                    for (int j = 0; j < iVar5; j++) {
                        if (pcVar3[j] != 3 && pcVar3[j] == 0) pcVar3[j] = 0xb;
                    }
                    pcVar3 += 0x1e;
                    iVar7--;
                } while (iVar7 != 0);
            }
        }
    }
}

// 0x5a9860
void Interior_c::Bedroom_AddTableItem(int p1, int p2, int mode, int p4, int p5, int p6) {
    float fA = (float)p4;
    float fB = (float)p5;
    if (mode == 0 || mode == 2) {
        fA = (float)(0.5 + fA);
    } else if (mode == 1 || mode == 3) {
        fB = (float)(fB + 0.5);
    }
    Furniture_c* r = g_furnitureMan.GetFurniture(p1, p2, (unsigned int)-1, m_box->m_status);
    float scale = (float)(p6 * 90.0);
    float arg1 = (float)(0.5 + fA);
    float arg2 = (float)(fB + 0.5);
    this->PlaceObject(1, r, arg1, arg2, 0.5f, scale);
}

// 0x5a93b0
void Interior_c::Init(C2dEffectInterior* p) {
    CalcMatrix(&p->m_Pos);
    ResetTiles();
    CEntity* mgr = this->m_pGroup->GetEntity();
    if (mgr->m_matrix == 0) {
        EnsureMatrix_5a74b0(mgr);
    }
    unsigned char mCopy_5b2440[0x48];
    new (mCopy_5b2440) CMatrix(*(CMatrix*)mgr->m_matrix); // the copy at ebp-0x5c
    tEffectInterior* cfg = m_box;                         // the bytes of the tEffectInterior (see C2dEffectInterior.h for the names)
    int local_18 = 0;
    float local_2c = 0.0f, local_30 = 0.0f, local_28 = 0.0f;
    if (cfg->m_type != 'c') {
        if (gDraft_c40ec4 == 0) {
            local_18 = (int)((float)cfg->m_seed + local_2c * local_30 * local_28 + 0.5f);
        } else {
            float* g = (float*)gDraft_c40ec4;
            local_18 = (int)(g[6] + 0.5f) * (int)(g[5] + 0.5f) * (int)(g[2] + 0.5f);
            local_18 += (int)(local_28 + 0.5f) * (int)(local_2c + 0.5f) * (int)(local_30 + 0.5f) + cfg->m_seed;
        }
        srand(local_18);
    }
    this->m_gotoPointCount = 0;
    this->m_interiorInfosCount = 0;
    unsigned char k = cfg->m_type;
    if (k == 0) this->FurnishShop(0);
    else if (k == 1) this->FurnishOffice();
    else if (k == 2) this->FurnishLounge();
    else if (k == 3) this->FurnishBedroom();
    else if (k == 4) this->FurnishKitchen();
    CalcExitPts();
    if (g_interiorMan.HasInteriorHadStealDataSetup(this) == 0 && gDraft_c40a2c < 0x40) {
        gDraft_c40a30[gDraft_c40a2c] = this->field_8;
        gDraft_c40a2c++;
    }
    if (m_box->m_type == 2 || m_box->m_type == 3) AddPickups();
}

// 0x5a95f0
unsigned char Interior_c::GetBoundingBox(FurnitureItem* r, CVector* corners) {
    unsigned char cVar1 = this->m_box->m_type;
    if (cVar1 != 0 && cVar1 != 1 && cVar1 != 6) return 0;
    int local_18 = (unsigned short)r->field_c, local_10 = (unsigned short)r->field_e;
    int local_c = local_10, local_8 = local_18;
    int grid[900];
    for (int i = 0; i < 900; i++) grid[i] = 0;
    grid[(unsigned int)(unsigned short)r->field_e + (unsigned int)(unsigned short)r->field_c * 0x1e] = 1;
    this->FindBoundingBox((unsigned short)r->field_c, (unsigned short)r->field_e, &local_18, &local_8, &local_10, &local_c, grid);
    float fVar6 = g_945314;
    float fVar5 = (float)0.5;
    tEffectInterior* cfg = this->m_box; // the bytes of the tEffectInterior (see C2dEffectInterior.h for the names)
    float* out = &corners->x;
    int local_14 = -(int)cfg->m_width;
    out[0] = (float)local_14 * fVar5 + (((float)local_18 - fVar5) - fVar6) + fVar5;
    out[1] = (float)(-(int)cfg->m_depth) * fVar5 + (float)local_c + fVar5 + fVar6 + fVar5;
    out[2] = fVar5 * (float)(-(int)cfg->m_height);
    RwV3dTransformPoints(&corners[0], &corners[0], 1, &m_matrix);
    out[3] = (float)(-(int)cfg->m_width) * fVar5 + (((float)local_18 - fVar5) - fVar6) + fVar5;
    out[4] = (float)(-(int)cfg->m_depth) * fVar5 + (((float)local_10 - fVar5) - fVar6) + fVar5;
    out[5] = fVar5 * (float)(-(int)cfg->m_height);
    RwV3dTransformPoints(&corners[1], &corners[1], 1, &m_matrix);
    out[6] = (float)(-(int)cfg->m_width) * fVar5 + fVar6 + (float)local_8 + fVar5 + fVar5;
    out[7] = (float)(-(int)cfg->m_depth) * fVar5 + (((float)local_10 - fVar5) - fVar6) + fVar5;
    out[8] = fVar5 * (float)(-(int)cfg->m_height);
    RwV3dTransformPoints(&corners[2], &corners[2], 1, &m_matrix);
    out[9] = (float)(-(int)cfg->m_width) * fVar5 + fVar6 + (float)local_8 + fVar5 + fVar5;
    out[10] = (float)(-(int)cfg->m_depth) * fVar5 + (float)local_c + fVar5 + fVar6 + fVar5;
    out[11] = fVar5 * (float)(-(int)cfg->m_height);
    RwV3dTransformPoints(&corners[3], &corners[3], 1, &m_matrix);
    return 1;
}

// 0x5a9920
// draft: the Ghidra float-typed slots that hold small integer bit patterns (1.4013e-45 = bits 1, ...) are
void Interior_c::FurnishBedroom() {
    Interior_c* param_1 = this;
    tEffectInterior* cfg = param_1->m_box;
    Interior_c* v = param_1;
    param_1->m_furnitureId = (unsigned char)g_furnitureMan.GetRandomId(3, 1, cfg->m_status);
    int kind = (signed char)param_1->m_furnitureId;
    ((Interior_c*)(intptr_t)param_1)->SetTilesStatus((int)cfg->m_door - 1, 0, 2, 2, 7, 0);
    int local_8 = 0, local_c = 0, local_14 = 0, local_10 = 0;
    CEntity* placed = v->PlaceFurnitureOnWall(3, 0, -1, 0, 1, -1, -1, 0, &local_8, &local_c, 0, 0, 0, 0);
    float local_20 = (float)(intptr_t)placed; // the draft's float slot also carried the pointer
    float local_1c, local_18, fVar6, fVar9, fVar10, fVar12;
    if (0 < local_c &&
        v->PlaceFurnitureOnWall(3, 1, kind, 0, 1, local_8, local_c - 1, 0, 0, 0, 0, 0, 0, 0) != 0) {
        if (local_8 == 1) {
            local_1c = BitsF_5a9920(1);
            local_18 = (float)(local_c - 1);
            fVar6 = BitsF_5a9920(3);
            fVar9 = BitsF_5a9920(2);
            fVar10 = local_18;
            fVar12 = BitsF_5a9920(2);
        } else if (local_8 == 3) {
            unsigned int u = cfg->m_width;
            local_1c = (float)(u - 2);
            local_18 = (float)(local_c - 1);
            fVar6 = BitsF_5a9920(4);
            fVar9 = BitsF_5a9920(2);
            fVar10 = local_18;
            fVar12 = (float)(u - 3);
        } else if (local_8 == 0) {
            unsigned int u = cfg->m_depth;
            local_18 = (float)(u - 2);
            local_1c = (float)(local_c - 1);
            fVar6 = BitsF_5a9920(3);
            fVar9 = BitsF_5a9920(1);
            fVar10 = (float)(u - 3);
            fVar12 = local_1c;
        } else {
            fVar6 = fVar9 = fVar10 = fVar12 = local_20;
            if (local_8 == 2) {
                local_1c = (float)(local_c - 1);
                local_18 = BitsF_5a9920(1);
                fVar6 = BitsF_5a9920(4);
                fVar9 = BitsF_5a9920(1);
                fVar10 = BitsF_5a9920(2);
                fVar12 = local_1c;
            }
        }
        ((Interior_c*)(intptr_t)param_1)->AddInteriorInfo(FloatBits(fVar6), (float)(int)local_1c, (float)(int)local_18, FloatBits(fVar9), placed);
        ((Interior_c*)(intptr_t)param_1)->SetTilesStatus((int)fVar12, (int)fVar10, 1, 1, 2, 0);
    }
    if (v->PlaceFurnitureOnWall(3, 1, kind, 0, 1, local_8, local_c + 2, 0, 0, 0, 0, 0, 0, 0) != 0) {
        if (local_8 == 1) {
            local_18 = BitsF_5a9920(1);
            local_1c = (float)(local_c + 2);
            fVar6 = BitsF_5a9920(4);
            fVar9 = 0.0f;
            fVar10 = local_1c;
            fVar12 = BitsF_5a9920(2);
        } else if (local_8 == 3) {
            unsigned int u = cfg->m_width;
            local_18 = (float)(u - 2);
            local_1c = (float)(local_c + 2);
            fVar6 = BitsF_5a9920(3);
            fVar9 = 0.0f;
            fVar10 = local_1c;
            fVar12 = (float)(u - 3);
        } else if (local_8 == 0) {
            unsigned int u = cfg->m_depth;
            local_18 = (float)(local_c + 2);
            local_1c = (float)(u - 2);
            fVar6 = BitsF_5a9920(4);
            fVar9 = BitsF_5a9920(3);
            fVar10 = (float)(u - 3);
            fVar12 = local_18;
        } else {
            fVar6 = fVar9 = fVar10 = fVar12 = local_20;
            if (local_8 == 2) {
                local_18 = (float)(local_c + 2);
                local_1c = BitsF_5a9920(1);
                fVar6 = BitsF_5a9920(3);
                fVar9 = BitsF_5a9920(3);
                fVar10 = BitsF_5a9920(2);
                fVar12 = local_18;
            }
        }
        ((Interior_c*)(intptr_t)param_1)->AddInteriorInfo(FloatBits(fVar6), (float)(int)local_18, (float)(int)local_1c, FloatBits(fVar9), placed);
        ((Interior_c*)(intptr_t)param_1)->SetTilesStatus((int)fVar12, (int)fVar10, 1, 1, 2, 0);
    }
    v->PlaceFurnitureOnWall(3, 3, kind, 0, 1, -1, -1, 0, 0, 0, 0, 0, 0, 0);
    v->PlaceFurnitureOnWall(3, 2, kind, 0, 1, -1, -1, 0, 0, 0, 0, 0, 0, 0);
    local_20 = (float)rand() * (float)0.000030517578125;
    int roll = (int)(local_20 * 100.0);
    int uVar14;
    if (roll < 0x19) {
        if (v->PlaceFurnitureOnWall(2, 6, -1, 0, 1, -1, -1, 0, &local_8, 0, &local_14, &local_10, 0, 0) == 0) goto LAB_5a9cfc;
        uVar14 = 8;
    } else {
        if (roll > 0x31) {
            if (roll > 0x4a) goto LAB_5a9cfc;
            if (v->PlaceFurnitureOnWall(2, 6, -1, 0, 1, -1, -1, 0, &local_8, 0, &local_14, &local_10, 0, 0) != 0)
                (param_1)->Bedroom_AddTableItem(2, 8, local_8, local_14, local_10, local_8);
        }
        if (v->PlaceFurnitureOnWall(2, 6, -1, 0, 1, -1, -1, 0, &local_8, 0, &local_14, &local_10, 0, 0) == 0) goto LAB_5a9cfc;
        uVar14 = 3;
    }
    param_1->Bedroom_AddTableItem(2, uVar14, local_8, local_14, local_10, local_8);
LAB_5a9cfc:
    {
        unsigned char bVar1 = cfg->m_status;
        int iVar5, iVar7;
        if (bVar1 < 0x4b) {
            if (bVar1 < 0x32) {
                local_20 = (float)rand() * (float)0.000030517578125;
                iVar7 = (int)(local_20 * 20.0);
                iVar5 = 0x32;
            } else {
                local_20 = (float)rand() * (float)0.000030517578125;
                iVar7 = (int)(local_20 * -30.0);
                iVar5 = 0x14;
            }
            iVar5 = iVar5 - iVar7;
        } else {
            local_20 = (float)rand() * (float)0.000030517578125;
            iVar5 = (int)(local_20 * -50.0);
        }
        int cx = 0, cy = 0;
        /* five placement attempts, each preceded by a random draw; the cell pick is 0x5a70f0 */
        local_20 = (float)rand() * (float)0.000030517578125;
        iVar7 = (int)(local_20 * 60.0);
        if (iVar7 < iVar5 && ((Interior_c*)(intptr_t)param_1)->FindEmptyTiles(2, 2, &cx, &cy)) {
            Furniture_c* obj2 = g_furnitureMan.GetFurniture(8, 2, -1, cfg->m_status);
            ((Interior_c*)(intptr_t)param_1)->PlaceObject(0, obj2, (float)cx + (float)0.5, (float)cy + (float)0.5, 0.05f, 0);
            ((Interior_c*)(intptr_t)param_1)->SetTilesStatus(cx, cy, 2, 2, 2, 0);
        }
        local_20 = (float)rand() * (float)0.000030517578125;
        iVar7 = (int)(local_20 * 100.0);
        if (iVar7 < iVar5 && ((Interior_c*)(intptr_t)param_1)->FindEmptyTiles(1, 1, &cx, &cy)) {
            Furniture_c* obj2 = g_furnitureMan.GetFurniture(8, 5, -1, cfg->m_status);
            ((Interior_c*)(intptr_t)param_1)->PlaceObject(0, obj2, (float)cx + (float)0.5, (float)cy + (float)0.5, 0.05f, 0);
            ((Interior_c*)(intptr_t)param_1)->SetTilesStatus(cx, cy, 1, 1, 2, 0);
        }
        local_20 = (float)rand() * (float)0.000030517578125;
        iVar7 = (int)(local_20 * 100.0);
        if (iVar7 < iVar5 && ((Interior_c*)(intptr_t)param_1)->FindEmptyTiles(1, 1, &cx, &cy)) {
            Furniture_c* obj2 = g_furnitureMan.GetFurniture(8, 4, -1, cfg->m_status);
            ((Interior_c*)(intptr_t)param_1)->PlaceObject(0, obj2, (float)cx + (float)0.5, (float)cy + (float)0.5, 0.05f, 0);
            ((Interior_c*)(intptr_t)param_1)->SetTilesStatus(cx, cy, 1, 1, 2, 0);
        }
        local_20 = (float)rand() * (float)0.000030517578125;
        iVar7 = (int)(local_20 * 100.0);
        if (iVar7 < iVar5 && ((Interior_c*)(intptr_t)param_1)->FindEmptyTiles(1, 1, &cx, &cy)) {
            Furniture_c* obj2 = g_furnitureMan.GetFurniture(8, 3, -1, cfg->m_status);
            ((Interior_c*)(intptr_t)param_1)->PlaceObject(0, obj2, (float)cx + (float)0.5, (float)cy + (float)0.5, 0.05f, 0);
            ((Interior_c*)(intptr_t)param_1)->SetTilesStatus(cx, cy, 1, 1, 2, 0);
        }
        local_20 = (float)rand() * (float)0.000030517578125;
        iVar7 = (int)(local_20 * 100.0);
        if (iVar7 < iVar5 && ((Interior_c*)(intptr_t)param_1)->FindEmptyTiles(2, 2, &cx, &cy)) {
            Furniture_c* obj2 = g_furnitureMan.GetFurniture(8, 6, -1, cfg->m_status);
            ((Interior_c*)(intptr_t)param_1)->PlaceObject(0, obj2, (float)cx + (float)0.5, (float)cy + (float)0.5, 0.05f, 0);
            ((Interior_c*)(intptr_t)param_1)->SetTilesStatus(cx, cy, 1, 1, 2, 0);
        }
        Furniture_c* obj = g_furnitureMan.GetFurniture(8, 1, -1, cfg->m_status);
        float local_28 = 0.0f, local_24 = 0.0f;
        int a = (int)((float)cfg->m_depth * (float)0.5 - (float)(unsigned char)obj->m_nWidthY * (float)0.5);
        int b = (int)((float)cfg->m_width * (float)0.5 - (float)(unsigned char)obj->m_nWidthX * (float)0.5);
        Func_5a82c0(obj, b, a, 0.0f, 0, 0.0f, &local_28, &local_24, 0);
    }
}
