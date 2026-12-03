// units.txt row 0x63cd1e-0x63d6f0 (exe bring-up). Placeholder names; fields by offset.
#include <string.h>
#include "Vector.h"
#include "ColSphere.h"
#include "tasks/TaskSimpleClasses.h"
#include "Object.h"
#include "Ped.h"
#include "Vehicle.h"

// Placeholder globals of the fight code (names from the addresses; no evidence for more).
extern void* g_ca5088;      // 0xca5088 init flag: &g_ca508c once set
extern short g_ca508c;      // 0xca508c
extern void* g_ca5094;      // 0xca5094 the CColSphere the fight uses
extern char g_ca4ff4;       // 0xca4ff4
extern float g_ca505c[10];  // 0xca505c: [0..2] -r, [3..5] r (box), [6..8] 0, [9] r
extern double g_8a17c8;     // 0x8a17c8 (x 0.5-ish scale; name from address)
extern float g_8a22c0;      // 0x8a22c0
extern float g_8a2408;      // 0x8a2408
extern float g_8b84c0;      // 0x8b84c0 (distance threshold, name from address)

// callees (this-call with the object in ecx). MSVC rejects __thiscall on free functions, so each one is a
// wrapper that calls the address through a __thiscall pointer type; names come from the addresses.
static inline float Func_63bfa0(void* self, void* ped) { return ((float (__thiscall*)(void*, void*))0x63bfa0)(self, ped); }
static inline void Func_5537f0(void* self) { ((void (__thiscall*)(void*))0x5537f0)(self); }
static inline void Func_553b20(void* self, float fx, float fy, float fz, float px, float py, float pz, int turn) {
    ((void (__thiscall*)(void*, float, float, float, float, float, float, int))0x553b20)(self, fx, fy, fz, px, py, pz, turn);
}
static inline void Func_5b7ee0(void* self, float f, void* pos, void* normal, void* by, int type) {
    ((void (__thiscall*)(void*, float, void*, void*, void*, int))0x5b7ee0)(self, f, pos, normal, by, type);
}
static inline void Func_4f1c70(void* self, int ev) { ((void (__thiscall*)(void*, int))0x4f1c70)(self, ev); }
static inline void Func_4ed9e0(void* self, int ev, float a, float b, void* c, int d, int f, int g) {
    ((void (__thiscall*)(void*, int, float, float, void*, int, int, int))0x4ed9e0)(self, ev, a, b, c, d, f, g);
}
static inline void Func_4a5cc0(void* self, void* pos, void* n, int k) { ((void (__thiscall*)(void*, void*, void*, int))0x4a5cc0)(self, pos, n, k); }
bool Func_54d790();                                                            // 0x54d790 (unit_5483f0.cpp; this in ecx is ignored)
static inline void Func_600510(void* self, void* pos, int a, int b) { ((void (__thiscall*)(void*, void*, int, int))0x600510)(self, pos, a, b); }
static inline bool Func_5fbea0(void* self) { return ((bool (__thiscall*)(void*))0x5fbea0)(self); }
static inline bool Func_5fb9a0(void* self) { return ((bool (__thiscall*)(void*))0x5fb9a0)(self); }
static inline void* Func_6adb90(void* self) { return ((void* (__thiscall*)(void*))0x6adb90)(self); }
extern double g_8a1fc0;     // 0x8a1fc0
extern double g_8a2238;     // 0x8a2238
extern double g_8a1fb0;     // 0x8a1fb0
extern double g_8a1fb8;     // 0x8a1fb8
extern double g_8a1fa8;     // 0x8a1fa8
extern double g_8a1df8;     // 0x8a1df8
extern float g_8a3610;      // 0x8a3610
extern float g_8a23dc;      // 0x8a23dc
extern float g_ca5024;      // 0xca5024

extern char gFx_b125e0[]; // 0xb125e0
extern int g_ca4744[]; // 0xca4744 sounds by (+0x24, +0x25)
// 0x63cd20
// Draft: the object branch (ApplyForce on obj, vcall slot 4 + 0x5537f0) is transcribed from the asm;
// the sound index and tail calls use field_24/field_25 of this and the ped's weapon table (stride 28).
void CTaskSimpleFight::Func_63cd20(CPed* ped, CEntity* obj, CVector* pos, CVector* normal, unsigned char a, unsigned char b) {
    CVector n = *normal;
    unsigned char* o = (unsigned char*)obj;
    float scale = (float)(Func_63bfa0(this, ped) * g_8a17c8);
    if (o[0x144] < 200 && !(o[0x40] & 4) && !(g_8b84c0 <= *(float*)((char*)((CObject*)obj)->m_objectData + 0x18))) {
        unsigned flags = *(unsigned*)(o + 0x1c);
        char* ci = (char*)((CObject*)obj)->m_objectData;
        if (((flags & 4) || (flags & 0x40000)) && !(0.0f < *(float*)(ci + 0x14))) {
            typedef void (__thiscall *VFn)(void*, int);
            ((VFn)(*(void***)obj)[4])(obj, 0);
            Func_5537f0(obj);
        }
        flags = *(unsigned*)(o + 0x1c);
        if (!(flags & 4) && !(flags & 0x40000)) {
            float k = (o[0x40] & 0x80) ? g_8a2408 : g_8a22c0;
            char* pbp = (*(char **)&obj->m_matrix) ? (*(char **)&obj->m_matrix) + 0x30 : (char*)obj + 4;
            float* pb = (float*)pbp;
            Func_553b20(obj, (float)(k * n.x), (float)(k * n.y), (float)(k * n.z),
                        pos->x - pb[0], pos->y - pb[1], pos->z - pb[2], 1);
        }
    }
    int idx = (*(signed char*)&ped->m_currentWeaponSlot);
    int weapon = *(int*)((char*)ped + 0x5a0 + idx * 28);
    Func_5b7ee0(obj, scale, pos, &n, ped, weapon);
    idx = (*(signed char*)&ped->m_currentWeaponSlot);
    if (*(int*)((char*)ped + 0x5a0 + idx * 28) == 9) Func_4f1c70((char*)ped + 0x394, 0x9b);
    int sound = g_ca4744[(*(signed char*)&this->field_25) + (*(signed char*)&this->field_24) * 0x22];
    Func_4ed9e0((char*)ped + 0x138, sound, 0.0f, 1.0f, obj, b, 0, 0);
    Func_4a5cc0((void*)gFx_b125e0, pos, &n, 4);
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
    g_ca505c[9] = radius;
    g_ca505c[6] = g_ca505c[7] = g_ca505c[8] = 0.0f;
    radius = -radius;
    g_ca505c[0] = g_ca505c[1] = g_ca505c[2] = radius;
    radius = -radius;
    g_ca505c[3] = g_ca505c[4] = g_ca505c[5] = radius;
}

// 0x63d030
// Draft: branch structure follows the asm; float temporaries are named by role. Parts marked
// "unsure" are read from the asm but not checked against the original's float order yet.
bool CTaskSimpleFight::Func_63d030(CPed* ped) {
    if (!Func_54d790()) return false;
    char* self = (char*)this;
    char* ped_c = (char*)ped;
    CVector origin = {0.0f, 0.0f, 0.0f};
    float row = *(float*)(0xca4944 + ((*(signed char*)&this->field_24) - 4) * 0x88);
    float reachLo = (float)(g_8a1fc0 + (row + g_ca5024));   // [ebp-0x18]
    float reachHi = (float)((row + g_ca5024) + g_8a2238);   // [ebp-0x10]
    CReferenced* target = this->field_18;

    if (target) {
        if ((*((unsigned char*)target + 0x36) & 7) != 3) { // 3: a ped; the rest of the use is CPed fields
            return target == (*(CReferenced **)&ped->field_568);
        }
        Func_600510(target, &origin, 3, 0);
        if (Func_5fbea0(target)) {
            char* p = (*(char **)&ped->m_matrix) ? (*(char **)&ped->m_matrix) + 0x30 : ped_c + 0x4;
            if (((float*)p)[2] - (float)g_8a1fc0 > 0.0f) {          // unsure: sign test on the ped's z
                if (!(((CPed*)target)->field_46c & 0x4000000)) return false;
                reachHi = (float)(reachHi - g_8a2238);
            }
        }
        char* e = (char*)Func_6adb90((char*)((CPed*)target)->m_intelligence + 4);
        if (e && *(char**)(e + 0x14)) {                              // unsure: vcall slot 4 == 0xcf part omitted
            char* inner = *(char**)(e + 0x14);
            float a = *(float*)(e + 0x20);
            float b = *(float*)(inner + 0x10);
            if (!(b <= a)) return false;
        }
    } else {
        // no target: search path (asm 63d264..)
        if (!Func_5fb9a0(ped)) return false;
    }

    // Candidate loop over the 16 entries of ped->0x47c->0x130 (asm 63d2a0..63d46e). Shape only.
    char* list = (*(char **)&ped->m_intelligence) + 0x130;
    char* best = nullptr;
    float bestDist = reachHi;
    for (int i = 0; i < 16; i++) {
        char* cand = *(char**)(list + i * 4);
        if (!cand) continue;
        Func_600510(cand, &origin, 3, 0);
        if (cand != nullptr && reachLo < bestDist) {                 // unsure: the real comparisons
            best = cand;
            bestDist = reachLo;
        }
    }
    if (best) {
        ped->field_55c = bestDist;   // asm 63d47a: store the chosen distance
        return true;
    }
    char* t2 = (*(char **)&ped->field_568);
    if (t2 && (*((unsigned char*)t2 + 0x36) & 7) == 2 && ((CVehicle*)t2)->m_nVehicleType == 0) return true;
    return false;
}

// 0x63d4c0
void CTaskSimpleFight::Func_63d4c0(void* assoc, void* task) {
    CTaskSimpleFight* t = (CTaskSimpleFight*)task;
    if (t->field_1c == (CUnk_4d8050*)assoc) {
        t->field_1c = 0;
    } else if (t->field_20 == (CUnk_4d8050*)assoc) {
        t->field_20 = 0;
    }
    if (*(short*)((char*)assoc + 0x2c) == 0x2f) t->field_8 = 1;
    if (t->field_20 == 0) {
        char m = t->field_27;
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
