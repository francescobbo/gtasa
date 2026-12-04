#include "Vehicle.h"
#include <windows.h>
#include "DraftArg.h"
#include "PlayerData.h"
#include "Membership.h"
#include "IntelView.h"
#include "TaskMgr.h"
#include "Intel.h"
#include "Camera.h"
#include "Weapon.h"
#include "PedGroup.h"
#include "PedIntelligence.h"
#include "EventGroup.h"
#include "events/EventClasses.h"
#include "tasks/TaskComplexClasses.h"
#include "Task.h"
#include "Pad.h"
#include <string.h>
#include <stdio.h>
#include <math.h>
#include "PlayerPed.h"
#include <new>

// Unit 0x627771-0x62d160 (no RTTI): player ped move anims and player setup. objmap puts 0x624f50-0x62d160
// in one object with CPlayerPed, so this may be part of Entity/Ped/PlayerPed.cpp.
char* PedPoolNew();                 // 0x600990 (CPed::operator new: a ped pool slot)
void WorldAdd(void* e);             // 0x57c410
extern char gPlayers_62a[2][0x190]; // 0xc100d0
struct CPlayerDataCtor_62a {
    void Construct(); // 0x564830 (CPlayerPedData, player info + 4)
};
struct CPedGroupMembers_62a {
    void SetLeader(void* ped); // 0x617570 (group + 8)
};
struct CPedGroupIntel_62a {
    void SetDefaultTaskAllocatorType(int t); // 0x617720 (group + 0x30)
};
extern char gPlayersD_62a[2][0x190];                                                          // 0xc100d0
extern char gPedGroups_c96780[8][0x2d4];                                                      // 0xc96780
extern int gPlayerIdleAnimBlock_c98f94;                                                       // 0xc98f94
int GetAnimBlockIndex(const char* name);                                                      // 0x4ddac0
int AddPedGroup();                                                                            // 0x6173e0
float GetPlayerMaxHealth_62a(int stat);                                                       // 0x570260 (from stat 9)
extern "C" __declspec(noreturn) void __cdecl gta_missing_at(unsigned addr, const char* what); // runtime.c
struct CAssoc_627 {                                                                           // CAnimBlendAssociation (see unit_4d8050.cpp)
    void* vtbl;
    void* link[2];
    short numNodes, groupId;
    void* nodes;
    char* hier;
    float blendAmount, blendDelta, currentTime, speed, timeStep;
    short animId;
    unsigned short flags;
    void SetCurrentTime(float t);                 // 0x4d8c70
    void SetFinishCallback(void* cb, void* data); // 0x4d8df0 (ret 8)
};
CAssoc_627* GetAssociation(void* clump, int id);                                                                                                           // 0x4e07c0
void UpdateRunningStats_627();                                                                                                                             // 0x5732c0
CAssoc_627* AddAnim(void* clump, int group, int id);                                                                                                       // 0x4ddc10
CAssoc_627* BlendAnimation(void* clump, int group, int id, float delta);                                                                                   // 0x4de870
extern unsigned g_c0fd74_627;                                                                                                                              // 0xc0fd74: game time (ms)
extern char g_9e0c9f_627;                                                                                                                                  // 0x9e0c9f
extern float gTimeScale;                                                                                                                                   // 0xc0fd58
extern char gCams[];                                                                                                                                       // 0xbfc5c8 (0x238 each; +0 mode word)
extern float g_945c58_627;                                                                                                                                 // 0x945c58 (1.0f; the pad turn anim speed is scaled by it)
void* Func_5fba50(void* assoc, void* ped);                                                                                                                 // 0x5fba50 anim finish callback (ResetTurnSpeed, returns the ped)
void Func_5731f0();                                                                                                                                        // 0x5731f0 (sprint stat)
int Func_5bc0b0();                                                                                                                                         // 0x5bc0b0
CEntity* Func_5831a0(CVector centre, float radius, CEntity* ignore, bool buildings, bool vehicles, bool peds, bool objects, bool dummies, bool checkTime); // 0x5831a0
struct CIntelView_627_61d350 {
    CTask* Func_61d350(); // 0x61d350 (on the ped intelligence)
};
extern unsigned char gActiveCam; // 0xbfc4a1
struct CAnimAssociationDelete_627 {
    virtual void DeletingDestructor(unsigned flags);
};
static void DeleteAssociation_627(CAssoc_627* association) {
    reinterpret_cast<CAnimAssociationDelete_627*>(association)->DeletingDestructor(1);
}

// Player movement animation branches needed by the intro and ordinary on-foot movement.
// 0x627780
void CPlayerPed::Func_627780() {
    void*& clump = this->m_rwObject;
    CAssoc_627* walk = GetAssociation(clump, 0);
    CAssoc_627* run = GetAssociation(clump, 1);
    CAssoc_627* sprint = GetAssociation(clump, 2);
    CAssoc_627* a5 = GetAssociation(clump, 5);
    CAssoc_627* idle = GetAssociation(clump, 3);
    CAssoc_627* a6 = GetAssociation(clump, 6);
    CAssoc_627* a7 = GetAssociation(clump, 7);
    CAssoc_627* a89 = GetAssociation(clump, 0x89);
    CAssoc_627* a8a = GetAssociation(clump, 0x8a);
    CAssoc_627* a10 = GetAssociation(clump, 10);
    CPlayerPedData* pd = this->m_playerData;
    int& moveState = this->field_534;
    if (this->field_470 & 1) {
        if (walk) walk->SetCurrentTime(0.0f);
        if (run) run->SetCurrentTime(0.0f);
        if (sprint) sprint->SetCurrentTime(0.0f);
        this->field_470 &= ~1u;
    }
    if ((a6 && (a6->flags & 1)) || (a7 && (a7->flags & 1))) {
        // anim 6/7 playing
        moveState = 6;
        if (a6 && !(a6->flags & 1) && a6->currentTime < *(float*)(a6->hier + 0x10))
            a6->flags |= 1;
        goto tail;
    }
    if ((a6 && a6->blendDelta >= 0.0f) || (a7 && a7->blendDelta >= 0.0f)) {
        // anim 6/7 blending in: fade it out and blend the idle anim in
        if (a6) {
            a6->flags |= 4;
            a6->blendAmount = 0.0f;
            a6->blendDelta = -8.0f;
        } else if (a7) {
            a7->flags |= 4;
            a7->blendAmount = 0.0f;
            a7->blendDelta = -8.0f;
        }
        ((CPed*)this)->ResetTurnSpeed();
        if (!idle)
            idle = BlendAnimation(clump, this->m_animGroup, 3, 8.0f);
        idle->blendAmount = 0.0f;
        idle->blendDelta = 8.0f;
        goto tail;
    }
    if (pd->m_fMoveBlendRatio != 0.0f || sprint) {
        int& group = this->m_animGroup;
        if (idle) {
            if (!a5)
                a5 = AddAnim(clump, group, 5);
            else {
                a5->blendAmount = 1.0f;
                a5->blendDelta = 0.0f;
            }
            if (walk) walk->SetCurrentTime(0.0f);
            if (run) run->SetCurrentTime(0.0f);
            DeleteAssociation_627(idle);
            if (a10) a10->blendDelta = -4.0f;
            if (sprint) DeleteAssociation_627(sprint);
            sprint = 0;
            moveState = 4;
        }
        if (a6) {
            DeleteAssociation_627(a6);
            ((CPed*)this)->ResetTurnSpeed();
        }
        if (a7) {
            DeleteAssociation_627(a7);
            ((CPed*)this)->ResetTurnSpeed();
        }
        if (a89) DeleteAssociation_627(a89);
        if (a8a) DeleteAssociation_627(a8a);
        if (!walk) {
            walk = AddAnim(clump, group, 0);
            walk->blendAmount = 0.0f;
        }
        if (!run) {
            run = AddAnim(clump, group, 1);
            run->blendAmount = 0.0f;
        }
        if (a5 && (!(a5->flags & 1) ||
                   a5->currentTime + a5->timeStep >= *(float*)(a5->hier + 0x10))) {
            DeleteAssociation_627(a5);
            walk->flags |= 1;
            run->flags |= 1;
            a5 = 0;
        }
        if (moveState == 7 && a5)
            moveState = 1;
        if (sprint && !(moveState == 7 && pd->m_fMoveBlendRatio >= 0.4)) {
            if (sprint->blendAmount == 1.0f) {
                sprint->flags |= 4;
                sprint->blendDelta = -1000.0f;
            } else if (sprint->blendDelta >= 1.0f || sprint->blendAmount >= 0.8) {
                if (pd->m_fMoveBlendRatio < 0.4) {
                    // sprint stops: the stop anim 6 (first half of the sprint cycle) or 7
                    int stopId = sprint->currentTime / *(float*)(sprint->hier + 0x10) < 0.5 ? 6 : 7;
                    CAssoc_627* stop = AddAnim(clump, 0, stopId);
                    stop->blendAmount = 1.0f;
                    stop->SetFinishCallback((void*)Func_5fba50, this);
                    this->field_560 = 0.0f;
                    sprint->flags |= 4;
                    sprint->blendDelta = -1000.0f;
                    walk->flags &= 0xfffe;
                    run->flags &= 0xfffe;
                    walk->blendAmount = 0.0f;
                    run->blendAmount = 0.0f;
                    walk->blendDelta = 0.0f;
                    run->blendDelta = 0.0f;
                } else if (sprint->blendDelta >= 0.0f) {
                    sprint->flags |= 4;
                    sprint->blendDelta = -1.0f;
                    run->blendDelta = 1.0f;
                }
            } else if (pd->m_fMoveBlendRatio < 1.0f) {
                sprint->blendDelta = -8.0f;
                run->blendDelta = 8.0f;
            }
            moveState = pd->m_fMoveBlendRatio > 1.0f ? 6 : 4;
        } else if (a5) {
            walk->flags &= 0xfffe;
            run->flags &= 0xfffe;
            walk->blendAmount = 0.0f;
            run->blendAmount = 0.0f;
        } else if (moveState == 7) {
            if (!sprint) {
                if (run->blendAmount < 1.0f) {
                    if (walk->blendAmount == 1.0f && run->blendAmount == 1.0f)
                        walk->blendAmount = 1.0f;
                    if (!(1.0f < run->blendDelta))
                        run = BlendAnimation(clump, group, 1, 4.0f);
                    pd->m_fMoveBlendRatio = (float)(run->blendDelta + 1.0);
                    goto tail;
                }
                sprint = BlendAnimation(clump, group, 2, 2.0f);
            } else if (sprint->blendDelta < 1.0f) {
                sprint->blendDelta = 2.0f;
                run->blendDelta = -2.0f;
            }
            if (sprint) {
                Func_5731f0();
                goto tail;
            }
        } else if (pd->m_fMoveBlendRatio < 1.0f) {
            walk->blendAmount = 1.0f;
            run->blendAmount = 0.0f;
            walk->blendDelta = 0.0f;
            run->blendDelta = 0.0f;
            moveState = 4;
        } else if (pd->m_fMoveBlendRatio < 2.0f) {
            walk->blendAmount = (float)(2.0 - pd->m_fMoveBlendRatio);
            run->blendAmount = (float)(pd->m_fMoveBlendRatio - 1.0);
            walk->blendDelta = 0.0f;
            run->blendDelta = 0.0f;
            moveState = 6;
        } else {
            walk->blendAmount = 0.0f;
            run->blendAmount = 1.0f;
            walk->blendDelta = 0.0f;
            run->blendDelta = 0.0f;
            moveState = 6;
            UpdateRunningStats_627();
        }
    } else {
        // no move input, no sprint: the pad turn anims (0x89 / 0x8a), then the idle / aim-less anims
        if (GetPad()->Func_551510() && GetPad()->Func_551a80(0) &&
            *(unsigned short*)(gCams + gActiveCam * 0x238) == 4) {
            CAssoc_627* turn;
            if ((double)GetPad()->Func_551a80(0) < 0.0) {
                turn = a89;
                if (!a89 || a89->blendDelta < 0.0f ||
                    (a89->blendAmount < 1.0f && !(a89->blendDelta > 0.0f)))
                    turn = a89 = BlendAnimation(clump, 0, 0x89, 16.0f);
            } else {
                turn = a8a;
                if (!a8a || a8a->blendDelta < 0.0f ||
                    (a8a->blendAmount < 1.0f && !(a8a->blendDelta > 0.0f)))
                    turn = a8a = BlendAnimation(clump, 0, 0x8a, 16.0f);
            }
            turn->speed = (float)(fabsf((float)GetPad()->Func_551a80(0)) * g_945c58_627 * 0.0078125);
            if (idle && idle->blendAmount <= 0.01f)
                DeleteAssociation_627(idle);
        } else if (!idle)
            BlendAnimation(clump, this->m_animGroup, 3, 4.0f);
        if (pd->m_fTimeCanRun < 0.0f) {
            CPedIntelligence* in = this->GetIntelligence();
            if (!in->Func_61d2d0() && !in->Func_61d310() && !in->Func_61d440(1) &&
                !((CIntelView_627_61d350*)in)->Func_61d350() && !in->GetTaskJetPack()) {
                CVector* p = this->m_matrix ? &this->m_matrix->pos : (CVector*)&this->m_placement;
                if (!Func_5831a0(*p, 0.5f, 0, true, false, false, false, false, false)) {
                    if (!a10) {
                        CAssoc_627* a = BlendAnimation(clump, Func_5bc0b0() == 0x37 ? 0x4c : 0, 10, 4.0f);
                        a->flags |= 1;
                    }
                    moveState = 1;
                    goto tail;
                }
            }
        }
        if (a10 && a10->blendAmount > 0.0f && a10->blendDelta >= 0.0f) {
            a10->flags &= 0xfffe;
            a10->blendDelta = -2.0f;
        }
        moveState = 1;
    }
tail:
    if ((*(unsigned char*)&pd->m_nPlayerFlags) & 2) {
        float v;
        if (pd->m_nAdrenalineEndTime < g_c0fd74_627 && !g_9e0c9f_627) {
            gTimeScale = 1.0f;
            pd->m_nPlayerFlags &= ~2u;
            v = 1.0f;
        } else {
            gTimeScale = 1.0f / 3.0f;
            v = 2.0f;
        }
        if (a5) a5->speed = v;
        if (walk) walk->speed = v;
        if (run) run->speed = v;
        if (sprint) sprint->speed = v;
    }
    if (sprint) {
        if (*(unsigned short*)(gCams + gActiveCam * 0x238) == 0xf) {
            sprint->speed = 0.7f;
            return;
        }
        float s = this->Func_627570(0);
        if (s < 1.0) s = 1.0f;
        sprint->speed = s;
    }
}

struct CWeaponInfoView_62a5;
CWeaponInfoView_62a5* GetWeaponInfo_62a5(int type, char skill); // 0x7771e0
extern CCamera gCamera_6282;                                    // 0xbfc448
void Func_775fa0(int pedType);                                  // 0x775fa0
// the change to a new weapon type: the old one put away, the clip refilled up to its size, aiming
// dropped for a weapon that cannot aim
// 0x628270
void CPlayerPed::Func_628270(int type) {
    CWeapon* w = &m_weapons[m_currentWeaponSlot];
    if (w)
        ((CWeapon*)w)->Func_76de50();
    if (m_pedState == 0xc)
        gCamera_6282.Func_5171e0();
    ((CPed*)this)->SetCurrentWeapon(type);
    ((char*)m_playerData)[0x20] = m_currentWeaponSlot;
    m_playerData->m_fAttackButtonCounter = 0.0f;
    char* info = (char*)GetWeaponInfo_62a5(m_weapons[m_currentWeaponSlot].type, GetCurrentWeaponSkill());
    CWeapon* cw = &m_weapons[m_currentWeaponSlot];
    int clip = *(short*)(info + 0x20);
    cw->inClip = cw->total < clip ? cw->total : clip;
    unsigned flags = *(unsigned*)(info + 0x18);
    if (!(flags & 1) && (m_pedType == 0 || m_pedType == 1)) {
        if (field_71c)
            ((CEntity*)field_71c)->CleanUpOldReference((void**)&field_71c);
        field_71c = 0;
        gCamera_6282.Func_5171e0();
        Func_775fa0(m_pedType);
    }
    if (!((*(unsigned*)(info + 0x18) >> 3) & 1))
        m_playerData->m_nPlayerFlags &= ~8;
    CAssoc_627* a = (CAssoc_627*)((char*)GetAssociation(m_rwObject, 0xe0));
    if (((char*)a))
        a->flags |= 9;
    gCamera_6282.Func_5171e0();
}

// Aim-at-ped target tracking: a line test (peds only, ignoring this ped) along the aim; a living ped hit
// becomes the target (+0x79c, held 1 s via +0x7a0) and, for a gun that can aim, gets a gun-aimed-at event
// (through its group when it has one). Not matched yet.
struct CCamFx_627 {
    void Func_521880(float range, CVector pos, CVector* start, CVector* end); // 0x521880 (ecx = 0xbfc448) the aim line
};
struct CIntel_61cfb0 {
    bool Func_61cfb0(CVector* pos); // 0x61cfb0 (ecx = the ped's intelligence)
};
void Func_57c3b0_627();                                                                                         // 0x57c3b0 resets the line test's ignored entity
char* Func_7771e0_627(int weaponType, int skill);                                                               // 0x7771e0
extern char g_bfc063;                                                                                           // 0xbfc063
extern unsigned g_gameTime_627;                                                                                 // 0xc0fd74
extern unsigned char g_activeCam_627;                                                                           // 0xbfc4a1
bool NextBulkCall_584a90(CVector*, CVector*, void*, CEntity**, bool, bool, bool, bool, bool, bool, bool, bool); // 0x584a90 ProcessLineOfSight
extern CEntity* g_lineTestIgnore_627;                                                                           // 0xc100b0
extern char g_c100b7_627;                                                                                       // 0xc100b7

// 0x6284a0
void CPed::UpdateAimedAtPed(bool b) {
    char* self = (char*)this;
    CPed* target = nullptr;
    if (!g_bfc063) {
        if (field_79c && (unsigned)field_7a0 < g_gameTime_627)
            field_79c = 0;
        return;
    }
    int* rec = (int*)(self + 0x5a0 + (*(signed char*)&this->m_currentWeaponSlot) * 0x1c); // weapon slot record, stride 0x1c
    float range = *(float*)(Func_7771e0_627(rec[0], this->GetCurrentWeaponSkill()) + 4);
    float* posBase = (*(char**)&this->m_matrix) ? (float*)((*(char**)&this->m_matrix) + 0x30) : (float*)(self + 4);
    CVector src;
    src.x = posBase[0];
    src.y = posBase[1];
    src.z = posBase[2];
    CVector start, end;
    if (b) {
        ((CCamFx_627*)0xbfc448)->Func_521880(range, *(CVector*)posBase, &start, &end);
    } else {
        // the active camera (stride 0x238): source at 0xbfc758, front at 0xbfc74c
        unsigned camOff = (unsigned)g_activeCam_627 * 0x238;
        start = *(CVector*)(uintptr_t)(0xbfc758u + camOff);
        CVector front = *(CVector*)(uintptr_t)(0xbfc74cu + camOff);
        float dot = front.y * (start.y - src.y) + front.x * (start.x - src.x) + front.z * (start.z - src.z);
        if (dot < 0.0f) { // the camera behind the ped: start level with it
            start.x -= dot * front.x;
            start.y -= dot * front.y;
            start.z -= dot * front.z;
        }
        end.x = start.x + range * front.x;
        end.y = start.y + range * front.y;
        end.z = start.z + range * front.z;
    }
    char colPoint[0x2c];
    CEntity* hit = nullptr;
    g_lineTestIgnore_627 = this;
    g_c100b7_627 = 1;
    if (NextBulkCall_584a90(&start, &end, colPoint, &hit, false, false, true, false, false, false, false, false) &&
        hit != this && ((CPed*)hit)->IsAlive())
        target = (CPed*)hit;
    Func_57c3b0_627();
    if (!target) {
        if (field_79c && (unsigned)field_7a0 < g_gameTime_627)
            field_79c = 0;
        return;
    }
    if (target != (CPed*)field_79c) {
        if (field_79c)
            ((CEntity*)field_79c)->CleanUpOldReference((void**)&field_79c);
        field_79c = (intptr_t)target;
        ((CEntity*)target)->RegisterReference((void**)&field_79c);
    }
    field_7a0 = g_gameTime_627 + 1000;
    if (*(int*)Func_7771e0_627(rec[0], 1) == 0) // melee
        return;
    if (!(*(unsigned char*)(Func_7771e0_627(rec[0], this->GetCurrentWeaponSkill()) + 0x18) & 1))
        return;
    CUnk_61bb76* tIntel = (CUnk_61bb76*)((*(char**)&target->m_intelligence));
    if (!((CIntel_61cfb0*)((char*)tIntel))->Func_61cfb0((CVector*)posBase))
        return;
    CTask* task = (*(CTask**)&tIntel->field_4); // the first primary task
    if (!task)
        task = (*(CTask**)&tIntel->field_8);
    if (!task)
        task = (*(CTask**)&tIntel->pad_9[3]);
    if (task && task->GetTaskType() == 0x259)
        return;
    if (rec[0] != 0x17)
        Say(0xb0, 0, 1.0f, 0, 0, 0);
    CPedGroup* group = FindPedGroupOf(target);
    if (group) {
        if (PedsInSameGroup(target, this))
            return;
        CEventGroupEvent ge((CReferenced*)target, (COwned*)new CEventGunAimedAt((CReferenced*)this));
        group->intel.AddEvent(&ge);
    } else {
        CEventGunAimedAt ev((CReferenced*)this);
        ((CUnk_61bb76*)((char*)tIntel))->GetEventGroup()->Add(&ev, false);
    }
}

// 0x628900
void CPlayerPed::RenderAimedAtPedMarker() {
    if (field_79c)
        gta_missing_at(0x628916, "draw the alternate targeting marker");
}

// move anim speed (player data +0x14): twice the 2d distance to target (at least 2), else by the
// move state (+0x534: 4 -> 1, 6 -> 1.8, 7 -> 2.5, other 0); then 0x627780
// Draft (0x628f80): is the aimed-at target out of reach or no longer valid. Approximate; not matched yet.
struct CPedAim2_627 {
    bool Func_5fbea0();
    bool Func_544140();
    unsigned char Func_5ff890(int w);
    bool Func_626bd0(CVector v, void* w, int z);
};
float Func_76de70_627(void* target, void* w);     // 0x76de70
int Func_4a3410_628(void* e);                     // 0x4a3410 the glass's alpha
bool Func_4a3130(void* e);                        // 0x4a3130
char* Func_7771e0_628(int weaponType, int skill); // 0x7771e0

// 0x628f80
bool CPed::ShouldDropTarget(CEntity* target, CWeapon* w) {
    if (!((*(unsigned char*)&target->m_flags) & 0x80)) return true;
    float scale = Func_76de70_627(target, w);
    CPed* tp = (CPed*)target;
    CVector* p = this->m_matrix ? &this->m_matrix->pos : (CVector*)&this->m_placement;
    CVector* q = tp->m_matrix ? &tp->m_matrix->pos : (CVector*)&tp->m_placement;
    float d[3] = {q->x - p->x, q->y - p->y, q->z - p->z};
    int other = *(int*)w;
    unsigned char skill = ((CPedAim2_627*)this)->Func_5ff890(other);
    float range = *(float*)(Func_7771e0_628(other, skill) + 4);
    float dist = (float)sqrt(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
    if (dist > range * scale) return true;
    if (*(int*)other == 0x29 && (target->m_typeStatus & 7) == 1 && Func_4a3130(target) &&
        Func_4a3410_628(target) == 0xff)
        return true;
    CVector at = *q;
    return !((CPedAim2_627*)this)->Func_626bd0(at, (void*)other, 0);
}

// Draft (0x6290b0): group-member loop that tells members to re-target. Approximate; not matched yet.
struct CPedGroupRef_6290 {
    bool Func_612120(void* ped); // 0x612120 (ecx = 0xc96788)
};
struct CGroupTask_6290 {
    void* Func_61d280(int type); // 0x61d280 (group)
};
struct CEventView_6290 {
    void* Func_4b2d70(int type); // 0x4b2d70 (group + 0x68)
};
void* Func_639c00_6290(int size);                                    // 0x639c00 (TaskNew)
void __fastcall Func_4b82d0_6290(void* e, int, int a, int b, int c); // 0x4b82d0 (sic: argument meaning unknown)

// 0x6290b0
void CPed::Func_6290b0() {
    char* self = (char*)this;
    char* group = (*(char**)&this->m_intelligence);
    for (int i = 0; i < 16; i++) {
        char* ped = *(char**)(group + 0x130 + i * 4);
        if (!ped || *(unsigned char*)(ped + 0x484) != 1) continue;
        if (*(unsigned*)(ped + 0x46c) & 0x100) continue;
        if (!((CPedAim2_627*)ped)->Func_5fbea0()) continue;
        if (((CPedGroupRef_6290*)0xc96788)->Func_612120(ped)) continue;
        if (!((CPedAim2_627*)ped)->Func_544140()) {
            void** vt = *(void***)ped;
            ((void(__thiscall*)(void*))vt[0x54 / 4])(ped);
            continue;
        }
        if (*(unsigned char*)(ped + 0x478) & 0x10) continue;
        char* pedGroup = *(char**)(ped + 0x47c);
        char* task = (char*)((CGroupTask_6290*)pedGroup)->Func_61d280(0x38f);
        if (task && *(char**)(task + 0xc) == (char*)self) continue;
        char* ev = (char*)((CEventView_6290*)(pedGroup + 0x68))->Func_4b2d70(0x20);
        if (ev) {
            void** vt = *(void***)ev;
            if (((int(__thiscall*)(void*))vt[0x10 / 4])(ev) == 0x38f) continue;
        }
        // task allocation and init (0x639c00, 0x6842c0, 0x4b82d0) are not reconstructed yet
        char* nt = (char*)Func_639c00_6290(0x40);
        Func_4b82d0_6290(nt, 0, 3, 0, 4);
    }
}

// 0x629410
void CPlayerPed::Func_629410(CVector* target) {
    CPed* ped = (CPed*)this;
    if (target) {
        CVector* pos = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
        float d[2];
        d[0] = target->x - pos->x;
        d[1] = target->y - pos->y;
        ped->m_playerData->m_fMoveBlendRatio = (float)sqrt(d[1] * d[1] + d[0] * d[0]) * 2.0f;
        if (2.0f >= ped->m_playerData->m_fMoveBlendRatio)
            ped->m_playerData->m_fMoveBlendRatio = 2.0f;
    } else {
        switch (ped->field_534) {
            case 4: ped->m_playerData->m_fMoveBlendRatio = 1.0f; break;
            case 6: ped->m_playerData->m_fMoveBlendRatio = 1.8f; break;
            case 7: ped->m_playerData->m_fMoveBlendRatio = 2.5f; break;
            default: ped->m_playerData->m_fMoveBlendRatio = 0.0f; break;
        }
    }
    Func_627780();
}

struct CUnk730_629e {
    void Func_549220(); // 0x549220 (ped +0x730)
};
struct CPedGroupIntel_629e {
    void SetDefaultTaskAllocatorType(int t); // 0x617720
};
struct CPedGroupEv_629e {
    void Func_612ef0(void* ev); // 0x612ef0 (group + 0x30)
};
struct CEventCmd_629e {                    // CEventPlayerCommandToGroup (0x1c)
    void Construct(int cmd, void* target); // 0x4b9dc0
    void Func_4bd620(void* group);         // 0x4bd620
    char Func_4b3c90();                    // 0x4b3c90
    void Destruct();                       // 0x4b9e60
    char b[0x1c];
};
struct CEventGroupEv_629e {              // event for the group (0x14)
    void Construct(void* ped, void* ev); // 0x4b5800
    void Destruct();                     // 0x4b58a0
    char b[0x14];
};
void Func_73b830();                      // 0x73b830
void RemoveAllAssociations(void* clump); // 0x4e0de0
void* TaskNew(int size);                 // 0x639c00
void* EventNew(int size);                // 0x4bd3d0
struct CTaskCtor_629e {
    void* PlayerOnFoot(); // 0x6b23a0
    void* Func_6beee0();  // 0x6beee0
};
extern float gTimeScale;                                      // 0xc0fd58
extern void* gVtbl_CEventPlayerCommandToGroupAttack_8b739c[]; // 0x8b739c
extern void* gVtbl_CEventPlayerCommandToGroupGather_8b7e6c[]; // 0x8b7e6c
extern char gGroupUsed_c96784[];                              // 0xc96784 (stride 0x2d4)
// player data +0x34 flag 0x200 set / cleared; set (without 0x400) makes the player's group active
// (allocator 5) with a gather command when the attack command test (0x4b3c90) allows it
// behavioural (the original has an EH frame)
// 0x629740
void CPlayerPed::Func_629740(bool on) {
    char* b = (char*)this;
    if (!on) {
        this->m_playerData->m_nPlayerFlags &= ~0x200u;
        return;
    }
    this->m_playerData->m_nPlayerFlags |= 0x200;
    CPlayerPedData* data = this->m_playerData;
    if (data->m_nPlayerFlags & 0x400)
        return;
    gGroupUsed_c96784[data->m_nPlayerGroup * 0x2d4] = 1;
    ((CPedGroupIntel_629e*)(gPedGroups_c96780[this->m_playerData->m_nPlayerGroup] + 0x30))->SetDefaultTaskAllocatorType(5);
    CEventCmd_629e ev;
    ev.Construct(0, 0);
    *(void***)ev.b = gVtbl_CEventPlayerCommandToGroupAttack_8b739c;
    ev.Func_4bd620(gPedGroups_c96780[this->m_playerData->m_nPlayerGroup]);
    if (ev.Func_4b3c90()) {
        CEventCmd_629e* e = (CEventCmd_629e*)EventNew(0x1c);
        if (e) {
            e->Construct(2, 0);
            *(void***)e->b = gVtbl_CEventPlayerCommandToGroupGather_8b7e6c;
        }
        *(short*)(e->b + 0xe) = *(short*)(ev.b + 0xe);
        CEventGroupEv_629e ge;
        ge.Construct(this, e);
        ((CPedGroupEv_629e*)(gPedGroups_c96780[this->m_playerData->m_nPlayerGroup] + 0x30))->Func_612ef0(&ge);
        ge.Destruct();
    }
    *(void***)ev.b = gVtbl_CEventPlayerCommandToGroupAttack_8b739c;
    ev.Destruct();
}

// player data +0x34 flag 0x400 set / cleared; set (without 0x200) makes the player's group inactive
// 0x6298c0
void CPlayerPed::Func_6298c0(bool on) {
    CPlayerPed* p = (CPlayerPed*)this;
    if (on) {
        p->m_playerData->m_nPlayerFlags |= 0x400;
        if (!(p->m_playerData->m_nPlayerFlags & 0x200)) {
            gGroupUsed_c96784[p->m_playerData->m_nPlayerGroup * 0x2d4] = 0;
            ((CPedGroupIntel_629e*)(gPedGroups_c96780[p->m_playerData->m_nPlayerGroup] + 0x30))->SetDefaultTaskAllocatorType(5);
        }
    } else
        p->m_playerData->m_nPlayerFlags &= ~0x400u;
}

struct CObjFlags_629d70 {
    bool Func_5b6200(); // 0x5b6200 m_objectFlags bit 9
};
bool Func_4a3130(void* e); // 0x4a3130
extern char g_bfc063;      // 0xbfc063
// 0x629d70
void CPed::Func_629d70() {
    if (gPedGroups[m_playerData->m_nPlayerGroup].membership.CountFollowers() < 1)
        return;
    if (!gPedGroups[m_playerData->m_nPlayerGroup].field_4)
        return;
    gPedGroups[m_playerData->m_nPlayerGroup].intel.FlushTasks_614450();
    int t = field_71c;
    if (g_bfc063 != 0 && t == 0)
        t = field_79c;
    int target = 0;
    if (t != 0 && (*(unsigned char*)(t + 0x36) & 7) == 3) {
        target = t;
    } else {
        if (t != 0) {
            if (Func_4a3130((void*)t))
                return;
            if ((*(unsigned char*)(t + 0x36) & 7) == 4 &&
                reinterpret_cast<CObjFlags_629d70*>(t)->Func_5b6200())
                return;
        }
        target = Func_629540();
    }
    if (target != 0)
        gPedGroups[m_playerData->m_nPlayerGroup].Func_613820(this, (CPed*)target);
}

// player ped initial state: flags, ped state 1, player on-foot task, secondary task 3, and (not
// a group member, no flag 0x400) its ped group made active with a gather command.
// behavioural (the original has an EH frame)
// 0x629e50
void CPlayerPed::SetInitialState(bool groupMember) {
    CPlayerPed* p = this;
    Func_73b830();
    gTimeScale = 1.0f;
    this->m_flags |= 1;
    this->m_physicalFlags |= 2;
    p->Func_5fafd0();
    p->Func_5fd600();
    this->field_46c |= 0x2000;
    if ((this->field_730))
        ((((CUnk730_629e*)this->field_730)))->Func_549220();
    p->SetPedState(1);
    p->SetMoveState(1);
    this->field_46c &= 0xfbffffff;
    this->field_474 = (this->field_474 & 0xffffffbd) | 0x4000000;
    ((*(CIntel**)&this->m_intelligence))->Func_61e1a0();
    RemoveAllAssociations(this->m_rwObject);
    void* t = TaskNew(0x1c);
    t = t ? ((CTaskCtor_629e*)t)->PlayerOnFoot() : 0;
    ((CTaskMgr*)((*(char**)&this->m_intelligence) + 4))->SetTask(t, 4, 0);
    CPlayerPedData* data = this->m_playerData;
    this->field_46c &= 0xffefffff;
    this->m_animGroup = 0x36;
    if (data)
        data->m_nPlayerFlags &= ~2u;
    ((CPlayerPed*)this)->Func_627780();
    (this->m_pedStats)[0x25] = 0x32;
    if (this->m_attachedTo && !(this->m_flags & 1))
        this->m_flags |= 1;
    this->m_attachedTo = (CEntity*)(intptr_t)(0);
    this->field_784 = 0;
    t = TaskNew(0x20);
    t = t ? ((CTaskCtor_629e*)t)->Func_6beee0() : 0;
    ((CTaskMgr*)((*(char**)&this->m_intelligence) + 4))->SetTaskSecondary((CTask*)(t), 3);
    data = this->m_playerData;
    if (!groupMember && !(data->m_nPlayerFlags & 0x400)) {
        int g = data->m_nPlayerGroup;
        gGroupUsed_c96784[g * 0x2d4] = 1;
        g = this->m_playerData->m_nPlayerGroup;
        ((CPedGroupIntel_629e*)(gPedGroups_c96780[g] + 0x30))->SetDefaultTaskAllocatorType(5);
        CEventCmd_629e ev;
        ev.Construct(0, 0);
        *(void***)ev.b = gVtbl_CEventPlayerCommandToGroupAttack_8b739c;
        ev.Func_4bd620(gPedGroups_c96780[this->m_playerData->m_nPlayerGroup]);
        if (ev.Func_4b3c90()) {
            CEventCmd_629e* e = (CEventCmd_629e*)EventNew(0x1c);
            if (e) {
                e->Construct(2, 0);
                *(void***)e->b = gVtbl_CEventPlayerCommandToGroupGather_8b7e6c;
            }
            *(short*)(e->b + 0xe) = *(short*)(ev.b + 0xe);
            CEventGroupEv_629e ge;
            ge.Construct(this, e);
            ((CPedGroupEv_629e*)(gPedGroups_c96780[this->m_playerData->m_nPlayerGroup] + 0x30))->Func_612ef0(&ge);
            ge.Destruct();
        }
        *(void***)ev.b = gVtbl_CEventPlayerCommandToGroupAttack_8b739c;
        ev.Destruct();
    }
    if (this->m_playerData)
        ((*(CPlayerData**)&this->m_playerData))->Func_562070();
}

// ---- for 0x62a550 / 0x62adb0
class CTask;
struct CGroupView_62a5 {
    float Func_616a20(); // 0x616a20
};
struct CMembers_62a5 {
    int Func_6121a0(); // 0x6121a0 the follower count
};
struct CWeaponInfoView_62a5 {
    int fireType;
};
CWeaponInfoView_62a5* GetWeaponInfo_62a5(int type, char skill); // 0x7771e0
struct CAcqView_62a5 {
    void Func_625330(int how, unsigned bits); // 0x625330 (clears the bits)
};
bool Func_625f00();                 // 0x625f00
int Func_560da0_62a5(int a, int b); // 0x560da0
unsigned Func_468270();             // 0x468270
int Func_43fa60();                  // 0x43fa60
int Func_444000();                  // 0x444000
int GetPedTypeBit(int pedType);     // 0x6251d0 the ped type's bit
char* FindPlayerPed(int player);    // 0x560ee0 the player's ped
struct CPedPool_62a5 {
    char* objects;
    unsigned char* flags;
    int size;
};
extern CPedPool_62a5* gPedPool; // 0xc018a8
extern char g_abaa48;           // 0xabaa48
extern char g_bfc063;           // 0xbfc063
extern float gTimeStep_c0fd4c;  // 0xc0fd4c
extern unsigned g_c0fd40_62a5;  // 0xc0fd40
extern short g_bfcc78;          // 0xbfcc78 a camera mode
static inline CPedGroupIntel_629e* GroupIntel_62a5(char* pd) { return (CPedGroupIntel_629e*)(gPedGroups_c96780[*(int*)(((char*)pd + 0x38))] + 0x30); }
static inline CMembers_62a5* GroupMembers_62a5(char* pd) { return (CMembers_62a5*)(gPedGroups_c96780[*(int*)(((char*)pd + 0x38))] + 8); }

// the group buttons: held to the end (1.2 s) 0x626d00; tapped, a recruit / follow-me command (with
// a remark by distance), or the disband; every 32 frames the gang (type 8) acquaintance to type 6
// follows the player's wanted level
// 0x62a550
void CPlayerPed::Func_62a550(void* p) {
    CPad* pad = (CPad*)p;
    if (g_abaa48 == 1)
        return;
    CEntity* tgt = (CEntity*)field_71c;
    if (g_bfc063 && !tgt)
        tgt = (CEntity*)field_79c;
    if (!Func_560da0_62a5(-1, 0)) {
        if (pad->Func_551bf0()) {
            CPlayerPedData* pd = m_playerData;
            pd->m_nPadUpPressedInMilliseconds += (short)(int)(gTimeStep_c0fd4c / 50.0 * 1000.0);
            pd = m_playerData;
            if (pd->m_nPadUpPressedInMilliseconds == 1200 && !(pd->m_nPlayerFlags & 0x100))
                ((CPlayerPed*)this)->Func_626d00();
        } else {
            CPlayerPedData* pd = m_playerData;
            unsigned short t = pd->m_nPadUpPressedInMilliseconds;
            if (t && t < 1200) {
                if (tgt && tgt->m_type == 3 && (((CPed*)tgt)->m_pedType == 8 || Func_625f00())) {
                    if (!(pd->m_nPlayerFlags & 0x100))
                        ((CPlayerPed*)this)->Func_629930(tgt);
                } else if (!(pd->m_nPlayerFlags & 0x400) && GroupMembers_62a5((char*)pd)->Func_6121a0()) {
                    gPedGroups_c96780[m_playerData->m_nPlayerGroup][4] = 1;
                    GroupIntel_62a5((char*)m_playerData)->SetDefaultTaskAllocatorType(5);
                    CEventCmd_629e ev;
                    ev.Construct(0, 0);
                    *(void***)ev.b = gVtbl_CEventPlayerCommandToGroupAttack_8b739c;
                    ev.Func_4bd620(gPedGroups_c96780[m_playerData->m_nPlayerGroup]);
                    if (ev.Func_4b3c90()) {
                        CEventCmd_629e* e = (CEventCmd_629e*)EventNew(0x1c);
                        if (e) {
                            e->Construct(2, 0);
                            *(void***)e->b = gVtbl_CEventPlayerCommandToGroupGather_8b7e6c;
                        }
                        *(short*)(e->b + 0xe) = *(short*)(ev.b + 0xe);
                        CEventGroupEv_629e ge;
                        ge.Construct(this, e);
                        ((CPedGroupEv_629e*)(gPedGroups_c96780[m_playerData->m_nPlayerGroup] + 0x30))->Func_612ef0(&ge);
                        ge.Destruct();
                    }
                    *(void***)ev.b = gVtbl_CEventPlayerCommandToGroupAttack_8b739c;
                    ev.Destruct();
                    int n = GroupMembers_62a5((char*)m_playerData)->Func_6121a0();
                    if (n > 0) {
                        float d = ((CGroupView_62a5*)gPedGroups_c96780[m_playerData->m_nPlayerGroup])->Func_616a20();
                        int id;
                        if (n <= 1)
                            id = d < 3.0f ? 0x9c : d < 10.0f ? 0x9a
                                                             : 0x98;
                        else
                            id = d < 3.0f ? 0x9b : d < 10.0f ? 0x99
                                                             : 0x97;
                        Say(id, 0, 1.0f, 0, 0, 0);
                    }
                }
            }
            m_playerData->m_nPadUpPressedInMilliseconds = 0;
        }
    }
    if (m_playerData->m_nPlayerFlags & 0x100)
        return;
    if (!Func_560da0_62a5(-1, 0)) {
        if (pad->Func_551c10()) {
            CPlayerPedData* pd = m_playerData;
            pd->m_nPadDownPressedInMilliseconds += Func_468270();
            if (m_playerData->m_nPadDownPressedInMilliseconds >= 1200)
                ((CPlayerPed*)this)->Func_626d00();
        } else {
            CPlayerPedData* pd = m_playerData;
            unsigned short t = pd->m_nPadDownPressedInMilliseconds;
            if (t && t < 1200) {
                if (tgt && tgt->m_type == 3 && ((CPed*)tgt)->m_pedType == 8) {
                    ((CPlayerPed*)this)->Func_629930(tgt);
                } else if (!(pd->m_nPlayerFlags & 0x200) && GroupMembers_62a5((char*)pd)->Func_6121a0()) {
                    gPedGroups_c96780[m_playerData->m_nPlayerGroup][4] = 0;
                    GroupIntel_62a5((char*)m_playerData)->SetDefaultTaskAllocatorType(5);
                    int n = GroupMembers_62a5((char*)m_playerData)->Func_6121a0();
                    if (n > 0) {
                        ((CGroupView_62a5*)gPedGroups_c96780[m_playerData->m_nPlayerGroup])->Func_616a20();
                        Say(n <= 1 ? 0xa0 : 0x9f, 0, 1.0f, 0, 0, 0);
                    }
                }
            }
            m_playerData->m_nPadDownPressedInMilliseconds = 0;
        }
    }
    if ((g_c0fd40_62a5 & 0x1f) != 6)
        return;
    CPedPool_62a5* pool = gPedPool;
    for (int i = pool->size; i;) {
        i--;
        if (pool->flags[i] & 0x80)
            continue;
        CPed* ped = (CPed*)(pool->objects + i * 0x7c4);
        if (!ped || ped->m_pedType != 8)
            continue;
        char* pp = FindPlayerPed(-1);
        char* w = ((CPed*)pp)->m_playerData ? *(char**)((CPed*)pp)->m_playerData : 0;
        if (*(int*)(w + 0x2c) > 0)
            ped->m_acquaintance.SetAsAcquaintance(4, GetPedTypeBit(6));
        else
            ((CAcqView_62a5*)&ped->m_acquaintance)->Func_625330(4, GetPedTypeBit(6));
        pool = gPedPool;
    }
}

// CPlayerPed ctor: player data, model 0, initial state; a non-group player gets its own ped group
// (led by it); health from the stats
// 0x62aac0
void CPed::Func_62aac0() { Func_629d70(); }

// 0x62aad0
CPlayerPed::CPlayerPed(int idx, bool groupMember) : CPed(0) {
    m_playerData = (CPlayerPedData*)(gPlayersD_62a[idx] + 4);
    ((CPlayerDataCtor_62a*)(gPlayersD_62a[idx] + 4))->Construct();
    SetModelIndex(0);
    SetInitialState(groupMember);
    void** ref = (void**)&field_71c;
    if (*ref)
        ((CEntity*)*ref)->CleanUpOldReference(ref);
    *ref = 0;
    SetPedState(1);
    gPlayerIdleAnimBlock_c98f94 = GetAnimBlockIndex("playidles");
    if (!groupMember) {
        CPlayerPedData* data = m_playerData;
        data->m_nPlayerGroup = AddPedGroup();
        int g = m_playerData->m_nPlayerGroup;
        ((CPedGroupIntel_62a*)(gPedGroups_c96780[g] + 0x30))->SetDefaultTaskAllocatorType(5);
        gPedGroups_c96780[m_playerData->m_nPlayerGroup][0x2d0] = 1;
        ((CPedGroupMembers_62a*)(gPedGroups_c96780[m_playerData->m_nPlayerGroup] + 8))->SetLeader(this);
        ((CPedGroup*)gPedGroups_c96780[m_playerData->m_nPlayerGroup])->Process();
        m_playerData->m_nPlayerFlags &= 0xfffffeff;
        m_playerData->m_nPlayerFlags &= 0xfffffdff;
        m_playerData->m_nPlayerFlags &= 0xfffffbff;
    }
    float h = GetPlayerMaxHealth_62a(9);
    field_544 = h;
    field_540 = h;
    field_72d = 0xf; // the original stores the short 0xf0f over +0x72d / +0x72e
    field_72e = 0xf;
    field_79c = 0;
    field_7a0 = 0;
    m_speechAudio.Initialise(this);
    char* in = (char*)m_intelligence;
    *(float*)(in + 0xc8) = 30.0f;
    *(int*)(in + 0xc4) = 2;
    field_478 ^= ((unsigned)(unsigned char)groupMember << 0x15 ^ field_478) & 0x200000;
}

// player ped idx created (index 1: the second player's ped type) and added to the world
// 0x62aca0
void SetupPlayerPed(int idx) {
    void* m = PedPoolNew();
    CPlayerPed* p = 0;
    if (m)
        p = ::new (m) CPlayerPed(idx, false);
    *(char**)gPlayers_62a[idx] = (char*)p;
    if (idx == 1)
        p->m_pedType = 1;
    p = *(CPlayerPed**)gPlayers_62a[idx];
    CMatrix* mat = (*(CMatrix**)&p->m_matrix);
    if (!mat)
        p->m_placement.heading = 0.0f;
    else {
        float x = mat->pos.x, y = mat->pos.y, z = mat->pos.z;
        mat->SetRotateXYZ(0, 0, 0);
        char* m2 = (*(char**)&p->m_matrix);
        *(float*)(m2 + 0x30) += x;
        *(float*)(m2 + 0x34) += y;
        *(float*)(m2 + 0x38) = z + *(float*)(m2 + 0x38);
    }
    WorldAdd(*(char**)gPlayers_62a[idx]);
    (*(char**)gPlayers_62a[idx])[0x71a] = 100;
    gPlayers_62a[idx][0xdc] = 0;
}

static inline bool Usable_62a(CPed* ped, int i) {
    return ped->m_weapons[i].type && ((CWeapon*)&ped->m_weapons[i])->Func_76dda0();
}
// the weapon switch buttons: the next / previous usable weapon slot (+0x20 of the player data); an
// empty gun falls back to a lower slot; the change is made unless an aim task blocks it
// 0x62adb0
void CPlayerPed::Func_62adb0(void* p) {
    CPad* pad = (CPad*)p;
    if (Func_43fa60() & 0xff)
        return;
    if (m_attachedTo)
        return;
    if (((CIntelView*)m_intelligence)->GetTaskJetPack())
        return;
    CPlayerPedData* pd = m_playerData;
    if (!field_71c && !(pd->m_nPlayerFlags & 8) && !((char*)pd)[0x85] && !(pd->m_nPlayerFlags & 0x800)) {
        if (pad->Func_551070()) {
            short m = g_bfcc78;
            if (m != 0x22 && m != 0x2a && m != 7 && m != 0x27 && m != 8 && m != 0x28 && m != 0x33 && m != 0x34 && m != 0x2e) {
                ((char*)m_playerData)[0x20] = m_currentWeaponSlot + 1;
                for (; ((char*)m_playerData)[0x20] < 13; ((char*)m_playerData)[0x20]++) {
                    if (Usable_62a(this, ((char*)m_playerData)[0x20])) {
                        if (!(Func_444000() & 0xff))
                            goto picked;
                        if (((CWeapon*)&m_weapons[((char*)m_playerData)[0x20]])->Func_771290())
                            goto picked;
                    }
                }
                ((char*)m_playerData)[0x20] = 0;
            }
        } else if (pad->Func_551040()) {
            short m = g_bfcc78;
            if (m != 0x22 && m != 7 && m != 8 && m != 0x33 && m != 0x2e) {
                ((char*)m_playerData)[0x20] = m_currentWeaponSlot - 1;
                for (;;) {
                    if (((char*)m_playerData)[0x20] < 0)
                        ((char*)m_playerData)[0x20] = 12;
                    if (!((char*)m_playerData)[0x20])
                        break;
                    if (Usable_62a(this, ((char*)m_playerData)[0x20])) {
                        if (!(Func_444000() & 0xff))
                            break;
                        if (((CWeapon*)&m_weapons[((char*)m_playerData)[0x20]])->Func_771290())
                            break;
                    }
                    ((char*)m_playerData)[0x20]--;
                }
            }
        }
    }
picked:
    if (!GetWeaponInfo_62a5(m_weapons[m_currentWeaponSlot].type, 1)->fireType)
        goto change;
    if (pad->Func_550b90(this) && m_weapons[m_currentWeaponSlot].type == 0x26)
        goto change;
    if (m_weapons[m_currentWeaponSlot].total > 0)
        goto change;
    {
        short m = g_bfcc78;
        if (m == 0x22 || m == 7 || m == 8 || m == 0x33)
            return;
    }
    if (m_weapons[m_currentWeaponSlot].type == 0x28 && m_weapons[8].type == 0x27)
        ((char*)m_playerData)[0x20] = 8;
    else
        ((char*)m_playerData)[0x20] = m_currentWeaponSlot - 1;
    for (;;) {
        signed char c = ((char*)m_playerData)[0x20];
        if (c < 0) {
            ((char*)m_playerData)[0x20] = 0;
            break;
        }
        if (c == 5 && m_weapons[5].type == 5)
            break;
        if (m_weapons[c].total > 0 && c != 0x12 && c != 0x11 && c != 0x10)
            break;
        ((char*)m_playerData)[0x20]--;
    }
change:
    if (((char*)m_playerData)[0x20] == m_currentWeaponSlot)
        return;
    {
        CIntelView* in = (CIntelView*)m_intelligence;
        if (in->Func_61d310()) {
            char b = in->Func_61d310()[0x10];
            if (b == 2 || b == 3)
                return;
            char* t = in->Func_61d310();
            if (t[0x10] == 4 && *(int*)(t + 0x2c))
                return;
        }
    }
    ((CPlayerPed*)this)->Func_60bf60(m_currentWeaponSlot, -1000.0f);
    signed char s = ((char*)m_playerData)[0x20];
    if (s != -1)
        ((CPlayerPed*)this)->Func_628270(m_weapons[s].type);
}

// ---- 0x62c1a0 the player's per-frame control
CPad* GetPad_550530(int i); // 0x550530
struct CAudioFront_62c {
    void ReportFrontendAudioEvent(int ev, float a, float b); // 0x512f80
};
extern CAudioFront_62c gAudio; // 0x93c998
extern CCamera gCamera_62c;    // 0xbfc448
struct CGroupView_62c {
    float Func_616ae0(CPed** out); // 0x616ae0
};
void Func_73b830();                                                              // 0x73b830
void Func_73b7e0(float f);                                                       // 0x73b7e0
float Func_570260(int stat);                                                     // 0x570260
int Func_57d1a0(CPed* ped);                                                      // 0x57d1a0 the player index
void Func_4255a0(int veh);                                                       // 0x4255a0
bool GetWaterLevel(float x, float y, float z, float* level, bool a, CVector* n); // 0x725b30
int Func_560da0(int a, int b);                                                   // 0x560da0
unsigned DrivingStatFrameTime();                                                 // 0x41cbe0
float RandomFloat(float lo, float hi);                                           // 0x41cc40 random float
int RandomRange(int lo, int hi);                                                 // 0x407320
char Func_440df0();                                                              // 0x440df0
float LimitAngle(float a);                                                       // 0x54ca40
extern float gTimeStep;                                                          // 0xc0fd50 time step
extern unsigned g_c0fd74_62c;                                                    // 0xc0fd74
extern unsigned g_c0fd40_62c;                                                    // 0xc0fd40
extern unsigned char gActiveCam;                                                 // 0xbfc4a1 the active camera
extern char g_bfc5c8_62c[];                                                      // 0xbfc5c8 the cameras (0x238 each)
extern char gPlayers_c100d0_62c[][0x190];                                        // 0xc100d0 player records
extern int gCurrArea;                                                            // 0xbffbe4
extern char gPedGroupRaw_62c[][0x2d4];                                           // 0xc96780 the ped groups
// the player's per-frame control: timers, the base ped control, aiming / heading from the
// camera, standing still, breath under water and remarks to the group
// 0x62c1a0
void CPlayerPed::ProcessControl() {
    CPlayerPed* self = (CPlayerPed*)this;
    CPlayerPedData* pd = m_playerData;
    if (pd->m_nCarDangerCounter)
        (pd->m_nCarDangerCounter)--;
    if (!m_playerData->m_nCarDangerCounter)
        (*(int*)&m_playerData->m_pDangerCar) = 0;
    pd = m_playerData;
    if (((char*)pd)[0x41]) {
        if ((int)pd->m_nDrunkenness - 1 > 0) {
            ((char*)pd)[0x40]--;
        } else {
            ((char*)pd)[0x40] = 0;
            Func_73b830();
            ((char*)m_playerData)[0x41] = 0;
        }
    }
    if (((char*)m_playerData)[0x40])
        Func_73b7e0((float)(m_playerData->m_nDrunkenness / 255.0));
    pd = m_playerData;
    if (((char*)pd)[0x34] & 0x80) {
        double v = pd->m_fBreath;
        if (Func_570260(8) > v)
            m_playerData->m_fBreath = gTimeStep + gTimeStep + m_playerData->m_fBreath;
        m_playerData->m_nPlayerFlags &= ~0x80;
    }
    m_playerData->m_nPlayerFlags |= 0x80;
    CPed::ProcessControl();
    field_478 |= 0x100;
    if ((m_flags >> 6) & 1)
        return;
    CPad* pad;
    if (m_pedType == 0)
        pad = GetPad_550530(0);
    else if (m_pedType == 1)
        pad = GetPad_550530(1);
    else
        pad = 0;
    ((CPlayerPed*)(m_playerData ? *(char**)m_playerData : 0))->Func_57beb0();
    self->Func_568d80();
    if (m_weapons[m_currentWeaponSlot].type == 0x26) {
        // weapon 0x26 (name unproven): the gun spin (player data +0x64, spins up while the fire anim of
        // the use-gun task (0x61d310 +0x2c) is before the info's +0x44, down otherwise) and its sound
        char* info = Func_7771e0_627(0x26, 1);
        CIntelView* in = (CIntelView*)m_intelligence;
        CAssoc_627* fire = 0;
        if (in->Func_61d310())
            fire = *(CAssoc_627**)(in->Func_61d310() + 0x2c);
        if (fire && fire->currentTime - fire->timeStep < *(float*)(info + 0x44)) {
            if (m_playerData->m_fGunSpinSpeed < 0.45) {
                m_playerData->m_fGunSpinSpeed = (float)(gTimeStep * 0.025 + m_playerData->m_fGunSpinSpeed);
                if (m_playerData->m_fGunSpinSpeed > 0.45)
                    m_playerData->m_fGunSpinSpeed = 0.45f;
            }
            if (pad->Func_550b90(this) && m_weapons[m_currentWeaponSlot].total > 0 &&
                !(*(float*)(info + 0x40) > fire->currentTime))
                m_weaponAudio.Func_4f1c70(0x96);
            else
                m_weaponAudio.Func_4f1c70(0x97);
        } else if (m_playerData->m_fGunSpinSpeed > 0.0f) {
            m_playerData->m_fGunSpinSpeed = (float)(m_playerData->m_fGunSpinSpeed - gTimeStep * 0.003);
            if (m_playerData->m_fGunSpinSpeed < 0.0f)
                m_playerData->m_fGunSpinSpeed = 0.0f;
        }
    }
    if (m_weapons[m_currentWeaponSlot].type == 9 && m_pedState != 0x10 && !(field_46c & 0x100))
        ((CIntelView*)m_intelligence)->GetTaskSwim();
    if (field_71c)
        gta_missing_at(0x62c49e, "player control: a locked-on target");
    {
        int s = field_534;
        if (s == 6) {
            self->Func_6271e0(0, 0.3f);
        } else if (s == 0) {
            if ((field_46c & 0x100) && field_58c && field_58c->m_nVehicleSubType != 0xa)
                self->Func_6271e0(0, 1.0f);
        } else if (s != 7) {
            self->Func_6271e0(0, 1.0f);
        }
    }
    ((CWeapon*)&m_weapons[m_currentWeaponSlot])->Update(this);
    if (m_pedState == 0x37 || m_pedState == 0x36) {
        self->ClearWeaponTarget();
        return;
    }
    if (pad) {
        if (pad->Func_550c60(this)) {
            int t = m_weapons[m_currentWeaponSlot].type;
            if ((!gCamera_62c.Func_518770() || m_weapons[m_currentWeaponSlot].state == 3) && !((CIntelView*)m_intelligence)->GetTaskSwim()) {
                if (t == 0x22)
                    gAudio.ReportFrontendAudioEvent(0x29, 0.0f, 1.0f);
                else if (t == 0x23 || t == 0x24)
                    gAudio.ReportFrontendAudioEvent(0x2a, 0.0f, 1.0f);
            }
        }
        if (self->Func_5fb0a0() && m_pedState != 0x24 && !*(int*)(gPlayers_c100d0_62c[Func_57d1a0(this)] + 0xb0))
            self->Func_62adb0(pad);
    }
    self->Func_6264a0();
    if (pad) {
        char* cam = g_bfc5c8_62c + gActiveCam * 0x238;
        if (*(short*)cam == 4 && !*(int*)(cam + 0x1c)) {
            field_748 = 0;
            cam = g_bfc5c8_62c + gActiveCam * 0x238;
            float y = -*(float*)(cam + 0x184);
            float x = *(float*)(cam + 0x188);
            float h = (float)atan2(y, x);
            float want = LimitAngle(h);
            float diff = fabsf(want - field_558);
            if (m_pedState == 0x10) {
                self->Func_5fd600();
            } else if (!(diff > 0.5235987901687622f) || !(5.759586811065674f > diff)) {
                self->Func_5fd600();
            } else {
                float h2 = want;
                if (2.6179940700531006f < diff && diff < 3.665191650390625) {
                    float a = LimitAngle((float)(field_558 - 2.6179940700531006));
                    float b = LimitAngle((float)(field_558 + 2.6179940700531006));
                    if (field_73c != 999999.0 && !(field_46c & 0x4000000)) {
                        float da = fabsf(a - field_73c);
                        float db = fabsf(b - field_73c);
                        h2 = da > db ? b : a;
                    } else {
                        h2 = a;
                    }
                }
                self->Func_5fae60(h2, 1, 0);
                double r = DrivingStatFrameTime();
                self->Func_5fb980((int)(__int64)(r * 5.0));
            }
        }
    }
    if (field_534 == 7 && (field_46c & 4)) {
        self->Func_5fd600();
        self->Func_5fb980(0xfa);
    }
    {
        float mx = this->m_moveSpeed[0];
        float my = this->m_moveSpeed[1];
        float sp = sqrtf(mx * mx + my * my);
        pd = m_playerData;
        if (sp < 0.1) {
            unsigned t = pd->m_nStandStillTimer;
            if (!t)
                pd->m_nStandStillTimer = g_c0fd74_62c + 500;
            else if (g_c0fd74_62c > t)
                pd->m_nPlayerFlags |= 1;
        } else {
            (*(int*)&pd->m_nStandStillTimer) = 0;
            m_playerData->m_nPlayerFlags &= ~1;
        }
    }
    if (((char*)m_playerData)[0x85] && IsPlayer() && !GetPad_550530(0)->Func_5510a0())
        ((char*)m_playerData)[0x85] = 0;
    if (m_pedState != 0xc && m_weapons[m_currentWeaponSlot].state == 1)
        m_playerData->m_nLastTimeFiring = g_c0fd74_62c;
    self->Func_62a550(pad);
    if (field_46c & 0x100)
        Func_4255a0(((intptr_t)field_58c));
    if (!(m_flags & 0x80))
        self->Func_542480();
    if (field_46c & 0x100) {
        CPad* p0 = GetPad_550530(0);
        if (p0->field_12 && !p0->field_42)
            ((char*)m_playerData)[0x8d] = 0;
        else if (GetPad_550530(0)->Func_54f9d0())
            ((char*)m_playerData)[0x8d] = 1;
    }
    // how far under water (+0x8e, 0..100)
    if (this->m_physicalFlags & 0x100) {
        CVector* p = m_matrix ? &m_matrix->pos : (CVector*)&m_placement;
        float x = p->x, y = p->y, z = p->z;
        float zz = (float)(z + 1.5);
        if (GetWaterLevel(x, y, zz, (float*)(((char*)m_playerData + 0x90)), 1, 0)) {
            float lo = *(float*)(self->Func_545010() + 0x8) + z;
            float hi = *(float*)(self->Func_545010() + 0x14) + z;
            float lvl = m_playerData->m_fWaterHeight;
            if (hi > lvl) {
                if (lo < lvl)
                    ((char*)m_playerData)[0x8e] = (char)(int)((lvl - lo) / (hi - lo) * 100.0);
                else
                    ((char*)m_playerData)[0x8e] = 0;
            } else {
                ((char*)m_playerData)[0x8e] = 0x64;
            }
        } else {
            this->m_physicalFlags &= ~0x100;
        }
    } else {
        ((char*)m_playerData)[0x8e] = 0;
    }
    // now and then a remark to the group, and its followers answer
    if (!(g_c0fd40_62c & 0x7f) && !Func_560da0(-1, 0)) {
        int g = m_playerData->m_nPlayerGroup;
        if (gPedGroupRaw_62c[g][4]) {
            int n = ((CMembership*)(gPedGroupRaw_62c[g] + 8))->Func_6121a0();
            if (n > 0) {
                float a = ((CGroupView_62c*)gPedGroupRaw_62c[m_playerData->m_nPlayerGroup])->Func_616ae0(0);
                if (a > 20.0f) {
                    float b = ((CGroupView_62c*)gPedGroupRaw_62c[m_playerData->m_nPlayerGroup])->Func_616ae0(0);
                    if (b < 100.0 && !gCurrArea) {
                        Say(n == 1 ? 0x9e : 0x9d, 0, 1.0f, 0, 0, 0);
                        for (int i = 0; i < 7; i++) {
                            CPed* m = ((CMembership*)(gPedGroupRaw_62c[m_playerData->m_nPlayerGroup] + 8))->GetMember(i);
                            if (m && RandomFloat(0.0f, 1.0f) < 0.5f)
                                m->Say(0x5c, RandomRange(3000, 4500), 1.0f, 0, 0, 0);
                        }
                    }
                }
            }
        }
    }
    if (!(field_46c & 0x100) && self->GetTotalLighting() <= 0.05 && !Func_440df0())
        Say(0x152, 0, 1.0f, 0, 0, 0);
}

class CTypedBulkCall_600510 {
public:
    void Call(unsigned int*, int, char); // 0x600510
};
class CTypedBulkCall_628270 {
public:
    void Call(unsigned int); // 0x628270
};
extern double gTypedDraft_8a1e18; // 0x8a1e18

// Field offsets follow the original object layout.
class CTypedBulkView_627771 {
public:
    void Func_62a0f0(int param_2);
};

// 0x62a0f0
void CTypedBulkView_627771::Func_62a0f0(int param_2) {
    int param_1 = (intptr_t)this;
    if (param_2 != -1) {
        ((CTypedBulkCall_628270*)(param_1))->Call((unsigned int)(*(unsigned int*)(param_1 + 0x5a0 + param_2 * 0x1c)));
    }
    return;
}

bool NextBulkCall_584a90(float*, float*, void*, unsigned int*, bool, bool, bool, bool, bool, bool, bool, bool); // 0x584a90
class CNextBulkCall_600510 {
public:
    void Call(unsigned int*, int, bool); // 0x600510
};
extern double gNextDraft_8a1e18; // 0x8a1e18

// draft: nearest eligible ped to the player's point, scanning gPedPool from the last slot down.
// Constants are the original's float/double literals (names unproven).
extern float gProbeDX_bfcdcc;                                     // 0xbfcdcc
extern float gProbeDY_bfcdd0;                                     // 0xbfcdd0
extern double gProbeScale_8a2228;                                 // 0x8a2228
extern float gBestInit_8a2488;                                    // 0x8a2488
extern float gDistThresh_8a1f7c;                                  // 0x8a1f7c
extern double gDistK_8a1d50;                                      // 0x8a1d50
extern double gDistAdd_8a1fc0;                                    // 0x8a1fc0
extern double gDistMul_8a1dd0;                                    // 0x8a1dd0
extern double gDistSub_8a1f70;                                    // 0x8a1f70
float* FindPlayerCoors_560ce0(float*, int);                       // 0x560ce0
char __fastcall Func_5fb9a0_629(void* ped, int /* unused edx */); // 0x5fb9a0
char __fastcall Func_5fbea0_629(void* ped, int /* unused edx */); // 0x5fbea0
float Func_415cd0_629(float* a, float* b, float* c);              // 0x415cd0
// 0x629540
int CPed::Func_629540() {
    int self = (intptr_t)this;
    CPlayerPedData* pd = this->m_playerData;
    float origin[3];
    FindPlayerCoors_560ce0(origin, -1);
    float probe[3] = {origin[0] + gProbeDX_bfcdcc * (float)gProbeScale_8a2228,
                      origin[1] + gProbeDY_bfcdd0 * (float)gProbeScale_8a2228,
                      0.0f};
    float best = gBestInit_8a2488;
    CPedPool_62a5* pool = gPedPool;
    int bestPed = 0;
    int count = pool->size;
    if (count == 0)
        return 0;
    for (int i = count - 1; i >= 0; i--) {
        char* ped = pool->objects + i * 0x7c4;
        if ((pool->flags[i] & 0x80) != 0 || *(int*)ped == 0)
            continue;
        if (Func_5fb9a0_629(ped, 0) || !Func_5fbea0_629(ped, 0) || ((CPedGroupRef_6290*)(gPedGroups_c96780[pd->m_nPlayerGroup] + 8))->Func_612120(ped))
            continue;
        if (*(int*)(ped + 0x598) == 8)
            continue;
        float* pos = *(int*)(ped + 0x14) == 0 ? (float*)(ped + 4) : (float*)(*(int*)(ped + 0x14) + 0x30);
        float dist = Func_415cd0_629(origin, probe, pos);
        float dx = pos[0] - origin[0];
        float dy = pos[1] - origin[1];
        float len = sqrtf(dx * dx + dy * dy);
        if (len > gDistThresh_8a1f7c)
            dist += (float)((len - gDistK_8a1d50) * gDistAdd_8a1fc0);
        int type = *(int*)(ped + 0x598);
        if (type > 6 && type < 0x11) {
            float f = (float)(dist * gDistMul_8a1dd0 - gDistSub_8a1f70);
            dist = f > 0.0f ? f : 0.0f;
        }
        if (dist < best) {
            best = dist;
            bestPed = (intptr_t)ped;
        }
    }
    return bestPed;
}

// draft: the player takes over a ped's group (the CODEPLR branch) or, when the ped is not one
// to take over, plays the short event branch. Callee roles are inferred from their use only.
extern unsigned char gNoJoinA_9e0ca4;                      // 0x9e0ca4
extern unsigned char gNoJoinB_9e0ca5;                      // 0x9e0ca5
extern unsigned char gNoJoinC_9e0ca6;                      // 0x9e0ca6
extern float gSpeechOk_8a1f38;                             // 0x8a1f38
extern float gGroupDist_8b7344;                            // 0x8b7344 (stored into the group membership +0x24: followers farther than this from the leader are dropped)
extern unsigned char gCodeplrR_944165;                     // 0x944165
extern unsigned char gCodeplrG_944171;                     // 0x944171
extern unsigned char gCodeplrB_94417d;                     // 0x94417d
void Func_4eed60_629(int, int, int, int, int);             // 0x4eed60
int Func_5701b0_629();                                     // 0x5701b0
float Func_56f540_629(int stat);                           // 0x56f540
void* FindPlayerPed_629(int player);                       // 0x560ee0
void Func_572cd0_629(int, float);                          // 0x572cd0
void Func_572370_629(int, int, float);                     // 0x572370
int Func_5a0b70_629(int, int, unsigned, int, const char*); // 0x5a0b70
void Func_5a0ea0_629(int, int);                            // 0x5a0ea0
void Func_5a0c80_629(int, unsigned);                       // 0x5a0c80
void Func_5a10a0_629(int, int);                            // 0x5a10a0

// 0x629930
void CPlayerPed::Func_629930(CEntity* e) {
    CPed* ped = (CPed*)e;
    if (ped->field_478 & 0x400) {
        this->Say(0x52, 0, 1.0f, 0, 0, 0);
        return;
    }
    if (ped->GetIntelligence()->GetTaskManager()->FindTaskByType(1000) != 0)
        return;
    if (ped->m_pedType != 8 && gNoJoinA_9e0ca4 == 0 && gNoJoinB_9e0ca5 == 0 && gNoJoinC_9e0ca6 == 0)
        return;
    if (gPedGroups[this->m_playerData->m_nPlayerGroup].membership.IsMember(ped))
        return;
    Func_4eed60_629(-1, 10000, 1, -1, -1);
    this->Say(0x7f, 0, 1.0f, 1, 0, 0);
    int n = Func_5701b0_629();
    int cap = this->m_playerData->m_nScriptLimitToGangSize;
    if (n >= cap)
        n = cap;
    if (Func_56f540_629(0xb5) == 1.0f || Func_56f540_629(0xb5) == gSpeechOk_8a1f38)
        n = 0;
    if ((gNoJoinA_9e0ca4 == 0 && gNoJoinB_9e0ca5 == 0 && gNoJoinC_9e0ca6 == 0) ||
        gPedGroups[this->m_playerData->m_nPlayerGroup].membership.CountFollowers() > 6) {
        if (gPedGroups[this->m_playerData->m_nPlayerGroup].membership.CountFollowers() >= n ||
            gPedGroups[this->m_playerData->m_nPlayerGroup].membership.CountFollowers() >= n) {
            // the ped refuses
            ped->Say(0x7d, 0x9c4, 1.0f, 1, 0, 0);
            CEventDontJoinPlayerGroup refuse((CReferenced*)this);
            ped->GetIntelligence()->GetEventGroup()->Add(&refuse, false);
            return;
        }
    }
    CPedGroup* oldGroup = FindPedGroupOf(ped);
    if (oldGroup)
        oldGroup->membership.Func_616d30(ped);
    CEventScriptCommand command(3, new CTaskComplexBeInGroup(((CPed*)FindPlayerPed_629(-1))->m_playerData->m_nPlayerGroup, 0), false);
    ped->GetIntelligence()->GetEventGroup()->Add(&command, false);
    gPedGroups[this->m_playerData->m_nPlayerGroup].membership.AddFollower(ped);
    gPedGroups[this->m_playerData->m_nPlayerGroup].Process();
    ped->Func_605100();
    CEventGroupEvent joined((CReferenced*)this, (COwned*)new CEventNewGangMember((CReferenced*)ped));
    gPedGroups[this->m_playerData->m_nPlayerGroup].intel.AddEvent(&joined);
    ped->field_470 &= 0xffefffffu;
    Func_572cd0_629(0xee, 1.0f);
    Func_572370_629(1, 0x150, 1.0f);
    int idx = (int)((char*)ped - gPedPool->objects) / 0x7c4;
    unsigned rgb = (((unsigned)gCodeplrR_944165 << 24) | ((unsigned)gCodeplrG_944171 << 16) | ((unsigned)gCodeplrB_94417d << 8)) | 0xff;
    int snd = Func_5a0b70_629(2, (unsigned)gPedPool->flags[idx] + idx * 0x100, rgb, 2, "CODEPLR");
    Func_5a0ea0_629(snd, 2);
    Func_5a0c80_629(snd, rgb);
    Func_5a10a0_629(snd, 1);
    ped->field_474 |= 0x2000;
    gPedGroups[this->m_playerData->m_nPlayerGroup].membership.field_24 = gGroupDist_8b7344;
    ped->Say(0x7e, 0x9c4, 1.0f, 1, 0, 0);
}

// draft: keeps the best candidate `other` for `self` (ecx): within maxDist, not blocked by the
// weapon test 0x628f80, scored by the heading difference to `angle`. Ghidra types param_2 as float;
// it is used as a pointer here. Scoring and the weight formula are reconstructed from the asm shape.
extern double gAngLo_8a1fa8;     // 0x8a1fa8
extern double gAngPeriod_8a1fb0; // 0x8a1fb0
extern double gAngHi_8a1fb8;     // 0x8a1fb8
extern double gAngScale_8a3e88;  // 0x8a3e88
extern float gAngNorm_945afc;    // 0x945afc
struct CPedView_626a10 {
    float Func_626a10(CPed* other); // 0x626a10 (ecx = the ped itself)
};
float Func_54cbd0_629(float x, float y);    // 0x54cbd0 (atan2-like)
bool Func_6283b0(int param_1, int param_2); // 0x6283b0

// 0x62a120
void CPed::Func_62a120(int other, int* outIdx, float* outBest, float maxDist, float angle) {
    int self = (intptr_t)this;
    float dx0 = 0.0f, dy0 = 0.0f;
    float* ps = (*(int*)&this->m_matrix) == 0 ? (float*)(self + 4) : (float*)((*(int*)&this->m_matrix) + 0x30);
    float* po = *(int*)(other + 0x14) == 0 ? (float*)(other + 4) : (float*)(*(int*)(other + 0x14) + 0x30);
    dx0 = po[0] - ps[0];
    dy0 = po[1] - ps[1];
    float dist = sqrtf(dx0 * dx0 + dy0 * dy0);
    if (dist > maxDist)
        return;
    if (this->ShouldDropTarget((CEntity*)(intptr_t)other, &this->m_weapons[this->m_currentWeaponSlot]))
        return;
    float heading = Func_54cbd0_629(dx0, dy0);
    float d = heading - angle;
    while (d > gAngLo_8a1fa8)
        d -= gAngPeriod_8a1fb0;
    while (d < gAngHi_8a1fb8)
        d += gAngPeriod_8a1fb0;
    d = d * gAngScale_8a3e88;
    if (d < 0.0f)
        d = -d;
    float weight = 1.0f - d / gAngNorm_945afc;
    if (dist > 1.0f)
        weight = (1.0f / sqrtf(dist)) * weight;
    float score = ((CPedView_626a10*)this)->Func_626a10((CPed*)(intptr_t)other) * weight;
    if (*outBest < score && !Func_6283b0(self, other)) {
        *outBest = score;
        *outIdx = other;
    }
}

// 0x6283b0
bool Func_6283b0(int param_1, int param_2) {
    int iVar1;
    bool bVar2;
    unsigned int* puVar3;
    unsigned char local_48[44];
    unsigned int local_1c;
    unsigned int local_18;
    unsigned int local_14;
    unsigned int local_10;
    unsigned int local_c;
    float local_8;

    iVar1 = param_1;
    if ((*(unsigned char*)(param_1 + 0x36) & 7) == 3) {
        ((CNextBulkCall_600510*)((void*)param_1))->Call((unsigned int*)(&local_10), (int)(4), (bool)(false));
        if ((*(unsigned int*)(iVar1 + 0x46c) & 0x4000000) != 0) {
            local_8 = local_8 + (float)gNextDraft_8a1e18;
        }
    } else {
        if (*(int*)(param_1 + 0x14) == 0) {
            puVar3 = (unsigned int*)(param_1 + 4);
        } else {
            puVar3 = (unsigned int*)(*(int*)(param_1 + 0x14) + 0x30);
        }
        local_10 = *puVar3;
        local_c = puVar3[1];
        local_8 = (float)puVar3[2];
    }
    iVar1 = param_2;
    if ((*(unsigned char*)(param_2 + 0x36) & 7) == 3) {
        ((CNextBulkCall_600510*)((void*)param_2))->Call((unsigned int*)(&local_1c), (int)(4), (bool)(false));
    } else {
        if (*(int*)(param_2 + 0x14) == 0) {
            puVar3 = (unsigned int*)(param_2 + 4);
        } else {
            puVar3 = (unsigned int*)(*(int*)(param_2 + 0x14) + 0x30);
        }
        local_1c = *puVar3;
        local_18 = puVar3[1];
        local_14 = puVar3[2];
    }
    bVar2 = NextBulkCall_584a90((float*)(&local_10), (float*)(&local_1c), (void*)(local_48), (unsigned int*)(&param_1), (bool)(true), (bool)(false), (bool)(false), (bool)(true), (bool)(false), (bool)(false), (bool)(false), (bool)(true));
    if (!bVar2) {
        return false;
    }
    return param_1 != iVar1;
}

extern char* gCamMatrix;       // 0xbfc45c (the camera placeable's matrix)
extern CVector gCamPos;        // 0xbfc44c (its position when it has none)
extern double gAngCone_8b7f20; // 0x8b7f20 (|heading| limit)
extern float gAngNone_8b7f58;  // 0x8b7f58 (score when the side is wrong)

// 0x62a330
void CPed::Func_62a330(int other, int* outIdx, float* outBest, float maxDist, float angle, char wantNegative) {
    int self = (intptr_t)this;
    float* ps = (*(int*)&this->m_matrix) == 0 ? (float*)(self + 4) : (float*)((*(int*)&this->m_matrix) + 0x30);
    float* po = *(int*)(other + 0x14) == 0 ? (float*)(other + 4) : (float*)(*(int*)(other + 0x14) + 0x30);
    float* pc = gCamMatrix == 0 ? (float*)&gCamPos : (float*)(gCamMatrix + 0x30);
    float dx0 = po[0] - ps[0];
    float dy0 = po[1] - ps[1];
    float dz0 = po[2] - ps[2];
    float dist = sqrtf(dx0 * dx0 + dy0 * dy0 + dz0 * dz0);
    if (dist > maxDist)
        return;
    if (((CPed*)this)->ShouldDropTarget((CEntity*)other, (CWeapon*)(self + 0x5a0 + (*(unsigned char*)&this->m_currentWeaponSlot) * 0x1c)))
        return;
    float d = Func_54cbd0_629(po[0] - pc[0], po[1] - pc[1]) - angle;
    while (d > gAngLo_8a1fa8)
        d -= gAngPeriod_8a1fb0;
    while (d < gAngHi_8a1fb8)
        d += gAngPeriod_8a1fb0;
    float a = d < 0.0f ? -d : d;
    if (a >= gAngCone_8b7f20)
        return;
    float score;
    if (!wantNegative)
        score = d < 0.0f ? d : gAngNone_8b7f58;
    else
        score = d > 0.0f ? -d : gAngNone_8b7f58;
    if (*outBest < score) {
        *outBest = score;
        *outIdx = other;
    }
}

// Partial draft of 0x62b200 (2553 bytes; Ped.h calls it AcquireTarget, the decomp returns int). Drafted:
// the held-target check and the setup. NOT drafted yet: the scans of the three pools (DAT_00c018a8,
// DAT_00c018ac, DAT_00c018b4) and the probe-based candidate search, so this does not reach the asm.
extern float gC_8a3910;                   // 0x8a3910 (initial best score)
extern double gC_8a1d30;                  // 0x8a1d30 (angle limit for the scan)
extern double gC_8a2448;                  // 0x8a2448 (offset)
extern float gC_bfc598;                   // 0xbfc598
float Func_54cae0(int a, int b, float c); // 0x54cae0
float Func_54ca40(float a);               // 0x54ca40

// 0x62b200
void CPed::AcquireTarget() {
    int p = (intptr_t)this;
    char* self = (char*)p;
    unsigned weapon = *(unsigned*)(self + 0x5a0 + *(unsigned char*)(self + 0x718) * 0x1c);
    unsigned char skill = this->GetCurrentWeaponSkill();
    char* wp = Func_7771e0_628((int)weapon, skill);
    float range = *(float*)(wp + 4);
    int* slot = (int*)(self + 0x71c);
    if (*slot != 0) {
        int target = *slot;
        float* tp = *(int*)(target + 0x14) == 0 ? (float*)(target + 4) : (float*)(*(int*)(target + 0x14) + 0x30);
        float* sp = (*(int*)&this->m_matrix) == 0 ? (float*)(p + 4) : (float*)((*(int*)&this->m_matrix) + 0x30);
        float dx = tp[0] - sp[0];
        float dy = tp[1] - sp[1];
        float dist = sqrtf(dx * dx + dy * dy);
        float lim = Func_76de70_627((void*)target, (void*)p) * range;
        if (dist > lim) {
            ((CEntity*)(intptr_t)target)->CleanUpOldReference((void**)slot);
            *slot = 0;
            return;
        }
        return;
    }
    float bestScore = gC_8a3910;
    float heading = Func_54cbd0_629(*(float*)(*(int*)(self + 0x14) + 0x10), *(float*)(*(int*)(self + 0x14) + 0x14));
    CPad* pad = 0; // sic: the original calls through a null pad for a non-player ped
    if (*(int*)(self + 0x598) == 0)
        pad = GetPad_550530(0);
    else if (*(int*)(self + 0x598) == 1)
        pad = GetPad_550530(1);
    short s = pad->Func_550650();
    float a = (float)s < 0 ? -(float)s : (float)s;
    if (a <= gC_8a1d30) {
        s = pad->Func_550700();
        a = (float)s < 0 ? -(float)s : (float)s;
    }
    (void)bestScore;
    (void)heading;
    (void)a;
    (void)gC_8a2448;
    (void)gC_bfc598;
    (void)Func_54ca40;
    (void)Func_54cae0;
    // The pool scans are not drafted yet: no candidate is chosen here.
    return;
}

// Partial draft of 0x62bc00 (1434 bytes; Ped.h calls it SwitchTarget). Drafted: the setup and the
// commit of the chosen target. NOT drafted yet: the three pool scans (0xc018a8, 0xc018b4, 0xc018ac) that
// call 0x62a330, and the task-creation branch with its EH frame (0x4b7f60, 0x4b2b30, 0x612ef0, ...).
extern float gC_bfcdcc; // 0xbfcdcc (the no-object fallback offset)
extern float gC_bfcdd0; // 0xbfcdd0
// (redeclaration of Func_602970 dropped: stubbed above)
// 0x62bc00
void CPed::SwitchTarget(CEntity* arg2, int arg3) {
    int p = (intptr_t)this;
    int target = (intptr_t)arg2;
    int b = arg3;
    char* self = (char*)p;
    unsigned weapon = *(unsigned*)(self + 0x5a0 + *(unsigned char*)(self + 0x718) * 0x1c);
    unsigned char skill = this->GetCurrentWeaponSkill();
    char* wp = Func_7771e0_628((int)weapon, skill);
    float range = *(float*)(wp + 4);
    int chosen = 0;
    float bestScore = gC_8a3910;
    float dx = gC_bfcdcc;
    float dy = gC_bfcdd0;
    (void)b;
    (void)bestScore;
    if (target != 0) {
        float* tp = (*(int*)&arg2->m_matrix) == 0 ? (float*)(target + 4) : (float*)((*(int*)&arg2->m_matrix) + 0x30);
        float* cp = gCamMatrix == 0 ? (float*)&gCamPos : (float*)(gCamMatrix + 0x30);
        dx = tp[0] - cp[0];
        dy = tp[1] - cp[1];
    }
    float heading = Func_54cbd0_629(dx, dy);
    (void)heading;
    (void)range;
    // The pool scans are not drafted yet: chosen stays 0 and the commit below is the only path.
    if (chosen == 0)
        return;
    int* slot = (int*)(self + 0x71c);
    if (*slot != 0)
        ((CEntity*)(intptr_t)*slot)->CleanUpOldReference((void**)slot);
    *slot = chosen;
    ((CEntity*)(intptr_t)chosen)->RegisterReference((void**)slot);
    *(unsigned char*)(*(int*)(self + 0x480) + 0x85) = 1;
    return;
}
