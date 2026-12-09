// Boundary: InteriorGroup_c (RTTI class), address run 0x5aa1a0-0x5ac600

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
#include "PathNode.h"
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
static inline void EnsureMatrix_5a74b0(CPlaceable* obj) {
    obj->AllocateMatrix();                                  // 0x560570
    obj->m_placement.UpdateMatrix((CMatrix*)obj->m_matrix); // 0x5600f0
}
int Func_62d160();                 // 0x62d160
int Func_62ef20(short type);       // 0x62ef20 (Entity/Ped/PedPopulation.cpp)
int GetLoadedPedModel(int start);  // 0x4082b0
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
void FindObjectsInRange_57dc80(CVector* pos, float radius, bool flat, short* count, short max, CEntity** out, bool buildings, bool vehicles, bool peds, bool objects, bool dummies); // 0x57dc80
static float* Draft_PedBoxPos_5ae680(CPlaceable* ped) {
    return ped->m_matrix ? &ped->m_matrix->pos.x : &ped->m_placement.x;
}
static bool Draft_OutsideBox_5ae680(const float* mn, const float* mx, const float* v) {
    return mn[0] > v[0] || mx[0] < v[0] || mn[1] > v[1] || mx[1] < v[1] || mn[2] > v[2] || mx[2] < v[2];
}
extern float g_945314; // 0x945314
static float BitsF_5a9920(unsigned int b) {
    union {
        unsigned int u;
        float f;
    } x;
    x.u = b;
    return x.f;
}

// 0x5aa7c0
CPed* InteriorGroup_c::GetPed(int i) { return m_peds[i]; }

// 0x5aa7d0
void InteriorGroup_c::Func_5aa7d0(CPed* a0) {
    int i;
    for (i = 0; i < 16; i++) {
        if (!m_pedsToRemove[i]) {
            m_pedsToRemove[i] = a0;
            return;
        }
    }
}

// 0x5aa800
CEntity* InteriorGroup_c::GetEntity() { return Entity(); }

// 0x5aa200
void InteriorGroup_c::AddInterior(Interior_c* r) {
    int i;
    for (i = 0; i < 8; i++) {
        if (!m_interiors[i]) {
            m_interiors[i] = r;
            m_numInteriors++;
            return;
        }
    }
}

// 0x5aa1a0
void InteriorGroup_c::Init(CEntity* p_param_2, int p_param_3) {
    unsigned char param_3 = (unsigned char)p_param_3;
    InteriorGroup_c* param_1 = this;
    int iVar2;

    m_interiors[0] = 0;
    m_interiors[1] = 0;
    m_interiors[2] = 0;
    m_interiors[3] = 0;
    m_interiors[4] = 0;
    m_interiors[5] = 0;
    m_interiors[6] = 0;
    m_interiors[7] = 0;
    iVar2 = 0;
    do {
        m_peds[iVar2] = 0;
        m_pedsToRemove[iVar2] = 0;
        iVar2 = iVar2 + 1;
    } while (iVar2 < 0x10);
    m_pEntity = p_param_2;
    m_groupId = param_3;
    this->m_numInteriors = 0;
    this->m_pathSetupComplete = 0;
    this->m_updatePeds = 0;
    m_isVisible = false;
    m_lastIsVisible = false;
    this->m_animBlockReferenced = 0;
    return;
}
#pragma auto_inline(on)

// 0x5aa2f0
int InteriorGroup_c::GetNumInteriorInfos(int param_2) {
    InteriorGroup_c* param_1 = this;
    Interior_c* iVar1;
    int iVar2;
    InteriorInfo_t* pcVar3;
    int iVar4;
    Interior_c** piVar5;
    int iVar6;

    iVar2 = 0;
    piVar5 = param_1->m_interiors;
    iVar6 = 8;
    do {
        iVar1 = *piVar5;
        if ((iVar1 != 0) && (iVar4 = (int)iVar1->m_interiorInfosCount, 0 < iVar4)) {
            pcVar3 = iVar1->m_aInteriorInfos;
            do {
                if ((char)pcVar3->type == param_2) {
                    iVar2 = iVar2 + 1;
                }
                pcVar3 = pcVar3 + 1;
                iVar4 = iVar4 + -1;
            } while (iVar4 != 0);
        }
        piVar5 = piVar5 + 1;
        iVar6 = iVar6 + -1;
    } while (iVar6 != 0);
    return iVar2;
}

// 0x5aaa50
void InteriorGroup_c::RemovePed(CPed* param_2) {
    InteriorGroup_c* param_1 = this;
    CPed** piVar1;
    int iVar2;

    iVar2 = 0;
    piVar1 = &param_1->m_peds[0];
    while ((*piVar1 == 0 || (*piVar1 != param_2))) {
        iVar2 = iVar2 + 1;
        piVar1 = piVar1 + 1;
        if (0xf < iVar2) {
            return;
        }
    }
    RemovePed_62e8f0((CEntity*)param_2);
    param_1->m_peds[iVar2] = 0;
    param_1->m_numPeds = param_1->m_numPeds + -1;
    return;
}

// 0x5aadd0
void InteriorGroup_c::CalcIsVisible() {
    InteriorGroup_c* param_1 = this;
    unsigned int uVar1;
    Interior_c** piVar2;
    int iVar3;

    iVar3 = 0;
    m_lastIsVisible = m_isVisible;
    m_isVisible = false;
    if ('\0' < this->m_numInteriors) {
        piVar2 = param_1->m_interiors;
        while (true) {
            uVar1 = (*piVar2)->IsVisible();
            if ((char)uVar1 != '\0') break;
            iVar3 = iVar3 + 1;
            piVar2 = piVar2 + 1;
            if (this->m_numInteriors <= iVar3) {
                return;
            }
        }
        m_isVisible = true;
    }
    return;
}

// 0x5aaf50
void InteriorGroup_c::Setup() {
    InteriorGroup_c* param_1 = this;
    int iVar1;
    unsigned int uVar2;
    Interior_c** piVar3;
    Interior_c** piVar4;

    piVar3 = param_1->m_interiors;
    iVar1 = 0;
    piVar4 = piVar3;
    do {
        if ((*piVar4 != 0) && ((char)(*piVar4)->m_box->m_type == '\x02')) {
            param_1->m_groupType = 0;
            param_1->ReferenceAnims();
            return;
        }
        iVar1 = iVar1 + 1;
        piVar4 = piVar4 + 1;
    } while (iVar1 < 8);
    iVar1 = 0;
    do {
        if ((*piVar3 != 0) && ((char)(*piVar3)->m_box->m_type == '\0')) goto LAB_005aafce;
        iVar1 = iVar1 + 1;
        piVar3 = piVar3 + 1;
    } while (iVar1 < 8);
    uVar2 = param_1->ContainsInteriorType((unsigned int)(6));
    if ((char)uVar2 == '\0') {
        uVar2 = param_1->ContainsInteriorType((unsigned int)(1));
        param_1->m_groupType = (-((char)uVar2 != '\0') & 3U) - 1;
        param_1->ReferenceAnims();
        return;
    }
LAB_005aafce:
    param_1->m_groupType = 1;
    param_1->ReferenceAnims();
    return;
}

// Drafts 0x5aafe0 .. 0x5ac290 (Ghidra reading, placeholders; not matched yet).
// callees on objects this unit reaches by address or by a pointer it holds (ecx at each call site, from the asm)
// kept: SetTask takes CTask*; the caller passes the new CTaskInteriorBeInHouse as an unsigned int
// kept for Func_451690 only: its definition is a copy (CPathFind_443e60 / CPathLoadCheck_451), no real class
// 0x560570 + 0x5600f0 as the original spells them at each site: give a placeable without a matrix one (from its placement)

// 0x5aafe0
// Box of the entry's six floats (x0,y0,z0,x1,y1,z1), eight corners moved by the object matrix, then the
// min/max of the moved corners go to CPathFind::ArePathsLoaded (0x451690). Names are placeholders.
bool InteriorGroup_c::ArePathsLoaded() {
    InteriorGroup_c* param_1 = this;
    float* p = &gModelInfos[param_1->m_pEntity->m_modelIndex]->m_pColModel->m_vecMin.x; // the col model starts with the box's six floats
    float x0 = p[0], y0 = p[1], z0 = p[2], x1 = p[3], y1 = p[4], z1 = p[5];
    CVector box[8] = {
        CVector(x0, y0, z0),
        CVector(x0, y1, z0),
        CVector(x1, y1, z0),
        CVector(x1, y0, z0),
        CVector(x0, y0, z1),
        CVector(x0, y1, z1),
        CVector(x1, y1, z1),
        CVector(x1, y0, z1),
    };
    CVector out;
    float minX = 999999.0f, minY = 999999.0f, minZ = 999999.0f;
    float maxX = -999999.0f, maxY = -999999.0f, maxZ = -999999.0f;

    for (int i = 0; i < 8; i++) {
        CEntity* obj = param_1->m_pEntity;
        if (obj->m_matrix == 0) {
            EnsureMatrix_5a74b0(obj);
        }
        CVector* moved = MultiplyMatrixWithVector(&out, obj->m_matrix, &box[i]);
        box[i].x = moved->x;
        box[i].y = moved->y;
        box[i].z = moved->z;
        if (box[i].x < minX) minX = box[i].x;
        if (box[i].y < minY) minY = box[i].y;
        if (box[i].z < minZ) minZ = box[i].z;
        if (maxX < box[i].x) maxX = box[i].x;
        if (maxY < box[i].y) maxY = box[i].y;
        if (maxZ < box[i].z) maxZ = box[i].z;
    }
    return gPaths.ArePathsLoaded(minX, maxX, minY, maxY);
}

// 0x5ac5b0
void InteriorGroup_c::Update() {
    CalcIsVisible();
    if (m_pathSetupComplete == 0) {
        SetupPaths();
    }
    if (m_pathSetupComplete != 0 && m_updatePeds == 0) {
        SetupPeds();
    }
    if (m_updatePeds != 0) {
        UpdatePeds();
    }
    ReferenceAnims();
}

// Builds the interior path nodes (SetupPaths, 0x5ab1a0) (gta-reversed InteriorGroup_c::SetupPaths, layout from the asm). Pass 1: one chain of
// nodes per goto point of every interior. Pass 2: per interior up to four door records (+0x512, +0x532, +0x552,
// +0x572, 0x20 apart; used when the interior effect's byte +5, +6, +0xa, +8 is not -1): two nodes each, linked to
// the goto-point nodes; the second node is tied to the closest outside node (0x454b10). Pass 3: the second nodes
// that found no outside node are paired by distance (0x451980) or unlinked (0x451a10). Then 0x455ff0.
// The door record (InteriorDoorRec) and the pass-2 state (SetupPathsPass2State) are in include/Interior.h.

// one door record of pass 2 (the original has the code four times; block 0 tests the bytes as > -1 and takes the
// second node's byte from the group type, the others test != -1; every block fills the interior's own fields once)
static __forceinline void SetupPaths_DoorBlock(InteriorGroup_c* g, Interior_c* in, int rec, int slotBase, bool& first, int& startId,
                                               SetupPathsPass2State& st, bool block0) {
    InteriorDoorRec* r = (InteriorDoorRec*)((char*)&in->field_512 + 0x20 * rec);
    unsigned short out1[2];
    gPaths.Func_454a80((short*)out1, r->m_pos1[0], r->m_pos1[1], r->m_pos1[2], 0, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff);
    unsigned firstAddr = out1[0] | ((unsigned)out1[1] << 16);
    if (block0 ? r->m_a > -1 : r->m_a != -1) {
        gPaths.Func_451980(st.m_nodeId, slotBase + r->m_a);
    }
    if (block0 ? r->m_b > -1 : r->m_b != -1) {
        gPaths.Func_451980(st.m_nodeId, slotBase + r->m_b);
    }
    if (!first) {
        in->field_3f0.SetRaw(firstAddr);
        in->m_position.x = r->m_pos1[0];
        in->m_position.y = r->m_pos1[1];
        in->m_position.z = r->m_pos1[2];
        first = true;
    }
    startId = st.m_nodeId;
    st.m_prevId++;
    st.m_nodeId++;
    unsigned short out2[2];
    gPaths.Func_454a80((short*)out2, r->m_pos2[0], r->m_pos2[1], r->m_pos2[2], block0 ? (g->m_groupType != 0) : 0, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff);
    gPaths.Func_451980(st.m_nodeId, st.m_prevId);
    CNodeAddress res = gPaths.Func_454b10(st.m_nodeId);
    if (res.m_wAreaId != 0xffff) {
        memcpy(&in->field_3ec, &res, 4);
        CPathNode* node = &gPaths.m_pPathNodes[res.m_wAreaId][res.m_wNodeId];
        CVector& at = in->m_outsidePos; // +0x3f4 .. +0x3fc: the outside node's position
        at.x = (float)(node->field_8 * 0.125);
        at.y = (float)(node->field_a * 0.125);
        at.z = (float)(node->field_c * 0.125);
        if (g->m_groupType == 0) {
            float dx = at.x - r->m_pos2[0];
            float dy = at.y - r->m_pos2[1];
            float dz = at.z - r->m_pos2[2];
            if (dx * dx + dy * dy + dz * dz <= 9.0f) {
                gPaths.AddInteriorLinkToExternalNode(st.m_nodeId, (int)res.Raw());
            }
        }
    } else {
        st.m_pts[st.m_numPts].x = r->m_pos2[0];
        st.m_pts[st.m_numPts].y = r->m_pos2[1];
        st.m_pts[st.m_numPts].z = r->m_pos2[2];
        st.m_ids[st.m_numPts] = st.m_nodeId;
        st.m_used[st.m_numPts] = 0;
        st.m_numPts++;
    }
    st.m_prevId = st.m_nodeId; // the original restores ebx from the first node's id and counts both up
    st.m_nodeId++;
}

// 0x5ab1a0
void InteriorGroup_c::SetupPaths() {
    if (!ArePathsLoaded()) {
        return;
    }
    gPaths.StartNewInterior((int)m_id);
    // pass 1: a chain of nodes per goto point; points 2k / 2k+1 are the two sides of a path
    int base[8]; // per interior: the id of its first goto-point node
    int total = 0;
    int cur = 0; // ebx
    for (int s = 0; s < 8; s++) {
        Interior_c* in = m_interiors[s];
        if (in == 0) {
            continue;
        }
        base[s] = total;
        if (in->m_gotoPointCount > 2) {
            unsigned short out[2];
            gPaths.Func_454a80((short*)out, in->m_gotoPts[0].m_pos.x, in->m_gotoPts[0].m_pos.y, in->m_gotoPts[0].m_pos.z, 0, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff);
            gPaths.Func_454a80((short*)out, in->m_gotoPts[1].m_pos.x, in->m_gotoPts[1].m_pos.y, in->m_gotoPts[1].m_pos.z, 0, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff);
            cur++;
            gPaths.Func_451980(cur, total);
            cur++;
            for (int i = 2; i < in->m_gotoPointCount; i++) {
                gPaths.Func_454a80((short*)out, in->m_gotoPts[i].m_pos.x, in->m_gotoPts[i].m_pos.y, in->m_gotoPts[i].m_pos.z, 0, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff);
                gPaths.Func_451980(cur, total + i - 2);
                if (i % 2 != 0) {
                    gPaths.Func_451980(cur, total + i - 1);
                }
                cur++;
            }
        }
        total += in->m_gotoPointCount;
    }

    // pass 2: the door records
    SetupPathsPass2State st;
    st.m_nodeId = total;
    st.m_prevId = total - 1;
    st.m_numPts = 0;
    int r0 = 0, r1 = 0, r2 = 0, r3 = 0; // first node id of each record (not reset per interior, sic)
    for (int s = 0; s < 8; s++) {
        Interior_c* in = m_interiors[s];
        if (in == 0) {
            continue;
        }
        bool first = false;
        if (in->m_box->m_door > -1) {
            SetupPaths_DoorBlock(this, in, 0, base[s], first, r0, st, true);
        }
        if (in->m_box->m_lDoorStart > -1) {
            SetupPaths_DoorBlock(this, in, 1, base[s], first, r1, st, false);
        }
        if (in->m_box->m_tDoorStart > -1) {
            SetupPaths_DoorBlock(this, in, 2, base[s], first, r2, st, false);
        }
        if (in->m_box->m_rDoorStart > -1) {
            SetupPaths_DoorBlock(this, in, 3, base[s], first, r3, st, false);
        }
        if (in->m_gotoPointCount == 0) {
            // no goto points: the door nodes are linked among themselves
            if (in->m_box->m_door > -1) {
                if (in->m_box->m_lDoorStart > -1) {
                    gPaths.Func_451980(r0, r1);
                }
                if (in->m_box->m_tDoorStart > -1) {
                    gPaths.Func_451980(r0, r2);
                }
                if (in->m_box->m_rDoorStart > -1) {
                    gPaths.Func_451980(r0, r3);
                }
            }
            if (in->m_box->m_tDoorStart > -1) {
                if (in->m_box->m_lDoorStart > -1) {
                    gPaths.Func_451980(r2, r1);
                }
                if (in->m_box->m_rDoorStart > -1) {
                    gPaths.Func_451980(r2, r3);
                }
            }
        }
    }

    // pass 3: pair the second nodes without an outside node with the closest other one (under 3 units squared), else unlink
    int n = st.m_numPts;
    for (int i = 0; i < n; i++) {
        if (st.m_used[i] != 0) {
            continue;
        }
        float best = 1000000000.0f;
        int bi = -1;
        for (int j = i + 1; j < n; j++) {
            if (st.m_used[j] == 0) {
                float dx = st.m_pts[i].x - st.m_pts[j].x;
                float dy = st.m_pts[i].y - st.m_pts[j].y;
                float dz = st.m_pts[i].z - st.m_pts[j].z;
                float d = dx * dx + dy * dy + dz * dz;
                if (d < best) {
                    best = d;
                    bi = j;
                }
            }
        }
        if (3.0f > best) {
            st.m_used[i] = 1;
            st.m_used[bi] = 1;
            gPaths.Func_451980(st.m_ids[i], st.m_ids[bi]);
        } else {
            gPaths.Func_451a10(st.m_ids[i]);
        }
    }
    gPaths.Func_455ff0(0);
    m_pathSetupComplete = 1;
}

// 0x5ac290
// Draft: picks a spawn slot (house-type pass), fills up to 16 slots at +0x38 and removes unused ones.
// The SEH frame of the original is not drafted.
void InteriorGroup_c::SetupHousePeds() {
    InteriorGroup_c* param_1 = this;
    CVector local_30 = CVector(0, 0, 0);
    CVector* puVar2;
    int iVar3, iVar7;
    float fVar4;
    int local_1c;
    float local_18, local_20;
    char local_11;
    CPed** piVar6;

    StreamSpecialPeds(0);
    LoadAllRequestedModels_40fc00(false);
    CEntity* ent = param_1->m_pEntity;
    this->m_numPeds = 0;
    if (ent->m_matrix == 0) {
        EnsureMatrix_5a74b0(ent);
    }
    puVar2 = MultiplyMatrixWithVector(&local_30, ent->m_matrix, &local_30);
    local_30.x = puVar2->x;
    local_30.y = puVar2->y;
    local_30.z = puVar2->z;

    local_20 = (float)(rand() & 0xffff) * (float)0.000030517578125;
    iVar3 = (int)(local_20 * 100.0);
    local_11 = 0;
    local_1c = (iVar3 < 0x33) + 1;
    fVar4 = local_20;
    if (gCurrentZoneInfo != 0 && (fVar4 = Func_62d160(), local_20 = fVar4, fVar4 != 0.0f) &&
        (iVar3 = Func_62ef20((int)fVar4 - 7), iVar3 >= 0)) {
        local_11 = 1;
        local_18 = (float)(rand() & 0xffff) * (float)0.000030517578125;
        iVar3 = (int)(local_18 * 100.0);
        if (iVar3 < 0x10) {
            iVar3 = rand();
            local_1c = (0x3ffe < iVar3) + 3;
        } else {
            local_11 = 0;
        }
    }
    local_18 = 0.0f;
    if (0 < local_1c) {
        do {
            if (local_11 == 0) {
                // the original pushes this value as an int (0 or 1), not as float bits: a start index
                int pedStart = (int)local_18;
                if (local_1c == 1) {
                    iVar3 = rand();
                    pedStart = (iVar3 < 0x3fff) ? 0 : 1;
                }
                iVar3 = GetLoadedPedModel(pedStart);
            } else {
                iVar3 = Func_62ef20((int)fVar4 - 7);
            }
            iVar7 = (int)this->m_numPeds;
            CPed* ped = AddPed(((CPedModelInfo*)gModelInfos[iVar3])->m_nPedType, iVar3,
                               &local_30, false);
            param_1->m_peds[iVar7] = ped;
            if (ped != 0) {
                this->m_numPeds = this->m_numPeds + 1;
                gBrains.StartOrRequestNewStreamedScriptBrainWithThisName("house", ped, 3); // 0xb08648: the brains manager (ecx at the call)
                ped->SetCharCreatedBy(2);
                ped->m_intelligence->SetPedDecisionMakerType(7);
                CTaskInteriorBeInHouse* taskPtr = new CTaskInteriorBeInHouse(param_1);
                ped->m_intelligence->GetTaskManager()->SetTask((CTask*)(intptr_t)taskPtr, 4, 0);
            }
            if (g_interiorMan.m_PedFlags[(int)local_18] == 0) {
                CPed* found = param_1->m_peds[iVar7];
                piVar6 = &param_1->m_peds[0];
                for (iVar7 = 0; iVar7 < 0x10; iVar7++, piVar6++) {
                    if (*piVar6 != 0 && *piVar6 == found) {
                        RemovePed_62e8f0((CEntity*)found);
                        param_1->m_peds[iVar7] = 0;
                        this->m_numPeds = this->m_numPeds - 1;
                        break;
                    }
                }
            }
            local_18 = (float)((int)local_18 + 1);
            fVar4 = local_20;
        } while ((int)local_18 < local_1c);
    }
}

// 0x5ac560
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void InteriorGroup_c::SetupPeds() {
    InteriorGroup_c* param_1 = this;
    char cVar1;

    if ((param_1->m_EnEx != 0) && (g_interiorMan.m_ArePedsEnabled != '\0')) {
        cVar1 = param_1->m_groupType;
        if (cVar1 == '\0') {
            param_1->SetupHousePeds();
            param_1->m_updatePeds = 1;
            return;
        }
        if (cVar1 == '\x01') {
            param_1->SetupShopPeds();
            param_1->m_updatePeds = 1;
            return;
        }
        if (cVar1 == '\x02') {
            param_1->SetupOfficePeds();
        }
        param_1->m_updatePeds = 1;
    }
    return;
}

// ---- drafts 0x5ac600, 0x5aceb0, 0x5ad080 (draft: callee roles and some constants are guessed from the decomp) ----
// Reinterprets a raw 32-bit pattern pushed as a float argument (Ghidra shows these as integer literals).
// (redeclaration of Func_5a6670 dropped: stubbed above)
// (Func_5a82c0 is now a method of Interior_c: Interior.h)
// (redeclaration of Func_5a6ba0 dropped: stubbed above)
// (redeclaration of Func_5a7330 dropped: stubbed above)
// (redeclaration of Func_5a71b0 dropped: stubbed above)

// 0x5aa230
bool InteriorGroup_c::Func_5aa230(Interior_c* a0) {
    int i;
    Interior_c** p = m_interiors;
    for (i = 0; i < 8; i++, p++) {
        if (*p == a0) {
            m_interiors[i] = 0;
            m_numInteriors--;
            break;
        }
    }
    for (i = 0, p = m_interiors; i < 8; i++, p++) {
        if (*p) return false;
    }
    return true;
}

// 0x5aa280
Interior_c* InteriorGroup_c::GetRandomInterior() {
    int sel = m_numInteriors;
    int r = rand() & 0xffff;
    float f = (float)((double)r * 0.000030517578125);
    int idx = (int)(f * (float)sel);
    int k = 0;
    int i;
    for (i = 0; i < 8; i++) {
        if (m_interiors[i]) {
            if (k == idx) return m_interiors[i];
            k++;
        }
    }
    return 0;
}

// 0x5aa430
// Draft: nearest entry (kind filter, -1 = any) within radius over the objects in the slot array.
bool InteriorGroup_c::FindClosestInteriorInfo(int kind, float x, float y, float z, float radius, InteriorInfo_t** outEntry, Interior_c** outObj, float* outDist) {
    CVector pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;
    float radiusSq = radius * radius;
    float best = 999999.0f;
    InteriorInfo_t* bestEntry = 0;
    Interior_c* bestObj = 0;
    Interior_c** slot = m_interiors;
    int s;
    for (s = 0; s < 8; s++) {
        Interior_c* obj = slot[s];
        if (obj == 0) continue;
        if (!(char)obj->IsPtInside(&pos, 0, 0, 0)) continue;
        int count = (int)(char)obj->m_interiorInfosCount;
        InteriorInfo_t* e = obj->m_aInteriorInfos;
        int k;
        for (k = 0; k < count; k++, e++) {
            if (kind != -1 && (char)e->type != kind) continue;
            if (e->inUse != 0) continue;
            float dx = pos.x - e->pos.x;
            float dy = pos.y - e->pos.y;
            float dz = pos.z - e->pos.z;
            float d = dz * dz + dx * dx + dy * dy;
            if (d < radiusSq && d < best) {
                bestEntry = e;
                bestObj = obj;
                best = d;
            }
        }
    }
    if (bestEntry == 0) return false;
    *outEntry = bestEntry;
    *outObj = bestObj;
    *outDist = best;
    return true;
}

// 0x5aa820
void InteriorGroup_c::SetupOfficePeds() {
    StreamSpecialPeds(2);
    LoadAllRequestedModels_40fc00(false);
    m_numPeds = 0;
}

// (redeclaration of Func_600a80 dropped: stubbed above)
// (redeclaration of SetPedDecisionMakerType dropped: stubbed above)
// (redeclaration of SetTask dropped: stubbed above)

// (redeclaration of Func_560570 dropped: stubbed above)
// (redeclaration of UpdateMatrix dropped: stubbed above)

// 0x5aa840
void InteriorGroup_c::SetupShopPeds() {
    int i;
    int count;
    float pos[3];
    int model;
    int lo, hi;
    int pedType;

    StreamSpecialPeds(1);
    LoadAllRequestedModels_40fc00(false);
    m_numPeds = 0;
    count = (2 - (int)((float)((rand() & 0xffff) * 3.0517578125e-5) * -3.0)) * (int)this->m_numInteriors + 1;
    for (i = 0; i < count; i++) {
        if (i == 0) {
            model = 0;
        } else {
            float r = (float)(rand() & 0xffff) * 3.0517578125e-05;
            model = 1 - (int)(r * -7.0);
        }
        model = GetLoadedPedModel(model);
        pedType = ((CPedModelInfo*)gModelInfos[model])->m_nPedType;
        pos[0] = 0.0f;
        pos[1] = 0.0f;
        pos[2] = 0.0f;
        Interior_c* rec = GetRandomInterior(); // the asm calls 0x5a6fc0 / 0x5a7080 on this record (edi), not on the node (the draft had the node)
        rec->GetRandomTile(3, &lo, &hi);
        rec->GetTileCentre((float)lo, (float)hi, pos);
        pos[2] = pos[2] + (float)1.0;
        {
            char slot = m_numPeds;
            CPed* obj = AddPed(pedType, model, (CVector*)pos, false);
            m_peds[slot] = obj;
            if (obj != 0) {
                m_numPeds = m_numPeds + 1;
                ((CPed*)(intptr_t)obj)->SetCharCreatedBy(2);
                ((CPedIntelligence*)(intptr_t)obj->m_intelligence)->SetPedDecisionMakerType(7);
                CTask* task;
                if (i == 0)
                    task = new CTaskInteriorShopKeeper(this, 0);
                else
                    task = new CTaskInteriorBeInShop(this);
                ((CPedIntelligence*)(intptr_t)obj->m_intelligence)->GetTaskManager()->SetTask((CTask*)(intptr_t)task, 4, 0);
            }
        }
    }
}

// 0x5aaab0
// Draft: clears the slots on the release flag, otherwise rolls up to 16 new peds.
void InteriorGroup_c::UpdateOfficePeds() {
    if (m_isVisible == 0) {
        goto clear;
    }
    if (m_lastIsVisible != 0) return;

    {
        CEntity* inner = Entity();
        CVector posBuf = CVector(0, 0, 0);
        CVector* p;
        int n;
        int half;
        int mdl;

        if (inner->m_matrix == 0) {
            EnsureMatrix_5a74b0(inner);
        }
        p = MultiplyMatrixWithVector(&posBuf, inner->m_matrix, &posBuf);
        posBuf.x = p->x;
        posBuf.y = p->y;
        posBuf.z = p->z;
        half = this->GetNumInteriorInfos(6);
        if (GetIsTimeInRange(9, 0x12) == 0) {
            if (GetIsTimeInRange(0x12, 0x16) == 0 && GetIsTimeInRange(6, 9) == 0) {
                return;
            }
            half = half / 2;
            n = 0;
        } else {
            n = half / 2;
        }
        n = RandomRange(n, half);
        if (n > 0xf) n = 0x10;
        if (n < 1) return;
        do {
            float r = (float)(rand() & 0xffff) * 3.0517578125e-05;
            mdl = (int)(r * 8.0);
            mdl = GetLoadedPedModel(mdl);
            {
                char slot = m_numPeds;
                CPed* obj = AddPed(((CPedModelInfo*)gModelInfos[mdl])->m_nPedType, mdl, &posBuf, false);
                m_peds[slot] = obj;
                if (obj != 0) {
                    m_numPeds = m_numPeds + 1;
                    ((CPed*)(intptr_t)obj)->SetCharCreatedBy(2);
                    obj->m_intelligence->SetPedDecisionMakerType(7);
                    // placement form kept: `new CTaskInteriorBeInOffice(this)` (the original's form, EH state 0) lowers
                    // this function's % (24.5% -> 24.2%: its branch layout differs from the original's)
                    void* mem = CTask::operator new(sizeof(CTaskInteriorBeInOffice));
                    CTask* task = mem ? ::new (mem) CTaskInteriorBeInOffice(this) : 0;
                    obj->m_intelligence->GetTaskManager()->SetTask((CTask*)(intptr_t)task, 4, 0);
                }
            }
            n = n - 1;
        } while (n != 0);
    }
    return;

clear:
    if (m_lastIsVisible != 0) {
        CPed** piVar = m_peds;
        int k;
        for (k = 0; k < 16; k++, piVar++) {
            if (*piVar != 0) {
                if ((*piVar)->IsPointerValid()) {
                    RemovePed_62e8f0((CEntity*)*piVar);
                }
                *piVar = 0;
            }
        }
        m_numPeds = 0;
    }
}

// 0x5aad60
// sic: when +0xe is not 0, 1 or 2, the original passes an uninitialised stack slot.
void InteriorGroup_c::DereferenceAnims() {
    if (m_animBlockReferenced != 0) {
        char cVar1 = m_groupType;
        int iVar2;
        if (cVar1 == 0) {
            iVar2 = CAnimManager::GetAnimationBlockIndex("int_house");
        } else if (cVar1 == 1) {
            iVar2 = CAnimManager::GetAnimationBlockIndex("int_shop");
        } else if (cVar1 == 2) {
            iVar2 = CAnimManager::GetAnimationBlockIndex("int_office");
        }
        CAnimManager::RemoveAnimBlockRef(iVar2);
        m_animBlockReferenced = 0;
    }
}

// 0x5aae20
bool InteriorGroup_c::ContainsInteriorType(unsigned int a) {
    Interior_c** p;
    int i;
    for (i = 0, p = m_interiors; i < 8; i++, p++) {
        if (*p && (*p)->m_box->m_type == a) {
            return true;
        }
    }
    return false;
}

// 0x5ac500
void InteriorGroup_c::UpdatePeds() {
    InteriorGroup_c* param_1 = this;
    CPed** piVar;
    int i;
    char cVar1;

    if (param_1->m_EnEx != 0 && g_interiorMan.m_ArePedsEnabled != '\0') {
        piVar = &param_1->m_pedsToRemove[0];
        for (i = 0x10; i != 0; i--) {
            if (*piVar) {
                if ((*piVar)->IsPointerValid()) {
                    this->RemovePed(*piVar);
                }
                *piVar = 0;
            }
            piVar++;
        }
        cVar1 = param_1->m_groupType;
        if (cVar1 != '\0' && cVar1 == '\x02') {
            UpdateOfficePeds();
        }
    }
}

// draft: the body of the manager's destructor path; the tail call target is not named

// 0x5aa340
bool InteriorGroup_c::FindInteriorInfo(int id, InteriorInfo_t** outEntry, Interior_c** outObj) {
    InteriorInfo_t* entries[64];
    Interior_c* owners[64];
    int n = 0;
    Interior_c** slot = m_interiors;
    for (int i = 0; i < 8; ++i) {
        Interior_c* obj = slot[i];
        if (obj == 0) continue;
        int cnt = obj->m_interiorInfosCount;
        for (int j = 0; j < cnt; ++j) {
            InteriorInfo_t* e = &obj->m_aInteriorInfos[j];
            if ((char)e->type == id && e->inUse == 0) {
                entries[n] = e;
                owners[n] = obj;
                ++n;
            }
        }
    }
    if (n > 0) {
        float f = (float)((rand() & 0xffff) * 0.000030517578125);
        int idx = (int)(f * (float)n);
        *outEntry = entries[idx];
        *outObj = owners[idx];
        return true;
    }
    *outEntry = 0;
    *outObj = 0;
    return false;
}

// 0x5aacd0
void InteriorGroup_c::ReferenceAnims() {
    InteriorGroup_c* param_1 = this;
    if (param_1->m_animBlockReferenced == 0) {
        char cVar1 = param_1->m_groupType;
        int iVar2; // sic: no block for another group type (the original reads whatever its register holds)
        if (cVar1 == 0) {
            iVar2 = CAnimManager::GetAnimationBlockIndex("int_house");
        } else if (cVar1 == 1) {
            iVar2 = CAnimManager::GetAnimationBlockIndex("int_shop");
        } else if (cVar1 == 2) {
            iVar2 = CAnimManager::GetAnimationBlockIndex("int_office");
        }
        if (gAnimBlocks[iVar2].isLoaded != 1) {
            RequestModel_408b00(iVar2 + 0x63e7, 8);
            return;
        }
        CAnimManager::AddAnimBlockRef(iVar2);
        param_1->m_animBlockReferenced = 1;
    }
}

#pragma auto_inline(off) // the original calls it, ours inlined it

// 0x5aae60
void InteriorGroup_c::Exit() {
    InteriorGroup_c* param_1 = this;
    Interior_c** piVar1 = param_1->m_interiors;
    CPed** piVar2;
    int iVar3 = 8;
    do {
        if (*piVar1 != 0) {
            (*piVar1)->Exit();
            g_interiorMan.ReturnInteriorToPool((CListLink*)*piVar1);
        }
        piVar1 = piVar1 + 1;
        iVar3 = iVar3 - 1;
    } while (iVar3 != 0);
    iVar3 = 0;
    piVar2 = &param_1->m_peds[0];
    do {
        if (*piVar2 != 0) {
            if (!(*piVar2)->IsPointerValid()) {
                g_interiorMan.m_PedFlags[iVar3] = 0;
            } else {
                if (!(*piVar2)->IsAlive()) {
                    g_interiorMan.m_PedFlags[iVar3] = 0;
                }
                RemovePed_62e8f0((CEntity*)*piVar2);
            }
            *piVar2 = 0;
        }
        iVar3 = iVar3 + 1;
        piVar2 = piVar2 + 1;
    } while (iVar3 < 0x10);
    this->m_numPeds = 0;
    gPaths.RemoveInterior(this->m_id);
    if (this->m_animBlockReferenced != 0) {
        char cVar1 = this->m_groupType;
        int iVar4; // sic: no block for another group type (the original reads whatever its register holds)
        if (cVar1 == 0) {
            iVar4 = CAnimManager::GetAnimationBlockIndex("int_house");
        } else if (cVar1 == 1) {
            iVar4 = CAnimManager::GetAnimationBlockIndex("int_shop");
        } else if (cVar1 == 2) {
            iVar4 = CAnimManager::GetAnimationBlockIndex("int_office");
        }
        CAnimManager::RemoveAnimBlockRef(iVar4);
        this->m_animBlockReferenced = 0;
    }
}
#pragma auto_inline(on)
