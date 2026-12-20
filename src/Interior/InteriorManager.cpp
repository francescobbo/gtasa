// Boundary: InteriorManager_c (RTTI class); the empty InteriorGroup_c constructor and destructor at 0x5adf40-0x5adf50 open this run

#include "Common.h"
#include "Vector.h"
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
float gGameAccelerationConst_InteriorManager1 = 0.0004f;           // 0x9433dc
float gGameAccelerationConst_InteriorManager2 = 0.0004f;           // 0x9433f0
void RemovePedFromWorld(CEntity* e); // 0x62e8f0
int RandomRange(int lo, int hi);   // 0x407320
extern unsigned char gFlag_c40ee0;
extern int g_c40ee8;
void StreamSpecialPeds(int a0);                        // 0x40cc20
void LoadAllRequestedModels(bool onlyPriority); // 0x40fc00
int PickGangToCreateMembersOf();                // 0x62d160
int ChooseGangOccupation(short type);      // 0x62ef20 (Entity/Ped/PedPopulation.cpp)
int GetLoadedPedModel(int start); // 0x4082b0
extern unsigned int gBranchDraft_9433f8;
int GetLoadedPedModel(int start); // 0x4082b0
int RandomRange(int lo, int hi);  // 0x407320
void WorldAdd(void* ent);         // 0x57c410
class CBuilding;
void WorldRemove(void* ent);                                                                                                                                                         // 0x57c480
void RequestModel(int id, int flags);                                                                                                                                         // 0x408b00
void FindObjectsByPositionInRange(CVector* pos, float radius, bool flat, short* count, short max, CEntity** out, bool buildings, bool vehicles, bool peds, bool objects, bool dummies); // 0x57dc80
extern float gArse1; // 0x945314
// 0x89b4b0 target: ??__EgGameAccelerationConstX10_InteriorManager1@@YAXXZ
float gGameAccelerationConstX10_InteriorManager1 = gGameAccelerationConst_InteriorManager1 * 10.0; // 0xc3c780
// 0x89d980 target: ??__Fg_interiorMan@@YAXXZ
InteriorManager_c g_interiorMan; // 0xc3c788
// 0x89b4f0 target: ??__EgGameAccelerationConstX10_InteriorManager2@@YAXXZ
float gGameAccelerationConstX10_InteriorManager2 = gGameAccelerationConst_InteriorManager2 * 10.0; // 0xc40ee4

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
static inline void EnsureMatrix_5a74b0(CPlaceable* obj) {
    obj->AllocateMatrix();                                  // 0x560570
    obj->m_placement.UpdateMatrix((CMatrix*)obj->m_matrix); // 0x5600f0
}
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
static inline void DestroyMatrix_5a74b0(void* m) { ((CMatrix*)m)->~CMatrix(); }
static float* Draft_PedBoxPos_5ae680(CPlaceable* ped) {
    return ped->m_matrix ? &ped->m_matrix->pos.x : &ped->m_placement.x;
}
static bool Draft_OutsideBox_5ae680(const float* mn, const float* mx, const float* v) {
    return mn[0] > v[0] || mx[0] < v[0] || mn[1] > v[1] || mx[1] < v[1] || mn[2] > v[2] || mx[2] < v[2];
}
static float BitsF_5a9920(unsigned int b) {
    union {
        unsigned int u;
        float f;
    } x;
    x.u = b;
    return x.f;
}

// 0x5adfc0
void InteriorManager_c::Func_5adfc0(char v) { m_IsFrozen = v; }

// 0x5adfd0
void InteriorManager_c::Func_5adfd0(char v) { m_IsActive = v; }

// 0x5adfe0
void InteriorManager_c::ActivatePeds(char v) { m_ArePedsEnabled = v; }

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; the header is Android's handlingMgr.h: static const GAME_ACCELERATION_CONST).

// 0x89b4d0 target: ??__Eg_interiorMan@@YAXXZ

// 0x5a74b0 (draft: the random cell pick and spawn calls are Ghidra's reading; not matched yet)

// 0x5adf40
InteriorGroup_c::InteriorGroup_c() {}

// 0x5adf50
InteriorGroup_c::~InteriorGroup_c() {}

// the first node holding id (0 when none)

// 0x5ae1b0
InteriorGroup_c* InteriorManager_c::GetPedsInteriorGroup(CPed* id) {
    for (InteriorGroup_c* n = (InteriorGroup_c*)m_InteriorGroupList.head; n; n = n->Next())
        for (int i = 0; i < n->m_numPeds; i++)
            if (n->m_peds[i] == id)
                return n;
    return 0;
}

// 0x5ae1f0
bool InteriorManager_c::IsGroupActive(int id) {
    for (InteriorGroup_c* n = (InteriorGroup_c*)m_InteriorGroupList.head; n; n = n->Next())
        if (n->m_groupType == id)
            return true;
    return false;
}

// 0x5ae220
bool InteriorManager_c::HasInteriorHadStealDataSetup(Interior_c* p) {
    for (int i = 0; i < m_InteriorCount; i++) {
        if (m_stealInfoSetupIds[i] == p->field_8)
            return true;
    }
    return false;
}

// 0x5ae460
void InteriorManager_c::ReturnInteriorToPool(CListLink* node) { m_InteriorPool.AddToFront(node); }

#pragma auto_inline(off) // the original's initializer calls the constructor; ours inlined it

// 0x5ae470
InteriorManager_c::InteriorManager_c() {
    m_EnExRect.left = 1000000.0f;
    m_EnExRect.top = 1000000.0f;
    m_EnExRect.right = -1000000.0f;
    m_EnExRect.bottom = -1000000.0f;
}
#pragma auto_inline(on)

// the nearest-to-camera entries first; when all points together exceed max, entries are taken in that
// order while they fit and lie within radius, the rest get skip

// 0x5ae9d0
void InteriorManager_c::PruneVisibleEffects(InteriorEffectInfo_t* e, int n, int max, float radius) {
    float r2 = radius * radius;
    int total = 0;
    int i;
    for (i = 0; i < n; i++)
        total += e[i].count;
    if (total <= max)
        return;
    for (i = 0; i < n; i++) {
        e[i].minDist = 100000000.0f;
        for (int j = 0; j < e[i].count; j++) {
            CEntity* ent = e[i].entity;
            if (!ent->m_matrix) {
                ent->AllocateMatrix();
                ent->m_placement.UpdateMatrix(ent->m_matrix);
            }
            CVector p;
            MultiplyMatrixWithVector(&p, ent->m_matrix, &e[i].points[j]->m_Pos);
            CVector* cam = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
            float dx = cam->x - p.x;
            float dy = cam->y - p.y;
            float dz = 0.0f;
            float d = dx * dx + dy * dy + dz * dz;
            if (d < e[i].minDist)
                e[i].minDist = d;
        }
    }
    for (i = 0; i < n - 1; i++)
        for (int k = i + 1; k < n; k++)
            if (e[k].minDist < e[i].minDist) {
                InteriorEffectInfo_t t = e[i];
                e[i] = e[k];
                e[k] = t;
            }
    int sum = 0;
    for (i = 0; i < n; i++) {
        int s = e[i].count + sum;
        if (s <= max && e[i].minDist <= r2)
            sum = s;
        else
            e[i].skip = true;
    }
}

// rebuilds the active nodes from up to 0x20 candidates (none while field_4750 is set); true when a
// record was handed out

// 0x5aef60
bool InteriorManager_c::Update() {
    InteriorEffectInfo_t e[0x20];
    if (m_IsFrozen)
        return false;
    int n = 0;
    bool added = false;
    CPed* ped = (CPed*)FindPlayerPed(-1);
    if ((char)ped->m_areaCode && m_IsActive) {
        CTaskManager* tm = &ped->m_intelligence->m_TaskMgr;
        if (tm->GetActiveTask() && tm->GetActiveTask()->GetTaskType() != 0x2c5)
            n = GetVisibleEffects(e, 0x20);
    }
    PruneVisibleEffects(e, n, 8, 20.0f);
    CList* active = &m_InteriorGroupList;
    InteriorGroup_c* next;
    for (InteriorGroup_c* node = (InteriorGroup_c*)active->head; node; node = next) {
        next = node->Next();
        int i;
        for (i = 0; i < n; i++)
            if (node->Entity() == e[i].entity && node->m_groupId == e[i].points[0]->m_groupId && !e[i].skip)
                break;
        if (i < n)
            continue;
        node->Exit();
        active->Remove((CListLink*)node);
        m_InteriorGroupPool.AddToFront((CListLink*)node);
    }
    for (int i = 0; i < n; i++) {
        if (e[i].skip)
            continue;
        bool found = false;
        for (InteriorGroup_c* node = (InteriorGroup_c*)active->head; node; node = node->Next())
            if (node->Entity() == e[i].entity && node->m_groupId == e[i].points[0]->m_groupId)
                found = true;
        if (found)
            continue;
        InteriorGroup_c* node = (InteriorGroup_c*)m_InteriorGroupPool.RemoveHead();
        CEntity* ent = e[i].entity;
        node->Init(ent, e[i].points[0]->m_groupId);
        node->m_EnEx = m_EnEx;
        active->AddToFront((CListLink*)node);
        int count = e[i].count;
        for (int j = 0; j < count; j++) {
            Interior_c* r = (Interior_c*)m_InteriorPool.RemoveHead();
            if (r) {
                CVector* pos = ent->m_matrix ? &ent->m_matrix->pos : (CVector*)&ent->m_placement;
                r->field_8 = (int)(pos->y * pos->x * pos->z) + e[i].vals[j];
                r->m_box = e[i].points[j];
                r->m_pGroup = node;
                r->m_areaCode = ent->m_areaCode;
                r->Init(e[i].points[j]);
                node->AddInterior(r);
                added = true;
            }
        }
        node->Setup();
        m_TimeLastPickupsGenerated = gTimeMs;
    }
    for (InteriorGroup_c* node = (InteriorGroup_c*)active->head; node; node = node->Next())
        node->Update();
    return added;
}

#pragma auto_inline(off) // the original calls it, ours inlined it into 0x5aef60
// kept below the auto_inline pragma: above it, the inlining changed the code of 0x5aef60

// 0x5ae0e0
void InteriorManager_c::SetEntryExitPtr(CEntryExit* exit) {
    char cVar1;

    if (exit->m_link == 0) {
        cVar1 = exit->field_32;
    } else {
        cVar1 = exit->m_link->field_32;
    }
    if (cVar1 != '\0') {
        if ((((this->m_EnExRect.bottom != exit->m_entranceRect.bottom) ||
              (this->m_EnExRect.top != exit->m_entranceRect.top)) ||
             (this->m_EnExRect.left != exit->m_entranceRect.left)) ||
            (this->m_EnExRect.right != exit->m_entranceRect.right)) {
            this->m_ObjectCount = 0;
            this->m_InteriorCount = 0;
            for (int i = 0; i < 16; i++)
                m_PedFlags[i] = 1;
        }
        this->m_EnEx = exit;
        this->m_EnExRect = exit->m_entranceRect;
    }
    return;
}

// 0x5ae260
int InteriorManager_c::FindStealableObjectIdAt(int param_2, int param_3, float param_4, float param_5, float param_6) {
    InteriorObject* piVar1;
    int iVar2;

    iVar2 = 0;
    if (0 < this->m_ObjectCount) {
        piVar1 = &m_Objects[0];
        do {
            if ((((piVar1->interiorId == param_2) && (piVar1->modelId == param_3)) && (piVar1->pos.x == param_4)) &&
                (piVar1->pos.y == param_5 && (piVar1->pos.z == param_6))) {
                return iVar2;
            }
            iVar2 = iVar2 + 1;
            piVar1 = piVar1 + 1;
        } while (iVar2 < this->m_ObjectCount);
    }
    return -1;
}

// 0x5ae2f0
int InteriorManager_c::FindStealableObjectId(CEntity* param_2) {
    int iVar1;
    InteriorObject* obj;

    iVar1 = 0;
    if (0 < this->m_ObjectCount) {
        obj = &m_Objects[0];
        do {
            if (obj->entity == param_2) {
                return iVar1;
            }
            iVar1 = iVar1 + 1;
            obj = obj + 1;
        } while (iVar1 < this->m_ObjectCount);
    }
    return -1;
}

// 0x5ae330
void InteriorManager_c::SetStealableObjectStolen(CEntity* param_2, unsigned char param_3) {
    int iVar1;
    InteriorObject* obj;

    iVar1 = 0;
    if (0 < this->m_ObjectCount) {
        obj = &m_Objects[0];
        do {
            if (obj->entity == param_2) {
                m_Objects[iVar1].wasStolen = param_3;
                return;
            }
            iVar1 = iVar1 + 1;
            obj = obj + 1;
        } while (iVar1 < this->m_ObjectCount);
    }
    return;
}

// 0x5ae380
Interior_c* InteriorManager_c::GetVectorsInterior(CVector* param_2) {
    InteriorGroup_c* iVar1;
    int iVar2;
    int iVar3;
    Interior_c** piVar4;

    iVar1 = (InteriorGroup_c*)this->m_InteriorGroupList.head;
    do {
        if (iVar1 == 0) {
            return 0;
        }
        iVar3 = 0;
        piVar4 = iVar1->m_interiors;
        do {
            if ((*piVar4 != 0) &&
                (iVar2 = (*piVar4)->IsPtInside(param_2, (float)0.0, (float)0.0, (float)0.0), (char)iVar2 != '\0')) {
                return iVar1->m_interiors[iVar3];
            }
            iVar3 = iVar3 + 1;
            piVar4 = piVar4 + 1;
        } while (iVar3 < 8);
        iVar1 = iVar1->Next();
    } while (true);
}

// collects up to 8 2d effects matching the entity's first one; the second stack arg is unused
// model info: +0xd count of 2d effects; Get2dEffect is the 0x4cec80 method (declared in Models/ModelInfoClasses.cpp)

// 0x5ae3e0 target: ?AddSameGroupEffectInfos@InteriorManager_c@@SGXPAUInteriorEffectInfo_t@@H@Z
void __stdcall InteriorManager_c::AddSameGroupEffectInfos(InteriorEffectInfo_t* e, int) {
    CBaseModelInfo* mi = gModelInfos[e->entity->m_modelIndex];
    for (int i = 0; i < mi->m_n2dfxCount; i++) {
        if (i != e->vals[0]) {
            C2dEffectInterior* fx = (C2dEffectInterior*)mi->Get2dEffect(i);
            if (fx->m_Type == 5 && e->points[0]->m_groupId == fx->m_groupId && e->count < 8) {
                e->points[e->count] = fx;
                e->vals[e->count] = i;
                e->count++;
            }
        }
    }
}

// 0x5ae5d0
Interior_c* InteriorManager_c::GetPedsInterior(CPed* param_2) {
    int iVar1;
    CVector* pfVar2;
    int iVar3;
    InteriorGroup_c* iVar4;
    CPed** piVar5;
    Interior_c** piVar6;
    Interior_c* in;
    float fVar6;
    float fVar7;
    float fVar8;

    iVar4 = (InteriorGroup_c*)this->m_InteriorGroupList.head;
    if (iVar4 == 0) {
        return 0;
    }
    do {
        iVar1 = 0;
        if (0 < iVar4->m_numPeds) {
            piVar5 = iVar4->m_peds;
            do {
                if ((intptr_t)*piVar5 == (intptr_t)(void*)param_2) {
                    iVar1 = 0;
                    piVar6 = iVar4->m_interiors;
                    do {
                        in = *piVar6;
                        if (in != 0) {
                            fVar8 = 0.0;
                            fVar7 = 0.0;
                            fVar6 = 0.0;
                            pfVar2 = ((CPlaceable*)param_2)->GetPosition();
                            iVar3 = in->IsPtInside(pfVar2, fVar6, fVar7, fVar8);
                            if ((char)iVar3 != '\0') {
                                return iVar4->m_interiors[iVar1];
                            }
                        }
                        iVar1 = iVar1 + 1;
                        piVar6 = piVar6 + 1;
                    } while (iVar1 < 8);
                    return 0;
                }
                iVar1 = iVar1 + 1;
                piVar5 = piVar5 + 1;
            } while (iVar1 < iVar4->m_numPeds);
        }
        iVar4 = iVar4->Next();
    } while (iVar4 != 0);
    return 0;
}

// ---- drafts 0x5af210, 0x5af3d0, 0x5af580 (draft: callee roles and the float/int split of the
// stack arguments are guessed from Ghidra; the asm reads most of them as ints, so they go through bit casts) ----
// (Func_5a82c0 is now a method of Interior_c: Interior.h)

// 0x5adf70
void InteriorManager_c::Exit() {
    for (InteriorGroup_c* n = (InteriorGroup_c*)m_InteriorGroupList.head; n; n = n->Next()) {
        n->Exit();
    }
    (&m_InteriorGroupList)->RemoveAll();
    (&m_InteriorPool)->RemoveAll();
    (&m_InteriorGroupPool)->RemoveAll();
    g_furnitureMan.Exit();
}

// draft: entries of each node are Interior_c pointers, tested by 0x5a6830, handed to 0x5a95f0

// 0x5adff0
bool InteriorManager_c::GetBoundingBox(CEntity* e, CVector* corners) {
    InteriorManager_c* self = this;
    InteriorGroup_c* node = (InteriorGroup_c*)self->m_InteriorGroupList.head;
    while (node != 0) {
        for (int i = 0; i < 8; i++) {
            if (node->m_interiors[i] != 0) {
                FurnitureItem* r = node->m_interiors[i]->GetFurnitureEntity(e);
                if (r != 0) {
                    return node->m_interiors[i]->GetBoundingBox(r, corners);
                }
            }
        }
        node = node->Next();
    }
    return false;
}

// draft: rand() scaled to a float, then truncated to int (the cast calls 0x853e30)

// 0x5ae050
bool InteriorManager_c::AreAnimsLoaded(int a) {
    int idx; // sic: not set for other group types; it lands in the argument's stack slot, so the type indexes the blocks
    if (a == 0)
        idx = CAnimManager::GetAnimationBlockIndex("int_house");
    else if (a == 1)
        idx = CAnimManager::GetAnimationBlockIndex("int_shop");
    else if (a == 2)
        idx = CAnimManager::GetAnimationBlockIndex("int_office");
    if (gAnimBlocks[idx].isLoaded == 1)
        return true;
    return false;
}

#pragma auto_inline(off) // the original's atexit function jumps to the destructor

// 0x5ae530
InteriorManager_c::~InteriorManager_c() {}
#pragma auto_inline(on)

// 0x5ae680
// draft: the decomp reuses param_2 as a flag byte; kept as separate locals. Returns the OR of three
// point-in-box tests (the camera box, the player 0 box, and the player 1 box when present).
bool InteriorManager_c::IsInteriorEffectVisible(C2dEffectInterior* effect, CEntity* entity) {
    (void)effect;
    CEntity* param_2 = entity;
    float* src = &gModelInfos[entity->m_modelIndex]->m_pColModel->m_vecMin.x; // the col model starts with the box's six floats
    float p0 = src[0], p1 = src[1], p2 = src[2], p3 = src[3], p4 = src[4], p5 = src[5];
    // the eight corners, as the decomp's stack slots lay them out (inputs to the transform below)
    CVector c[8] = {
        CVector(p0, p1, p2),
        CVector(p0, p4, p2),
        CVector(p3, p4, p2),
        CVector(p3, p1, p2),
        CVector(p0, p1, p5),
        CVector(p0, p4, p5),
        CVector(p3, p4, p5),
        CVector(p3, p1, p5),
    };
    float mn[3] = {999999.0f, 999999.0f, 999999.0f};
    float mx[3] = {-999999.0f, -999999.0f, -999999.0f};
    for (int n = 0; n < 8; n++) {
        CVector* pv = &c[n];
        if (param_2->m_matrix == 0) {
            EnsureMatrix_5a74b0(param_2);
        }
        CVector tmp;
        CVector* pf4 = MultiplyMatrixWithVector(&tmp, param_2->m_matrix, pv);
        pv->x = pf4->x;
        pv->y = pf4->y;
        pv->z = pf4->z;
        if (pv->x < mn[0]) mn[0] = pv->x;
        if (mx[0] < pv->x) mx[0] = pv->x;
        if (pv->y < mn[1]) mn[1] = pv->y;
        if (mx[1] < pv->y) mx[1] = pv->y;
        if (pv->z < mn[2]) mn[2] = pv->z;
        if (mx[2] < pv->z) mx[2] = pv->z;
    }
    float* cam = gCamera.m_matrix ? &gCamera.m_matrix->pos.x : &gCamera.m_placement.GetPos()->x;
    bool inCam = !Draft_OutsideBox_5ae680(mn, mx, cam);

    CPlaceable* ped0 = (CPlaceable*)FindPlayerPed(0);
    bool inPed0 = !Draft_OutsideBox_5ae680(mn, mx, Draft_PedBoxPos_5ae680(ped0));

    bool inPed1 = false;
    CPlaceable* ped1 = (CPlaceable*)FindPlayerPed(1);
    if (ped1 != 0) inPed1 = !Draft_OutsideBox_5ae680(mn, mx, Draft_PedBoxPos_5ae680(ped1));

    // decomp: return bVar6 | param_2._3_1_ | local_5
    return inPed1 | inPed0 | inCam;
}

// 0x5aedc0
// draft: candidate buffer and the per-entry layout (int stride 0x14, entry +0x28 lists) are guesses from
// the decomp; the 8 KiB candidate array is on the stack as in the original.
int InteriorManager_c::GetVisibleEffects(InteriorEffectInfo_t* e, int param_2) {
    CEntity* found[0x800];
    short count = -1;
    int local_18 = 0;
    int iVar6 = 0;
    float camRadius = 100.0f; // (extern below)
    float* cam = gCamera.m_matrix ? &gCamera.m_matrix->pos.x : &gCamera.m_placement.GetPos()->x;
    FindObjectsByPositionInRange((CVector*)cam, camRadius, 0, &count, 0x800, found, 1, 0, 0, 0, 0);
    for (int i = 0; i < count; i++) {
        CEntity* ent = found[i];
        CBaseModelInfo* model = gModelInfos[ent->m_modelIndex];
        if (ent->m_rwObject == 0) continue;
        if (!(ent->m_areaCode == gCurrArea || ent->m_areaCode == 0xd)) continue;
        if ((char)model->m_n2dfxCount == 0) continue;
        int local_10 = 0;
        InteriorEffectInfo_t* info = e + iVar6; // the slot the next effect of this entity goes to
        int iVar5 = iVar6;
        while (local_10 < (int)(unsigned int)(unsigned char)(char)model->m_n2dfxCount) {
            C2dEffectInterior* eff = (C2dEffectInterior*)model->Get2dEffect(local_10);
            iVar6 = iVar5;
            if (eff->m_Type == 5 && IsInteriorEffectVisible(eff, found[i])) {
                bool dup = false;
                for (int n = 0; n < iVar5; n++) {
                    if (e[n].entity == found[i] &&
                        (iVar6 = local_18, e[n].points[0]->m_groupId == eff->m_groupId))
                        dup = true;
                }
                if (!dup && iVar6 < param_2) {
                    iVar6 = iVar6 + 1;
                    info->entity = found[i];
                    info->points[0] = eff;
                    info->vals[0] = local_10;
                    info->count = 1;
                    info->skip = false;
                    info++;
                    local_18 = iVar6;
                }
            }
            local_10++;
            iVar5 = iVar6;
        }
    }
    for (int n = 0; n < iVar6; n++) {
        AddSameGroupEffectInfos(&e[n], param_2);
    }
    return iVar6;
}

// Separate retail leaf entries return incoming ECX without accessing storage.
// The fastcall adapters preserve observed ABI; original class ownership is unestablished.
// 0x5adf60
void* __fastcall Func_5adf60(void* self) { return self; }
