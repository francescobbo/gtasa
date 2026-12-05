// units.txt rows 0x693530-0x693738 (CTaskComplexWander and trivial overrides) and 0x6939c0-0x69fea9: one original object
// (0x69d210 inlines ~CTaskComplexWander 0x693530). Class names from RTTI; slot names are placeholders.
#include "Ped.h"
#include "WanderView.h"
#include "Pad.h"
#include "DataGlobals.h"
#include "RdataConsts.h"
#include "PointRoute.h"
#include "DraftArg.h"
#include "GoToPointView.h"
#include "IkMgr.h"
#include "PathNode.h"
#include "Wanted.h"
#include "PathFind.h"
#include "PedAttractor.h"
#include "EventHandler.h"
#include "AttrMgr.h"
#include "Event.h"
#include "ColSphere.h"
#include "InteriorMgr.h"
#include "Timer.h"
#include "Vector2D.h"
#include "SurfaceInfos.h"
#include "EventGroup.h"
#include "Weapon.h"
#include "Task.h"
#include "AnimManager.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "Entity.h"
#include "tasks/TaskSimpleClasses.h"
#include "tasks/TaskComplexClasses.h"
#include "PlayerPed.h"
#include "PlayerInfo.h"
#include "Vehicle.h"
#include "PedIntelligence.h"
#include "PedGroup.h"
#include "BaseModelInfo.h"
#include "PatrolRoute.h"
#include "TaskManager.h"
#include "Physical.h"
#include "events/EventClasses.h"
#include <new>
#include "StaticObjects.h"
#include "tasks/TaskComplexSeekEntity.h"
#include "AnimBlendAssocGroup.h"
extern char* gPathNodes[];     // 0x9e7294 path nodes per area (0x1c each)

// 0x6994e0 target: ??_GCTaskComplexWander@@UAEPAXI@Z

// 0x693530
CTaskComplexWander::~CTaskComplexWander() {}

// at a path node, sometimes picks a new direction (+6 or +2 octants) and keeps it if the
// path search's direction is within 3 octants of the old one
// 0x6935b0
void CTaskComplexWander::UpdateDir(void* p) {
    CPed* ped = (CPed*)p;
    CTaskComplexWander* b = (CTaskComplexWander*)((char*)this);
    unsigned char newDir = ((char*)b)[0x10];
    unsigned short area = (*(unsigned short*)&this->node);
    if (area != 0xffff && gPathNodes[area]) {
        char* node = gPathNodes[(*(unsigned short*)&this->node)] + ((*(unsigned int*)&b->node) >> 16) * 0x1c;
        if (node && (node[0x18] & 0xf) >= 3 && gFrameCounter != (*(unsigned int*)&this->field_20) && (((char*)b)[0x24] & 1)) {
            (*(unsigned int*)&this->field_20) = gFrameCounter;
            unsigned char r = (unsigned char)(((unsigned short)ped->m_randomSeed + gFrameCounter * 3) % 100);
            if (r > 90)
                newDir = (unsigned char)(((char*)b)[0x10] + 6) % 8;
            else if (r > 80)
                newDir = (unsigned char)(newDir + 10) % 8;
        }
    }
    if (newDir != (unsigned char)((char*)b)[0x10]) {
        int prev = b->lastNode;
        int cur = b->node;
        unsigned char out;
        UpdatePathNodes(ped, newDir, &prev, &cur, &out);
        unsigned char old = ((char*)b)[0x10];
        unsigned char hi = out > old ? out : old;
        unsigned char lo = hi == old ? out : old;
        if ((unsigned char)((hi - lo + 8) % 8) <= 3)
            ((char*)b)[0x10] = newDir;
    }
}

// 0x6936e0
void CTaskComplexWander::UpdatePathNodes(void* p, unsigned char dir, int* prevNode, int* curNode, unsigned char* outDir) {
    CPed* ped = (CPed*)p;
    *prevNode = *curNode;
    *(unsigned short*)curNode = 0xffff;
    CVector* pos = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    gPaths.Func_4557c0(1, *pos, prevNode, curNode, dir, outDir);
}

// 0x693540
void CWanderView::Func_693540(unsigned dir) {
    unsigned char* task = (unsigned char*)this;
    if (task[0x10] != dir) {
        task[0x24] |= 2;
        task[0x10] = dir;
    }
}

// takes over the other wander's nodes (+0x18 previous, +0x1c current, as two shorts each) and
// direction (+0x10) when they differ, with flag 4 of +0x24 (raw offsets: the derived classes in
// tasks/TaskComplexClasses.h still declare +0xc.. as their own)
// 0x693560
void CTaskComplexWander::Func_693560(CTaskComplexWander* other) {
    unsigned char* b = (unsigned char*)this;
    unsigned char* o = (unsigned char*)other;
    if ((*(short*)&this->lastNode) != (*(short*)&other->lastNode) || *(short*)(b + 0x1a) != *(short*)(o + 0x1a) || (*(short*)&this->node) != (*(short*)&other->node) || *(short*)(b + 0x1e) != *(short*)(o + 0x1e)) {
        this->lastNode = other->lastNode;
        this->node = other->node;
        b[0x24] |= 4;
        b[0x10] = o[0x10];
    }
}

// ---- FollowNodeRoute internals
extern char* gPathNodes[];                                            // 0x9e7294 the nodes of each area (0x1c each)
float GroundZ(float x, float y, float z, bool* found, CEntity** hit); // 0x582a50 ground z
static inline CPathNode* NodeOf_699(int addr) {
    return (CPathNode*)(gPathNodes[addr & 0xffff] + ((unsigned)addr >> 16) * 0x1c);
}
bool IsLineOfSightClear(CVector* a, CVector* b, char c, char d, char e, char f, char g, char h, char i); // 0x583820 line of sight
float Func_54cae0_695(float x1, float y1, float x2, float y2);                                           // 0x54cae0
// the route pools (0x4680e0 / 0x468180 forward to these; called directly here because their definitions
// in unit_466292.cpp are declared without the returned pointer)
struct CRoutePool_698 {
    void* Func_467f30(); // 0x467f30
    void* Func_468050(); // 0x468050
};
extern CRoutePool_698* g_c018c8;                                    // 0xc018c8 (0x64: count, 8 points)
extern CRoutePool_698* g_c018d0;                                    // 0xc018d0 (0x24: count, 8 node addresses)
int Func_60edf0(CVector* a, CVector* b, float maxDz, int maxSteps); // 0x60edf0 walkability
bool Func_60f820(CEntity* e, CVector* p, float r);                  // 0x60f820
// shortcut: placement stand-ins for ctors of classes still abstract in the task headers
float Func_687620(int moveState);                              // 0x687620
extern CSurfaceInfos gSurfaceInfos_c0c750;                     // 0xc0c750
extern unsigned char gPlayerIndex;                             // 0xc100bc
extern float g_8add80;                                         // 0x8add80 0.04
int IsStreamingBusy();                                         // 0x4078a0
bool IsPlayerInSpecialArea();                                  // 0x4449a0
int Func_61e110(CPed* a, CPed* b);                             // 0x61e110 either respects / likes the other
int RandomRange(int lo, int hi);                               // 0x407320
CWeaponInfo* GetWeaponInfo_697(int type, char skill);          // 0x7771e0
char* GetPad(int i);                                           // 0x550530
float Func_54cae0_697(float x1, float y1, float x2, float y2); // 0x54cae0 angle between points
float LimitAngle(float a);                                     // 0x54ca40
extern float gTimeStep;                                        // 0xc0fd50
bool Func_6776b0(CVehicle* veh, CPed* ped);                    // 0x6776b0
extern float g_8a3e6c;                                         // 0x8a3e6c FLT_MAX
extern float g_8a22e0_697;                                     // 0x8a22e0
extern float g_8a1f38;                                         // 0x8a1f38 2.0
extern float g_8a1dcc;                                         // 0x8a1dcc 1.0
extern float g_8a34c8;                // 0x8a34c8 9.0
void Func_4680f0(int);                              // 0x4680f0
void Func_468190(int);                              // 0x468190
bool Func_60d670(int, int, int*, int*, int*, int*); // 0x60d670
// ---- AvoidOtherPedWhileWandering
bool Func_60d670_69c(CEntity* e, CColSphere* s, CVector* from, CVector* target, CVector* clipped, CVector* out); // 0x60d670
bool Func_6399d0(CTask* t);                                                                                      // 0x6399d0 type 900 or 926
extern float g_ca649c;                                                                                           // 0xca649c
char* FindPlayerPed(int player);                                                                                 // 0x560ee0
extern char gCarDriveTimedVtbl_8a37b8[];                                                                         // 0x8a37b8 CTaskSimpleCarDriveTimed vtable

class CFollowRouteTaskData { // name inferred: route/vector copy helpers of the follow-node-route and patrol-route tasks (0x69db40 calls CTaskComplexFollowNodeRoute::CreateFirstSubTask)
public:
    CFollowRouteTaskData* Func_698ae0(CFollowRouteTaskData* p0);
    void Func_69dd20(CFollowRouteTaskData* p0);
    void Func_697070(int); // 0x697070 sic: CPatrolRoute::Assign(const CPatrolRoute*); a call through this declaration keeps the register shape (the in-unit definition of Assign changes it)
    CFollowRouteTaskData* Func_69bc70(int a0);
    void Func_69db40(int a0);
    int field_0; // +0x0
    int field_4; // +0x4
    int field_8; // +0x8
    int field_c; // +0xc
    char pad_10[0x10];
    float field_20; // +0x20
    char pad_24[0x4];
    int field_28; // +0x28
    char pad_2c[0x8];
    int field_34; // +0x34
    char pad_38[0xc];
    int field_44; // +0x44
    int field_48; // +0x48
    int field_4c; // +0x4c
    int field_50; // +0x50
    unsigned char : 3;
    unsigned char field_54_b3 : 1; // +0x54
    unsigned char : 4;
    char pad_55[0xf];
    int field_64;  // +0x64
    int field_68;  // +0x68
    char field_6c; // +0x6c
};

class CWanderAvoidanceState { // name inferred: 0x694580 forwards its fields to Func_60d670, the ped-avoidance test of the wander tasks
public:
    bool Func_694580(int a0, int a1);
    char pad_0[0x14];
    int field_14; // +0x14
    char pad_18[0x8];
    int field_20; // +0x20
    char pad_24[0x8];
    int field_2c; // +0x2c
    char pad_30[0x8];
    int field_38; // +0x38
};

// on an abort by a bump (events 1 / 0x38) into a ped standing on the next point, the go-to's radius
// grows to that ped's distance; then the subtask decides
// 0x692db0
bool CTaskComplexFollowNodeRoute::MakeAbortable(void* p, int priority, void* e) {
    char* q = (char*)this;
    CEvent* ev = (CEvent*)e;
    if (ev && (*(int*)&this->pad_34[4]) + 1 != *(((int*)this->field_30))) {
        int t = ev->GetEventType();
        CEntity* other = t == 1      ? (CEntity*)((CEventVehicleCollision*)ev)->field_14
                         : t == 0x38 ? (CEntity*)((CEventPotentialWalkIntoVehicle*)ev)->field_14
                                     : 0;
        int st = m_pSubTask->GetTaskType();
        if (st == 0x384 || st == 0x39e) {
            char* g = (char*)m_pSubTask;
            if (g && other) {
                float* v = ((CPhysical*)other)->m_moveSpeed; // events 1 / 0x38 carry a vehicle
                float s2 = v[1] * v[1] + v[0] * v[0] + v[2] * v[2];
                if (s2 < 0.015625f && Func_60f820(other, (CVector*)(g + 0xc), *(float*)(g + 0x18))) {
                    CEntity* o = other;
                    CVector* a = o->m_matrix ? &o->m_matrix->pos : (CVector*)&o->m_placement;
                    CEntity* me = (CEntity*)p;
                    CVector* b = me->m_matrix ? &me->m_matrix->pos : (CVector*)&me->m_placement;
                    CVector d;
                    d.x = b->x - a->x;
                    d.y = b->y - a->y;
                    d.z = b->z - a->z;
                    *(float*)(g + 0x18) = d.Magnitude2D();
                }
            }
        }
    }
    return m_pSubTask->MakeAbortable(p, priority, e);
}

// the subtask type at route point i: 0x384 go to point, 0x387 the last one (stand still), 0x516
// past the end (looped routes only)
// 0x692ee0
int Func_692ee0(int i, bool looped, int* count) {
    if (!looped)
        return 0x384;
    if (i == *count)
        return 0x516;
    return i + 1 == *count ? 0x387 : 0x384;
}

// the subtask for a type at the current route point
// 0x692f20
CTask* CTaskComplexFollowNodeRoute::CreateSubTask(int type, void* p) {
    char* q = (char*)this;
    CVector* pts = (CVector*)((((char*)this->field_30)) + 4);
    int idx = (*(int*)&this->pad_34[4]);
    int ms = (*(int*)&this->pad_c[12]);
    switch (type) {
        case 0x384:
            return new CTaskSimpleGoToPoint(ms, &pts[idx], 0.5f, 0, 0);
        case 0x2c0: {
            void* m = CTask::operator new(0x34);
            return m ? (CTask*)::new (m) CTaskComplexLeaveCar(((CPed*)p)->field_58c, 0, 0, 1, 0) : 0;
        }
        case 0xcb: {
            void* m = CTask::operator new(0x20);
            CTask* t = m ? (CTask*)::new (m) CTaskSimpleStandStill(0, 0, 0, 8.0f) : 0;
            CVector* tg = (CVector*)(q + 0xc);
            ((CEntity*)p)->Teleport(tg->x, tg->y, tg->z, 0); // a CVector and 0
            return t;
        }
        case 0x387: {
            void* m = CTask::operator new(0x28);
            return m ? (CTask*)::new (m) CTaskComplexGoToPointAndStandStill(ms, &pts[idx], (*(float*)&this->pad_c[16]), (*(float*)&this->pad_c[20]), 0, 0) : 0;
        }
        case 0x39e: {
            void* m = CTask::operator new(0x24);
            return m ? (CTask*)::new (m) CTaskSimpleGoToPointFine(Func_687620(ms), pts[idx], 0.5f, 0) : 0;
        }
    }
    return 0;
}

// the point route (+0x30: count, 8 points) from the node route's node positions, then the target;
// flag 2 when the target fitted
static inline bool AddPoint_699(int* pts, CVector* v) {
    if (pts[0] >= 8)
        return false;
    *(CVector*)(pts + 1 + pts[0] * 3) = *v;
    pts[0]++;
    return true;
}
// 0x693180
CVector* CTaskComplexFollowNodeRoute::Func_693180(CVector* out, void* p) {
    int* pts = (((int*)this->field_30));
    if (pts[0] == 1) {
        *out = *(CVector*)(pts + 1);
        return out;
    }
    int idx = (*(int*)&this->pad_34[4]);
    CEntity* e = (CEntity*)p;
    CVector* src = idx ? (CVector*)(pts + 1) + (idx - 1) : (e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement);
    *out = *src;
    return out;
}

// 0x6931e0
CVector* CTaskComplexFollowNodeRoute::Func_6931e0(CVector* out, void* p) {
    int* pts = (((int*)this->field_30));
    int n = pts[0];
    if (n == 1) {
        *out = *(CVector*)(pts + 1);
        return out;
    }
    int idx = (*(int*)&this->pad_34[4]);
    CVector* src = idx + 1 < n ? (CVector*)(pts + 1) + (idx + 1) : (CVector*)(pts + 1) + (idx - 1);
    *out = *src;
    return out;
}

// 0x693240
void CTaskComplexFollowNodeRoute::Func_693240() {
    char* q = (char*)this;
    ((((int*)this->field_30)))[0] = 0;
    int n = ((this->field_2c))[0];
    for (int i = 0; i < n; i++) {
        int a = ((this->field_2c))[1 + i];
        char* area = gPathNodes[a & 0xffff]; // sic: no 0xffff check
        if (!area)
            continue;
        short* c = (short*)(area + ((unsigned)a >> 16) * 0x1c + 8);
        CVector v;
        v.x = (float)(c[0] * 0.125);
        v.y = (float)(c[1] * 0.125);
        v.z = (float)(c[2] * 0.125);
        AddPoint_699((((int*)this->field_30)), &v);
    }
    bool ok = AddPoint_699((((int*)this->field_30)), (CVector*)(q + 0xc));
    (*(unsigned int*)&this->pad_4a[2]) = ((*(unsigned int*)&this->pad_4a[2]) & ~2u) | (ok ? 2 : 0);
}

// 0x6939c0
CTaskComplexAvoidOtherPedWhileWandering::CTaskComplexAvoidOtherPedWhileWandering(CPed* ped, CVector* target, int moveState) {
    field_c = ped;
    field_1c = *target;
    field_28 = *target;
    field_40 = 0;
    field_44 = 0;
    field_48 = 0;
    field_4c = 0;
    field_50 = 0;
    field_54 = 0;
    field_5c &= 0xf8;
    field_58 = moveState;
    if (field_c)
        field_c->RegisterReference((CEntity**)&field_c);
}

// 0x693a60
int CTaskComplexAvoidOtherPedWhileWandering::GetTaskType() { return 917; }

// 0x693a70
CTaskComplexAvoidOtherPedWhileWandering::~CTaskComplexAvoidOtherPedWhileWandering() {
    if (field_c) {
        field_c->CleanUpOldReference((CEntity**)&field_c);
        return;
    }
}

// 0x693ad0
void CTaskComplexAvoidOtherPedWhileWandering::Func_693ad0(CPed* ped) {
    if ((field_5c & 1) && gIkMgr.Func_635f30(ped))
        gIkMgr.Func_636020(ped, 250);
}

// 0x693b10
bool CTaskComplexAvoidOtherPedWhileWandering::MakeAbortable(void* a, int b, void* c) {
    if (m_pSubTask->MakeAbortable(a, b, c)) {
        Func_693ad0((CPed*)a);
        ((CPed*)a)->field_478 &= ~0x40;
        return true;
    }
    return false;
}

// 0x693b70
void* CTaskComplexAvoidOtherPedWhileWandering::CreateNextSubTask(void* p) {
    if (m_pSubTask->GetTaskType() == 203)
        return CreateFirstSubTask(p);
    Func_693ad0((CPed*)p);
    ((CPed*)p)->field_478 &= ~0x40;
    return 0;
}

// the sphere round the (up to 16) peds, 1.05 beyond the farthest one in the xy plane
// 0x693bd0
void CTaskComplexAvoidOtherPedWhileWandering::Func_693bd0(void* sphere, CPed** peds) {
    CColSphere* out = (CColSphere*)sphere;
    CVector c;
    c.x = c.y = c.z = 0.0f;
    int n = 0;
    for (int i = 0; i < 16; i++) {
        CPed* e = peds[i];
        if (e) {
            n++;
            CVector* p = (e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement);
            c.x += p->x;
            c.y += p->y;
            c.z += p->z;
        }
    }
    float inv = 1.0f / n;
    c.x *= inv;
    c.y *= inv;
    c.z *= inv;
    float best = 0.0f;
    for (int i = 0; i < 16; i++) {
        CPed* e = peds[i];
        if (e) {
            CVector* p = (e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement);
            float dx = p->x - c.x, dy = p->y - c.y;
            float d = dx * dx + dy * dy + 0.0f * 0.0f;
            if (best < d)
                best = d;
        }
    }
    float r = sqrtf(best);
    r = r + 1.05;
    out->Set_41aa80(r, c, 0, 0, 0xff);
}

// 0x693f50
void CTaskComplexAvoidOtherPedWhileWandering::Func_693f50(void* e, void* sphere) {
    CEntity* ent = (CEntity*)e;
    CVector from = field_10;
    CVector to = field_1c;
    float z = (ent->m_matrix ? &ent->m_matrix->pos : (CVector*)&ent->m_placement)->z;
    from.z = z;
    to.z = z;
    ((CColSphere*)sphere)->m_center.z = z;
    Func_60d670_69c(ent, (CColSphere*)sphere, &from, &to, &field_34, &field_28);
}

// 0x693fe0
void CTaskComplexAvoidOtherPedWhileWandering::Func_693fe0(CPed* ped) {
    CPad* pad = (CPad*)(GetPad(0));
    if ((char*)ped == FindPlayerPed(-1) && !pad->field_10e)
        return;
    if (!((CEntity*)ped)->IsOnScreen() || (field_5c & 1) || gIkMgr.Func_635f70(ped))
        return;
    if (((CTaskManager*)((char*)ped->m_intelligence + 4))->GetTaskSecondary(5))
        return;
    if (m_Parent && (m_Parent->GetTaskType() == 0x395 || m_Parent->GetTaskType() == 0x3ab))
        return;
    CVector* q = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    CVector d;
    float dy = field_1c.y - q->y;
    float dz = field_1c.z - q->z;
    d.x = field_1c.x - q->x;
    d.y = dy;
    d.z = dz;
    if (!(d.MagnitudeSqr() > g_8a34c8))
        return;
    d.Normalise();
    CMatrixLink* m = ped->m_matrix;
    if (!(g_ca649c > DotProduct(d, m->up)))
        return;
    CVector at = field_1c;
    q = m ? &m->pos : (CVector*)&ped->m_placement;
    at.z = q->z;
    CVector o;
    o.x = d.x * 2.0;
    o.y = d.y * 2.0;
    o.z = d.z * 2.0;
    at.x += o.x;
    at.y += o.y;
    float z = o.z + at.z;
    at.z = (float)(z + 0.6100000143051147);
    gIkMgr.Func_636750("TaskAvoidOthPed", ped, 0, 5000, -1, &at, 0, 0.25f, 500, 3, 0);
    field_5c |= 1;
}

// 0x694260
int CTaskComplexAvoidEntity::GetTaskType() { return 939; }

// 0x694270
CTaskComplexAvoidEntity::~CTaskComplexAvoidEntity() {
    if (field_c) {
        ((CEntity*)field_c)->CleanUpOldReference((CEntity**)&field_c);
        return;
    }
}

// 0x694580
bool CWanderAvoidanceState::Func_694580(int a0, int a1) { return Func_60d670(a0, a1, &field_14, &field_20, &field_38, &field_2c); }

// the ped's active task, when of this task's kind, gets +0x34 = now + 100 s
// two ordinary, non-gang (types 7..16), non-player peds that respect / like each other
// 0x6946c0
bool CTaskComplexWanderStandard::Func_6946c0(CPed* a, CPed* b) {
    if (a->m_pedType == 0x14 || b->m_pedType == 0x14 || a->m_pedType == 6 || b->m_pedType == 6)
        return false;
    if (a->IsPlayer() || b->IsPlayer())
        return false;
    if ((unsigned)(a->m_pedType - 7) <= 9 || (unsigned)(b->m_pedType - 7) <= 9)
        return false;
    return Func_61e110(a, b) != 0;
}

// 0x694740
void CTaskComplexWanderStandard::Func_694740(CPed* ped) {
    CTaskManager* tm = (CTaskManager*)((char*)ped->m_intelligence + 4);
    CTask* t = (CTask*)tm->Func_6ad8d0();
    if (!t)
        return;
    if (t->GetTaskType() != GetTaskType())
        return;
    if (((CTaskComplexWander*)t)->GetWanderType() != GetWanderType())
        return;
    CTask* a = (CTask*)((CTaskManager*)((char*)ped->m_intelligence + 4))->Func_6ad8d0();
    ((CTaskComplexWanderStandard*)a)->field_34 = gTimeMs + 100000;
}

// a valuable (over 40000), healthy (over 500) vehicle of the ped's vehicle scanner, within 5,
// in front and in sight: a CEventSexyVehicle for the ped
// 0x6947c0
bool CTaskComplexWanderStandard::Func_6947c0(CPed* ped) {
    CVector* p = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    char* in = (char*)ped->m_intelligence;
    for (int i = 0; i < 16;) {
        CVehicle* v = (CVehicle*)(*(char**)(in + 0xe0 + i * 4));
        i++;
        if (!v || (char*)v == (char*)ped->field_58c)
            continue;
        if (!(*(unsigned*)((*(char**)&v->m_pHandlingData) + 0xd8) > 40000))
            continue;
        if (!(v->m_fHealth > 500.0))
            continue;
        CEntity* ve = (CEntity*)v;
        CVector* q = ve->m_matrix ? &ve->m_matrix->pos : (CVector*)&ve->m_placement;
        CVector d;
        d.x = q->x - p->x;
        d.y = q->y - p->y;
        d.z = q->z - p->z;
        float d2 = d.x * d.x + d.y * d.y + d.z * d.z;
        if (!(d2 < 25.0))
            continue;
        CMatrixLink* m = ped->m_matrix;
        float dot = d.z * m->up.z + d.x * m->up.x + m->up.y * d.y;
        if (!(dot > g_8a1d68))
            continue;
        if (!IsLineOfSightClear(p, q, 1, 0, 0, 1, 0, 0, 0))
            continue;
        CEventSexyVehicle ev((CVehicle*)v);
        ((CEventGroup*)((char*)ped->m_intelligence + 0x68))->Add(&ev, 0);
        Func_694740(ped);
        return true;
    }
    return false;
}

// 0x694980
void CTaskComplexWanderStandard::Func_694980(unsigned a0) { field_34 = a0; }

// ---- CTaskComplexWanderCop's helpers (its fields after the wander ones)
char* FindPlayerWanted(int player);                      // 0x560f00 the player's CWanted
char* FindPlayerVehicle_560da0(int player, bool remote); // 0x560da0
// the player is wanted, the subtask is not 0x44f and the wanted level lets this cop chase
// 0x694990
int CTaskComplexWanderCop::Func_694990(CPed* ped) {
    if (*(int*)(FindPlayerWanted(-1) + 0x2c) > 0) {
        if (!m_pSubTask || m_pSubTask->GetTaskType() != 0x44f) {
            if (((CWanted*)FindPlayerWanted(-1))->Func_57c1b0(ped))
                return 1;
        }
    }
    return 0;
}

// the player's vehicle (an automobile, with an alarm id, not a boat-like 0x28 type) within 20:
// the player gets wanted level 1
// 0x6949f0
void CTaskComplexWanderCop::Func_6949f0(CPed* ped) {
    if (!FindPlayerVehicle_560da0(-1, 0))
        return;
    if (*(int*)(FindPlayerVehicle_560da0(-1, 0) + 0x590) != 0)
        return;
    CVehicle* v = (CVehicle*)(FindPlayerVehicle_560da0(-1, 0));
    unsigned short id = (*(unsigned short*)&v->m_nAlarmState);
    if (!id || id == 0xffff || (((char*)v)[0x36] & 0xf8) == 0x28)
        return;
    CVector* pp = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    CEntity* ve = (CEntity*)FindPlayerVehicle_560da0(-1, 0);
    CVector* vp = ve->m_matrix ? &ve->m_matrix->pos : (CVector*)&ve->m_placement;
    float x = vp->x - pp->x;
    float y = vp->y - pp->y;
    float z = vp->z - pp->z;
    float d2 = x * x + y * y + z * z;
    if (d2 < 400.0)
        ((CPlayerPed*)FindPlayerPed(-1))->RaiseWantedLevel(1);
}

// not wanted, in a vehicle with flag 0x428 bit 0: wanted level 1
// 0x694af0
void CTaskComplexWanderCop::Func_694af0(CPed* ped) {
    char* pd = *(char**)(FindPlayerPed(-1) + 0x480);
    char* w = pd ? *(char**)pd : 0;
    if (*(int*)(w + 0x2c))
        return;
    if (!*(int*)(FindPlayerPed(-1) + 0x58c))
        return;
    if (!((*(char**)(FindPlayerPed(-1) + 0x58c))[0x428] & 1))
        return;
    ((CPlayerPed*)FindPlayerPed(-1))->RaiseWantedLevel(1);
}

// a gang ped (or a criminal other than the last one) of the ped scanner doing this task, within
// 10, in front and in sight: a CEventPedToChase for the cop and a CEventPedToFlee for it
// 0x694b60
bool CTaskComplexWanderCop::Func_694b60(CPed* ped) {
    CVector* pp = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    char* in = (char*)ped->m_intelligence;
    for (int i = 0; i < 16;) {
        CPed* o = *(CPed**)(in + 0x130 + i * 4);
        i++;
        if (!o)
            continue;
        int t = o->m_pedType;
        if (!((unsigned)(t - 7) <= 9 || (t == 0x14 && (int)(intptr_t)o != field_40)))
            continue;
        if (!((CTaskManager*)((char*)o->m_intelligence + 4))->Func_6ad8d0())
            continue;
        CTask* a = (CTask*)((CTaskManager*)((char*)o->m_intelligence + 4))->Func_6ad8d0();
        if (a->GetTaskType() != GetTaskType())
            continue;
        CVector* op = o->m_matrix ? &o->m_matrix->pos : (CVector*)&o->m_placement;
        CVector d;
        d.x = op->x - pp->x;
        d.y = op->y - pp->y;
        d.z = op->z - pp->z;
        float d2 = d.y * d.y + d.x * d.x + d.z * d.z;
        if (!(d2 < 100.0))
            continue;
        CMatrixLink* m = ped->m_matrix;
        float dot = m->up.y * d.y + d.x * m->up.x + d.z * m->up.z;
        if (!(dot > g_8a1d68))
            continue;
        if (!IsLineOfSightClear(pp, op, 1, 0, 0, 1, 0, 0, 0))
            continue;
        CEventPedToChase chase(o);
        ((CEventGroup*)(in + 0x68))->Add(&chase, 0);
        CEventPedToFlee flee(ped);
        ((CEventGroup*)((char*)o->m_intelligence + 0x68))->Add(&flee, 0);
        field_38 = gTimeMs + 30000;
        field_40 = (int)(intptr_t)o;
        return true;
    }
    return false;
}

// the nearest vehicle of the scanner the ped could steal (0x6776b0): +0x34 = now + 30 s, and one
// time in five a CEventVehicleToSteal for it
// 0x694d80
void CTaskComplexWanderCriminal::Func_694d80(CPed* ped) {
    float best = g_8a3e6c;
    char* in = (char*)ped->m_intelligence;
    CEntity* found = 0;
    for (int i = 0; i < 16;) {
        CEntity* v = *(CEntity**)(in + 0xe0 + i * 4);
        i++;
        if (!v || !Func_6776b0((CVehicle*)v, ped))
            continue;
        CVector* q = v->m_matrix ? &v->m_matrix->pos : (CVector*)&v->m_placement;
        CVector* pp = ped->GetPosition();
        CVector d;
        d.x = pp->x - q->x;
        d.y = pp->y - q->y;
        d.z = pp->z - q->z;
        float d2 = d.z * d.z + d.y * d.y + d.x * d.x;
        if (d2 < best) {
            found = v;
            best = d2;
        }
    }
    if (!found)
        return;
    field_34 = gTimeMs + 30000;
    float r = (float)((float)rand() / 32767.0 * 1.0 + 0.0);
    if (r < 0.2000000029802322) {
        CEventVehicleToSteal ev((CVehicle*)found);
        ((CEventGroup*)((char*)ped->m_intelligence + 0x68))->Add(&ev, 0);
    }
}

// 0x694ef0
CTaskComplexGoToAttractor::CTaskComplexGoToAttractor(void* attractor, CVector* pos, float heading, float r, int a, int moveState) {
    field_c = attractor;
    field_10 = *pos;
    field_1c = heading;
    field_20 = r;
    field_24 = a;
    field_28 = moveState;
}

// 0x694f40
int CTaskComplexGoToAttractor::GetTaskType() { return 915; }

// 0x694f60
bool CTaskComplexGoToAttractor::MakeAbortable(void* a, int b, void* c) { return m_pSubTask->MakeAbortable(a, b, c); }

CAttrMgr* GetPedAttractorManager(); // 0x608cd0
// 0x694f70
void* CTaskComplexGoToAttractor::CreateNextSubTask(void* p) {
    CPed* ped = (CPed*)p;
    GetPedAttractorManager()->Func_60bb30(ped, field_c);
    if (ped->field_474 & 0x200000) {
        if (((CPedAttractor*)field_c)->Func_606c10() != ped)
            ped->field_474 &= ~0x200000;
    }
    return 0;
}

// 0x694fc0
void* CTaskComplexGoToAttractor::ControlSubTask(void* p) { return m_pSubTask; }

// 0x695020
int CTaskComplexGoToPointAnyMeans::GetTaskType() { return 918; }

// 0x6950c0
CTaskComplexGoToPointAnyMeans::~CTaskComplexGoToPointAnyMeans() {
    if (field_20) {
        ((CEntity*)field_20)->CleanUpOldReference((CEntity**)&field_20);
        return;
    }
}

// 0x695120 target: ??0CTaskComplexTurnToFaceEntityOrCoord@@QAE@PAVCEntity@@MM@Z
CTaskComplexTurnToFaceEntityOrCoord::CTaskComplexTurnToFaceEntityOrCoord(CEntity* e, float a, float b) {
    field_c = e;
    field_10 = true;
    if (e)
        ((CEntity*)e)->RegisterReference((CEntity**)&field_c);
    field_20 = a;
    field_24 = b;
}

// 0x695190
int CTaskComplexTurnToFaceEntityOrCoord::GetTaskType() { return 920; }

// 0x6951a0 target: ??0CTaskComplexTurnToFaceEntityOrCoord@@QAE@PAUCVector@@MM@Z
CTaskComplexTurnToFaceEntityOrCoord::CTaskComplexTurnToFaceEntityOrCoord(CVector* target, float a, float b) {
    field_c = 0;
    field_10 = false;
    field_14 = *target;
    field_20 = a;
    field_24 = b;
}

// 0x6951e0
CTaskComplexTurnToFaceEntityOrCoord::~CTaskComplexTurnToFaceEntityOrCoord() {
    if (field_c) {
        ((CEntity*)field_c)->CleanUpOldReference((CEntity**)&field_c);
        return;
    }
}

// 0x695240
void* CTaskComplexTurnToFaceEntityOrCoord::CreateNextSubTask(void* p) { return 0; }

// 0x695250
float CTaskComplexTurnToFaceEntityOrCoord::Func_695250(void* p) {
    CVector t;
    if (field_10) {
        CEntity* e = field_c;
        t = e->m_matrix ? e->m_matrix->pos : *(CVector*)&e->m_placement;
    } else {
        t = field_14;
    }
    CEntity* ped = (CEntity*)p;
    CVector* q = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    CVector d;
    d.x = t.x - q->x;
    d.y = t.y - q->y;
    d.z = t.z - q->z;
    d.Normalise();
    return Func_54cae0_695(d.x, d.y, 0.0f, 0.0f);
}

// 0x695420
int CTaskComplexGotoDoorAndOpen::GetTaskType() { return 932; }

// the owner's area at +0xc (owner class not named yet): x0 +8, y0 +0xc, x1 +0x10, y1 +0x14, z +0x18
struct CArea_695bb0 {
    char pad_0[8];
    float x0, y0, x1, y1, z;
};
extern char gGoToPointVtbl_8baedc[]; // 0x8baedc CTaskSimpleGoToPoint vtable
struct CAreaOwner_695bb0 {
    char pad_0[0xc];
    CArea_695bb0* area;
    CTaskSimpleGoToPoint* Func_695bb0(void* unused);
}; // +0xc, one stack arg (ret 4) never read

// the GoToPoint task to the middle of the area (radius 0.5f)
// 0x695bb0
CTaskSimpleGoToPoint* CAreaOwner_695bb0::Func_695bb0(void* unused) {
    CArea_695bb0* a = area;
    float cx = (a->x1 + a->x0) * 0.5f;
    float cy = (a->y1 + a->y0) * 0.5f;
    float cz = a->z;
    CTaskSimpleGoToPoint* t = (CTaskSimpleGoToPoint*)CTask::operator new(0x30);
    if (t) {
        ((CTaskSimple*)t)->CTaskSimple::CTaskSimple();
        t->field_18 = 0.5f;
        t->field_1c &= 0xc0;
        *((unsigned char*)t + 0x20) &= 0xe0;
        t->field_c.x = cx;
        t->field_c.y = cy;
        t->field_8 = 6;
        t->field_c.z = cz;
        *(char**)t = gGoToPointVtbl_8baedc;
    }
    return t;
}

// the delegate's sub-task at +8 (CTaskComplex-like); class not named yet
struct CDelegate_695c70 {
    char pad_0[8];
    CTask* field_8;
    bool Func_695c70(void* a, int b, void* c);
};
// 0x695c70
bool CDelegate_695c70::Func_695c70(void* a, int b, void* c) {
    if (b == 2)
        return field_8->MakeAbortable(a, 2, c);
    return false;
}

void WorldRemove(CPed* e);  // 0x57c480
void WorldAdd(CPed* e);     // 0x57c410
// the object at +0x10 (class not named yet): floats +0x20, +0x24, +0x28, +0x2c, byte +0x32
struct CSource_695ca0 {
    char pad_0[0x20];
    float field_20, field_24, field_28, field_2c;
    char pad_30[2];
    unsigned char field_32;
};
// this task: +0xc value copied to ped+0x78c, +0x10 the source
struct CSetupTask_695ca0 {
    char pad_0[0xc];
    int field_c;
    CSource_695ca0* field_10;
    void Func_695ca0(CPed* ped);
    CTask* Func_69b5c0(CPed* ped);
};
// 0x695ca0
void CSetupTask_695ca0::Func_695ca0(CPed* ped) {
    CSource_695ca0* s = field_10;
    float x = s->field_20, y = s->field_24, z = s->field_28;
    ped->m_areaCode = s->field_32;
    ped->field_78c = (void*)(intptr_t)(field_c);
    ped->Teleport(x, y, z, 0);                                                         // slot 14: put at the source point
    float heading = (float)((double)field_10->field_2c * g_8a1fa8 / g_8a2b68); // the heading from the source's +0x2c
    ped->field_558 = heading;
    ped->field_55c = heading;
    WorldRemove(ped);
    ped->m_flags |= 0x40000;
    WorldAdd(ped);
}

// base-only ctor (CTaskSimpleAnim(0), no RunNamedAnim fields); the original inlines it into 0x695d40
inline CTaskSimpleRunNamedAnim::CTaskSimpleRunNamedAnim(int) : CTaskSimpleAnim(0) {}
// 0x695d40 target: ??0CTaskSimpleSlideToCoord@@QAE@PAUCVector@@MM@Z
CTaskSimpleSlideToCoord::CTaskSimpleSlideToCoord(CVector* src, float heading, float speed) : CTaskSimpleRunNamedAnim(0) {
    (*(int*)&this->pad_40[4]) = 0; // sic: raw RunNamedAnim pad bytes
    (*(int*)&this->pad_40[8]) = 0;
    (*(short*)&this->pad_40[12]) = 0;
    field_64 = *src;
    field_70 = heading;
    field_74 = speed;
    field_78 = (field_78 & ~2) | 1;
}

// 0x695db0 target: ??0CTaskSimpleSlideToCoord@@QAE@PAUCVector@@MMPBD1HM_NH@Z
CTaskSimpleSlideToCoord::CTaskSimpleSlideToCoord(CVector* target, float heading, float speed, const char* anim,
                                                 const char* block, int flags, float blend, bool b4, int time)
    : CTaskSimpleRunNamedAnim(anim, block, flags, blend, time, false, b4, false, false) {
    field_64 = *target;
    field_70 = heading;
    field_74 = speed;
    field_78 |= 3;
    field_7c = (unsigned)-1;
}

// 0x695e30
bool CTaskSimpleSlideToCoord::MakeAbortable(void* a, int b, void* c) {
    if (field_78 & 2)
        return CTaskSimpleAnim::MakeAbortable(a, b, c);
    return true;
}

// 0x695da0
int CTaskSimpleSlideToCoord::GetTaskType() { return 934; }

extern int g_8b89c4_695;    // 0x8b89c4 (20000) the stand-still time
extern double g_8bb1d8_695; // 0x8bb1d8 (squared distance below which the slide stops)
// a CTaskSimpleStandStill on the stack (ctor, slot 7 and dtor called directly)
// slides the ped to the target: its velocity (+0x4d8, +0x4dc) is the way to go in the ped's own axes
// until it is close; done once the end time has passed, or when it stopped and faces the heading
// 0x695e50
bool CTaskSimpleSlideToCoord::ProcessPed(void* p) {
    CPed* ped = (CPed*)p;
    bool animOk = true;
    if (field_78 & 2)
        animOk = CTaskSimpleRunNamedAnim::ProcessPed(ped);
    if (field_7c == (unsigned)-1) {
        if (!(field_78 & 2))
            field_7c = gTimeMs + 2000;
        else if (animOk)
            field_7c = gTimeMs + 500;
    }
    if (field_78 & 1) {
        CTaskSimpleStandStill s(g_8b89c4_695, 0, 0, 8.0f);
        s.ProcessPed(ped);
        if (ped->IsPlayer())
            (*(CTask**)((char*)ped->m_intelligence + 0x14))->MakeAbortable(ped, 2, 0);
        ped->field_55c = field_70;
        field_78 &= 0xfe;
    }
    CMatrixLink* m = ped->m_matrix;
    CVector* pos = m ? &m->pos : (CVector*)&ped->m_placement;
    float dx = pos->x - field_64.x;
    float dy = pos->y - field_64.y;
    float dz = 0.0f;
    float dist2 = dx * dx + dy * dy + dz * dz;
    float v;
    if (g_8bb1d8_695 > dist2) {
        ped->field_4d8 = 0.0f;
        v = 0.0f;
    } else {
        pos = m ? &m->pos : (CVector*)&ped->m_placement;
        CVector d;
        d.x = field_64.x - pos->x;
        d.y = field_64.y - pos->y;
        d.z = field_64.z - pos->z;
        float s = field_74;
        d.x = d.x * s;
        d.y = d.y * s;
        d.z = d.z * s;
        float* f = (float*)m;
        v = f[5] * d.y + f[4] * d.x + f[6] * d.z;
        ped->field_4d8 = f[1] * d.y + f[0] * d.x + f[2] * d.z;
    }
    ped->field_4dc = v;
    if (field_7c < gTimeMs)
        return true;
    if (animOk && g_8bb1d8_695 > dist2 && fabsf(LimitAngle(ped->field_558 - ped->field_55c)) < g_8a1d10)
        return true;
    return false;
}

// 0x6960b0
CTaskComplexInvestigateDisturbance::CTaskComplexInvestigateDisturbance(CVector* pos, CEntity* ent) {
    *(CVector*)pad_c = *pos; // pad_c is the +0xc position
    field_18 = ent;
    if (ent)
        ent->RegisterReference(&field_18);
}

// 0x696120
int CTaskComplexInvestigateDisturbance::GetTaskType() { return 935; }

// 0x696130
CTaskComplexInvestigateDisturbance::~CTaskComplexInvestigateDisturbance() {
    if (field_18) {
        field_18->CleanUpOldReference(&field_18);
        return;
    }
}

// 0x696450
void* CTaskComplexInvestigateDisturbance::ControlSubTask(void* p) { return m_pSubTask; }

// 0x696680 target: ?SetBit3@?$CTaskComplexSeekEntity@VCEntitySeekPosCalculatorFixedPos@@@@QAEXD@Z
template <>
void CTaskComplexSeekEntity<CEntitySeekPosCalculatorFixedPos>::SetBit3(char a0) { bit3 = a0; }

// 0x6966a0 target: ?SetMoveState@?$CTaskComplexSeekEntity@VCEntitySeekPosCalculatorFixedPos@@@@QAEXH@Z
template <>
void CTaskComplexSeekEntity<CEntitySeekPosCalculatorFixedPos>::SetMoveState(int a0) { moveState = a0; }

// 0x6966b0 target: ?SetRadius3@?$CTaskComplexSeekEntity@VCEntitySeekPosCalculatorFixedPos@@@@QAEXM@Z
template <>
void CTaskComplexSeekEntity<CEntitySeekPosCalculatorFixedPos>::SetRadius3(float a0) { radius3 = a0; }

// 0x696190
bool CTaskComplexInvestigateDisturbance::MakeAbortable(void* a, int b, void* c) {
    if (m_pSubTask)
        return m_pSubTask->MakeAbortable(a, b, c);
    return true;
}

// The probe's type (0x3e or 0x3f) picks a reaction line, then the task turns to the disturbance
// (entity if set, else the coord) and may warn the ped when it is behind it.
int Func_853e0c();           // 0x853e0c
extern float g_8a2480_6961;  // 0x8a2480
extern float g_8a1d44_6961;  // 0x8a1d44
extern float g_8a23c4_6961;  // 0x8a23c4
// 0x6961b0
void* CTaskComplexInvestigateDisturbance::CreateFirstSubTask(void* p) {
    if (CEvent* probe = ((CPed*)p)->GetIntelligence()->GetEventHandler()->history.GetCurrentEvent()) {
        int type = probe->GetEventType();
        if (type == 0x3e || type == 0x3f) {
            int say = (type == 0x3e) ? 0xca : 0xcb;
            if (!(g_8a1fc0 <= (float)Func_853e0c() / g_8a1f20))
                say = 0xcc;
            ((CPed*)p)->Say(say, 0, 1.0f, 0, 0, 0);
        }
    }
    // the ped's direction object (+0x14) gives a point (+0x30) and a direction (+0x10..+0x18);
    // without it the ped's own position (+4) is used
    char* dir = *(char**)((char*)p + 0x14);
    float* q = dir ? (float*)(dir + 0x30) : (float*)((char*)p + 4);
    CVector* at = (CVector*)pad_c;
    CVector d;
    d.x = at->x - q[0];
    d.y = at->y - q[1];
    d.z = at->z - q[2];
    d.Normalise();
    float dot = *(float*)(dir + 0x18) * d.z + d.x * *(float*)(dir + 0x10) + *(float*)(dir + 0x14) * d.y;
    if (g_8a2480_6961 <= dot)
        ((CPed*)p)->GetIntelligence()->SetTaskDuckSecondary(5000);
    else
        gIkMgr.Func_636750("TaskInvDisturb", (CPed*)p, 0, 5000, -1, (CVector*)pad_c, 0, g_8a1f3c, 500, 3, 0);
    if (field_18 == 0)
        return new CTaskComplexTurnToFaceEntityOrCoord((CEntity*)at, g_8a1d44_6961, g_8a23c4_6961);
    return new CTaskComplexTurnToFaceEntityOrCoord((CEntity*)field_18, g_8a1d44_6961, g_8a23c4_6961);
}

struct CStrBuf_699 {
    void Func_6966f0(char* src);
}; // copies the string at src into this, then the one at src+0x18 into this+0x18
// 0x6966f0
void CStrBuf_699::Func_6966f0(char* src) {
    char* p = src;
    char* base = (char*)this - (intptr_t)src;
    char c;
    do {
        c = *p;
        p[(intptr_t)base] = c;
        p++;
    } while (c != 0);
    p = src + 0x18;
    do {
        c = *p;
        p[(intptr_t)base] = c;
        p++;
    } while (c != 0);
}

// 0x696730
CTask* CTaskSimpleGoToPoint::Clone() {
    return new CTaskSimpleGoToPoint(field_8, &field_c, field_18, bit0, bit3);
}

// 0x696950
CTask* CTaskComplexGoToPointAndStandStill::Clone() { return new CTaskComplexGoToPointAndStandStill(field_c, &field_10, field_1c, field_20, field_24_b0, field_24_b1); }

// 0x696ba0
CTask* CTaskComplexAvoidEntity::Clone() { return new CTaskComplexAvoidEntity(field_10, field_c, &field_20); }

// 0x696c10
CTask* CTaskComplexGoToAttractor::Clone() {
    return new CTaskComplexGoToAttractor(field_c, &field_10, field_1c, field_20, field_24, field_28);
}

// 0x696cb0
CTask* CTaskComplexGoToPointAnyMeans::Clone() { return new CTaskComplexGoToPointAnyMeans(field_18, &field_c, field_20, field_1c, field_24); }

// 0x696d30
CTask* CTaskComplexTurnToFaceEntityOrCoord::Clone() {
    if (field_10)
        return new CTaskComplexTurnToFaceEntityOrCoord(field_c, field_20, field_24);
    CTaskComplexTurnToFaceEntityOrCoord* t = new CTaskComplexTurnToFaceEntityOrCoord((CEntity*)0, field_20, field_24);
    if (t) {
        t->field_10 = false; // the coord ctor (0x6951a0), inlined in the original
        t->field_14 = field_14;
    }
    return t;
}

// 0x696e50
CTask* CTaskSimpleSlideToCoord::Clone() {
    if (!(field_78 & 2))
        return new CTaskSimpleSlideToCoord(&field_64, field_70, field_74);
    // the anim, block, flags, blend, time and bit 4 of +0xc come from this task
    return new CTaskSimpleSlideToCoord(&field_64, field_70, field_74, (const char*)this + 0x10,
                                       (const char*)this + 0x28, (*(int*)&this->pad_40[28]),
                                       (*(float*)&this->pad_10[40]),
                                       (*((unsigned char*)this + 0xc) & 0x10) != 0,
                                       (*(int*)&this->pad_40[0]));
}

// 0x696f80
CTask* CTaskComplexInvestigateDisturbance::Clone() {
    return new CTaskComplexInvestigateDisturbance((CVector*)pad_c, field_18);
}

// 0x697000 target: ??0CPatrolRoute@@QAE@XZ
__declspec(noinline) CPatrolRoute::CPatrolRoute() {
    count = 0;
    for (int i = 0; i < 8; i++) {
        pairs[i].name[0] = 0;
        pairs[i].name2[0] = 0;
    }
}

// walk to the target: move state, heading, arrival (bit 2) when within the radius or past it
// (the tail at 0x6976bb is part of this function)
// 0x6972c0
bool CTaskSimpleGoToPoint::ProcessPed(void* p) {
    CPed* ped = (CPed*)p;
    ped->m_member50c.m_flags |= 8;
    if (HasCircledTarget(ped) && !bit4) {
        bit2 = 1;
        if ((field_1c & 0x10) && gIkMgr.Func_635f30(ped))
            gIkMgr.Func_636020(ped, 0xfa);
        return true;
    }
    if (ped->field_474 & 8) {
        ped->GetIntelligence()->GetSub18c()->ScanForEventsNow(ped, 0);
        ped->field_474 &= ~8;
    } else if (ped->field_474 & 0x80) {
        ped->GetIntelligence()->GetSub18c()->ScanForEventsNow(ped, 1);
        ped->field_474 &= ~0x80;
    } else {
        CVector* pos = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
        float dx = field_c.x - pos->x;
        float dy = field_c.y - pos->y;
        float dzAbs = fabsf(pos->z - field_c.z);
        CVector2D dir;
        dir.x = dx;
        dir.y = dy;
        float dist2 = dx * dx + dy * dy;
        dir.Normalise();
        CPedIntelligence* intel = (CPedIntelligence*)ped->m_intelligence;
        if (intel->GetTaskDuck(0)) {
            float v = 1.1f;
            if (field_8 == 4)
                v = 0.75f;
            ((CTaskSimpleDuck*)((CTask*)intel->GetTaskDuck(0)))->Func_6c06f0(0.0f, -v);
        } else {
            ped->SetMoveState(field_8);
            if (ped->IsPlayer()) {
                CPlayerPed* pl = (CPlayerPed*)ped;
                if (*(short*)(GetPad(0) + 0x10e)) {
                    pl->Func_629410(0);
                    pl->Func_627780();
                } else {
                    bool walk = false;
                    CWeaponInfo* wi = GetWeaponInfo_697(ped->m_weapons[ped->m_currentWeaponSlot].type, 1);
                    if (!(wi->flags >> 9 & 1)) {
                        CTask* t = intel->GetTaskHold(0);
                        if (!t || !*(int*)((char*)intel->GetTaskHold(0) + 0x38)) {
                            CAnimBlendAssocGroup* g = &gAnimAssocGroups[ped->m_animGroup];
                            if (!((char*)ped->m_playerData)[0x84] && !gSurfaceInfos_c0c750.Func_577010((*(unsigned char*)&ped->m_nContactSurface))) {
                                CAnimBlendHierarchy* a = g->GetAnimation(1)->hier;
                                if (a != g->GetAnimation(2)->hier &&!(pl->Func_6272f0(0) < 1.0f)) {
                                    ped->SetMoveState(7);
                                    walk = true;
                                }
                            }
                        }
                    }
                    if (!walk && ped->field_534 == 7)
                        ped->SetMoveState(6);
                    pl->Func_629410(bit0 ? &field_c : 0);
                    pl->Func_627780();
                }
            } else {
                ped->Vfunc23();
            }
        }
        float r2 = field_18 * field_18;
        bool inRadius = r2 > dist2;
        float px = field_c.x - field_24.x;
        float py = field_c.y - field_24.y;
        bool passed = py * dy + px * dx < 0.0;
        field_24 = *pos;
        bool arrived = false;
        if (inRadius && !bit4 && ((ped->field_478 & 0x40) || 2.0f > dzAbs) && (!bit3 || passed)) {
            arrived = true;
        } else if (!bit3) {
            float* mv = (float*)((char*)ped + 0x44);
            float sx = mv[0] * gTimeStep;
            float sy = gTimeStep * mv[1];
            float ex = field_c.x - (pos->x + sx);
            float ey = field_c.y - (pos->y + sy);
            float dot = dy * ey + dx * ex;
            if (!(0.0f < dot) && !bit4)
                arrived = true;
        }
        if (arrived || bit1) {
            if (arrived)
                bit2 = 1;
            if ((field_1c & 0x10) && gIkMgr.Func_635f30(ped))
                gIkMgr.Func_636020(ped, 0xfa);
            return true;
        }
        ped->field_55c = LimitAngle(Func_54cae0_697(dir.x, dir.y, 0.0f, 0.0f));
    }
    if (field_1c & 0x20) {
        if ((field_1c & 0x10) && gIkMgr.Func_635f30(ped))
            gIkMgr.Func_636020(ped, 0xfa);
        field_1c &= ~0x20;
    }
    Func_691170(ped);
    bit4 = 0;
    return false;
}

// after the go-to (0x384) the stand still (0xcb, keeping its bit 2 as our bit 4), after leaving a
// car the go-to; done otherwise
// 0x6977a0
void* CTaskComplexGoToPointAndStandStill::CreateNextSubTask(void* p) {
    CPed* ped = (CPed*)p;
    switch (m_pSubTask->GetTaskType()) {
        case 0xcb:
            return 0;
        case 0x2c0:
            if (ped->field_46c & 0x100)
                return 0;
            return CreateSubTask(0x384, ped);
        case 0x384: {
            unsigned char* fl = (unsigned char*)this + 0x24;
            unsigned char sub = *((unsigned char*)m_pSubTask + 0x20);
            *fl ^= ((sub << 2) ^ *fl) & 0x10;
            return CreateSubTask(0xcb, ped);
        }
    }
    return 0;
}

// 0x697830
void* CTaskComplexGoToPointAndStandStill::CreateFirstSubTask(void* p) {
    CPed* ped = (CPed*)p;
    *((unsigned char*)this + 0x24) &= ~4;
    if (ped->field_46c & 0x100) {
        void* m = CTask::operator new(0x34);
        return m ? (CTask*)::new (m) CTaskComplexLeaveCar(ped->field_58c, 0, 0, 1, 0) : 0;
    }
    return CreateSubTask(0x384, ped);
}

// 0x697a00
void* CTaskComplexGoToPointAiming::CreateNextSubTask(void* p0) {
    m_pSubTask->GetTaskType();
    return 0;
}

// 0x697e00
CTaskComplexFollowPointRoute::~CTaskComplexFollowPointRoute() {
    if (field_20) {
        Func_4680f0((intptr_t)field_20);
        return;
    }
}

// 0x697e60
int CTaskComplexFollowPointRoute::GetTaskType() { return 905; }

// 0x697e70
void CTaskComplexFollowPointRoute::Func_697e70(CPointRoute* src, float radius, float slowRadius, bool force) {
    if (!force && field_20->Equals_690d20(src) && this->radius == radius && this->slowRadius == slowRadius)
        return;
    CPointRoute* dst = field_20;
    dst->count = src->count;
    for (int i = 0; i < dst->count; i++)
        dst->points[i] = src->points[i];
    this->radius = radius;
    field_28 |= 2;
    laps = 0;
    field_24 = 0;
    this->slowRadius = slowRadius;
    if (field_28 & 8) {
        field_2c[0] = 0.0f;
        field_2c[1] = 0.0f;
        field_28 = (field_28 & ~0x20u) | 0x40;
        field_2c[2] = 0.0f;
        field_2c[3] = 0.0f;
    }
}

// 0x69bdb0 target: ??_GCTaskComplexFollowPointRoute@@UAEPAXI@Z

typedef char CTaskComplexFollowPointRoute_size_check[sizeof(CTaskComplexFollowPointRoute) == 0x3c || sizeof(void*) != 4 ? 1 : -1];

// 0x699780 target: ??_GCTaskComplexAvoidEntity@@UAEPAXI@Z

// 0x69b6a0 target: ??_GCTaskComplexInvestigateDisturbance@@UAEPAXI@Z

// 0x69bc90
CTaskComplexFollowPointRoute::CTaskComplexFollowPointRoute(int moveState, const void* points, int mode,
                                                           float radius, float slowRadius,
                                                           bool a, bool b, bool c) {
    this->mode = mode;
    this->moveState = moveState;
    field_28 = (field_28 & ~0xdu) | (a ? 1 : 0) | (b ? 8 : 0) | (c ? 4 : 0);
    if (b) {
        field_28 &= ~0x60u;
        for (int i = 0; i < 4; ++i)
            field_2c[i] = 0.0f;
    }
    CPointRoute* route = (CPointRoute*)g_c018c8->Func_467f30();
    const CPointRoute* source = (const CPointRoute*)points;
    route->count = source->count;
    for (int i = 0; i < route->count; ++i)
        route->points[i] = source->points[i];
    field_20 = route;
    field_28 |= 2;
    this->radius = radius;
    this->slowRadius = slowRadius;
    field_24 = 0;
    laps = 0;
    if (b) {
        field_28 = (field_28 & ~0x20u) | 0x40u;
        for (int i = 0; i < 4; ++i)
            field_2c[i] = 0.0f;
    }
}

// 0x698990
CTaskComplexFollowNodeRoute::CTaskComplexFollowNodeRoute(int moveState, CVector* target, float r1, float r2, float r3, char a, int time, char b) {
    char* q = (char*)this;
    (*(CVector*)&this->pad_c[0]) = *target;
    (*(float*)&this->pad_c[16]) = r1;
    (*(float*)&this->pad_c[20]) = r2;
    (*(int*)&this->pad_c[12]) = moveState;
    (*(float*)&this->pad_c[24]) = r3;
    (*(unsigned short*)&this->pad_c[28]) = 0xffff;
    (*(unsigned short*)&this->pad_34[0]) = 0xffff;
    (*(int*)&this->pad_34[8]) = time;
    (*(int*)&this->pad_34[4]) = 0;
    (*(int*)&this->timerStart) = 0;
    (*(int*)&this->timerLength) = 0;
    (*(short*)&this->timerSet) = 0;
    unsigned fl = ((*(unsigned int*)&this->pad_4a[2]) & ~9u) | ((b & 1) << 3) | (a & 1);
    (*(unsigned int*)&this->pad_4a[2]) = fl;
    if (fl & 8) {
        (*(unsigned int*)&this->pad_4a[2]) = fl & ~0x60u;
        (*(float*)&this->pad_4a[6]) = 0.0f;
        (*(float*)&this->pad_4a[10]) = 0.0f;
        (*(float*)&this->pad_4a[14]) = 0.0f;
        (*(float*)&this->pad_4a[18]) = 0.0f;
    }
    int* pr = (int*)g_c018c8->Func_467f30();
    if (pr)
        *pr = 0;
    this->field_30 = (void*)pr;
    int* nr = (int*)g_c018d0->Func_468050();
    if (nr) {
        nr[0] = 0;
        for (int i = 0; i < 8; i++)
            *(unsigned short*)(nr + 1 + i) = 0xffff;
    }
    (this->field_2c) = nr;
    (*(unsigned short*)&this->pad_34[0]) = 0xffff;
    (*(int*)&this->pad_c[28]) = gForbiddenNode;
}

// 0x698ad0
int CTaskComplexFollowNodeRoute::GetTaskType() { return 906; }

// 0x698ae0
CFollowRouteTaskData* CFollowRouteTaskData::Func_698ae0(CFollowRouteTaskData* p0) {
    field_28 = p0->field_0;
    return p0;
}

// 0x698af0
CTaskComplexFollowNodeRoute::~CTaskComplexFollowNodeRoute() {
    if (field_30) {
        Func_4680f0(((intptr_t)field_30));
    }
    if (field_2c) {
        Func_468190(((intptr_t)field_2c));
        return;
    }
}

// for a go-to-point at speed (move state over 4): a slow-down (+0x58, 0..1.5 or 3 when sprinting)
// for a sharp turn at the current point; 0x39e (run) once flag 0x20 is set
// 0x698b60
int CTaskComplexFollowNodeRoute::Func_698b60(void* p, int type) {
    char* q = (char*)this;
    if (type != 0x384)
        return type;
    (*(unsigned int*)&this->pad_4a[2]) &= ~0x10u;
    (*(float*)&this->pad_4a[18]) = (*(float*)&this->pad_4a[14]);
    if ((*(int*)&this->pad_c[12]) > 4) {
        int* pts = (((int*)this->field_30));
        int idx = (*(int*)&this->pad_34[4]);
        if (idx >= pts[0])
            idx = pts[0] - 1;
        if (idx < 0)
            return 0x384;
        CVector* cur = (CVector*)(pts + 1) + idx;
        CVector tmp;
        CVector* prev = Func_693180(&tmp, p);
        CVector a;
        a.x = cur->x - prev->x;
        a.y = cur->y - prev->y;
        a.z = 0.0f;
        a.Normalise();
        cur = (CVector*)((((int*)this->field_30)) + 1) + idx;
        CVector* next = Func_6931e0(&tmp, p);
        CVector b;
        b.x = next->x - cur->x;
        b.y = next->y - cur->y;
        b.z = 0.0f;
        b.Normalise();
        float dot = a.y * b.y + b.x * a.x + b.z * a.z;
        if (dot < 0.707f) {
            float f = (float)(1.0f - (dot + 1.0f) / 1.7070000171661377);
            if (f < 0.0f)
                f = 0.0f;
            else if (1.0f < f)
                f = 1.0f;
            if ((*(int*)&this->pad_c[12]) == 7) {
                (*(float*)&this->pad_4a[14]) = (float)(f * 3.0);
                (*(unsigned int*)&this->pad_4a[2]) |= 0x10;
                (*(float*)&this->pad_4a[6]) = 5.0f;
                (*(float*)&this->pad_4a[10]) = 5.0f;
            } else {
                (*(float*)&this->pad_4a[14]) = (float)(f * 1.5);
                (*(unsigned int*)&this->pad_4a[2]) |= 0x10;
                (*(float*)&this->pad_4a[6]) = 4.0f;
                (*(float*)&this->pad_4a[10]) = 4.0f;
            }
        } else {
            (*(unsigned int*)&this->pad_4a[2]) &= ~0x10u;
        }
    }
    unsigned fl = (*(unsigned int*)&this->pad_4a[2]);
    if (fl & 0x20) {
        (*(unsigned int*)&this->pad_4a[2]) = (fl & ~0x20u) | 0x40;
        return 0x39e;
    }
    (*(unsigned int*)&this->pad_4a[2]) = fl & ~0x60u;
    return type;
}

// within the slow-down radius of the next (or the previous) point: the move ratio eased down by
// the turn's slow-down (cosine over the distance), never below walking (state 4) + 0.75; -1 outside
// 0x698d20
float CTaskComplexFollowNodeRoute::Func_698d20(void* p, bool toNext) {
    char* q = (char*)this;
    CEntity* e = (CEntity*)p;
    float d2, r;
    if (toNext) {
        CVector* pp = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
        CVector* pt = (CVector*)((((int*)this->field_30)) + 1) + (*(int*)&this->pad_34[4]);
        CVector d;
        d.x = pt->x - pp->x;
        d.y = pt->y - pp->y;
        d.z = pt->z - pp->z;
        d2 = d.y * d.y + d.x * d.x + d.z * d.z;
        r = (*(float*)&this->pad_4a[6]);
    } else {
        CVector* pp = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
        CVector tmp;
        CVector* pr = Func_693180(&tmp, p);
        CVector d;
        d.x = pp->x - pr->x;
        d.y = pp->y - pr->y;
        d.z = pp->z - pr->z;
        d2 = d.y * d.y + d.x * d.x + d.z * d.z;
        r = (*(float*)&this->pad_4a[10]);
    }
    float r2 = r * r;
    if (!(r2 > d2))
        return -1.0f;
    float t = d2 / r2;
    if (t < 0.0f)
        t = 0.0f;
    else if (1.0f < t)
        t = 1.0f;
    t = (float)(t * 3.1415927410125732);
    float c = cosf(t);
    c = (float)(c * 0.5 + 0.5);
    float slow = (toNext ? (*(float*)&this->pad_4a[14]) : (*(float*)&this->pad_4a[18])) * c;
    float m = Func_687620((*(int*)&this->pad_c[12]));
    float walk = (float)(Func_687620(4) + 0.75);
    float v = m - slow;
    return v < walk ? walk : v;
}

// 0x698ed0
bool CTaskComplexFollowNodeRoute::Func_698ed0(void* p, CVector* a, CVector* b, float maxDist) {
    CVector d;
    d.x = a->x - b->x;
    d.y = a->y - b->y;
    d.z = a->z - b->z;
    float dist = sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
    if (maxDist < dist)
        return false;
    if (((CPed*)p)->field_478 & 0x8000)
        return true;
    return Func_60edf0(a, b, (*(float*)&this->pad_c[24]), 4) == 4;
}

// the node route from the ped to the target (+0xc): the target put on the ground, the path
// finder's route unless the target is in reach, cut where the route leads away, shortened to the
// first node from which the target is reachable (inside: between interiors); +0x38 / +0x34 the
// current node
// 0x698f80
void CTaskComplexFollowNodeRoute::Func_698f80(void* p) {
    char* q = (char*)this;
    CPed* ped = (CPed*)p;
    int* route = (this->field_2c);
    CVector* target = (CVector*)(q + 0xc);
    route[0] = 0;
    bool found = false;
    float gz = GroundZ(target->x, target->y, (float)(target->z + 1.0), &found, 0);
    if (found)
        target->z = (float)(gz + 1.0);
    CVector* pp = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    if (!Func_698ed0(ped, pp, target, *(float*)((char*)ped->m_intelligence + 0xcc))) {
        pp = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
        gPaths.Func_4564e0(1, pp, target, (int*)(q + 0x28), (this->field_2c));
        (*(int*)&this->pad_c[28]) = gForbiddenNode;
    }
    route = (this->field_2c);
    pp = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    float dz = fabsf(pp->z - target->z);
    double slack = (*(float*)&this->pad_c[24]) > dz ? 3.0 : 50.0;
    if (route[0] > 0 && !(q[0x4c] & 1) && (unsigned short)route[1] != 0xffff && gPathNodes[route[1] & 0xffff]) {
        CVector np;
        NodeOf_699(route[1])->Func_690970(&np);
        CVector a;
        a.x = target->x - np.x;
        a.y = target->y - np.y;
        a.z = 0.0f;
        pp = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
        CVector b;
        b.x = target->x - pp->x;
        b.y = target->y - pp->y;
        b.z = 0.0f;
        float la = a.Magnitude();
        if (la > b.Magnitude() + slack)
            ((this->field_2c))[0] = 0;
    }
    if (!g_interiorMan.GetPedsInteriorGroup((int)(intptr_t)ped)) {
        CVector np;
        for (int i = 0; i < ((this->field_2c))[0];) {
            int n = ((this->field_2c))[1 + i];
            if ((unsigned short)n != 0xffff && gPathNodes[n & 0xffff]) {
                short* c = (short*)((char*)NodeOf_699(n) + 8);
                np.x = (float)(c[0] * 0.125);
                np.y = (float)(c[1] * 0.125);
                np.z = (float)(c[2] * 0.125);
            }
            np.z = (float)(np.z + 1.0);
            bool ok = Func_698ed0(ped, &np, target, *(float*)((char*)ped->m_intelligence + 0xcc));
            i++;
            if (ok) {
                if (i <= 8)
                    ((this->field_2c))[0] = i;
                break;
            }
        }
    } else {
        int* r = (this->field_2c);
        if (r[0] && (unsigned short)r[1] != 0xffff && gPathNodes[(unsigned short)r[1]]) {
            char* mine = (char*)g_interiorMan.GetPedsInterior(ped); // the interior record (+0x3f0 its node)
            CVector np;
            NodeOf_699(r[1])->Func_690970(&np);
            np.z = (float)(np.z + 1.0);
            char* there = (char*)g_interiorMan.GetVectorsInterior(&np);
            if (mine) {
                if (mine != there && !gPaths.Func_450b10(r[1], *(int*)(mine + 0x3f0))) {
                    ((this->field_2c))[0] = 0;
                    pp = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
                    gPaths.Func_4564e0(1, pp, target, (int*)(mine + 0x3f0), (this->field_2c));
                }
            } else if (there && !gPaths.Func_450b10(r[1], *(int*)(there + 0x3f0))) {
                ((this->field_2c))[0] = 0;
                pp = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
                gPaths.Func_4564e0(1, target, pp, (int*)(there + 0x3f0), (this->field_2c));
                ((CNodeRoute*)(this->field_2c))->Reverse_690fa0();
            }
        }
    }
    int* r = (this->field_2c);
    (*(int*)&this->pad_34[4]) = 0;
    int cnt = r[0];
    if ((*(unsigned short*)&this->pad_34[0]) != 0xffff) {
        for (int i = 0; i < cnt; i++) {
            short* nd = (short*)&r[1 + i];
            if ((*(short*)&this->pad_34[0]) == nd[0] && (*(short*)&this->pad_34[2]) == nd[1]) {
                (*(int*)&this->pad_34[4]) = i;
                break;
            }
        }
    }
    if (r[0] > 0)
        (*(int*)&this->pad_34[0]) = r[1 + (*(int*)&this->pad_34[4])];
}

// 0x699480
CTaskComplexWander::CTaskComplexWander(int moveState, char dir, char b, float r) {
    char* p = (char*)this;
    this->field_14 = r;
    this->field_c = moveState;
    p[0x10] = dir;
    (*(unsigned short*)&this->lastNode) = 0xffff;
    (*(unsigned short*)&this->node) = 0xffff;
    this->field_20 = 0;
    p[0x24] = (p[0x24] & 0xf0) | (b & 1);
}

// whether p is within e's bounding radius + 1 (in x / y); 0 without e
// 0x699510
int CTaskComplexWander::Func_699510(CVector* p, CEntity* e) {
    if (!e)
        return false;
    float r = (float)(*(float*)((char*)gModelInfos[e->m_modelIndex]->m_pColModel + 0x24) + 1.0);
    CVector* q = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
    float dx = p->x - q->x;
    float dy = p->y - q->y;
    float d2 = dx * dx + dy * dy + 0.0f * 0.0f;
    float r2 = r * r;
    if (r2 > d2)
        return 1;
    return 0;
}

// 0x6995b0
float CTaskComplexWander::Func_6995b0(CPed* ped) {
    CVector tmp;
    CVector p = *gPaths.Func_454540(&tmp, node, ped->m_randomSeed);
    CVector* q = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    float dx = p.x - q->x;
    float dy = p.y - q->y;
    float a = Func_54cae0_697(dx, dy, 0.0f, 0.0f);
    return LimitAngle(a);
}

// 0x699640
CTaskComplexWanderGang::CTaskComplexWanderGang(int moveState, unsigned char dir, int time, bool b, float r)
    : CTaskComplexWander(moveState, dir, b, r) {
    field_28 = 0;
    field_2c = 0;
    field_30 = 0;
    field_31 = 0;
    field_34 = time;
    field_2c = time;
    field_28 = gTimeMs;
    field_30 = 1;
}

// 0x6996b0
int CTaskComplexWanderGang::GetWanderType() { return 4; }

// 0x6996c0
void CTaskComplexWanderGang::ScanForStuff(void* ped) {}

// 0x6996e0 target: ??_GCTaskComplexWanderGang@@UAEPAXI@Z

// a ped of another group with followers, near the next node and on the ped's side of it: a
// CEventAcquaintancePedDislike (response 940) for the ped; never for group members
// a chat: a ped of the scanner doing the same wander task, both free (no tasks 0x4b4 / 0x4bf, no
// event 0x13), within 10, face to face and in sight: CEventChatPartner for both
// 0x699710 target: ??_GCTaskComplexAvoidOtherPedWhileWandering@@UAEPAXI@Z

// 0x699d60
bool CTaskComplexWanderStandard::Func_699d60(CPed* ped) {
    if (!gSurfaceInfos_c0c750.Func_576f90((*(unsigned char*)&ped->m_nContactSurface)) || field_c > 4)
        return false;
    CPed* pl = (CPed*)gPlayerInfos[gPlayerIndex].m_ped;
    CEntity* veh = (CEntity*)pl->field_58c;
    if ((pl->field_46c & 0x100) && veh) {
        float* mv = (float*)((char*)veh + 0x44);
        float s2 = mv[1] * mv[1] + mv[0] * mv[0] + mv[2] * mv[2];
        if (s2 > 0.040000003f)
            return false;
    }
    if (IsStreamingBusy() & 0xff)
        return false;
    if (IsPlayerInSpecialArea())
        return false;
    CVector* p = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    char* in = (char*)ped->m_intelligence;
    for (int i = 0; i < 16;) {
        CPed* o = *(CPed**)(in + 0x130 + i * 4);
        i++;
        if (!o || !gSurfaceInfos_c0c750.Func_576f90((*(unsigned char*)&o->m_nContactSurface)))
            continue;
        CTaskManager* otm = (CTaskManager*)((char*)o->m_intelligence + 4);
        if (!otm->Func_6ad8d0())
            continue;
        if (((CTask*)otm->Func_6ad8d0())->GetTaskType() != GetTaskType())
            continue;
        CPedIntelligence* pi = (CPedIntelligence*)ped->m_intelligence;
        CPedIntelligence* oi = (CPedIntelligence*)o->m_intelligence;
        if (pi->Func_61d280(0x4b4) || oi->Func_61d280(0x4b4))
            continue;
        if (((CEventGroup*)((char*)pi + 0x68))->GetEventOfType(0x13) || ((CEventGroup*)((char*)oi + 0x68))->GetEventOfType(0x13))
            continue;
        if (pi->Func_61d280(0x4bf) || oi->Func_61d280(0x4bf))
            continue;
        if (!Func_6946c0(ped, o))
            continue;
        CVector* q = o->m_matrix ? &o->m_matrix->pos : (CVector*)&o->m_placement;
        CVector d;
        d.x = q->x - p->x;
        d.y = q->y - p->y;
        d.z = q->z - p->z;
        if (!(d.MagnitudeSqr() < 100.0))
            continue;
        if (!(DotProduct(ped->m_matrix->up, d) > 0.0f))
            continue;
        if (!(DotProduct(o->m_matrix->up, d) < 0.0f))
            continue;
        if (!IsLineOfSightClear(p, q, 1, 0, 0, 1, 0, 0, 0))
            continue;
        CEventChatPartner e1(1, o);
        ((CEventGroup*)((char*)ped->m_intelligence + 0x68))->Add(&e1, 0);
        CEventChatPartner e2(0, ped);
        ((CEventGroup*)((char*)o->m_intelligence + 0x68))->Add(&e2, 0);
        Func_694740(ped);
        Func_694740(o);
        return true;
    }
    return false;
}

// 0x69a0a0
bool CTaskComplexWanderStandard::Func_69a0a0(CPed* ped) {
    if (FindPedGroupOf(ped))
        return false;
    CVector tmp;
    gPaths.Func_454540(&tmp, node, ped->m_randomSeed);
    CVector* np = &tmp;
    float nx = np->x;
    float ny = np->y;
    float nz = (float)(np->z + 1.0);
    CVector* p = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    char* in = (char*)ped->m_intelligence;
    for (int i = 0; i < 16;) {
        CPed* o = *(CPed**)(in + 0x130 + i * 4);
        i++;
        if (!o)
            continue;
        CVector a;
        a.x = p->x - nx;
        a.y = p->y - ny;
        a.z = p->z - nz;
        CVector* q = o->m_matrix ? &o->m_matrix->pos : (CVector*)&o->m_placement;
        CVector b;
        b.x = q->x - nx;
        b.y = q->y - ny;
        b.z = q->z - nz;
        if (!(0.0f < b.z * a.z + b.x * a.x + b.y * a.y))
            continue;
        float d2 = b.z * b.z + b.x * b.x + b.y * b.y;
        if (!(d2 < 25.0))
            continue;
        CPedGroup* g = FindPedGroupOf(o);
        if (!g || g->membership.CountFollowers() <= 0)
            continue;
        CEventAcquaintancePedDislike ev(o);
        ev.field_e = 0x3ac;
        ((CEventGroup*)((char*)ped->m_intelligence + 0x68))->Add(&ev, 0);
        Func_694740(ped);
        return true;
    }
    return false;
}

// every 50 ms, once +0x34 (set the first time, random) has passed: 0x694d80
// every 50 ms (unless the subtask is 0x44f): the wanted-level checks, then a gang ped to chase
// 0x69a2a0
void CTaskComplexWanderCop::ScanForStuff(void* p) {
    CPed* ped = (CPed*)p;
    if (!field_2c.set) {
        field_2c.start = gTimeMs;
        field_2c.length = 50;
        field_2c.set = true;
    }
    if (m_pSubTask->GetTaskType() == 0x44f || !field_2c.set)
        return;
    if (field_2c.reset) {
        field_2c.start = gTimeMs;
        field_2c.reset = false;
    }
    if (!(field_2c.start + field_2c.length <= gTimeMs))
        return;
    field_2c.length = 50;
    field_2c.start = gTimeMs;
    field_2c.set = true;
    if (gTimeMs >= (unsigned)field_3c) {
        Func_6949f0(ped);
        Func_694af0(ped);
    }
    if (gTimeMs >= field_38)
        Func_694b60(ped);
}

// 0x69a340
void CTaskComplexWanderCriminal::ScanForStuff(void* p) {
    CPed* ped = (CPed*)p;
    if (!field_28.set) {
        field_28.start = gTimeMs;
        field_28.length = 50;
        field_28.set = true;
        unsigned now = gTimeMs;
        float r = (float)((rand() & 0xffff) * 3.0517578125e-05);
        field_34 = (unsigned)(__int64)(r * 30000.0) + now;
        if (!field_28.set)
            return;
    }
    if (field_28.reset) {
        field_28.start = gTimeMs;
        field_28.reset = false;
    }
    if (!(field_28.start + field_28.length <= gTimeMs))
        return;
    field_28.start = gTimeMs;
    field_28.length = 50;
    field_28.set = true;
    if (gTimeMs < field_34)
        return;
    Func_694d80(ped);
}

// 0x69a410 target: ??_GCTaskComplexGoToAttractor@@UAEPAXI@Z

bool Func_624a40(CVector* pos); // 0x624a40
// 0x69a440
void* CTaskComplexGoToAttractor::CreateFirstSubTask(void* p) {
    CPed* ped = (CPed*)p;
    int moveState = field_28;
    int t = ((CPedAttractor*)field_c)->GetType();
    if (t == 4)
        moveState = t + 2;
    if (ped->field_474 & 0x200000) {
        Func_624a40(&field_10);
        float x = field_10.x;
        float y = field_10.y;
        float z = field_10.z;
        if (ped->m_matrix) {
            ped->m_matrix->pos.x = x;
            ped->m_matrix->pos.y = y;
            ped->m_matrix->pos.z = z;
        } else {
            ((CVector*)&ped->m_placement)->x = x;
            ((CVector*)&ped->m_placement)->y = y;
            ((CVector*)&ped->m_placement)->z = z;
        }
        ped->field_55c = field_1c;
        ped->field_558 = field_1c;
        void* m = CTask::operator new(0x20);
        return m ? (void*)::new (m) CTaskSimpleStandStill(0, 0, 0, 8.0f) : 0;
    }
    void* m = CTask::operator new(0x40);
    CTaskComplexSequence* seq = m ? ::new (m) CTaskComplexSequence() : 0;
    m = CTask::operator new(0x28);
    seq->AddTask(m ? (CTask*)::new (m) CTaskComplexGoToPointAndStandStill(moveState, &field_10, 0.5f, 2.0f, 0, 0) : 0);
    m = CTask::operator new(0x80);
    seq->AddTask(m ? (CTask*)::new (m) CTaskSimpleSlideToCoord(&field_10, field_1c, 0.5f) : 0);
    return seq;
}

// Sub-task factory: the owner's fields (+0xc pos, +0x18 int/entity, +0x1c float, +0x20, +0x24) feed the
// sub-task picked by type. Placeholder ctor shapes for the callees.
extern float g_8a1f38_69a; // 0x8a1f38
extern float g_8a1d44_69a; // 0x8a1d44
struct CSubTaskOwner_69a {
    char pad_0[0xc];
    CVector field_c;                           // +0xc
    void* field_18;                            // +0x18
    void* field_1c;                            // +0x1c
    void* field_20;                            // +0x20
    void* field_24;                            // +0x24
    CTask* CreateSubTask(int type, CPed* ped); // 0x69a6a0
};
// 0x69a6a0
CTask* CSubTaskOwner_69a::CreateSubTask(int type, CPed* ped) {
    if (type < 0x341) {
        if (type == 0x340) {
            void* m = CTask::operator new(0x34);
            if (!m) return 0;
            char* node = (*(char**)&ped->m_matrix);
            CVector* pos = node ? (CVector*)(node + 0x30) : (CVector*)((char*)ped + 4);
            return (CTask*)::new (m) CTaskSimpleCreateCarAndGetIn(pos, (int)(intptr_t)field_24);
        }
        if (type == 0x2bd) {
            void* m = CTask::operator new(0x50);
            return m ? (CTask*)::new (m) CTaskComplexEnterCarAsDriver((CVehicle*)field_20) : 0;
        }
        if (type == 0x2c0) {
            void* m = CTask::operator new(0x34);
            return m ? (CTask*)::new (m) CTaskComplexLeaveCar(ped->field_58c, 0, 0, 1, 0) : 0;
        }
        if (type == 0x2c6) {
            void* m = CTask::operator new(0x3c);
            return m ? (CTask*)::new (m) CTaskComplexDriveToPoint((CVehicle*)field_20, &field_c, g_8a1dc8, 0, -1, g_8a1dc8, 0) : 0;
        }
        return 0;
    }
    if (type == 0x387) {
        void* m = CTask::operator new(0x28);
        return m ? (CTask*)::new (m) CTaskComplexGoToPointAndStandStill(*(int*)&field_18, (CVector*)&field_c, *(float*)&field_1c, g_8a1f38_69a, 0, 0) : 0;
    }
    if (type == 0x38a) {
        void* m = CTask::operator new(0x60);
        return m ? (CTask*)::new (m) CTaskComplexFollowNodeRoute(*(int*)&field_18, &field_c, *(float*)&field_1c, g_8a1d44_69a, g_8a1f38_69a, 0, -1, 1) : 0;
    }
    return 0;
}

// 0x69a900 target: ??_GCTaskComplexTurnToFaceEntityOrCoord@@UAEPAXI@Z

// 0x69a970
void* CTaskComplexTurnToFaceEntityOrCoord::CreateFirstSubTask(void* ped) {
    if (field_10 && !field_c)
        return 0;
    float h = Func_695250(ped);
    return new CTaskSimpleAchieveHeading(h, field_20, field_24);
}

// 0x69aa30
void* CTaskComplexTurnToFaceEntityOrCoord::ControlSubTask(void* ped) {
    if (!field_10)
        return m_pSubTask;
    float h = field_c ? Func_695250(ped) : ((CPed*)ped)->field_558;
    CTaskSimpleAchieveHeading* a = (CTaskSimpleAchieveHeading*)m_pSubTask;
    if (a->field_8 != h || a->field_c != field_20 || a->field_10 != field_24) {
        a->field_8 = h;
        a->field_c = field_20;
        a->field_10 = field_24;
    }
    return m_pSubTask;
}

// 0x69ab60
int CTaskComplexFollowPatrolRoute::GetTaskType() { return 931; }

// 0x69bb60
CTask* CTaskComplexFollowNodeRoute::Clone() {
    char* s = (char*)this;
    CTaskComplexFollowNodeRoute* t = new CTaskComplexFollowNodeRoute(
        (*(int*)&this->pad_c[12]), (CVector*)(s + 0xc), (*(float*)&this->pad_c[16]), (*(float*)&this->pad_c[20]), (*(float*)&this->pad_c[24]),
        this->pad_4a[2] & 1, (*(int*)&this->pad_34[8]), ((*(unsigned int*)&this->pad_4a[2]) >> 3) & 1);
    (*(int*)&t->pad_c[28]) = (*(int*)&this->pad_c[28]); // sic: written even when new failed (null)
    return t;
}

// (+0x24 bit 0 is the wander's own flag, passed back as b; the radius is always 0.5)
// 0x69bbf0
CTask* CTaskComplexWanderGang::Clone() {
    return new CTaskComplexWanderGang(field_c, (unsigned char)field_10, field_34,
                                      field_24 & 1, 0.5f);
}

// 0x69bc70
CFollowRouteTaskData* CFollowRouteTaskData::Func_69bc70(int a0) {
    Func_697070(a0);
    return this;
}

// the node's point (raised 1) is within 3 of the ped and taken by the closest ped or vehicle
// 0x69bee0 target: ??_GCTaskComplexFollowNodeRoute@@UAEPAXI@Z

// the timer starts, a ped in a vehicle gets out first, else the route is computed and the first
// point's subtask made (0x516: none, 0x384 / 0x387 for the last point, 0x39e with flag 2)
// 0x69bf60
void CTaskComplexFollowNodeRoute::Func_69bf60(void* ped, CVector* target, float r1, float r2, float r3, bool force) {
    char* q = (char*)this;
    CVector* pos = (CVector*)(q + 0xc);
    if (!force && target->x == pos->x && target->y == pos->y && target->z == pos->z && r1 == (*(float*)&this->pad_c[16]) && r2 == (*(float*)&this->pad_c[20]) && r3 == (*(float*)&this->pad_c[24]))
        return;
    *pos = *target;
    (*(float*)&this->pad_c[16]) = r1;
    (*(float*)&this->pad_c[20]) = r2;
    (*(float*)&this->pad_c[24]) = r3;
    unsigned fl = (*(unsigned int*)&this->pad_4a[2]);
    if (fl & 8) {
        (*(float*)&this->pad_4a[6]) = 0.0f;
        (*(float*)&this->pad_4a[10]) = 0.0f;
        (*(float*)&this->pad_4a[14]) = 0.0f;
        (*(float*)&this->pad_4a[18]) = 0.0f;
        (*(unsigned int*)&this->pad_4a[2]) = (fl & ~0x20u) | 0x40;
    }
    Func_698f80(ped);
    Func_693240();
    (*(unsigned int*)&this->pad_4a[2]) |= 4;
}

// 0x69c030
void* CTaskComplexFollowNodeRoute::CreateFirstSubTask(void* p) {
    char* q = (char*)this;
    CPed* ped = (CPed*)p;
    int time = (*(int*)&this->pad_34[8]);
    if (time >= 0) {
        this->timerStart = gTimeMs;
        (*(int*)&this->timerLength) = time;
        q[0x48] = 1;
    }
    unsigned fl = (*(unsigned int*)&this->pad_4a[2]);
    if ((fl >> 3) & 1) {
        (*(float*)&this->pad_4a[6]) = 0.0f;
        (*(float*)&this->pad_4a[10]) = 0.0f;
        (*(float*)&this->pad_4a[14]) = 0.0f;
        (*(float*)&this->pad_4a[18]) = 0.0f;
    }
    if (ped->field_46c & 0x100) {
        void* m = CTask::operator new(0x34);
        return m ? (CTask*)::new (m) CTaskComplexLeaveCar(ped->field_58c, 0, 0, 1, 0) : 0;
    }
    if ((fl >> 3) & 1) {
        (*(float*)&this->pad_4a[6]) = 0.0f;
        (*(float*)&this->pad_4a[10]) = 0.0f;
        (*(float*)&this->pad_4a[14]) = 0.0f;
        (*(float*)&this->pad_4a[18]) = 0.0f;
        (*(unsigned int*)&this->pad_4a[2]) = (fl & ~0x20u) | 0x40;
    }
    Func_698f80(ped);
    Func_693240();
    (*(unsigned int*)&this->pad_4a[2]) &= ~4u;
    fl = (*(unsigned int*)&this->pad_4a[2]);
    int count = *(((int*)this->field_30));
    int idx = (*(int*)&this->pad_34[4]);
    int type;
    if ((fl >> 1) & 1) {
        if (idx == count)
            type = 0x516;
        else
            type = idx + 1 == count ? 0x387 : 0x384;
    } else {
        type = 0x384;
    }
    if (fl & 8)
        type = Func_698b60(ped, type);
    return CreateSubTask(type, ped);
}

// a recompute when flagged; after the timer a stand still facing the target; else the run /
// slow-down speed of the go-to near turn points
// 0x69c190
void* CTaskComplexFollowNodeRoute::CreateNextSubTask(void* p) {
    CPed* ped = (CPed*)p;
    char* q = (char*)this;
    if (q[0x48]) {
        if (q[0x49]) {
            this->timerStart = gTimeMs;
            q[0x49] = 0;
        }
        if (this->timerLength + this->timerStart <= gTimeMs && m_pSubTask->GetTaskType() == 0xcb) {
            float* pos = (float*)(q + 0xc);
            ped->Teleport(pos[0], pos[1], pos[2], 0); // slot 14: put at the target
            return 0;
        }
    }
    if (m_pSubTask->GetTaskType() == 0x2c0) {
        if (ped->field_46c & 0x100)
            return 0;
        return CreateFirstSubTask(ped);
    }
    unsigned fl = (*(unsigned int*)&this->pad_4a[2]);
    int type;
    if ((fl >> 1) & 1) {
        switch (m_pSubTask->GetTaskType()) {
            case 0x387:
                ++(*(int*)&this->pad_34[4]);
                break;
            case 0x384:
            case 0x39e: {
                int i = ++(*(int*)&this->pad_34[4]);
                int* nodes = (this->field_2c);
                if (i < *nodes)
                    (*(int*)&this->pad_34[0]) = nodes[i + 1];
                break;
            }
            default:
                return 0;
        }
        type = Func_692ee0((*(int*)&this->pad_34[4]), ((*(unsigned int*)&this->pad_4a[2]) >> 1) & 1, (((int*)this->field_30)));
        fl = (*(unsigned int*)&this->pad_4a[2]);
    } else {
        int i = (*(int*)&this->pad_34[4]) + 1;
        int* route = (((int*)this->field_30));
        if (i == *route) {
            Func_69bf60(ped, (CVector*)(q + 0xc), (*(float*)&this->pad_c[16]), (*(float*)&this->pad_c[20]), (*(float*)&this->pad_c[24]), true);
            return CreateFirstSubTask(ped);
        }
        (*(int*)&this->pad_34[4]) = i;
        (*(int*)&this->pad_34[0]) = ((this->field_2c))[i + 1];
        type = Func_692ee0(i, (fl >> 1) & 1, route);
    }
    if (fl & 8)
        type = Func_698b60(ped, type);
    return CreateSubTask(type, ped);
}

// 0x69c340
void* CTaskComplexFollowNodeRoute::ControlSubTask(void* p) {
    char* q = (char*)this;
    CPed* ped = (CPed*)p;
    if (((*(unsigned int*)&this->pad_4a[2]) & 4) && m_pSubTask->GetTaskType() != 0x2c0)
        return CreateFirstSubTask(p);
    if (q[0x48]) {
        if (q[0x49]) {
            this->timerStart = gTimeMs;
            q[0x49] = 0;
        }
        if (this->timerStart + this->timerLength <= gTimeMs && m_pSubTask->GetTaskType() != 0xcb) {
            if (!m_pSubTask->MakeAbortable(p, 1, 0))
                return m_pSubTask;
            void* m = CTask::operator new(0x20);
            CTask* t = m ? (CTask*)::new (m) CTaskSimpleStandStill(0, 0, 0, 8.0f) : 0;
            CVector* tg = (CVector*)(q + 0xc);
            ((CEntity*)p)->Teleport(tg->x, tg->y, tg->z, 0); // a CVector and 0
            return t;
        }
    }
    unsigned fl = (*(unsigned int*)&this->pad_4a[2]);
    if (!(fl & 8))
        return m_pSubTask;
    if ((fl & 0x20) && m_pSubTask->GetTaskType() == 0x39e) {
        float f = Func_698d20(p, 1);
        if (0.0f > f)
            f = Func_687620((*(int*)&this->pad_c[12]));
        ((CTaskSimpleGoToPointFine*)m_pSubTask)->Func_687b10(f);
    } else if ((fl & 0x40) && m_pSubTask->GetTaskType() == 0x39e) {
        float f = Func_698d20(p, 0);
        if (f < 0.0f) {
            (*(unsigned int*)&this->pad_4a[2]) &= ~0x40u;
            ((CTaskSimpleGoToPointFine*)m_pSubTask)->Func_687b10(Func_687620((*(int*)&this->pad_c[12])));
            CVector* pt = (CVector*)((((int*)this->field_30)) + 1) + (*(int*)&this->pad_34[4]);
            return new CTaskSimpleGoToPoint((*(int*)&this->pad_c[12]), pt, 0.5f, 0, 0);
        }
        ((CTaskSimpleGoToPointFine*)m_pSubTask)->Func_687b10(f);
    }
    fl = (*(unsigned int*)&this->pad_4a[2]);
    if ((fl & 0x10) && !(fl & 0x20) && m_pSubTask->GetTaskType() != 0x387) {
        float f = Func_698d20(p, 1);
        if (!(0.0f <= f))
            return m_pSubTask;
        (*(unsigned int*)&this->pad_4a[2]) = ((*(unsigned int*)&this->pad_4a[2]) & ~0x50u) | 0x20;
        if (m_pSubTask->GetTaskType() == 0x39e) {
            ((CTaskSimpleGoToPointFine*)m_pSubTask)->Func_687b10(f);
            return m_pSubTask;
        }
        CTask* t = CreateSubTask(0x39e, p);
        ((CTaskSimpleGoToPointFine*)t)->Func_687b10(f);
        return t;
    }
    return m_pSubTask;
}

// 0x69c650
CTask* CTaskComplexWander::Func_69c650(CPed* ped, int type) {
    switch (type) {
        case 0x1a5:
            return new CTaskSimpleScratchHead();
        case 0xe3:
            return new CTaskComplexCrossRoadLookAndAchieveHeading(2000, Func_6995b0(ped));
        case 0xe1:
            return new CTaskComplexObserveTrafficLightsAndAchieveHeading(2000, Func_6995b0(ped));
        case 0x2c0:
            return (CTask*)::new (CTask::operator new(0x34)) CTaskComplexLeaveCar(ped->field_58c, 0, 0, 1, 0);
        case 0x384: {
            CVector tmp;
            CVector p = *gPaths.Func_454540(&tmp, node, ped->m_randomSeed);
            p.z = (float)(p.z + 1.0);
            return new CTaskSimpleGoToPoint(field_c, &p, field_14, 0, 0);
        }
        case 0x2cf: {
            // shortcut: CTaskSimpleCarDriveTimed has no ctor in the headers yet; built from the CarDrive one
            char* t = (char*)CTask::operator new(0x70);
            if (!t)
                return 0;
            ::new (t) CTaskSimpleCarDrive((CVehicle*)ped->field_58c, 0, 0);
            *(char**)t = gCarDriveTimedVtbl_8a37b8;
            *(int*)(t + 0x60) = 2000;
            *(int*)(t + 0x64) = 0;
            *(int*)(t + 0x68) = 0;
            *(short*)(t + 0x6c) = 0;
            return (CTask*)t;
        }
        case 0x516:
            return 0;
    }
    return 0;
}

// 0x69c8e0
bool CTaskComplexWander::Func_69c8e0(CPed* ped, int* n) {
    CVector tmp;
    gPaths.Func_454540(&tmp, *n, ped->m_randomSeed);
    CVector pt = tmp;
    pt.z = (float)(pt.z + 1.0);
    CVector* q = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    float dx = pt.x - q->x;
    float dy = pt.y - q->y;
    float d2 = dx * dx + dy * dy + 0.0f * 0.0f;
    if (d2 > 9.0f)
        return false;
    CPedIntelligence* in = (CPedIntelligence*)ped->m_intelligence;
    if (Func_699510(&pt, in->m_pedScanner.GetClosestPedInRange()))
        return true;
    if (Func_699510(&pt, in->m_vehicleScanner.GetClosestVehicleInRange()))
        return true;
    return false;
}

// every 50 ms (after +0x34): 0x69a0a0, else 0x699d60, else 0x6947c0
// moves the candidates that touch the sphere into the group; true when any moved
// 0x69c9c0
bool CTaskComplexAvoidOtherPedWhileWandering::Func_69c9c0(CPed* ped, void* sphere, CPed** cands, CPed** group) {
    bool moved = false;
    for (int i = 0; i < 16; i++) {
        CPed* e = cands[i];
        if (e) {
            CColSphere s;
            s.Set_41aa80(1.05f, *(e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement), 0, 0, 0xff);
            if (((CColSphere*)sphere)->IntersectSphere(&s)) {
                for (int j = 0; j < 16; j++) {
                    if (!group[j]) {
                        cands[i] = 0;
                        moved = true;
                        group[j] = e;
                        break;
                    }
                }
            }
        }
    }
    return moved;
}

// 0x69ca60
void CTaskComplexAvoidOtherPedWhileWandering::Func_69ca60(CPed* ped, void* sphere) {
    char* intel = (char*)ped->m_intelligence;
    CEntity* other = (CEntity*)field_c;
    CVector* p = other->m_matrix ? &other->m_matrix->pos : (CVector*)&other->m_placement;
    ((CColSphere*)sphere)->Set_41aa80(1.05f, *p, 0, 0, 0xff);
    CPed* group[16] = {0};
    CPed* cands[16];
    for (int i = 0; i < 16; i++) {
        CPed* e = ((CPed**)(intel + 0x130))[i];
        if (e != (CPed*)field_c && !PedsInSameGroup(ped, e))
            cands[i] = ((CPed**)(intel + 0x130))[i];
        else
            cands[i] = 0;
    }
    group[0] = (CPed*)field_c;
    while (Func_69c9c0(ped, sphere, cands, group))
        Func_693bd0(sphere, group);
}

// 0x69cb80
bool CTaskComplexAvoidOtherPedWhileWandering::Func_69cb80(CPed* ped) {
    CColSphere s;
    Func_69ca60(ped, &s);
    CVector from = field_10;
    CVector to = field_1c;
    from.z = (ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement)->z;
    to.z = (ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement)->z;
    s.m_center.z = (ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement)->z;
    return Func_60d670_69c((CEntity*)ped, &s, &from, &to, &field_34, &field_28);
}

// 0x69cc20
void* CTaskComplexAvoidOtherPedWhileWandering::ControlSubTask(void* p) {
    CPed* ped = (CPed*)p;
    if (!field_c) {
        Func_693ad0(ped);
        ped->field_478 &= ~0x40;
        return 0;
    }
    if ((field_5c & 2) && m_pSubTask->MakeAbortable(ped, 1, 0)) {
        ped->field_478 &= ~0x40;
        return 0;
    }
    CTimer* look = (CTimer*)&field_40;
    if (!look->set) {
        look->start = gTimeMs;
        look->length = 200;
        look->set = 1;
    }
    Func_693fe0(ped);
    if (m_pSubTask->GetTaskType() == 203)
        return m_pSubTask;
    if (*(int*)((char*)ped->m_intelligence + 0x274) > 30) {
        Func_693ad0(ped);
        return ::new (CTask::operator new(0x20)) CTaskSimpleStandStill(RandomRange(0, 2000) + 500, 0, 0, 8.0f);
    }
    CEntity* other = (CEntity*)field_c;
    CVector* pp = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    CVector* op = other->m_matrix ? &other->m_matrix->pos : (CVector*)&other->m_placement;
    float dz = pp->z - op->z;
    dz = fabsf(dz);
    if (!(dz > 3.0f)) {
        op = other->m_matrix ? &other->m_matrix->pos : (CVector*)&other->m_placement;
        pp = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
        float dx = pp->x - op->x, dy = pp->y - op->y;
        float d2 = dx * dx + dy * dy + 0.0f * 0.0f;
        CTask* t = ((CTaskManager*)((char*)((CPed*)other)->m_intelligence + 4))->GetSimplestActiveTask();
        bool skip = false;
        if (t && ((CTimer*)&field_4c)->IsOutOfTime() && Func_6399d0(t)) {
            CPed* o = (CPed*)field_c;
            if (!(DotProduct(ped->m_matrix->up, o->m_matrix->up) < 0.9229999780654907)) {
                CVector v1, v2;
                v1.x = ped->m_moveSpeed[0] * 50.0;
                v1.y = ped->m_moveSpeed[1] * 50.0;
                v2.x = o->m_moveSpeed[0] * 50.0;
                v2.y = o->m_moveSpeed[1] * 50.0;
                v1.z = v2.z = 0.0f;
                float m = (float)(v2.MagnitudeSqr() + 0.25);
                if (!(m < v1.MagnitudeSqr()) && 1.0f < d2)
                    skip = true;
            }
        }
        static float s_ca648c = 2.5f * 2.5f + 1.0; // 0xca648c (guard 0xca6490)
        if (!skip && !(s_ca648c < d2)) {
            CTimer* tm = (CTimer*)&field_40;
            if (!tm->IsOutOfTime())
                return m_pSubTask;
            tm->start = gTimeMs;
            tm->length = 200;
            tm->set = 1;
            if (field_5c & 4) {
                CTaskComplexGangFollower* g = (CTaskComplexGangFollower*)((CPedIntelligence*)ped->m_intelligence)->Func_61d280(1207);
                CEntity* leader;
                if (g && (leader = (CEntity*)g->field_10)) {
                    CVector off = g->Func_687420();
                    CVector* lp = leader->m_matrix ? &leader->m_matrix->pos : (CVector*)&leader->m_placement;
                    field_1c.x = off.x + lp->x;
                    field_1c.y = lp->y + off.y;
                    field_1c.z = lp->z + off.z;
                }
            }
            if (Func_69cb80(ped)) {
                ((CGoToPointView*)m_pSubTask)->Func_66a600(&field_28, 0.5f, 0);
                return m_pSubTask;
            }
        }
    }
    Func_693ad0(ped);
    ped->field_478 &= ~0x40;
    return 0;
}

// 0x69d0f0 target: ?ScanForStuff@CTaskComplexWanderStandard@@UAEXPAX@Z
__declspec(noinline) void CTaskComplexWanderStandard::ScanForStuff(void* entity) {
    UpdateWander((CPed*)entity);
}

void CTaskComplexWanderStandard::UpdateWander(CPed* ped) {
    if (!field_28.set) {
        field_28.start = gTimeMs;
        field_28.length = 50;
        field_28.set = true;
    }
    if (gTimeMs < field_34 || !field_28.set)
        return;
    if (field_28.reset) {
        field_28.start = gTimeMs;
        field_28.reset = false;
    }
    if (!(field_28.start + field_28.length <= gTimeMs))
        return;
    field_28.length = 50;
    field_28.start = gTimeMs;
    field_28.set = true;
    if (Func_69a0a0(ped))
        return;
    if (Func_699d60(ped))
        return;
    Func_6947c0(ped);
}

// CTaskComplexWanderProstitute (vtable stored by hand: the class is still abstract in the header)
extern void* gVtbl_CEventAcquaintancePedRespect[];     // 0x8b773c
bool Func_68a4a0(CPed* ped, CPed* other);              // 0x68a4a0
// kept: CEventAcquaintancePed (events/EventClasses.h) is abstract here (no CloneEditable etc.), so it cannot be a local
struct CEventAcqPed_69d {        // CEventAcquaintancePed (Events/unit_4b3370.cpp) built on the stack
    CEventAcqPed_69d(CPed* ped); // 0x4b7090
    ~CEventAcqPed_69d();         // 0x4b7100
    char data[0x18];
};
// 0x69d180
CTaskComplexWanderProstitute::CTaskComplexWanderProstitute(int moveState, unsigned char d, bool b) : CTaskComplexWanderStandard(moveState, d, b) {
    field_38 = 0;
}

// 0x69d1f0
int CTaskComplexWanderProstitute::GetWanderType() { return 7; }

// The original inlines ~CTaskComplexWander here (stores vtable 0x8bb02c, calls ~CTaskComplex 0x639a50): 0x693530 is
// in the same original file (now the same unit here). An inline destructor in the header costs the MATCH of
// 0x465660 and 0x465770. relocs.py not rerun for this function (full run not allowed to this agent).
// 0x69d210 target: ??_GCTaskComplexWanderProstitute@@UAEPAXI@Z

// every 2 s: unless a cop is among the scanned peds, a driver among them (not driving the ped's
// vehicle) whose vehicle is valuable enough (random) and slow (|speed * 50|^2 < 4) and who
// passes 0x68a4a0 gets a CEventAcquaintancePedRespect (0x51d) in the ped's events
// 0x69d240
void CTaskComplexWanderProstitute::ScanForStuff(void* p) {
    CPed* ped = (CPed*)p;
    UpdateWander(ped);
    if (gTimeMs <= field_38)
        return;
    field_38 = gTimeMs + 2000;
    char* in = (char*)ped->m_intelligence;
    int i;
    for (i = 0; i < 16; i++) {
        CPed* p = *(CPed**)(in + 0x130 + i * 4);
        if (p && p->m_pedType == 6)
            return;
    }
    CPed** pp = (CPed**)(in + 0x130);
    for (i = 16; i != 0; i--, pp++) {
        CPed* p = *pp;
        if (!p || !p->m_playerData || !p->field_58c)
            continue;
        if (p->m_playerData->m_pLastProstituteShagged == ped)
            continue;
        float r = (float)((rand() & 0xffff) * 3.0517578125e-05);
        CVehicle* veh = (CVehicle*)((char*)p->field_58c);
        if (!(*(unsigned*)((*(char**)&veh->m_pHandlingData) + 0xd8) > (unsigned)(int)(r * 50000.0)))
            continue;
        CVector* ms = (CVector*)(((char*)veh) + 0x44);
        float x = ms->x * 50.0;
        float y = ms->y * 50.0;
        float z = ms->z * 50.0;
        float m2 = x * x + y * y + z * z;
        if (!(4.0f > m2))
            continue;
        if (!Func_68a4a0(ped, p))
            continue;
        CEventAcqPed_69d ev(p);
        *(void**)&ev = gVtbl_CEventAcquaintancePedRespect;
        *(short*)(ev.data + 0xe) = 0x51d;
        ((CEventGroup*)(in + 0x68))->Add((CEvent*)&ev, 0);
        *(void**)&ev = gVtbl_CEventAcquaintancePedRespect;
    }
}

// 0x69db40
void CFollowRouteTaskData::Func_69db40(int a0) {
    field_64 = gTimeMs;
    field_68 = -1;
    field_6c = 1;
    ((CTaskComplexFollowNodeRoute*)this)->CTaskComplexFollowNodeRoute::CreateFirstSubTask((void*)(intptr_t)a0);
}

// 0x69dd20
void CFollowRouteTaskData::Func_69dd20(CFollowRouteTaskData* p0) {
    field_44 = p0->field_4;
    field_48 = p0->field_8;
    field_4c = p0->field_c;
}

// the wander task for the ped's type: cop (6), medic (18), criminal (20), prostitute (22) or standard
// 0x69ece0
CTask* GetWanderTaskByPedType(CPed* ped) {
    void* m;
    switch (ped->m_pedType) {
        case 6:
            m = CTask::operator new(0x50);
            return m ? (CTask*)::new (m) CTaskComplexWanderCop(4, (unsigned char)RandomRange(0, 8)) : 0;
        case 18:
            m = CTask::operator new(0x28);
            return m ? (CTask*)::new (m) CTaskComplexWanderMedic(4, (unsigned char)RandomRange(0, 8), 1) : 0;
        case 20:
            m = CTask::operator new(0x38);
            return m ? (CTask*)::new (m) CTaskComplexWanderCriminal(4, (unsigned char)RandomRange(0, 8), 1) : 0;
        case 22:
            m = CTask::operator new(0x3c);
            return m ? (CTask*)::new (m) CTaskComplexWanderProstitute(4, (unsigned char)RandomRange(0, 8), 1) : 0;
    }
    m = CTask::operator new(0x38);
    if (!m)
        return 0;
    float r = (float)((rand() & 0xffff) * 3.0517578125e-05);
    return (CTask*)::new (m) CTaskComplexWanderStandard(4, (unsigned char)(int)(r * 8.0), 1);
}

// 0x69f0e0
void* CTaskComplexWander::CreateFirstSubTask(void* p) {
    CPed* ped = (CPed*)p;
    if (ped->field_46c & 0x100)
        return new CTaskComplexLeaveCar(ped->field_58c, 0, 0, 1, 0);
    CTaskComplexWander* b = (CTaskComplexWander*)(this);
    UpdateDir(ped);
    UpdatePathNodes(ped, ((char*)b)[0x10], (int*)((char*)b + 0x18), (int*)((char*)b + 0x1c), (unsigned char*)((char*)b + 0x10));
    CVector tmp;
    CVector pt = *gPaths.Func_454540(&tmp, b->node, ped->m_randomSeed);
    pt.z = pt.z + 1.0;
    return new CTaskSimpleGoToPoint(this->field_c, &pt, this->field_14, 0, 0);
}

// 0x69f210
void* CTaskComplexWander::CreateNextSubTask(void* p) {
    CPed* ped = (CPed*)p;
    CTaskComplexWander* w = this;
    switch (m_pSubTask->GetTaskType()) {
        case 0xe3:
        case 0xe1: {
            CVector tmp;
            CVector pt = *gPaths.Func_454540(&tmp, w->node, ped->m_randomSeed);
            pt.z = pt.z + 1.0;
            return new CTaskSimpleGoToPoint(w->field_c, &pt, w->field_14, 0, 0);
        }
        case 0x1a5:
            w->dir++;
            UpdatePathNodes(ped, w->dir, &w->lastNode, &w->node, &w->dir);
            if ((unsigned short)w->node != 0xffff && (unsigned short)w->lastNode != 0xffff && ((short)w->node != (short)w->lastNode || (short)(w->node >> 16) != (short)(w->lastNode >> 16))) {
                CVector tmp;
                CVector pt = *gPaths.Func_454540(&tmp, w->node, ped->m_randomSeed);
                pt.z = pt.z + 1.0;
                return new CTaskSimpleGoToPoint(w->field_c, &pt, w->field_14, 0, 0);
            }
            return new CTaskSimpleScratchHead();
        case 0xf4:
        case 0x384: {
            if (w->flags & 8) {
                w->flags &= ~8;
                return new CTaskSimpleScratchHead();
            }
            UpdateDir(ped);
            int prev = w->lastNode;
            UpdatePathNodes(ped, w->dir, &w->lastNode, &w->node, &w->dir);
            if ((short)w->node == (short)prev && (short)(w->node >> 16) == (short)(prev >> 16)) {
                CTaskComplexSequence* seq = new CTaskComplexSequence();
                seq->AddTask((CTask*)::new (CTask::operator new(0x20)) CTaskSimpleStandStill(500, 0, 0, 8.0f));
                seq->AddTask(new CTaskSimpleRunAnim(ped->m_animGroup, 4, 4.0f, 0));
                seq->AddTask(new CTaskSimpleScratchHead());
                CVector pt;
                Func_693780(ped, &pt, &w->node);
                seq->AddTask(new CTaskSimpleGoToPoint(w->field_c, &pt, w->field_14, 0, 0));
                return seq;
            }
            if (!Func_693740())
                return new CTaskSimpleScratchHead();
            if (w->flags & 1) {
                if (gPaths.LinkFlag2_450d70(w->lastNode, w->node))
                    return new CTaskComplexObserveTrafficLightsAndAchieveHeading(2000, w->Func_6995b0(ped));
                if ((w->flags & 1) && gPaths.LinkFlag1_4510d0(w->lastNode, w->node))
                    return new CTaskComplexCrossRoadLookAndAchieveHeading(2000, w->Func_6995b0(ped));
            }
            return w->Func_69c650(ped, 900);
        }
        case 0x2c0:
            if (ped->field_46c & 0x100)
                return w->Func_69c650(ped, 0x2cf);
            return CreateFirstSubTask(ped);
        case 0x2cf:
            return CreateFirstSubTask(ped);
    }
    return 0;
}

// a go-to-point subtask whose node is blocked: aborted, the next node chosen; flag 8 when that
// one is blocked too or leads back
// 0x69f7d0
void CTaskComplexWander::Func_69f7d0(CPed* ped) {
    if (m_pSubTask->GetTaskType() != 900)
        return;
    if ((unsigned short)node == 0xffff)
        return;
    if (!Func_69c8e0(ped, &node))
        return;
    m_pSubTask->MakeAbortable(ped, 0, 0);
    unsigned char d = dir;
    int prev = lastNode;
    int cur = node;
    UpdatePathNodes(ped, d, &prev, &cur, &d);
    if (Func_69c8e0(ped, &cur) || ((short)cur == (short)lastNode && (short)(cur >> 16) == (short)(lastNode >> 16)))
        flags |= 8;
}

// 0x69f880
void* CTaskComplexAvoidOtherPedWhileWandering::CreateFirstSubTask(void* p) {
    CPed* ped = (CPed*)p;
    if (!field_c) {
        ped->field_478 &= ~0x40;
        return 0;
    }
    field_10 = *(ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement);
    if (!Func_69cb80(ped)) {
        Func_693ad0(ped);
        ped->field_478 &= ~0x40;
        return 0;
    }
    ped->field_478 |= 0x40;
    CTask* t = new CTaskSimpleGoToPoint(field_58, &field_28, 0.5f, 0, 0);
    CTimer* tm = (CTimer*)&field_4c;
    tm->start = gTimeMs;
    tm->length = 2000;
    tm->set = 1;
    return t;
}

// a cop: a standing still one (+0x79c) waits, a pursuit when the player is wanted (0x694990), else
// a clone of the +0x28 task; otherwise the wander's first subtask
// 0x69f9a0
void* CTaskComplexWanderCop::CreateFirstSubTask(void* p) {
    CPed* ped = (CPed*)p;
    if (ped->m_pedType == 6) {
        void* m;
        if (*((char*)ped + 0x79c)) {
            m = CTask::operator new(0x20);
            return m ? (void*)::new (m) CTaskSimpleStandStill(100000, 1, 0, 8.0f) : 0;
        }
        if (Func_694990(ped))
            return new CTaskComplexPolicePursuit();
        if (field_28)
            return field_28->Clone();
    }
    return CTaskComplexWander::CreateFirstSubTask(ped);
}

// a cop: a standing still one (+0x79c) aborts; when the subtask is 0x44f the 3 s timer starts and
// the +0x28 task (cloned) or the wander's first subtask follows; a +0x28 task of the subtask's type
// already running stays (0), another one is cloned; otherwise the wander's next subtask
// 0x69fab0
void* CTaskComplexWanderCop::CreateNextSubTask(void* p) {
    CPed* ped = (CPed*)p;
    if (ped->m_pedType != 6)
        return CTaskComplexWander::CreateNextSubTask(ped);
    if (*((char*)ped + 0x79c))
        return 0;
    if (m_pSubTask->GetTaskType() == 0x44f) {
        field_44 = gTimeMs;
        field_48 = 3000;
        *(char*)&field_4c = 1;
        if (field_28)
            return field_28->Clone();
        return CTaskComplexWander::CreateFirstSubTask(ped);
    }
    if (!field_28)
        return CTaskComplexWander::CreateNextSubTask(ped);
    if (m_pSubTask->GetTaskType() == field_28->GetTaskType())
        return 0;
    if (field_28)
        return field_28->Clone();
    return CTaskComplexWander::CreateNextSubTask(ped);
}

// 0x69fb70
void* CTaskComplexWanderProstitute::CreateFirstSubTask(void* p0) { return Func_69f0e0(p0); }

// 0x69ec70
CTask* CTaskComplexWanderProstitute::Clone() {
    return new CTaskComplexWanderProstitute(field_c, dir, flags & 1);
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_948824; // 0x948824
// 0x89c100 target: ??__Eg_ca6498@@YAXXZ
float g_ca6498 = g_948824 * 10.0; // 0xca6498

// 0x89c120 target: ??__Eg_ca649c@@YAXXZ
float g_ca649c = cosf(0.39269909f); // 0xca649c

// the object is not identifiable: its dtor is empty
// 0x89c140 target: ??__EgStatic_89c140@@YAXXZ
// 0x89dd90 target: ??__FgStatic_89c140@@YAXXZ
CStaticE_89c140 gStatic_89c140;
// 0x89c150 target: ??__Eg_ca6508@@YAXXZ
// 0x89dda0 target: ??__Fg_ca6508@@YAXXZ
CPatrolRoute g_ca6508; // 0xca6508

// 0x6928a0
int CTaskComplexFollowPointRoute::NextTaskType() {
    for (;;) {
        int count = field_20->count;
        if (!count)
            return 0x516;
        if (field_24 + 1 < count)
            return 900;
        if (field_24 + 1 == count)
            return field_28 & 4 ? 903 : 900;
        if (field_24 != count)
            return 200;
        ++laps;
        switch (mode) {
            case 0:
                if (field_28 & 8)
                    field_28 &= ~0x70u;
                return 0x516;
            case 1:
                if (laps != 1)
                    return 0x516;
            case 2:
                for (int left = 0, right = count - 1; left < right; ++left, --right) {
                    CVector point = field_20->points[left];
                    field_20->points[left] = field_20->points[right];
                    field_20->points[right] = point;
                }
            case 3:
                field_24 = 0;
                break;
            default:
                return 200;
        }
    }
}


// 0x692950
CTask* CTaskComplexFollowPointRoute::CreateRouteTask(int type, CPed* ped) {
    CVector* target = &field_20->points[field_24];
    switch (type) {
        case 900:
            return new CTaskSimpleGoToPoint(moveState, target, 0.5f, false, (field_28 & 1) != 0);
        case 200:
            return new CTaskSimpleNone;
        case 0xcb: {
            void* m = CTask::operator new(0x20);
            return m ? (CTask*)::new (m) CTaskSimpleStandStill(20000, 0, 0, g_8a251c) : 0;
        }
        case 0x2c0: {
            void* m = CTask::operator new(0x34);
            return m ? (CTask*)::new (m) CTaskComplexLeaveCar(ped->field_58c, 0, 0, 1, 0) : 0;
        }
        case 0x39e: {
            void* m = CTask::operator new(0x24);
            CTask* task = m ? (CTask*)::new (m) CTaskSimpleGoToPointFine(Func_687620(moveState), *target, 0.5f, 0) : 0;
            if ((field_28 & 0x20) && m_pSubTask && m_pSubTask->GetTaskType() == 900)
                ((char*)task)[0x1c] ^= (((char*)m_pSubTask)[0x1c] ^ ((char*)task)[0x1c]) & 0xf;
            return task;
        }
        case 903: {
            float slow = (mode == 2 || mode == 3 || (mode == 1 && !laps)) ? 0.0f : slowRadius;
            bool keep = m_Parent && m_Parent->GetTaskType() == 0x1fc && ((CTaskComplexWalkRoundCar*)m_Parent)->HasDoor();
            void* m = CTask::operator new(0x28);
            return m ? (CTask*)::new (m) CTaskComplexGoToPointAndStandStill(moveState, (CVector*)target, radius, slow, 0, keep) : 0;
        }
        default:
            return 0;
    }
}

static CVector RoutePedPosition_692(CPed* ped) {
    return ped->m_matrix ? ped->m_matrix->pos : *(CVector*)&ped->m_placement;
}

// 0x692c40
CVector* CTaskComplexFollowPointRoute::PreviousRoutePoint(CVector* out, CPed* ped) {
    if (field_20->count == 1)
        *out = field_20->points[0];
    else if ((unsigned)mode >= 4)
        *out = CVector();
    else if (field_24)
        *out = field_20->points[field_24 - 1];
    else if (laps >= 1)
        *out = field_20->points[field_20->count - 1];
    else
        *out = RoutePedPosition_692(ped);
    return out;
}

// 0x692cd0
CVector* CTaskComplexFollowPointRoute::NextRoutePoint(CVector* out, CPed*) {
    int count = field_20->count;
    if (count == 1 || (mode == 3 && field_24 + 1 == count))
        *out = field_20->points[0];
    else if ((unsigned)mode >= 4)
        *out = CVector();
    else
        *out = field_20->points[mode < 3 && field_24 + 1 >= count ? field_24 - 1 : field_24 + 1];
    return out;
}

extern float gRouteTurnDot_8a2480;        // 0x8a2480
extern double gRouteTurnDivisor_8bb280;   // 0x8bb280
extern double gRouteRunSlow_8a22b0;       // 0x8a22b0
extern float gRouteSprintDistance_8bae50; // 0x8bae50
extern float gRouteRunDistance_8a24b8;    // 0x8a24b8

// 0x697f20
int CTaskComplexFollowPointRoute::UpdateTurnSpeed(CPed* ped, int type) {
    field_28 &= ~0x10u;
    field_2c[3] = field_2c[2];
    if (moveState > 4) {
        int i = field_24 < field_20->count ? field_24 : field_20->count - 1;
        if (i < 0)
            return type;
        CVector prev, next;
        PreviousRoutePoint(&prev, ped);
        NextRoutePoint(&next, ped);
        const CVector& point = field_20->points[i];
        CVector from = {point.x - prev.x, point.y - prev.y, 0.0f};
        CVector to = {next.x - point.x, next.y - point.y, 0.0f};
        from.Normalise();
        to.Normalise();
        float dot = from.x * to.x + from.y * to.y + from.z * to.z;
        if (dot < gRouteTurnDot_8a2480) {
            float factor = (float)(1.0 - (dot + 1.0) / gRouteTurnDivisor_8bb280);
            if (factor < 0.0f) factor = 0.0f;
            if (factor > 1.0f) factor = 1.0f;
            bool sprint = moveState == 7;
            field_2c[2] = factor * (float)(sprint ? g_8a2220 : gRouteRunSlow_8a22b0);
            field_2c[0] = field_2c[1] = sprint ? gRouteSprintDistance_8bae50 : gRouteRunDistance_8a24b8;
            field_28 |= 0x10;
        }
    }
    if ((field_28 & 0x20) && (type == 900 || type == 903)) {
        field_28 = (field_28 & ~0x20u) | 0x40;
        return 0x39e;
    }
    field_28 &= ~0x60u;
    return type;
}

// 0x698600
float CTaskComplexFollowPointRoute::RouteSpeed(CPed* ped, bool atTarget) {
    CVector point = RoutePedPosition_692(ped);
    CVector target;
    if (atTarget)
        target = field_20->points[field_24];
    else
        PreviousRoutePoint(&target, ped);
    CVector delta = {target.x - point.x, target.y - point.y, target.z - point.z};
    float distanceSq = delta.MagnitudeSqr();
    float limit = field_2c[atTarget ? 0 : 1];
    if (distanceSq >= limit * limit)
        return -1.0f;
    float slow = field_2c[atTarget ? 2 : 3];
    float phase = (float)(distanceSq / (limit * limit) * 3.1415927410125732);
    float blend = (float)(0.5 + (float)cos(phase) * 0.5);
    float speed = Func_687620(moveState) - slow * blend;
    float walk = Func_687620(4);
    return walk < speed ? speed : walk;
}

// 0x6980e0
void* CTaskComplexFollowPointRoute::CreateFirstSubTask(void* p) {
    CPed* ped = (CPed*)p;
    field_28 &= ~2u;
    if (field_28 & 8)
        for (int i = 0; i < 4; ++i)
            field_2c[i] = 0.0f;
    int count = field_20->count;
    if (!count)
        return new CTaskSimpleNone;
    if (ped->field_46c & 0x100)
        return CreateRouteTask(0x2c0, ped);
    if (mode) {
        CVector position = RoutePedPosition_692(ped);
        int selected = -1;
        float best = g_8a3e6c;
        for (int i = 0; i < count; ++i) {
            int next = (i + 1) % count;
            const CVector& from = field_20->points[i];
            const CVector& to = field_20->points[next];
            CVector direction = {to.x - from.x, to.y - from.y, to.z - from.z};
            float length = direction.Magnitude();
            direction.Normalise();
            CVector offset = {position.x - from.x, position.y - from.y, position.z - from.z};
            float projected = offset.x * direction.x + offset.y * direction.y + offset.z * direction.z;
            if (projected > 0.0f && projected < length) {
                CVector delta = {offset.x - projected * direction.x, offset.y - projected * direction.y,
                                 offset.z - projected * direction.z};
                float d = delta.MagnitudeSqr();
                if (d < best * best) {
                    best = d;
                    selected = next;
                }
            }
        }
        if (selected == -1) {
            best = g_8a3e6c;
            for (int i = 0; i < count; ++i) {
                const CVector& v = field_20->points[i];
                CVector delta = {v.x - position.x, v.y - position.y, v.z - position.z};
                float d = delta.MagnitudeSqr();
                if (d < best * best) {
                    best = d;
                    selected = i;
                }
            }
        }
        field_24 = selected;
    }
    int type = NextTaskType();
    if (field_28 & 8)
        type = UpdateTurnSpeed(ped, type);
    return CreateRouteTask(type, ped);
}

// 0x69be20
void* CTaskComplexFollowPointRoute::CreateNextSubTask(void* p) {
    CPed* ped = (CPed*)p;
    int task = m_pSubTask->GetTaskType();
    if (task == 0x2c0)
        return (ped->field_46c & 0x100) ? 0 : CreateFirstSubTask(p);
    if (task == 0x516 || task == 200 || task == 0xcb)
        return 0;
    if (task == 900 && field_24 + 1 == field_20->count && !(field_28 & 4))
        return 0;
    ++field_24;
    int type = NextTaskType();
    if (field_28 & 8)
        type = UpdateTurnSpeed(ped, type);
    return CreateRouteTask(type, ped);
}

// 0x6987b0
void* CTaskComplexFollowPointRoute::ControlSubTask(void* p) {
    CPed* ped = (CPed*)p;
    int task = m_pSubTask->GetTaskType();
    if (task == 0x2c0)
        return m_pSubTask;
    if (*(int*)((char*)ped->m_intelligence + 0x274) > 30 || field_20->count < 1)
        return 0;
    if (field_28 & 2)
        return CreateFirstSubTask(p);
    if (field_28 & 8) {
        if (task == 200) {
            field_28 &= ~0x70u;
            return m_pSubTask;
        }
        if (task == 0x39e && (field_28 & 0x20)) {
            float speed = RouteSpeed(ped, true);
            ((CTaskSimpleGoToPointFine*)m_pSubTask)->Func_687b10(speed < 0.0f ? Func_687620(moveState) : speed);
        } else if (task == 0x39e && (field_28 & 0x40)) {
            float speed = RouteSpeed(ped, false);
            if (speed < 0.0f) {
                field_28 &= ~0x40u;
                ((CTaskSimpleGoToPointFine*)m_pSubTask)->Func_687b10(Func_687620(moveState));
                return CreateRouteTask(900, ped);
            }
            ((CTaskSimpleGoToPointFine*)m_pSubTask)->Func_687b10(speed);
        }
        if ((field_28 & 0x10) && !(field_28 & 0x20)) {
            float speed = RouteSpeed(ped, true);
            if (speed > 0.0f) {
                field_28 = (field_28 & ~0x50u) | 0x20;
                CTask* route = task == 0x39e ? m_pSubTask : CreateRouteTask(0x39e, ped);
                ((CTaskSimpleGoToPointFine*)route)->Func_687b10(speed);
                return route;
            }
        }
    }
    return m_pSubTask;
}

// 0x692780
bool CTaskComplexFollowPointRoute::MakeAbortable(void* ped, int priority, void* event) {
    if (event && field_24 + 1 < field_20->count) {
        int type = ((CEvent*)event)->GetEventType();
        CEntity* obstacle = (type == 1 || type == 0x38) ? *(CEntity**)((char*)event + 0x14) : 0;
        int task = m_pSubTask->GetTaskType();
        if ((task == 900 || task == 0x39e) && obstacle) {
            CVector speed = ((CPhysical*)obstacle)->m_vecMoveSpeed; // events 1 / 0x38 carry a vehicle
            CVector* target = (CVector*)((char*)m_pSubTask + 0xc);
            float& r = ((CTaskSimpleGoTo*)m_pSubTask)->field_18;
            if (speed.MagnitudeSqr() < 0.015625f && Func_60f820(obstacle, target, r)) {
                CVector from = RoutePedPosition_692((CPed*)ped);
                CVector to = obstacle->m_matrix ? obstacle->m_matrix->pos : *(CVector*)&obstacle->m_placement;
                CVector delta = {from.x - to.x, from.y - to.y, from.z - to.z};
                r = delta.Magnitude2D();
            }
        }
    }
    if (priority == 0)
        field_20->count = 0;
    return m_pSubTask->MakeAbortable(ped, priority, event);
}

// 0x69ebd0
CTask* CTaskComplexFollowPointRoute::Clone() {
    return new CTaskComplexFollowPointRoute(moveState, field_20, mode, radius, slowRadius,
                                            (field_28 & 1) != 0, (field_28 & 8) != 0, (field_28 & 4) != 0);
}

// ---- bulk pass (agent 10): the remaining functions of the row, in address order
bool Func_624a40(CVector* pos); // 0x624a40

// 0x696830
CTask* CTaskComplexGoToPointAiming::Clone() {
    return new CTaskComplexGoToPointAiming(field_c, &field_20, field_10, field_14, field_2c, field_30);
}

// 0x6968c0
CTask* CTaskComplexGoToPointShooting::Clone() {
    return new CTaskComplexGoToPointShooting(field_c, &field_20, field_10, field_14, field_2c, field_30);
}

// 0x6969e0
CTask* CTaskComplexGoToPointAndStandStillTimed::Clone() {
    return new CTaskComplexGoToPointAndStandStillTimed(field_c, &field_10, field_1c, field_20, field_28);
}

// 0x696a80
CTask* CTaskComplexGoToPointAndStandStillAndAchieveHeading::Clone() {
    return new CTaskComplexGoToPointAndStandStillAndAchieveHeading(field_c, &field_10, field_20, field_1c, field_24,
                                                                   field_28);
}

// 0x6978d0 target: ??_GCTaskComplexGoToPointAndStandStillTimed@@UAEPAXI@Z

// the time limit starts with the first subtask
// 0x697900
void* CTaskComplexGoToPointAndStandStillTimed::CreateFirstSubTask(void* ped) {
    if (field_28 >= 0) {
        timerStart = gTimeMs;
        timerLength = field_28;
        timerSet = true;
    }
    return CTaskComplexGoToPointAndStandStill::CreateFirstSubTask(ped);
}

// out of time while still going: the ped is put at the target (if that is clear)
// 0x697920
void* CTaskComplexGoToPointAndStandStillTimed::ControlSubTask(void* p) {
    CPed* ped = (CPed*)p;
    if (timerSet) {
        if (timerReset) {
            timerStart = gTimeMs;
            timerReset = false;
        }
        if (timerStart + timerLength <= gTimeMs && m_pSubTask->GetTaskType() != 0xcb) {
            if (Func_624a40((CVector*)&field_10))
                ped->SetPosnV((CVector*)&field_10);
        }
    }
    return CTaskComplexGoToPointAndStandStill::ControlSubTask(ped);
}

// with a gun that aims (weapon flag 2) the use-gun secondary task is started (or told to aim again);
// a gun with flag 1 and fire type 1 or 3 gets the gun control subtask; else the go-to
// 0x697a10
void* CTaskComplexGoToPointAiming::CreateFirstSubTask(void* p) {
    CPed* ped = (CPed*)p;
    field_34 &= ~1;
    CWeaponInfo* info = GetWeaponInfo_697(ped->m_weapons[ped->m_currentWeaponSlot].type, ped->GetCurrentWeaponSkill());
    CTaskManager* mgr = (CTaskManager*)((char*)ped->m_intelligence + 4);
    if ((info->flags >> 1) & 1) {
        if (!mgr->GetTaskSecondary(0)) {
            CTask* t;
            if (GetTaskType() == 0x385)
                t = new CTaskSimpleUseGun((CEntity*)field_10, field_14, 3, 3, 0);
            else
                t = new CTaskSimpleUseGun((CEntity*)field_10, field_14, 1, 1, 0);
            mgr->SetTaskSecondary(t, 0);
        } else {
            mgr->GetTaskSecondary(0)->MakeAbortable(ped, 1, 0);
        }
    } else if ((info->flags & 1) && (info->fireType == 1 || info->fireType == 3)) {
        return CreateSubTask(0x3fc);
    }
    return new CTaskComplexGoToPointAndStandStill(field_c, &field_20, field_2c, field_30, 0, 0);
}

// 0x697be0 target: ??_GCTaskComplexGoToPointShooting@@UAEPAXI@Z

// go-to -> stand still -> achieve the heading -> done
// 0x697c80
void* CTaskComplexGoToPointAndStandStillAndAchieveHeading::CreateNextSubTask(void* ped) {
    switch (m_pSubTask->GetTaskType()) {
        case 0xcb:
            return new CTaskSimpleAchieveHeading(field_20, field_24, field_28);
        case 0x384:
            return new CTaskSimpleStandStill(0, 0, 0, 8.0f);
        case 0x386:
            return 0;
    }
    return 0;
}

// The original's CreateSubTask(type) inlined with a constant (0x697d80's table has 3 states, only the
// first `new` live): GoToPoint (type 0x384) is state 0, then the two Vfunc8 creates. Types from Vfunc8.
static CTask* CreateSubTask_697d80(CTaskComplexGoToPointAndStandStillAndAchieveHeading* t, int type) {
    switch (type) {
        case 0x384:
            return new CTaskSimpleGoToPoint(t->field_c, &t->field_10, t->field_1c, 0, 0);
        case 0xcb:
            return new CTaskSimpleStandStill(0, 0, 0, 8.0f);
        case 0x386:
            return new CTaskSimpleAchieveHeading(t->field_20, t->field_24, t->field_28);
    }
    return 0;
}

// 0x697d80
void* CTaskComplexGoToPointAndStandStillAndAchieveHeading::CreateFirstSubTask(void* ped) {
    field_2c &= ~1;
    return CreateSubTask_697d80(this, 0x384);
}

// ---- CTaskComplexFollowPatrolRoute

// 0x695320
bool CTaskComplexFollowPatrolRoute::MakeAbortable(void* p, int priority, void* event) {
    CPed* ped = (CPed*)p;
    if (priority == 0)
        route->count = 0;
    field_24 = ped->m_matrix ? ped->m_matrix->pos : *(CVector*)&ped->m_placement;
    bool r = m_pSubTask->MakeAbortable(ped, priority, event);
    flags ^= ((unsigned)r * 2 ^ flags) & 2;
    return (flags >> 1) & 1;
}

// 0x695390
void* CTaskComplexFollowPatrolRoute::ControlSubTask(void* ped) {
    if (flags & 3) {
        index = 0;
        return CreateFirstSubTask(ped);
    }
    return m_pSubTask;
}

// 0x697070
void CPatrolRoute::Assign(const CPatrolRoute* o) {
    count = o->count;
    for (int i = 0; i < count; i++) {
        points[i] = o->points[i];
        strcpy(pairs[i].name, o->pairs[i].name);
        strcpy(pairs[i].name2, o->pairs[i].name2);
    }
}

// 0x697100
void CPatrolRoute::Reverse() {
    for (int i = 0, j = count - 1; i < j; i++, j--) {
        CVector t = points[i];
        points[i] = points[j];
        points[j] = t;
        CNamePair_697 n;
        strcpy(n.name, pairs[i].name);
        strcpy(n.name2, pairs[i].name2);
        strcpy(pairs[i].name, pairs[j].name);
        strcpy(pairs[i].name2, pairs[j].name2);
        strcpy(pairs[j].name, n.name);
        strcpy(pairs[j].name2, n.name2);
    }
}

// 0x69aaf0
CTaskComplexFollowPatrolRoute::~CTaskComplexFollowPatrolRoute() {
    if (route)
        delete route;
}

// 0xc8: none (empty route), 0x384: go to the next point, 0x387: go to the last one and stand still,
// 0x516: done; at the end the mode turns the route round (once or always) or restarts it
// 0x69ab70
int CTaskComplexFollowPatrolRoute::NextTaskType() {
    int n = route->count;
    if (n == 0)
        return 0x516;
    int i = index;
    if (i + 1 < n)
        return 0x384;
    if (i + 1 == n)
        return 0x387;
    if (i == n) {
        loops++;
        switch (mode) {
            case 0:
                return 0x516;
            case 1:
                if (loops != 1)
                    return 0x516;
                route->Reverse();
                index = 0;
                return NextTaskType();
            case 2:
                route->Reverse();
                index = 0;
                return NextTaskType();
            case 3:
                index = 0;
                return NextTaskType();
        }
    }
    return 0xc8;
}

// 0x69ac30
CTask* CTaskComplexFollowPatrolRoute::CreateSubTask(int type) {
    switch (type) {
        case 0x384:
            return new CTaskSimpleGoToPoint(moveState, &route->points[index], radius, 0, 0);
        case 0x191: {
            CNamePair_697* a = &route->pairs[index];
            return new CTaskSimpleRunNamedAnim(a->name, a->name2, 0x58, 4.0f, -1, 0, 0, 0, 0);
        }
        case 0xc8:
            return new CTaskSimpleNone();
        case 0x387: {
            float r2 = radius2;
            if (mode == 1 ? loops == 0 : (mode == 2 || mode == 3))
                r2 = 0.0f;
            return new CTaskComplexGoToPointAndStandStill(moveState, (CVector*)&route->points[index], radius, r2, 0, 0);
        }
        case 0x38a: {
            if (route->count == 0)
                return 0;
            if (index == route->count)
                index--;
            CVector p = route->points[index];
            return new CTaskComplexFollowNodeRoute(moveState, &p, 0.5f, 3.0f, 2.0f, 0, -1, 1);
        }
        case 0x516:
            return 0;
    }
    return 0;
}

// after the node route the patrol starts; after a go-to the point's anim (if it has one)
// 0x69aeb0
void* CTaskComplexFollowPatrolRoute::CreateNextSubTask(void* ped) {
    if (m_pSubTask->GetTaskType() == 0x38a)
        return CreateSubTask(NextTaskType());
    if (m_pSubTask->GetTaskType() == 0xc8)
        return 0;
    if (m_pSubTask->GetTaskType() != 0x191) {
        CNamePair_697* a = &route->pairs[index];
        if (!a->IsEmpty())
            return new CTaskSimpleRunNamedAnim(a->name, a->name2, 0x58, 4.0f, -1, 0, 0, 0, 0);
    }
    index++;
    return CreateSubTask(NextTaskType());
}

// starts at the end of the route segment nearest the ped (else the nearest point); after an accepted
// abort it walks back to the route along the paths first
// 0x69afe0
void* CTaskComplexFollowPatrolRoute::CreateFirstSubTask(void* p) {
    CPed* ped = (CPed*)p;
    flags &= ~1;
    if (route->count == 0)
        return new CTaskSimpleNone();
    float best = g_8a3e6c;
    int bestIndex = -1;
    CVector* pos = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    int n = route->count;
    for (int i = 0; i < n; i++) {
        int a = i % n;
        int b = (i + 1) % n;
        CVector* pa = &route->points[a];
        CVector* pb = &route->points[b];
        CVector d;
        d.x = pb->x - pa->x;
        d.y = pb->y - pa->y;
        d.z = pb->z - pa->z;
        float len = (float)sqrt(d.y * d.y + d.x * d.x + d.z * d.z);
        d.Normalise();
        CVector e;
        e.x = pos->x - pa->x;
        e.y = pos->y - pa->y;
        e.z = pos->z - pa->z;
        float t = e.y * d.y + e.x * d.x + e.z * d.z;
        if (t > 0.0f && len > t) {
            CVector q;
            q.x = d.x * t + pa->x;
            q.y = d.y * t + pa->y;
            q.z = d.z * t + pa->z;
            CVector f;
            f.x = pos->x - q.x;
            f.y = pos->y - q.y;
            f.z = pos->z - q.z;
            float dist2 = f.y * f.y + f.x * f.x + f.z * f.z;
            // the best squared distance is compared squared again (sic)
            if (best * best > dist2) {
                best = dist2;
                bestIndex = b;
            }
        }
    }
    best = g_8a3e6c;
    if (bestIndex == -1) {
        for (int i = 0; i < n; i++) {
            CVector f;
            f.x = pos->x - route->points[i].x;
            f.y = pos->y - route->points[i].y;
            f.z = pos->z - route->points[i].z;
            float dist2 = f.y * f.y + f.x * f.x + f.z * f.z;
            if (best * best > dist2) {
                best = dist2;
                bestIndex = i;
            }
        }
    }
    index = bestIndex;
    if (flags & 2) {
        flags &= ~2;
        if (route->count == 0)
            return 0;
        if (index == route->count)
            index--;
        CVector t = route->points[index];
        return new CTaskComplexFollowNodeRoute(moveState, &t, 0.5f, 3.0f, 2.0f, 0, -1, 1);
    }
    flags &= ~2;
    return CreateSubTask(NextTaskType());
}

// 0x69da00 target: ??_GCTaskComplexFollowPatrolRoute@@UAEPAXI@Z

// 0x69da80
void CTaskComplexFollowPatrolRoute::SetRoute(CPatrolRoute* r, float rad, float rad2, bool force) {
    if (force || !route->Equals(r) || rad != radius || rad2 != radius2) {
        route->Assign(r);
        radius = rad;
        flags |= 1;
        radius2 = rad2;
        index = 0;
        loops = 0;
    }
}

// 0x69fb80
CTaskComplexFollowPatrolRoute::CTaskComplexFollowPatrolRoute(int ms, CPatrolRoute* r, int m, float rad, float rad2) {
    flags &= ~2;
    mode = m;
    moveState = ms;
    route = new CPatrolRoute;
    route->Assign(r);
    radius = rad;
    flags |= 1;
    radius2 = rad2;
    loops = 0;
    index = 0;
}

extern float g_8a1f38;     // 0x8a1f38 2.0

// 0x69fc30
void* CTaskComplexInvestigateDisturbance::CreateNextSubTask(void* arg) {
    char* s = (char*)this;
    void* src = (*(void**)&this->m_pSubTask);
    int t = ((int(__thiscall*)(void*))(*(void***)src)[4])(src); // src->Vfunc4() (task type)
    void* m;
    if (t == 0x190) {
        ((CPed*)arg)->Say(0xce, 0, 1.0f, 0, 0, 0);
        m = CTask::operator new(0x20);
        if (!m) return 0;
        ::new (m) CTaskSimpleRunAnim(0, 0x87, gRouteRunDistance_8a24b8, 0x1a5, (const char*)0x8a39c4, 0);
        *(void**)m = (void*)0x8a399c; // vtable store after the ctor, as in the asm
        return m;
    }
    if (t == 0x387 || t == 0x38b) {
        m = CTask::operator new(0x20);
        if (!m) return 0;
        ::new (m) CTaskSimpleRunAnim(((CPed*)arg)->m_animGroup, 4, gRouteRunDistance_8a24b8, 0);
        return m;
    }
    if (t == 0x398) {
        if ((*(void**)&this->field_18) == 0) {
            m = CTask::operator new(0x28);
            if (!m) return 0;
            ::new (m) CTaskComplexGoToPointAndStandStill(4, (CVector*)(s + 0xc), g_8a1e20, g_8a1f38, 0, 0);
            return m;
        }
        m = CTask::operator new(0x58);
        if (!m) return 0; // sic: the asm writes the three fields through the null pointer here
        CTaskComplexSeekEntity<CEntitySeekPosCalculatorFixedPos>* o = ::new (m) CTaskComplexSeekEntity<CEntitySeekPosCalculatorFixedPos>((*(CEntity**)&this->field_18), 0xc350, 0x3e8, g_8a1e20, g_8a1f38, g_8a1f38, true, true);
        *(int*)&o->calc.pos.x = (*(int*)&this->pad_c[0]);
        *(int*)&o->calc.pos.y = (*(int*)&this->pad_c[4]);
        *(int*)&o->calc.pos.z = (*(int*)&this->pad_c[8]);
        return o;
    }
    return 0;
}

// 0x69fe30
CTask* CTaskComplexFollowPatrolRoute::Clone() {
    return new CTaskComplexFollowPatrolRoute(moveState, route, mode, radius, radius2);
}

// ---- CTaskComplexAvoidEntity

// 0x6941c0
CTaskComplexAvoidEntity::CTaskComplexAvoidEntity(int moveState, int entity, int* target) {
    field_c = entity;
    field_10 = moveState;
    *(CVector*)&field_20 = *(CVector*)target;
    field_2c = *(CVector*)target;
    field_44 = 0;
    field_48 = 0;
    field_4c = 0;
    field_50 &= ~1;
    if (field_c)
        ((CEntity*)field_c)->RegisterReference((CEntity**)&field_c);
}

// 0x6942d0
void CTaskComplexAvoidEntity::Func_6942d0(CPed* ped) {
    CPad* pad = (CPad*)(GetPad(0));
    if ((char*)ped == FindPlayerPed(-1) && !pad->field_10e)
        return;
    if (!((CEntity*)ped)->IsOnScreen() || (field_50 & 1) || gIkMgr.Func_635f70(ped))
        return;
    if (((CTaskManager*)((char*)ped->m_intelligence + 4))->GetTaskSecondary(5))
        return;
    if (m_Parent && (m_Parent->GetTaskType() == 0x395 || m_Parent->GetTaskType() == 0x3ab))
        return;
    CVector* q = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    CVector* t = (CVector*)&field_20;
    CVector d;
    d.x = t->x - q->x;
    d.y = t->y - q->y;
    d.z = t->z - q->z;
    if (!(d.MagnitudeSqr() > 9.0f))
        return;
    d.Normalise();
    CMatrixLink* m = ped->m_matrix;
    if (!(DotProduct(d, m->up) < g_ca649c))
        return;
    q = m ? &m->pos : (CVector*)&ped->m_placement;
    CVector at;
    at.x = d.x * 2.0 + t->x;
    at.y = t->y + d.y * 2.0;
    at.z = (float)(2.0 * d.z + q->z + 0.6100000143051147);
    gIkMgr.Func_636750("TaskAvoidEntity", ped, 0, 5000, -1, &at, 0, 0.25f, 500, 3, 0);
    field_50 |= 1;
}

// 0x6944b0
void CTaskComplexAvoidEntity::Func_6944b0(CPed* ped) {
    if ((field_50 & 1) && gIkMgr.Func_635f30(ped))
        gIkMgr.Func_636020(ped, 250);
}

// 0x6944f0
bool CTaskComplexAvoidEntity::MakeAbortable(void* p, int priority, void* event) {
    CPed* ped = (CPed*)p;
    if ((field_50 & 1) && gIkMgr.Func_635f30(ped))
        gIkMgr.Func_636020(ped, 250);
    return true;
}

// 0x694530
void* CTaskComplexAvoidEntity::CreateNextSubTask(void* p) {
    CPed* ped = (CPed*)p;
    if ((field_50 & 1) && gIkMgr.Func_635f30(ped))
        gIkMgr.Func_636020(ped, 250);
    return 0;
}

// done once the entity is gone or far (beyond 2 * 7.5) while the intelligence's +0x274 count is
// at most 30
// 0x6945b0
void* CTaskComplexAvoidEntity::ControlSubTask(void* p) {
    CPed* ped = (CPed*)p;
    if (field_c) {
        Func_6942d0(ped);
        if (*(int*)((char*)ped->m_intelligence + 0x274) <= 30) {
            CEntity* e = (CEntity*)field_c;
            CVector* a = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
            CVector* b = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
            float dx = b->x - a->x, dy = b->y - a->y, dz = b->z - a->z;
            if (dz * dz + dy * dy + dx * dx <= (float)(2.0 * 7.5f) * (float)(2.0 * 7.5f))
                return m_pSubTask;
        }
    }
    if ((field_50 & 1) && gIkMgr.Func_635f30(ped))
        gIkMgr.Func_636020(ped, 250);
    return 0;
}

// 0x6997f0
void CTaskComplexAvoidEntity::Func_6997f0(void* sphere, CEntity** e) {
    CVector c;
    c.x = 0.0f;
    c.y = 0.0f;
    int n = 0;
    for (int i = 0; i < 16; i++) {
        if (e[i]) {
            n++;
            CVector* p = e[i]->m_matrix ? &e[i]->m_matrix->pos : (CVector*)&e[i]->m_placement;
            c.x = p->x + c.x;
            c.y = p->y + c.y;
        }
    }
    c.x = (float)(1.0 / n) * c.x;
    c.y = (float)(1.0 / n) * c.y;
    c.z = 0.0f;
    float best = 0.0f;
    for (int i = 0; i < 16; i++) {
        if (e[i]) {
            CVector* p = e[i]->m_matrix ? &e[i]->m_matrix->pos : (CVector*)&e[i]->m_placement;
            float dx = p->x - c.x, dy = p->y - c.y, dz = c.z - c.z;
            float r = *(float*)((char*)(gModelInfos[e[i]->m_modelIndex])->m_pColModel + 0x24); // its col model's radius
            float d = r * r + (dx * dx + dy * dy + dz * dz);
            if (best < d)
                best = d;
        }
    }
    float r = (float)sqrt(best);
    ((CColSphere*)sphere)->Set_41aa80((float)(r + 0.7f), c, 0, 0, 0xff);
}

// 0x699cb0
void CTaskComplexAvoidEntity::Func_699cb0(CPed* ped, void* sphere) {
    CEntity* e[16];
    e[0] = (CEntity*)field_c;
    for (int i = 1; i < 16; i++)
        e[i] = 0;
    Func_6997f0(sphere, e);
    ((CColSphere*)sphere)->m_center.z = ped->m_matrix ? ped->m_matrix->pos.z : ped->m_placement.z;
}

// 0x697260 target: ??_GCTaskSimpleGoTo@@UAEPAXI@Z
CTaskSimpleGoTo::~CTaskSimpleGoTo() {}
// 0x69b670 target: ??_GCTaskSimpleSlideToCoord@@UAEPAXI@Z
CTaskSimpleSlideToCoord::~CTaskSimpleSlideToCoord() {}

// 0x699d20
void CTaskComplexAvoidEntity::Func_699d20(CPed* ped) {
    CColSphere s;
    Func_699cb0(ped, &s);
    Func_60d670_69c((CEntity*)ped, &s, &field_14, (CVector*)&field_20, &field_38, &field_2c);
}

// a detour round the entity's sphere when the way to the target crosses it
// 0x69cff0
void* CTaskComplexAvoidEntity::CreateFirstSubTask(void* p) {
    CPed* ped = (CPed*)p;
    field_14 = ped->m_matrix ? ped->m_matrix->pos : *(CVector*)&ped->m_placement;
    CColSphere s;
    Func_699cb0(ped, &s);
    if (Func_60d670_69c((CEntity*)ped, &s, &field_14, (CVector*)&field_20, &field_38, &field_2c))
        return new CTaskSimpleGoToPoint(field_10, &field_2c, 0.5f, 0, 0);
    if ((field_50 & 1) && gIkMgr.Func_635f30(ped))
        gIkMgr.Func_636020(ped, 250);
    return 0;
}

// ---- CTaskComplexGoToPointAnyMeans

// 0x694fd0 target: ??0CTaskComplexGoToPointAnyMeans@@QAE@HPAHMH@Z
CTaskComplexGoToPointAnyMeans::CTaskComplexGoToPointAnyMeans(int moveState, int* target, float radius, int model) {
    *(CVector*)&field_c = *(CVector*)target;
    field_1c = radius;
    field_20 = 0;
    field_18 = moveState;
    field_24 = model;
    timerStart = 0;
    timerLength = 0;
    timerSet = false;
    timerReset = false;
}

// 0x695030 target: ??0CTaskComplexGoToPointAnyMeans@@QAE@HPAHHMH@Z
__declspec(noinline) CTaskComplexGoToPointAnyMeans::CTaskComplexGoToPointAnyMeans(int moveState, int* target, int veh,
                                                                                  float radius, int model) {
    *(CVector*)&field_c = *(CVector*)target;
    field_1c = radius;
    field_18 = moveState;
    field_20 = veh;
    field_24 = model;
    timerStart = 0;
    timerLength = 0;
    timerSet = false;
    timerReset = false;
    if (field_20)
        ((CEntity*)field_20)->RegisterReference((CEntity**)&field_20);
}

// 0x69a630 target: ??_GCTaskComplexGoToPointAnyMeans@@UAEPAXI@Z

// 0x69d3f0
void* CTaskComplexGoToPointAnyMeans::CreateNextSubTask(void* p) {
    CPed* ped = (CPed*)p;
    int t = m_pSubTask->GetTaskType();
    if (t > 0x340)
        return 0;
    if (t == 0x340) {
        if (ped->field_46c & 0x100)
            return new CTaskComplexDriveToPoint((CVehicle*)field_20, (CVector*)&field_c, -1.0f, 0, -1, -1.0f, 0);
    } else if (t == 0x2bd) {
        if ((ped->field_46c & 0x100) && ped->field_58c)
            return new CTaskComplexDriveToPoint((CVehicle*)field_20, (CVector*)&field_c, -1.0f, 0, -1, -1.0f, 0);
    } else if (t == 0x2c0) {
        return new CTaskComplexGoToPointAndStandStill(field_18, (CVector*)&field_c, field_1c, 2.0f, 0, 0);
    } else if (t == 0x2c6) {
        return new CTaskComplexLeaveCar(ped->field_58c, 0, 0, 1, 0);
    } else {
        return 0;
    }
    return new CTaskComplexFollowNodeRoute(field_18, (CVector*)&field_c, field_1c, 3.0f, 2.0f, 0, -1, 1);
}

// in its own vehicle (as the driver) it drives; with a vehicle to use it gets in; else it walks
// 0x69d650
void* CTaskComplexGoToPointAnyMeans::CreateFirstSubTask(void* p) {
    CPed* ped = (CPed*)p;
    if (field_20) {
        if (ped->field_58c && (ped->field_46c & 0x100))
            return new CTaskComplexDriveToPoint((CVehicle*)field_20, (CVector*)&field_c, -1.0f, 0, -1, -1.0f, 0);
        return new CTaskComplexEnterCarAsDriver((CVehicle*)field_20);
    }
    if (ped->field_58c && (ped->field_46c & 0x100) && ((CVehicle*)ped->field_58c)->Func_70bcd0(ped))
        return new CTaskComplexDriveToPoint((CVehicle*)field_20, (CVector*)&field_c, -1.0f, 0, -1, -1.0f, 0); // sic: no vehicle
    return new CTaskComplexFollowNodeRoute(field_18, (CVector*)&field_c, field_1c, 3.0f, 2.0f, 0, -1, 1);
}

// walking: every 3 s (with a model) a car of that model is created to get in; out of reach (50) a
// usable vehicle the intelligence found is taken
// 0x69d800
void* CTaskComplexGoToPointAnyMeans::ControlSubTask(void* p) {
    CPed* ped = (CPed*)p;
    CTask* sub = m_pSubTask;
    if (sub->GetTaskType() != 0x38a)
        return sub;
    if (field_24 != -1 && !timerSet) {
        timerStart = gTimeMs;
        timerLength = 3000;
        timerSet = true;
    }
    if (timerSet) {
        if (timerReset) {
            timerStart = gTimeMs;
            timerReset = false;
        }
        if (timerStart + timerLength <= gTimeMs) {
            CTask* t = new CTaskSimpleCreateCarAndGetIn(
                ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement, field_24);
            timerSet = true;
            timerStart = gTimeMs;
            timerLength = 3000;
            return t;
        }
    }
    CVector* q = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    float dx = q->x - *(float*)&field_c, dy = q->y - field_10, dz = q->z - field_14;
    if (dz * dz + dy * dy + dx * dx <= 2500.0f)
        return sub;
    int v = (int)(intptr_t)((CPedIntelligence*)ped->m_intelligence)->m_vehicleScanner.GetClosestVehicleInRange();
    if (v && v != field_20 && Func_6776b0((CVehicle*)v, ped)) {
        field_20 = v;
        CTask* t = new CTaskComplexEnterCarAsDriver((CVehicle*)field_20);
        ((CEntity*)field_20)->RegisterReference((CEntity**)&field_20);
        return t;
    }
    return sub;
}

// ---- CTaskComplexGotoDoorAndOpen
CEventGroup* GetEventGlobalGroup_4b31c0();                                       // 0x4b31c0 the global event group (name from use)
CAnimBlendAssociation* Func_4e07c0(void* clump, int id);                         // 0x4e07c0 the clump's anim by id

// 0x6953b0 target: ??0CTaskComplexGotoDoorAndOpen@@QAE@PAVCEntity@@@Z
CTaskComplexGotoDoorAndOpen::CTaskComplexGotoDoorAndOpen(CEntity* door) {
    field_c = door;
    timerStart = 0;
    timerLength = 0;
    timerSet = false;
    timerReset = false;
    field_34 = (field_34 & 0xf1) | 1;
    if (field_c)
        field_c->RegisterReference((CEntity**)&field_c);
}

// 0x695430 target: ??0CTaskComplexGotoDoorAndOpen@@QAE@PAUCVector@@0@Z
CTaskComplexGotoDoorAndOpen::CTaskComplexGotoDoorAndOpen(CVector* a, CVector* b) {
    field_c = 0;
    field_10 = *a;
    field_1c = *b;
    timerStart = 0;
    timerLength = 0;
    timerSet = false;
    timerReset = false;
    field_34 &= 0xf4;
}

// 0x695490
CTaskComplexGotoDoorAndOpen::~CTaskComplexGotoDoorAndOpen() {
    if (field_c)
        field_c->CleanUpOldReference((CEntity**)&field_c);
    if (field_34 & 8)
        *(unsigned short*)(GetPad(0) + 0x10e) &= ~8;
}

// 0x695510
bool CTaskComplexGotoDoorAndOpen::MakeAbortable(void* ped, int priority, void* event) {
    if (priority == 2)
        return m_pSubTask->MakeAbortable(ped, 2, event);
    return false;
}

// 0x695540
CTask* CTaskComplexGotoDoorAndOpen::Clone() {
    if (field_34 & 1)
        return new CTaskComplexGotoDoorAndOpen(field_c);
    return new CTaskComplexGotoDoorAndOpen(&field_10, &field_1c);
}

// the points 0.5 before and 2 beyond the door (0.75 along it) on the ped's side; a locked door is
// unlocked (flag 4); an area-codes event is raised first
// 0x695630
void* CTaskComplexGotoDoorAndOpen::CreateFirstSubTask(void* p) {
    CPed* ped = (CPed*)p;
    if (ped->IsPlayer()) {
        *(unsigned short*)(GetPad(0) + 0x10e) |= 8;
        field_34 |= 8;
    }
    CEventAreaCodes ev(ped);
    GetEventGlobalGroup_4b31c0()->Add(&ev, 0);
    timerStart = gTimeMs;
    timerLength = 1000;
    timerSet = true;
    CEntity* door = field_c;
    if (door) {
        CVector* dp = door->m_matrix ? &door->m_matrix->pos : (CVector*)&door->m_placement;
        CMatrixLink* m = door->m_matrix;
        CVector up = m->up;
        CVector* pp = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
        CVector c;
        c.x = 0.75f * m->right.x + dp->x;
        c.y = m->right.y * 0.75f + dp->y;
        c.z = dp->z + 0.75f * m->right.z;
        CVector a, b;
        if (up.z * (dp->z - pp->z) + up.y * (dp->y - pp->y) + up.x * (dp->x - pp->x) <= g_8a1d68) {
            a.x = c.x - -0.5f * up.x;
            a.y = c.y - up.y * -0.5f;
            a.z = c.z - -0.5f * up.z;
            b.x = c.x - 2.0f * up.x;
            b.y = c.y - 2.0f * up.y;
            b.z = c.z - up.z * 2.0f;
        } else {
            a.x = c.x + -0.5f * up.x;
            a.y = c.y + up.y * -0.5f;
            a.z = c.z + -0.5f * up.z;
            b.x = 2.0f * up.x + c.x;
            b.y = 2.0f * up.y + c.y;
            b.z = c.z + up.z * 2.0f;
        }
        field_10 = a;
        field_1c = b;
        if (((CPhysical*)door)->m_physicalFlags & 8) {
            field_34 |= 4;
            ((CPhysical*)door)->m_physicalFlags &= ~8;
            ((CPhysical*)field_c)->m_physicalFlags &= ~4;
        }
        if (Func_4e07c0(ped->m_rwObject, 2))
            CAnimManager::BlendAnimation(ped->m_rwObject, ped->m_animGroup, 0, 1000.0f);
        return new CTaskSimpleGoToPoint(4, &field_10, 0.35f, 0, 0);
    }
    if (field_34 & 1)
        return 0;
    field_34 |= 2;
    return new CTaskSimpleGoToPoint(4, &field_1c, 0.5f, 0, 0);
}

// in front of the door: a secondary open-door anim (0x99), then through it
// 0x695a00
void* CTaskComplexGotoDoorAndOpen::CreateNextSubTask(void* p) {
    CPed* ped = (CPed*)p;
    CTask* t = 0;
    if (m_pSubTask->GetTaskType() == 0x384) {
        if (field_34 & 2) {
            if (ped->IsPlayer())
                *(unsigned short*)(GetPad(0) + 0x10e) |= 8;
            return 0;
        }
        CTaskManager* mgr = (CTaskManager*)((char*)ped->m_intelligence + 4);
        if (!mgr->GetTaskSecondary(4))
            mgr->SetTaskSecondary(new CTaskSimpleRunAnim(0, 0x99, 8.0f, 0), 4);
        t = new CTaskSimpleGoToPoint(4, &field_1c, 0.2f, 0, 0);
        field_34 |= 2;
    }
    return t;
}

// after a second (or without a door entity) the subtask is aborted when it can be
// 0x695b20
void* CTaskComplexGotoDoorAndOpen::ControlSubTask(void* p) {
    CPed* ped = (CPed*)p;
    if (timerSet) {
        if (timerReset) {
            timerStart = gTimeMs;
            timerReset = false;
        }
        if (gTimeMs >= timerStart + timerLength)
            goto abort;
    }
    if (field_c || !(field_34 & 1))
        return m_pSubTask;
abort:
    if (m_pSubTask->MakeAbortable(ped, 1, 0)) {
        if (ped->IsPlayer())
            *(unsigned short*)(GetPad(0) + 0x10e) |= 8;
        return 0;
    }
    return m_pSubTask;
}

// 0x69b530 target: ??_GCTaskComplexGotoDoorAndOpen@@UAEPAXI@Z

int Func_442170(char* entryExit, float radius); // defined in unit_4b9d80.cpp
extern float g_8a1f80;                          // 0x8a1f80
// 0x69b5c0
CTask* CSetupTask_695ca0::Func_69b5c0(CPed* ped) {
    if (!(*((char*)this + 0x14) & 1)) { // +0x14 flag, set once
        *((char*)this + 0x14) |= 1;
        char* p = (char*)field_c;
        int sub = *(int*)(p + 0x38);
        if (sub)
            field_10 = (CSource_695ca0*)sub;
        else
            field_10 = (CSource_695ca0*)p;
        int door = Func_442170(p, g_8a1f80);
        if (door)
            return new CTaskComplexGotoDoorAndOpen((CEntity*)door);
        Func_695ca0(ped);
        return 0;
    }
    Func_695ca0(ped);
    return 0;
}

// ---- CTaskComplexSeekEntity<CEntitySeekPosCalculatorFixedPos> (RTTI, vtable 0x8bb224, 0x58 bytes)
// The same template as the Standard instance (include/tasks/TaskComplexSeekEntity.h); the members the
// Standard instance defines in src/Tasks/TaskTypes/unit_46f3a0.cpp / unit_4747b0.cpp are repeated here for this
// instance (their text is the template's, plus `t->calc = calc` in Clone, a no-op for Standard).
typedef CTaskComplexSeekEntity<CEntitySeekPosCalculatorFixedPos> CTaskComplexSeekEntityFixedPos;

static inline bool TimerOutOfTime_69e(CSeekEntityTimer& t) {
    if (!t.set)
        return false;
    if (t.reset) {
        t.start = gTimeMs;
        t.reset = false;
    }
    return t.start + t.length <= gTimeMs;
}
// the original rounds both sides of these distance checks to float (inline helpers returning float)
static inline float Sq_69e(float x) { return x * x; }
static inline float DistSqr2D_69e(CVector* q, CVector& pos) {
    CVector d;
    d.x = q->x - pos.x;
    d.y = q->y - pos.y;
    d.z = 0.0f;
    return d.MagnitudeSqrInline();
}
static inline CVector* EntityPos_69e(CEntity* e) { return e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement; }

// 0x696460 target: ??0?$CTaskComplexSeekEntity@VCEntitySeekPosCalculatorFixedPos@@@@QAE@PAVCEntity@@HHMMM_N1@Z

// 0x696530 target: ?GetTaskType@?$CTaskComplexSeekEntity@VCEntitySeekPosCalculatorFixedPos@@@@UAEHXZ
template <>
void* CTaskComplexSeekEntity<CEntitySeekPosCalculatorFixedPos>::CreateFirstSubTask(void* p); // declared before its first use (clang)
template <>
int CTaskComplexSeekEntity<CEntitySeekPosCalculatorFixedPos>::GetTaskType() { return 0x38b; }

// 0x696540 target: ??1?$CTaskComplexSeekEntity@VCEntitySeekPosCalculatorFixedPos@@@@UAE@XZ

// 0x6965a0 target: ?MakeAbortable@?$CTaskComplexSeekEntity@VCEntitySeekPosCalculatorFixedPos@@@@UAE_NPAXH0@Z
template <>
bool CTaskComplexSeekEntity<CEntitySeekPosCalculatorFixedPos>::MakeAbortable(void* ped, int b, void* c) {
    if (!b) {
        time = -1;
        limitTimer.start = gTimeMs;
        limitTimer.length = (unsigned)-1;
        limitTimer.set = true;
    }
    bool aborted = m_pSubTask->MakeAbortable(ped, b, c);
    if (aborted) {
        retargetTimer.start = gTimeMs;
        retargetTimer.length = 0;
        retargetTimer.set = true;
    }
    return aborted;
}

// 0x696600 target: ??_G?$CTaskComplexSeekEntity@VCEntitySeekPosCalculatorFixedPos@@@@UAEPAXI@Z

// 0x6966c0 target: ?GetSeekPos@?$CTaskComplexSeekEntity@VCEntitySeekPosCalculatorFixedPos@@@@QAE?AUCVector@@PAVCPed@@@Z

// 0x69b710 target: ??4CEntitySeekPosCalculatorFixedPos@@QAEAAV0@ABV0@@Z

// 0x69b730 target: ?Clone@?$CTaskComplexSeekEntity@VCEntitySeekPosCalculatorFixedPos@@@@UAEPAVCTask@@XZ
template <>
CTask* CTaskComplexSeekEntity<CEntitySeekPosCalculatorFixedPos>::Clone() {
    CTaskComplexSeekEntity<CEntitySeekPosCalculatorFixedPos>* t =
        new CTaskComplexSeekEntity<CEntitySeekPosCalculatorFixedPos>(entity, time, retargetTime, radius, radius2, field_24, bit0, true);
    t->calc = calc;
    t->moveState = moveState;
    t->bit3 = bit3;
    t->radius3 = radius3;
    t->moveState = moveState;
    return t;
}

// 0x69dd40 target: ?CreateNextSubTask@?$CTaskComplexSeekEntity@VCEntitySeekPosCalculatorFixedPos@@@@UAEPAXPAX@Z
template <>
void* CTaskComplexSeekEntity<CEntitySeekPosCalculatorFixedPos>::CreateNextSubTask(void* p) {
    CPed* ped = (CPed*)p;
    if (!entity)
        return 0;
    switch (m_pSubTask->GetTaskType()) {
        case 0x387:
        case 0x38a: {
            CVector pos = GetSeekPos(ped);
            float d2 = DistSqr2D_69e(EntityPos_69e(ped), pos);
            if (Sq_69e(radius) < d2) {
                if (radius3 != 0.0f) {
                    if (Sq_69e(radius3) < d2)
                        return CreateSubTask(0x38a, ped);
                    return CreateSubTask(0x387, ped);
                }
                return CreateSubTask(0x38a, ped);
            }
            if (bit1) {
                bit2 = 1;
                return CreateSubTask(0x398, ped);
            }
            bit2 = 1;
            return 0;
        }
        case 0xf4:
        case 0x398:
            return 0;
        case 0xdb: {
            CTaskSimpleStandStill still(-1, false, false, 8.0f);
            still.ProcessPed(ped);
            return 0;
        }
        case 0x2c0:
            if (ped->field_46c & 0x100)
                return 0;
            return CreateSubTask(0x2cf, ped);
        case 0x2cf:
            return CreateFirstSubTask(ped);
        case 0xcb:
            if (ped->m_attachedTo)
                return CreateSubTask(0xcb, ped);
            return CreateFirstSubTask(ped);
    }
    return 0;
}

// 0x69e140 target: ?CreateFirstSubTask@?$CTaskComplexSeekEntity@VCEntitySeekPosCalculatorFixedPos@@@@UAEPAXPAX@Z
template <>
void* CTaskComplexSeekEntity<CEntitySeekPosCalculatorFixedPos>::CreateFirstSubTask(void* p) {
    CPed* ped = (CPed*)p;
    retargetTimer.start = gTimeMs;
    retargetTimer.length = retargetTime;
    retargetTimer.set = true;
    if (time != -1) {
        limitTimer.start = gTimeMs;
        limitTimer.length = time;
        limitTimer.set = true;
    }
    if (!entity)
        return CreateSubTask(0xdb, ped);
    if ((ped->field_46c & 0x100) && ped->field_58c)
        return CreateSubTask(0x2c0, ped);
    CVector pos = GetSeekPos(ped);
    float d2 = DistSqr2D_69e(EntityPos_69e(ped), pos);
    if (d2 < Sq_69e(radius)) {
        bit2 = 1;
        ped->SetMoveState(1);
        return CreateSubTask(0xf4, ped);
    }
    if (radius3 != 0.0f) {
        if (Sq_69e(radius3) < d2)
            return CreateSubTask(0x38a, ped);
        return CreateSubTask(0x387, ped);
    }
    return CreateSubTask(0x38a, ped);
}

// 0x69e480 target: ?ControlSubTask@?$CTaskComplexSeekEntity@VCEntitySeekPosCalculatorFixedPos@@@@UAEPAXPAX@Z
template <>
void* CTaskComplexSeekEntity<CEntitySeekPosCalculatorFixedPos>::ControlSubTask(void* p) {
    CPed* ped = (CPed*)p;
    CTask* result = m_pSubTask;
    CEntity* e = entity;
    if (e && e->m_type == 3 && PedsInSameGroup(ped, (CPed*)e)) {
        CPed* ep = (CPed*)e; // type 3 = ped
        CEntity* veh = 0;
        if (!(ep->m_physicalFlags & 0x100)) {
            CEntity* v = (CEntity*)ep->field_568;
            if (v && v->m_type == 2 && ((((CEntity*)ped->field_568)) == v || (ped->field_584) == v)) {
                if (((CVehicle*)v)->m_nVehicleType == 5)
                    veh = v;
            } else {
                v = (CEntity*)ep->field_584;
                if (v && v->m_type == 2 && ((((CEntity*)ped->field_568)) == v || (ped->field_584) == v) && ((CVehicle*)v)->m_nVehicleType == 5)
                    veh = v;
            }
        }
        if (!ped->m_attachedTo) {
            if (veh && m_pSubTask->GetTaskType() != 0xcb && m_pSubTask->MakeAbortable(ped, 1, 0)) {
                CVector* pp = EntityPos_69e(ped);
                CVector* vp = EntityPos_69e(veh);
                CVector off;
                off.x = vp->x - pp->x;
                off.y = vp->y - pp->y;
                off.z = vp->z - pp->z;
                CVector dir = off;
                dir.Normalise();
                off.x -= dir.x * 0.25;
                off.y -= dir.y * 0.25;
                off.z -= dir.z * 0.25;
                vp = EntityPos_69e(veh);
                off.x = vp->x - off.x;
                off.y = vp->y - off.y;
                off.z = vp->z - off.z;
                CVector ground = off;
                if (Func_624a40(&ground))
                    off = ground;
                vp = EntityPos_69e(veh);
                off.x -= vp->x;
                off.y -= vp->y;
                off.z -= vp->z;
                CMatrix inv;
                inv.m_attached = 0;
                inv.m_ownsAttached = 0;
                Func_5b1b70(veh->m_matrix, &inv);
                CVector local;
                local.Func_5b31c0(&inv, &off);
                float heading = LimitAngle(Func_54cae0_697(dir.x, dir.y, 0.0f, 0.0f));
                ped->Func_6040f0(veh, local, (unsigned short)heading, 0.2f,
                                 ped->m_weapons[ped->m_currentWeaponSlot].type);
                return CreateSubTask(0xcb, ped);
            }
        } else if (!veh) {
            ped->DetachFromEntity();
        }
    }
    if (m_pSubTask->GetTaskType() == 0x38a || m_pSubTask->GetTaskType() == 0x387) {
        if (!entity) {
            if (m_pSubTask->MakeAbortable(ped, 1, 0))
                result = 0;
        } else if (TimerOutOfTime_69e(limitTimer)) {
            if (m_pSubTask->MakeAbortable(ped, 1, 0)) {
                if (bit0)
                    result = CreateSubTask(0xdb, ped);
                else
                    result = 0;
            }
        } else if (TimerOutOfTime_69e(retargetTimer)) {
            retargetTimer.start = gTimeMs;
            retargetTimer.length = retargetTime;
            retargetTimer.set = true;
            CVector pos = GetSeekPos(ped);
            float d2 = DistSqr2D_69e(EntityPos_69e(ped), pos);
            if (m_pSubTask->GetTaskType() == 0x38a) {
                if (radius3 != 0.0f) {
                    float lim = (radius3 - 1.0) * (radius3 - 1.0);
                    if (d2 < lim) {
                        if (m_pSubTask->MakeAbortable(ped, 1, 0))
                            return CreateSubTask(0x387, ped);
                        goto done;
                    }
                }
                ((CTaskComplexFollowNodeRoute*)m_pSubTask)->Func_69bf60(ped, &pos, radius, radius2, field_24, false);
            } else if (!(*((unsigned char*)m_pSubTask + 0x24) & 0x10)) {
                if (radius3 != 0.0f) {
                    float lim = (radius3 + 1.0) * (radius3 + 1.0);
                    if (lim < d2) {
                        if (m_pSubTask->MakeAbortable(ped, 1, 0))
                            return CreateSubTask(0x38a, ped);
                        goto done;
                    }
                }
                ((CTaskComplexGoToPointAndStandStill*)m_pSubTask)->SetTarget(&pos, radius, radius2, 0);
            }
        done:
            result = m_pSubTask;
        }
    }
    e = entity;
    if (e && e->m_type == 3 && ((CPed*)e)->IsPlayer()) {
        CPed* pl = (CPed*)FindPlayerPed(-1);
        int g = pl->m_playerData->m_nPlayerGroup;
        if (gPedGroups[g].membership.IsMember(ped)) {
            int st = ped->field_534;
            if ((st == 5 || st == 6 || st == 7) && !(((*(unsigned short*)&ped->m_randomSeed) + gFrameCounter) & 0x3fff))
                ped->Say(0x5b, 0, 1.0f, 0, 0, 0);
        }
    }
    return result;
}

// 0x6952f0 target: ??_GCPatrolRoute@@QAEPAXI@Z
CPatrolRoute::~CPatrolRoute() {}

// 0x6967b0
CTask* CTaskSimpleAchieveHeading::Clone() { return new CTaskSimpleAchieveHeading(field_8, field_c, field_10); }

// 0x696b30
CTask* CTaskComplexAvoidOtherPedWhileWandering::Clone() {
    CTaskComplexAvoidOtherPedWhileWandering* p = new CTaskComplexAvoidOtherPedWhileWandering(field_c, &field_1c, field_58);
    if (field_5c & 4) p->field_5c |= 4;
    return p;
}

// ---- 0x69b7e0 .. 0x69eee0 drafts (task factories; init stand-ins are defined above)
extern double g_8a24b0_699;                   // 0x8a24b0
extern int g_948810_699;                      // 0x948810 the game time for a new sub task
extern int g_948814_699;                      // 0x948814 the game time for a repeated sub task
unsigned int* CastBulkCall_7771e0(int, char); // 0x7771e0
// sic: the original also stores bit 3 of the factory's +0x54 flags into +0x24 of the new task
static void SetFlag8_699(CTask* t, unsigned char flags) {
    unsigned char* f = (unsigned char*)t + 0x24;
    *f = (unsigned char)((*f & ~8) | (flags & 8));
}
// 0x69b7e0
CTask* Func_69b7e0(void* self, int type, CPed* ped) {
    char* b = (char*)self;
    unsigned char flags = *(unsigned char*)(b + 0x54);
    CVector pos;
    void* m;
    // shortcut: the original's failed-allocation path for 0x387 writes to address 0x24; not reproduced
    switch (type) {
        case 0x2cf:
            return new CTaskSimpleCarDriveTimed((CVehicle*)ped->field_58c, 2000);
        case 0xf4: {
            m = CTask::operator new(0x40);
            CTaskComplexSequence* seq = m ? ::new (m) CTaskComplexSequence() : 0;
            if (!seq) return 0;
            if (flags & 2)
                seq->AddTask(new CTaskComplexTurnToFaceEntityOrCoord(*(CEntity**)(b + 0xc), g_8a1e20, g_8a23c4_6961));
            m = CTask::operator new(0x20);
            seq->AddTask(m ? (CTask*)::new (m) CTaskSimpleStandStill(100, 0, 0, g_8a251c) : 0);
            return (CTask*)seq;
        }
        case 0xcb:
            m = CTask::operator new(0x20);
            return m ? (CTask*)::new (m) CTaskSimpleStandStill(2000, 0, 0, g_8a251c) : 0;
        case 0xdb:
            return new CTaskSimpleTired(1000);
        case 0x2c0:
            m = CTask::operator new(0x34);
            return m ? (CTask*)::new (m) CTaskComplexLeaveCar(ped->field_58c, 0, 0, 1, 0) : 0;
        case 0x398:
            return new CTaskComplexTurnToFaceEntityOrCoord(*(CEntity**)(b + 0xc), g_8a1e20, g_8a23c4_6961);
        case 0x387: {
            m = CTask::operator new(0x28);
            if (!m) return 0;
            (*(CEntitySeekPosCalculator**)(b + 0x40))->Compute(ped, *(CEntity**)(b + 0xc), &pos);
            CTask* t = (CTask*)::new (m) CTaskComplexGoToPointAndStandStill(*(int*)(b + 0x50), &pos, *(float*)(b + 0x18), *(float*)(b + 0x1c), 0, 0);
            SetFlag8_699(t, flags);
            return t;
        }
        case 0x38a: {
            CVector pos2;
            m = CTask::operator new(0x60);
            if (!m) return 0;
            (*(CEntitySeekPosCalculator**)(b + 0x40))->Compute(ped, *(CEntity**)(b + 0xc), &pos2);
            return (CTask*)::new (m) CTaskComplexFollowNodeRoute(*(int*)(b + 0x50), &pos2, *(float*)(b + 0x18), *(float*)(b + 0x1c), *(float*)(b + 0x24), 0, -1, 1);
        }
        default: // 0x516 and the other ids: no task
            return 0;
    }
}

// 0x69daf0
int CTaskComplexFollowNodeRoute::Func_69daf0(CPed* ped) {
    int r = (intptr_t)CTaskComplexFollowNodeRoute::CreateNextSubTask(ped);
    if (r == 0) {
        CTask* t = (CTask*)((CTaskManager*)((char*)ped->m_intelligence + 4))->GetTaskSecondary(0);
        if (t && t->GetTaskType() == 0x3f9)
            t->MakeAbortable(ped, 1, 0);
    }
    return r;
}

// 0x69db60
void Func_69db60(CTaskComplexFollowNodeRoute* self, CPed* ped) {
    char* b = (char*)self;
    if (*(int*)(b + 0x60) != 0) {
        CTask* t = (CTask*)((CTaskManager*)((char*)ped->m_intelligence + 4))->GetTaskSecondary(0);
        if (!t) {
            if (*(char*)(b + 0x6c) != 0) {
                if (*(char*)(b + 0x6d) != 0) {
                    *(int*)(b + 0x64) = gTimeMs;
                    *(char*)(b + 0x6d) = 0;
                }
                if ((unsigned)(*(int*)(b + 0x68) + *(int*)(b + 0x64)) <= (unsigned)gTimeMs) {
                    int who = *(int*)((char*)ped + 0x5a0 + ped->m_currentWeaponSlot * 0x1c);
                    unsigned int* r = CastBulkCall_7771e0(who, (char)ped->GetCurrentWeaponSkill());
                    if (((r[6] >> 1) & 1) != 0) {
                        *(int*)(b + 0x64) = gTimeMs;
                        *(int*)(b + 0x68) = g_948810_699;
                        *(char*)(b + 0x6c) = 1;
                        CVector zero = {0.0f, 0.0f, 0.0f};
                        CTask* sub = new CTaskSimpleUseGun(*(CEntity**)(b + 0x60), zero, 3, 3, 0);
                        ((CTaskManager*)((char*)ped->m_intelligence + 4))->SetTaskSecondary(sub, 0);
                    }
                }
            }
        } else if (t->GetTaskType() == 0x3f9) {
            if (*(char*)(b + 0x6c) == 0) {
                ((CTaskSimpleUseGun*)self)->Func_63db60(ped, *(CEntity**)(b + 0x60), 3);
            } else {
                if (*(char*)(b + 0x6d) != 0) {
                    *(int*)(b + 0x64) = gTimeMs;
                    *(char*)(b + 0x6d) = 0;
                }
                if ((unsigned)gTimeMs < (unsigned)(*(int*)(b + 0x68) + *(int*)(b + 0x64))) {
                    ((CTaskSimpleUseGun*)self)->Func_63db60(ped, *(CEntity**)(b + 0x60), 3);
                } else if (((CTaskSimpleUseGun*)t)->field_10 == 3) {
                    *(int*)(b + 0x64) = gTimeMs;
                    *(int*)(b + 0x68) = g_948814_699;
                    *(char*)(b + 0x6c) = 1;
                    ((CTaskSimpleUseGun*)self)->Func_63db60(ped, *(CEntity**)(b + 0x60), 6);
                }
            }
        }
    }
    self->ControlSubTask(ped);
}

// 0x69eee0
CTask* Func_69eee0(int type) {
    void* m;
    switch (type) {
        case 6:
            m = CTask::operator new(0x50);
            return m ? (CTask*)::new (m) CTaskComplexWanderCop(4, (unsigned char)RandomRange(0, 8)) : 0;
        case 0x12:
            m = CTask::operator new(0x28);
            return m ? (CTask*)::new (m) CTaskComplexWanderMedic(4, (unsigned char)RandomRange(0, 8), true) : 0;
        case 0x14:
            m = CTask::operator new(0x38);
            return m ? (CTask*)::new (m) CTaskComplexWanderCriminal(4, (unsigned char)RandomRange(0, 8), true) : 0;
        case 0x16:
            m = CTask::operator new(0x3c);
            return m ? (CTask*)::new (m) CTaskComplexWanderProstitute(4, (unsigned char)RandomRange(0, 8), true) : 0;
        default: {
            m = CTask::operator new(0x38);
            if (!m) return 0;
            float f = (float)(unsigned short)Func_853e0c() * g_8a1cf8 * g_8a24b0_699;
            return (CTask*)::new (m) CTaskComplexWanderStandard(4, (unsigned char)((int)(f + 0.5f) & 0xff) /* ROUND, f >= 0 */, true);
        }
    }
}
