// 0x6528a0-0x652fa4: trivial virtual overrides
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "EffectId.h"
#include "Common.h"
#include "Task.h"
#include "tasks/TaskSimpleClasses.h"
#include "tasks/TaskPlaceholders.h"
#include "Ped.h"
#include "PedIntelligence.h"
#include "Automobile.h"
#include "Weapon.h"
#include "Vector.h"
#include "AccidentManager.h"
#include "EventGroup.h"
#include "events/EventClasses.h"
#include <math.h>
#include "Timer.h"
#include "DataGlobalsC.h"
#include "Shadows.h"
#include "events/EventGlobalGroup.h"
#include "CarEnterExit.h"
#include "GameFlags.h"
#include "WaterLevel.h"

// 0x6528a0
CTaskSimpleDead::CTaskSimpleDead(int a0, char a1) {
    m_TimeOfDeathMs = a0;
    field_c = (a1 & 1) + (a1 & 1) | field_c & 249 | 1;
}

// 0x6528e0
int CTaskSimpleDead::GetTaskType() { return 218; }

// 0x6528f0
bool CTaskSimpleDead::MakeAbortable(CPed* a, int b, CEvent* c) { return true; }

// field_c: bit 0 just died (first call), bit 1 falls on its own legs / stays, bit 2 blood pool made.
// First call: the death anim, ped state 0x37, the weapon model dropped, the dead-ped event;
// then (when it came to rest) the body's lean angles are set (+0x518 / +0x520), after 2 s a blood
// pool grows under it (not in water) and peds nearby (within a growing radius) are scared
// 0x652910
bool CTaskSimpleDead::ProcessPed(CPed* p) {
    CPed* ped = p;
    bool isPlayer = false;
    bool fallen = false;
    if (field_c & 1) {
        if (ped->m_nPedFlags & 0x100) {
            int door = ComputeTargetDoorToExit(ped->m_pVehicle, ped);
            if (door == 10 || door == 11)
                CAnimManager::BlendAnimation(ped->m_rwObject, 0, 0xbb, 4.0f);
            else
                CAnimManager::BlendAnimation(ped->m_rwObject, 0, 0xbc, 4.0f);
        }
        ped->SetPedState(0x37);
        field_c &= ~1;
        if ((ped->m_nPedFlags & 1) || ((ped->m_nPedFlags >> 1) & 1))
            fallen = true;
        if (((CPed*)FindPlayerPed(0))->m_pTargetedObject == ped)
            isPlayer = true;
        else if (FindPlayerPed(1) && ((CPed*)FindPlayerPed(1))->m_pTargetedObject == ped)
            isPlayer = true;
        if (!(field_c & 2) && !ped->m_standingOnEntity && !isPlayer)
            ped->m_flags &= ~1u;
        ped->m_fHealth = 0.0f;
        ped->RemoveWeaponModel(GetWeaponInfo(ped->m_weapons[ped->m_currentWeaponSlot].type, 1)->model);
        ped->m_currentWeaponSlot = 0;
        if (!ped->IsPlayer()) {
            ped->RemoveWeaponAnims(0, -1000.0f);
            ped->CreateDeadPedWeaponPickups();
            ped->CreateDeadPedMoney();
        }
        CEventDeadPed ev(ped, ((unsigned char)field_c >> 1) & 1, m_TimeOfDeathMs);
        GetEventGlobalGroup()->Add(&ev, false);
        CAccidentManager::GetInstance()->ReportAccident(ped);
    }
    bool lean = false;
    if (!(field_c & 1) && (field_c & 2) && (ped->m_nPedFlags & 1)) {
        ped->m_flags &= ~1u;
        field_c &= ~2;
        CAnimBlendAssociation* a = CAnimManager::BlendAnimation(ped->m_rwObject, 0, 0x27, 8.0f);
        a->flags &= 0xfff7;
        lean = true;
    } else if ((ped->m_flags & 1) && !(field_c & 2) && (ped->m_nPedFlags & 1) && !ped->m_standingOnEntity &&
               ((CPed*)FindPlayerPed(0))->m_pTargetedObject != ped &&
               (!FindPlayerPed(1) || ((CPed*)FindPlayerPed(1))->m_pTargetedObject != ped) && !isPlayer) {
        ped->m_flags &= ~1u;
        lean = true;
    } else if (fallen) {
        lean = true;
    }
    if (lean) {
        CMatrixLink* m = ped->m_matrix;
        float* f = &ped->m_surfaceNormal.x;
        float a = m->up.y * f[1] + f[0] * m->up.x + m->up.z * f[2];
        float b = m->right.y * f[1] + m->right.x * f[0] + m->right.z * f[2];
        if (b < -1.0)
            b = -1.0f;
        else if (b > 1.0)
            b = 1.0f;
        ped->m_pedIK.m_fSlopeRoll = asin(b); // 0x8545b0 is _CIasin (the original; was acos)
        if (a < -1.0)
            a = -1.0f;
        else if (a > 1.0)
            a = 1.0f;
        ped->m_pedIK.m_fSlopePitch = asin(a);
    }
    // sic: 0x6e28b0 is CAutomobile's method (Automobile.cpp), and the original calls it with this = the ped
    ((CAutomobile*)ped)->MakeTyresMuddy();
    if (BloodOn() && !(field_c & 2)) {
        unsigned dt = gTimeMs - m_TimeOfDeathMs;
        float t;
        if (dt < 2000)
            t = 0.0f;
        else if (dt > 7000)
            t = 0.75000006f;
        else
            t = (float)((dt - 2000) * 0.0001500000071246177);
        CEntity** peds = ped->m_intelligence->m_pedScanner.m_apEntities;
        for (int i = 0; i < 16; i++) {
            CPed* o = (CPed*)peds[i];
            if (o) {
                float* op = o->m_matrix ? &o->m_matrix->pos.x : &o->m_placement.x;
                CVector* mp = ped->GetPosition();
                CVector d;
                d.x = op[0] - mp->x;
                d.y = op[1] - mp->y;
                d.z = op[2] - mp->z;
                float d2 = d.y * d.y + d.x * d.x + d.z * d.z;
                if (d2 < t * t) {
                    o->m_nPedFlags |= 0x10000000;
                    o->m_nDeathTimeMS = 200;
                }
            }
        }
        if (dt > 2000 && !(field_c & 4)) {
            float* pp = ped->m_matrix ? &ped->m_matrix->pos.x : &ped->m_placement.x;
            CVector pos;
            pos.x = pp[0];
            pos.y = pp[1];
            pos.z = pp[2];
            dt -= 2000;
            if (dt <= gTimeMs - gPrevTimeInMs) {
                float* q = ped->m_matrix ? &ped->m_matrix->pos.x : &ped->m_placement.x;
                float level;
                if (GetWaterLevelNoWaves(q[0], q[1], q[2], &level, 0, 0)) {
                    float* r = ped->m_matrix ? &ped->m_matrix->pos.x : &ped->m_placement.x;
                    if (!(level < r[2]))
                        field_c |= 4;
                }
            }
            if (!(field_c & 4) && BloodOn()) {
                if (dt < 5000) {
                    float v = (float)dt;
                    StoreStaticShadow(MakeEffectId(this, 0x11), 1, gShadowTextures[8], &pos, (float)(v * 0.0001500000071246177), 0.0f,
                                      0.0f, (float)(v * -0.0001500000071246177), 0xff, 0xc8, 0, 0, 4.0f, 1.0f, 40.0f, 0, 0.0f);
                } else {
                    AddPermanentShadow(1, gShadowTextures[8], &pos, 0.75000006f, 0.0f, 0.0f, -0.75000006f, 0xff, 0xc8, 0, 0, 4.0f, 40000, 1.0f);
                    field_c |= 4;
                }
            }
        }
    }
    if (field_c & 2) {
        ped->m_nPedFlags &= ~3u;
    } else {
        ped->m_pedIK.m_flags |= 8;
        CVector z;
        z.x = 0.0f;
        z.y = 0.0f;
        z.z = 0.0f;
        ped->m_vecMoveSpeed.x = z.x;
        ped->m_vecMoveSpeed.y = z.y;
        ped->m_vecMoveSpeed.z = z.z;
    }
    return false;
}

// deleting dtor: annotated here because this unit emits the class's vtable
// 0x65a5c0 target: ??_GCTaskSimpleDead@@UAEPAXI@Z
