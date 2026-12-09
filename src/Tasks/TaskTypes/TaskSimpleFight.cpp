// units.txt row 0x63cd1e-0x63d6f0 (exe bring-up). Placeholder names; fields by offset.
#include <string.h>
#include <math.h>
#include "DataGlobals.h"
#include "RdataConsts.h"
#include "PedIntelligence.h"
#include "Vector.h"
#include "FxManager.h"
#include "ColSphere.h"
#include "ColModel.h"
#include "ColData.h"
#include "tasks/TaskSimpleClasses.h"
#include "Object.h"
#include "ObjectInfo.h"
#include "Ped.h"
#include "Vehicle.h"
#include "AnimBlendAssoc.h"
#include "TaskManager.h"
#include "MeleeCombo.h"

// Placeholder globals of the fight code (names from the addresses; no evidence for more).
CColSphere gFightSphere_ca4ff4; // 0xca4ff4 the sphere of the fight's col model (gColModel_ca505c -> gColData_ca508c)
extern CColData gColData_ca508c; // 0xca508c (Tasks/TaskTypes/TaskComplexKillPedSubTasks.cpp)
extern CColModel gColModel_ca505c; // 0xca505c (the col model owner's type; the fight writes its bound box and sphere)

// callees (this-call with the object in ecx): member calls on the class that declares the address.
static inline void Func_5537f0(CEntity* self) { ((CPhysical*)self)->AddToMovingList(); }
static inline void Func_553b20(CEntity* self, float fx, float fy, float fz, float px, float py, float pz, int turn) {
    CVector f = CVector(fx, fy, fz);
    CVector p = CVector(px, py, pz);
    ((CPhysical*)self)->ApplyForce(f, p, turn != 0);
}
static inline void Func_5b7ee0(CEntity* self, float f, CVector* pos, CVector* normal, CPed* by, int type) {
    ((CObject*)self)->TakeDamage(f, pos, normal, by, type);
}
bool Func_54d790(); // 0x54d790 (Pad.cpp; this in ecx is ignored)
static inline void GetBonePosition(CEntity* self, CVector* pos, int a, int b) { ((CPed*)self)->GetBonePosition_600510(pos, a, b != 0); }
// 0x5fbea0 is CPed::IsAlive (Ped.h); the caller tests the target as a ped (see the type test above)
static inline bool Func_5fbea0(CEntity* self) { return ((CPed*)self)->IsAlive(); }
static inline bool IsPlayer(CPed* self) { return self->IsPlayer(); }

int gSounds[109]; // 0xca4744 sounds by (+0x24, +0x25)
// 0x63cd20
// Draft: the object branch (ApplyForce on obj, vcall slot 4 + 0x5537f0) is transcribed from the asm;
// the sound index and tail calls use field_24/field_25 of this and the ped's weapon table (stride 28).
void CTaskSimpleFight::Func_63cd20(CPed* ped, CEntity* obj, CVector* pos, CVector* normal, unsigned char a, unsigned char b) {
    CVector n = *normal;
    CEntity* o = obj;
    float scale = (float)(this->Func_63bfa0(ped) * 10.0);
    if (((CObject*)o)->m_damageEffect < 200 && !(((CPhysical*)o)->m_physicalFlags & 4) && !(99.9f <= ((CObject*)obj)->m_objectData->colDamageMultiplier)) {
        unsigned flags = obj->m_flags;
        CObjectInfo* ci = ((CObject*)obj)->m_objectData;
        if (((flags & 4) || (flags & 0x40000)) && !(0.0f < ci->uprootLimit)) {
            obj->SetIsStatic(0);
            Func_5537f0(obj);
        }
        flags = obj->m_flags;
        if (!(flags & 4) && !(flags & 0x40000)) {
            float k = (((CPhysical*)o)->m_physicalFlags & 0x80) ? -0.1f : -0.5f;
            CVector* pb = obj->m_matrix ? &obj->m_matrix->pos : obj->m_placement.GetPos();
            Func_553b20(obj, (float)(k * n.x), (float)(k * n.y), (float)(k * n.z),
                        pos->x - pb->x, pos->y - pb->y, pos->z - pb->z, 1);
        }
    }
    int idx = ped->m_currentWeaponSlot;
    int weapon = ped->m_weapons[idx].type;
    Func_5b7ee0(obj, scale, pos, &n, ped, weapon);
    idx = ped->m_currentWeaponSlot;
    if (ped->m_weapons[idx].type == 9) ped->m_weaponAudio.Func_4f1c70(0x9b);
    int sound = gSounds[this->combo_move + this->m_nComboSet * 0x22];
    ped->m_audio.Func_4ed9e0(sound, 0.0f, 1.0f, obj, b, 0, 0);
    gFx.Func_4a5cc0(pos, &n, 4);
    (void)a;
}

// 0x63cf50
void CTaskSimpleFight::Func_63cf50(float radius) {
    if (gColModel_ca505c.m_pColData == 0) {
        gColModel_ca505c.m_pColData = &gColData_ca508c;
        gColData_ca508c.m_pSpheres = &gFightSphere_ca4ff4;
        gColData_ca508c.m_nNumSpheres = 1;
    }
    CVector c = CVector(0.0f, 0.0f, 0.0f);
    gColData_ca508c.m_pSpheres->Set_41aa80(radius, c, 0, 0, 0xff);
    gColModel_ca505c.m_boundSphere.m_radius = radius;
    gColModel_ca505c.m_boundSphere.m_center.x = gColModel_ca505c.m_boundSphere.m_center.y = gColModel_ca505c.m_boundSphere.m_center.z = 0.0f;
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
    CVector origin = CVector(0.0f, 0.0f, 0.0f);
    float row = gMeleeCombos[this->m_nComboSet - 4].radius[3];
    float reachLo = (float)(0.20000000298023224 + (row + gMeleeLevels_ca5008[2][1])); // [ebp-0x18]
    float reachHi = (float)((row + gMeleeLevels_ca5008[2][1]) + 0.4000000059604645); // [ebp-0x10]
    CEntity* target = this->m_pTargetEntity;

    if (target) {
        if ((target->m_typeStatus & 7) != 3) { // 3: a ped; the rest of the use is CPed fields
            return target == ((ped->m_standingOnEntity));
        }
        GetBonePosition(target, &origin, 3, 0);
        if (Func_5fbea0(target)) {
            CVector* p = ped->m_matrix ? &ped->m_matrix->pos : ped_c->m_placement.GetPos();
            if (p->z - (float)0.20000000298023224 > 0.0f) { // unsure: sign test on the ped's z
                if (!(((CPed*)target)->m_nPedFlags & 0x4000000)) return false;
                reachHi = (float)(reachHi - 0.4000000059604645);
            }
        }
        CTask* e = ((CPed*)target)->m_intelligence->m_TaskMgr.GetSimplestActiveTask();
        if (e && e->GetTaskType() == 0xcf && ((CTaskSimpleFall*)e)->m_pAnim) { // 0xcf: CTaskSimpleFall
            CAnimBlendAssociation* anim = ((CTaskSimpleFall*)e)->m_pAnim;
            if (!(anim->hier->totalTime <= anim->currentTime)) return false;
        }
        // 63d148: a target without a matrix gets one (asm 63d14b..63d15f: the matrix, then the placement's update)
        if (!target->m_matrix) {
            target->AllocateMatrix();                              // 0x560570 (ecx = target)
            target->m_placement.UpdateMatrix(target->m_matrix);    // 0x5600f0
        }
        // 63d164..63d1cd: unsure: the float order of this test is not checked yet (dot with the target's matrix rows)
        CVector* tp = target->m_matrix ? &target->m_matrix->pos : target->m_placement.GetPos();
        CVector* pp = ped->m_matrix ? &ped->m_matrix->pos : ped->m_placement.GetPos();
        float dx = tp->x - pp->x;
        float dy = tp->y - pp->y;
        float dz = tp->z - pp->z;
        if (!(dx * dx + dy * dy + dz * dz < reachHi)) return false; // 63d1cd: jne 63d25c = return false
        target->GetMatrix();                                       // 0x410120 (ecx = target); the result is not used here
        // 63d1d8..63d23d: the same vectors again against reachLo
        tp = target->m_matrix ? &target->m_matrix->pos : target->m_placement.GetPos();
        pp = ped->m_matrix ? &ped->m_matrix->pos : ped->m_placement.GetPos();
        dx = tp->x - pp->x;
        dy = tp->y - pp->y;
        dz = tp->z - pp->z;
        if (dx * dx + dy * dy + dz * dz < reachLo) return true;     // 63d23f: al = 1
        return false;                                              // 63d25c with ecx = target: return false
    } else {
        // no target: search path (asm 63d264..)
        if (!IsPlayer(ped)) return false;
    }

    // Candidate loop over the 16 entries of ped->0x47c->0x130 (asm 63d2a0..63d46e). Shape only.
    CEntity** list = ped->m_intelligence->m_pedScanner.m_apEntities;
    CEntity* best = (CEntity*)nullptr;
    float bestDist = reachHi;
    float bestAngle = 0.0f;                                  // [ebp-0x24]
    for (int i = 0; i < 16; i++) {
        CEntity* cand = list[i];
        if (!cand) continue;
        GetBonePosition(cand, &origin, 3, 0);                // 63d2b8: 0x600510 (origin = bone position)
        if (((CPed*)cand)->m_pedState != 0x37) {             // 63d2bd: a cand of state 0x37 skips the height test
            CVector* hp = ped->GetPosition();                // 63d2ce: 0x404b30 (ecx = ped)
            if (!(hp->z - 0.20000000298023224 > origin.z)) continue; // unsure: the sign and the operands
        }
        CVector* cp = cand->m_matrix ? &cand->m_matrix->pos : cand->m_placement.GetPos(); // 63d2ea..63d2f4
        CVector* pp = ped->GetPosition();                    // 63d2fa: 0x404b30 (ecx = ped), second call
        float dx = cp->x - pp->x;                            // unsure: asm stores these to [ebp-0x40..-0x38]
        float dy = cp->y - pp->y;
        float dz = cp->z - pp->z;
        float dist2 = dx * dx + dy * dy + dz * dz;           // unsure: asm tests a dot with cand's matrix rows
        if (!(dist2 < reachHi)) continue;                    // 63d352: unsure bound
        if (!(dist2 < reachLo)) continue;                    // 63d384: unsure bound
        float angle = (float)atan2((double)dy, (double)dx);  // 63d390: 0x8547ea (x87 operands, order unsure)
        if (!best || dist2 < bestDist) {                     // 63d3fb..63d408: unsure comparison
            best = cand;
            bestDist = dist2;
            bestAngle = angle;
        }
    }
    if (best) {
        ped->m_fAimingRotation = bestAngle; // 63d47a: [ebx+0x55c] = the angle
        return true;
    }
    CEntity* t2 = ped->m_standingOnEntity;
    // 63d48e..63d4a3 (sic: the test is the word at +0x590 of the vehicle, not a type; name not known yet)
    if (t2 && (t2->m_typeStatus & 7) == 2 && ((CVehicle*)t2)->m_nVehicleType == 0) return true;
    return false;
}

// 0x63d4c0
void CTaskSimpleFight::Func_63d4c0(CAnimBlendAssociation* assoc, void* task) {
    CTaskSimpleFight* t = (CTaskSimpleFight*)task;
    if (t->attack_anim == assoc) {
        t->attack_anim = 0;
    } else if (t->stance_anim == assoc) {
        t->stance_anim = 0;
    }
    if (assoc->animId == 0x2f) t->field_8 = 1;
    if (t->stance_anim == 0) {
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
