// units.txt row 0x63cd1e-0x63d6f0 (exe bring-up). Placeholder names; fields by offset.
#include <string.h>
#include "DataGlobals.h"
#include "RdataConsts.h"
#include "PedIntelligence.h"
#include "Vector.h"
#include "FxManager.h"
#include "ColSphere.h"
#include "ColModel.h"
#include "tasks/TaskSimpleClasses.h"
#include "Object.h"
#include "ObjectInfo.h"
#include "Ped.h"
#include "Vehicle.h"

// Placeholder globals of the fight code (names from the addresses; no evidence for more).
extern void* g_ca5088;     // 0xca5088 init flag: &g_ca508c once set
extern short g_ca508c;     // 0xca508c
extern void* g_ca5094;     // 0xca5094 the CColSphere the fight uses
extern char g_ca4ff4;      // 0xca4ff4
extern CColModel gColModel_ca505c; // 0xca505c (the col model owner's type; the fight writes its bound box and sphere)
extern float g_8a2408;     // 0x8a2408
extern float g_8b84c0;     // 0x8b84c0 (distance threshold, name from address)

// callees (this-call with the object in ecx). MSVC rejects __thiscall on free functions, so each one is a
// wrapper that calls the address through a __thiscall pointer type; names come from the addresses.
static inline void Func_5537f0(CEntity* self) { ((void(__thiscall*)(void*))0x5537f0)(((void*)self)); }
static inline void Func_553b20(CEntity* self, float fx, float fy, float fz, float px, float py, float pz, int turn) {
    ((void(__thiscall*)(void*, float, float, float, float, float, float, int))0x553b20)(((void*)self), fx, fy, fz, px, py, pz, turn);
}
static inline void Func_5b7ee0(CEntity* self, float f, CVector* pos, CVector* normal, CPed* by, int type) {
    ((void(__thiscall*)(void*, float, void*, void*, void*, int))0x5b7ee0)(((void*)self), f, ((void*)pos), ((void*)normal), ((void*)by), type);
}
static inline void Func_4f1c70(void* self, int ev) { ((void(__thiscall*)(void*, int))0x4f1c70)(self, ev); }
static inline void Func_4ed9e0(void* self, int ev, float a, float b, CEntity* c, int d, int f, int g) {
    ((void(__thiscall*)(void*, int, float, float, void*, int, int, int))0x4ed9e0)(self, ev, a, b, ((void*)c), d, f, g);
}
bool Func_54d790(); // 0x54d790 (unit_5483f0.cpp; this in ecx is ignored)
static inline void GetBonePosition(CEntity* self, CVector* pos, int a, int b) { ((void(__thiscall*)(void*, void*, int, int))0x600510)(((void*)self), ((void*)pos), a, b); }
static inline bool Func_5fbea0(CEntity* self) { return ((bool(__thiscall*)(void*))0x5fbea0)(((void*)self)); }
static inline bool IsPlayer(CPed* self) { return ((bool(__thiscall*)(void*))0x5fb9a0)(((void*)self)); }
static inline void* GetSimplestActiveTask(void* self) { return ((void*(__thiscall*)(void*))0x6adb90)(self); }
extern float g_8a23dc;  // 0x8a23dc
extern float g_ca5024;  // 0xca5024

extern int g_ca4744[];    // 0xca4744 sounds by (+0x24, +0x25)
extern float g_ca4944[];  // 0xca4944 table of 0x88-byte rows; the fight reads the first float of the row
// 0x63cd20
// Draft: the object branch (ApplyForce on obj, vcall slot 4 + 0x5537f0) is transcribed from the asm;
// the sound index and tail calls use field_24/field_25 of this and the ped's weapon table (stride 28).
void CTaskSimpleFight::Func_63cd20(CPed* ped, CEntity* obj, CVector* pos, CVector* normal, unsigned char a, unsigned char b) {
    CVector n = *normal;
    CEntity* o = obj;
    float scale = (float)(this->Func_63bfa0(ped) * g_8a17c8);
    if (((CObject*)o)->m_damageEffect < 200 && !(((CPhysical*)o)->m_physicalFlags & 4) && !(g_8b84c0 <= ((CObject*)obj)->m_objectData->colDamageMultiplier)) {
        unsigned flags = obj->m_flags;
        CObjectInfo* ci = ((CObject*)obj)->m_objectData;
        if (((flags & 4) || (flags & 0x40000)) && !(0.0f < ci->uprootLimit)) {
            typedef void(__thiscall * VFn)(void*, int);
            ((VFn)(*(void***)obj)[4])(obj, 0);
            Func_5537f0(obj);
        }
        flags = obj->m_flags;
        if (!(flags & 4) && !(flags & 0x40000)) {
            float k = (((CPhysical*)o)->m_physicalFlags & 0x80) ? g_8a2408 : g_8a22c0;
            CVector* pb = obj->m_matrix ? &obj->m_matrix->pos : obj->m_placement.GetPos();
            Func_553b20(obj, (float)(k * n.x), (float)(k * n.y), (float)(k * n.z),
                        pos->x - pb->x, pos->y - pb->y, pos->z - pb->z, 1);
        }
    }
    int idx = ped->m_currentWeaponSlot;
    int weapon = ped->m_weapons[idx].type;
    Func_5b7ee0(obj, scale, pos, &n, ped, weapon);
    idx = ped->m_currentWeaponSlot;
    if (ped->m_weapons[idx].type == 9) Func_4f1c70(&ped->m_weaponAudio, 0x9b);
    int sound = g_ca4744[this->field_25 + this->m_nComboSet * 0x22];
    Func_4ed9e0(&ped->m_audio, sound, 0.0f, 1.0f, obj, b, 0, 0);
    gFx.Func_4a5cc0(pos, &n, 4);
    (void)a;
}

// 0x63cf50
void CTaskSimpleFight::Func_63cf50(float radius) {
    if (g_ca5088 == 0) {
        g_ca5088 = &g_ca508c;
        g_ca5094 = &g_ca4ff4;
        g_ca508c = 1;
    }
    CVector c = {0.0f, 0.0f, 0.0f};
    ((CColSphere*)g_ca5094)->Set_41aa80(radius, c, 0, 0, 0xff);
    gColModel_ca505c.m_boundSphereRadius = radius;
    gColModel_ca505c.m_boundSphereCenter.x = gColModel_ca505c.m_boundSphereCenter.y = gColModel_ca505c.m_boundSphereCenter.z = 0.0f;
    radius = -radius;
    gColModel_ca505c.m_vecMin.x = gColModel_ca505c.m_vecMin.y = gColModel_ca505c.m_vecMin.z = radius;
    radius = -radius;
    gColModel_ca505c.m_vecMax.x = gColModel_ca505c.m_vecMax.y = gColModel_ca505c.m_vecMax.z = radius;
}

// 0x63d030
// Draft: branch structure follows the asm; float temporaries are named by role. Parts marked
// "unsure" are read from the asm but not checked against the original's float order yet.
bool CTaskSimpleFight::Func_63d030(CPed* ped) {
    if (!Func_54d790()) return false;
    CPed* ped_c = ped;
    CVector origin = {0.0f, 0.0f, 0.0f};
    float row = g_ca4944[(this->m_nComboSet - 4) * 0x22];
    float reachLo = (float)(g_8a1fc0 + (row + g_ca5024)); // [ebp-0x18]
    float reachHi = (float)((row + g_ca5024) + g_8a2238); // [ebp-0x10]
    CEntity* target = this->m_pTargetEntity;

    if (target) {
        if ((target->m_typeStatus & 7) != 3) { // 3: a ped; the rest of the use is CPed fields
            return target == ((ped->m_standingOnEntity));
        }
        GetBonePosition(target, &origin, 3, 0);
        if (Func_5fbea0(target)) {
            CVector* p = ped->m_matrix ? &ped->m_matrix->pos : ped_c->m_placement.GetPos();
            if (p->z - (float)g_8a1fc0 > 0.0f) { // unsure: sign test on the ped's z
                if (!(((CPed*)target)->m_nPedFlags & 0x4000000)) return false;
                reachHi = (float)(reachHi - g_8a2238);
            }
        }
        char* e = (char*)GetSimplestActiveTask(&((CPed*)target)->m_intelligence->m_TaskMgr);
        if (e && *(char**)(e + 0x14)) { // unsure: vcall slot 4 == 0xcf part omitted
            char* inner = *(char**)(e + 0x14);
            float a = *(float*)(e + 0x20);
            float b = *(float*)(inner + 0x10);
            if (!(b <= a)) return false;
        }
    } else {
        // no target: search path (asm 63d264..)
        if (!IsPlayer(ped)) return false;
    }

    // Candidate loop over the 16 entries of ped->0x47c->0x130 (asm 63d2a0..63d46e). Shape only.
    CEntity** list = ped->m_intelligence->m_pedScanner.m_apEntities;
    CEntity* best = (CEntity*)nullptr;
    float bestDist = reachHi;
    for (int i = 0; i < 16; i++) {
        CEntity* cand = list[i];
        if (!cand) continue;
        GetBonePosition(cand, &origin, 3, 0);
        if (cand != nullptr && reachLo < bestDist) { // unsure: the real comparisons
            best = cand;
            bestDist = reachLo;
        }
    }
    if (best) {
        ped->m_fAimingRotation = bestDist; // asm 63d47a: store the chosen distance
        return true;
    }
    CEntity* t2 = ped->m_standingOnEntity;
    if (t2 && (t2->m_typeStatus & 7) == 2 && ((CVehicle*)t2)->m_nVehicleType == 0) return true;
    return false;
}

// 0x63d4c0
void CTaskSimpleFight::Func_63d4c0(void* assoc, void* task) {
    CTaskSimpleFight* t = (CTaskSimpleFight*)task;
    if (t->field_1c == (CAnimBlendAssociation*)assoc) {
        t->field_1c = 0;
    } else if (t->field_20 == (CAnimBlendAssociation*)assoc) {
        t->field_20 = 0;
    }
    if (((CAnimBlendAssociation*)assoc)->animId == 0x2f) t->field_8 = 1;
    if (t->field_20 == 0) {
        char m = t->m_nLastCommand;
        if (m == 0x10 || m == 0x11 || m == 0xf || m == 1) t->field_8 = 1;
    }
}

// melee skill (anim style) index from WEAPON.DAT names; unknown names are unarmed (4)
// 0x63d510
int GetMeleeSkill(const char* s) {
    if (!strcmp(s, "UNARMED")) return 4;
    if (!strcmp(s, "BBALLBAT")) return 8;
    if (!strcmp(s, "KNIFE")) return 9;
    if (!strcmp(s, "GOLFCLUB")) return 10;
    if (!strcmp(s, "SWORD")) return 0xb;
    if (!strcmp(s, "CHAINSAW")) return 0xc;
    if (!strcmp(s, "DILDO")) return 0xd;
    if (!strcmp(s, "FLOWERS")) return 0xe;
    return 4;
}
