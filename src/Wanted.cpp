#include "Common.h"
#include <float.h>
#include "Vector.h"
#include "Darkel.h"
#include "DataGlobals.h"
#include <windows.h>
#include "Ped.h"
#include "PlayerPed.h"
#include "Wanted.h"
#include "Vehicle.h"
#include "Pool.h"
#include <stdio.h>
#include <new>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "PS2Keyboard.h"
#include "PlaceName.h"
#include "CurrentVehicle.h"
#include "Zone.h"
#include "BaseModelInfo.h"
#include "VehicleModelInfo.h"
#include "AEAudioEntity.h"
#include "Text.h"
#include "Timer.h"
#include "Pools.h"
#include "PlayerInfo.h"
#include "OnscreenTimer.h"
int g_940880 = 6; // 0x940880

// Unit 0x57abf0-0x57c2e0 (split from unit_56061a.cpp; start: low objmap boundary, behaviour agrees): wanted level.
CPlaceName gPauseMapZone; // 0xc0fed8
CCurrentVehicle g_c0fee0; // 0xc0fee0
int gMaxChaos = 9200; // 0x940884
char g_c0fee4; // 0xc0fee4
// CDarkel's state (.bss) lives in Darkel.cpp's block; defined here because a definition in Darkel.cpp changes
// Update's code there (see the note in Darkel.cpp)
short CDarkel::Status; // 0x9e21f4



// 0x57abf0
void Func_57abf0() {
    gPauseMapZone.m_pZone = 0;
    gPauseMapZone.m_nAdditionalTimer = 0;
    gOnscreenTimer.Init();
    g_c0fee0.m_pVehicle = 0;
}

void TransformEntryExitPosition(CVector* pos); // 0x441c00
CZone* FindSmallestZone(float* pos, char skipFlagged); // 0x585d70
void Func_594c80(const char* a, int b);              // 0x594c80
void Func_595080(const char* a0);                     // 0x595080
extern CText gText; // 0x949960
// the zone the player is in (+0) and a countdown (+4) while it shows; pushes its name to the HUD
// 0x57ac30
void CPlaceName::Process() {
    CPlayerPed* ped = gPlayerInfos[gPlayerIndex].m_ped;
    float pos[3];
    const char* name; // sic: read uninitialised when there is no zone
    if (ped->m_nPedFlags & 0x100) {
        CVehicle* veh = ped->m_pVehicle;
        float* v = veh->m_matrix ? &veh->m_matrix->pos.x : &veh->m_placement.x;
        pos[0] = v[0];
        pos[1] = v[1];
        pos[2] = v[2];
    } else {
        float* v = ped->m_matrix ? &ped->m_matrix->pos.x : &ped->m_placement.x;
        pos[0] = v[0];
        pos[1] = v[1];
        pos[2] = v[2];
        TransformEntryExitPosition((CVector*)pos);

    }
    CZone* zone = FindSmallestZone(pos, 0);
    if (!zone) {
        m_pZone = zone;
        m_nAdditionalTimer = 0;
    }
    CZone* cur = m_pZone;
    if ((zone == cur || gCurrArea) && cur || zone && cur && zone->labelWords[0] == cur->labelWords[0] && zone->labelWords[1] == cur->labelWords[1]) {
        if (m_nAdditionalTimer)
            m_nAdditionalTimer -= 1;
    } else {
        m_pZone = zone;
        m_nAdditionalTimer = 250;
    }
    if (m_pZone)
        name = m_pZone->Func_585a00();
    Func_594c80(name, 0);
}

// the player's vehicle (+0) when in one; its model's name to the HUD
// 0x57ad50
void CCurrentVehicle::Process() {
    CPlayerPed* ped = gPlayerInfos[gPlayerIndex].m_ped;
    if (ped->m_nPedFlags & 0x100) {
        CVehicle* veh = ped->m_pVehicle;
        m_pVehicle = veh;
        if (veh) {
            Func_595080(gText.Get(((CVehicleModelInfo*)gModelInfos[veh->m_modelIndex])->m_szGameName));
            return;
        }
    } else {
        m_pVehicle = 0;
    }
    Func_595080(0);
}

// 0x57adb0
void Func_57adb0() {
    gPauseMapZone.Process();
    gOnscreenTimer.Process();
    g_c0fee0.Process();
}

// 0x57add0
void Func_57add0() {
    g_940880 = 6;
    gMaxChaos = 9200;
    g_c0fee4 = 0;
}

extern int gMaxChaos;                             // 0x940884
void IncrementStat_572cd0(unsigned short stat, float v); // 0x572cd0
// wanted level (+0x2c) from the chaos value (+0), clamped to the maximum (0x940884);
// +0x19/+0x1a/+0x1c cop counts per level (placeholder meaning)
// 0x57adf0
void CWanted::UpdateWantedLevel() {
    CWanted* b = this;
    int old = this->m_WantedLevel;
    if (b->m_ChaosLevel > gMaxChaos)
        b->m_ChaosLevel = gMaxChaos;
    int chaos = b->m_ChaosLevel;
    if (chaos >= 4600) {
        IncrementStat_572cd0(0x83, (float)(6 - old));
        this->m_WantedLevel = 6;
        this->m_MaxCopsInPursuit = 10;
        this->field_1a = 3;
        this->m_ChanceOnRoadBlock = 30;
    } else if (chaos >= 2400) {
        IncrementStat_572cd0(0x83, (float)(5 - old));
        this->m_WantedLevel = 5;
        this->m_MaxCopsInPursuit = 8;
        this->field_1a = 3;
        this->m_ChanceOnRoadBlock = 24;
    } else if (chaos >= 1200) {
        IncrementStat_572cd0(0x83, (float)(4 - old));
        this->m_WantedLevel = 4;
        this->m_MaxCopsInPursuit = 6;
        this->field_1a = 2;
        this->m_ChanceOnRoadBlock = 18;
    } else if (chaos >= 550) {
        IncrementStat_572cd0(0x83, (float)(3 - old));
        this->m_WantedLevel = 3;
        this->m_MaxCopsInPursuit = 4;
        this->field_1a = 2;
        this->m_ChanceOnRoadBlock = 12;
    } else if (chaos >= 180) {
        IncrementStat_572cd0(0x83, (float)(2 - old));
        this->m_WantedLevel = 2;
        this->m_MaxCopsInPursuit = 3;
        this->field_1a = 2;
        this->m_ChanceOnRoadBlock = 0;
    } else if (chaos >= 50) {
        IncrementStat_572cd0(0x83, (float)(1 - old));
        this->m_WantedLevel = 1;
        this->m_MaxCopsInPursuit = 1;
        this->field_1a = 1;
        this->m_ChanceOnRoadBlock = 0;
    } else {
        if (old == 1)
            IncrementStat_572cd0(0x84, 1.0f);
        this->m_WantedLevel = 0;
        this->m_MaxCopsInPursuit = 0;
        this->field_1a = 0;
        this->m_ChanceOnRoadBlock = 0;
    }
    if (old != this->m_WantedLevel)
        this->m_LastTimeWantedLevelChanged = gTimeMs;
    if ((char)b->m_Flags & 7) {
        this->m_MaxCopsInPursuit = 0;
        this->field_1a = 0;
        this->m_ChanceOnRoadBlock = 0;
    }
}

extern int gMaxChaos; // 0x940884
// 0x57afc0
void SetMaxWantedLevel(int level) {
    static const int chaos[7] = {0, 0x73, 0x16d, 0x36b, 0x708, 0xdac, 0x1af4};
    if ((unsigned)level <= 6) {
        g_940880 = level;
        gMaxChaos = chaos[level];
    }
}

// 0x57b0a0
int CWanted::AreSwatRequired() {
    if (m_WantedLevel != 4 && !(m_Flags & 8)) {
        return 0;
    }
    return 1;
}

// 0x57b0c0
int CWanted::AreFbiRequired() {
    if (m_WantedLevel != 5 && !(m_Flags & 16)) {
        return 0;
    }
    return 1;
}

// 0x57b0e0
int CWanted::AreArmyRequired() {
    if (m_WantedLevel != 6 && !(m_Flags & 32)) {
        return 0;
    }
    return 1;
}

// 0 when flag bits 0-2 of +0x1e are set, 1 at level 3, 2 at levels 4-6, else 0
// 0x57b100
int CWanted::NumOfHelisRequired() {
    if (m_Flags & 7)
        return 0;
    int lvl = this->m_WantedLevel;
    if (lvl != 3)
        return (unsigned)(lvl - 4) <= 2 ? 2 : 0;
    return 1;
}

// clears the 16 crime records (0x1c each from +0x34)
// 0x57b140
void CWanted::ClearQdCrimes() {
    CCrimeBeingQd* p = m_crimes;
    for (int i = 16; i; i--) {
        p->type = 0;
        p++;
    }
}

extern char g_c0fee4;          // 0xc0fee4
// 0x57b430
bool CWanted::IsInPursuit(CPed* cop) {
    for (int i = 0; i < 10; i++) {
        if (m_CopsInPursuit[i] == cop) {
            return true;
        }
    }
    return false;
}

// 0x57b460
void Func_57b460() {
    CWanted* w = FindPlayerWanted(-1); // the player record's +4: the object 0x57b100 and friends read
    if ((char)w->m_Flags & 7 || w->m_WantedLevel != 3 && (unsigned)(w->m_WantedLevel - 4) > 2)
        g_c0fee4 = 1;
}

// wanted-state reset (the object 0x564830 creates, 0x29c): counters, 16 records of 0x1c, flags
// behavioural
// 0x57b490
void CWanted::Func_57b490() {
    m_Flags &= 0xc0;
    this->m_Multiplier = 1.0f;
    m_ChaosLevel = 0;
    m_ChaosLevelBeforeParole = 0;
    m_LastTimeWantedDecreased = 0;
    m_LastTimeWantedLevelChanged = 0;
    m_TimeOfParole = 0;
    this->m_NumCopsInPursuit = 0;
    this->m_MaxCopsInPursuit = 0;
    this->m_TimeCounting = 0;
    this->m_StoredPoliceBackOff = 0;
    this->m_WantedLevel = 0;
    this->m_WantedLevelBeforeParole = 0;
    this->field_1a = 0;
    this->field_1b = 0;
    this->m_ChanceOnRoadBlock = 0;
    for (int i = 0; i < 10; i++)
        m_CopsInPursuit[i] = 0;
    for (int i = 0; i < 16; i++)
        m_crimes[i].type = 0;
}

// 0x57b510
void CWanted::Func_57b510() { Func_57b490(); }

// 0x57b520
void CWanted::RegisterCrime(int type, CVector* pos, CPed* victim, bool policeVictim) { AddCrimeToQ(type, victim, pos, 0, policeVictim); }

// peds with +0x598 == 6 that pass 0x5fbea0, and vehicles (flag +0x428 bit 0 or model 0x1f1, not the
// player's, status not 4/5) closer than radius to (x, y, z)
// 0x57b690
void CWanted::SetWantedLevelNoDrop(int a0) {
    if (m_WantedLevel < m_WantedLevelBeforeParole) {
        Func_57b580(m_WantedLevelBeforeParole);
    }
    if (a0 > m_WantedLevel) {
        Func_57b580(a0);
    }
}

// 0x57b660
void CWanted::CheatWantedLevel(int a0) {
    if (a0 > g_940880) {
        SetMaxWantedLevel(a0);
    }
    Func_57b580(a0);
    UpdateWantedLevel();
}

// 0x57b710
int Func_57b710(CVector pos, float radius) {
    ObjectPool<CPed>* pool = gPedPool;
    int n = 0;
    for (int i = pool->size; i;) {
        i--;
        if (pool->flags[i].free)
            continue;
        CPed* e = &pool->objects[i];
        if (!e || e->m_pedType != 6)
            continue;
        if (!e->IsAlive())
            continue;
        CVector* v = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement.x;
        float dx = pos.x - v->x, dy = pos.y - v->y, dz = pos.z - v->z;
        if (sqrtf(dx * dx + dy * dy + dz * dz) < radius)
            n++;
    }
    ObjectPool<CVehiclePoolSlot>* vpool = gVehiclePool;
    for (int i = vpool->size; i;) {
        i--;
        if (vpool->flags[i].free)
            continue;
        CVehiclePoolSlot* e = &vpool->objects[i];
        if (!e)
            continue;
        if (!(e->m_vehicleFlagBytes[0] & 1) && e->m_modelIndex != 0x1f1)
            continue;
        if (e == FindPlayerVehicle(-1, false))
            continue;
        unsigned char st = (unsigned char)(char)e->m_typeStatus >> 3;
        if (st == 4 || st == 5)
            continue;
        float* v = e->m_matrix ? &e->m_matrix->pos.x : &e->m_placement.x;
        float dx = pos.x - v[0], dy = pos.y - v[1], dz = pos.z - v[2];
        if (sqrtf(dx * dx + dy * dy + dz * dz) < radius)
            n++;
    }
    return n;
}

// crime records: reported after 500 ms (0x57b240), forgotten after 10 s
// 0x57b8c0
void CWanted::UpdateCrimesQ() {
    for (int i = 0; i < 16; i++) {
        CCrimeBeingQd* r = &m_crimes[i];
        int type = r->type;
        if (!type)
            continue;
        if (gTimeMs > r->startTime + 500 && !r->reported) {
            ReportCrimeNow(type, &r->pos, (char)r->flag2);
            r->reported = 1;
        }
        if (gTimeMs > r->startTime + 10000)
            r->type = 0;
    }
}

// the a1 slots (+0x1f4..) nearest to the player whose entity is at a0 (up to 10 slots):
// bool: a0 is among those a1 nearest (the squared distance is from the player's position)
// 0x57b930
bool CWanted::IsClosestCop(CPed* a0, int a1) {
    CPed* list[10];
    CPed* result[10] = {0};
    float dist[10] = {FLT_MAX, FLT_MAX, FLT_MAX, FLT_MAX, FLT_MAX, FLT_MAX, FLT_MAX, FLT_MAX, FLT_MAX, FLT_MAX}; // the original stores 0x8a3e6c ten times (fst)
    int n = 0;
    for (int i = 0; i < 10; i++) {
        if (m_CopsInPursuit[i])
            list[n++] = m_CopsInPursuit[i];
    }
    // the position: the matrix's +0x30 when there is one, else the entity's +4
    CPed* ref = (CPed*)(FindPlayerPed(-1));
    CVector* rp = ref->m_matrix ? &ref->m_matrix->pos : (CVector*)&ref->m_placement.x;
    for (int i = 0; i < n; i++) {
        CPed* e = list[i];
        float* p = e->m_matrix ? &e->m_matrix->pos.x : &e->m_placement.x;
        float dx = rp->x - p[0];
        float dy = rp->y - p[1];
        float dz = rp->z - p[2];
        dist[i] = dx * dx + dy * dy + dz * dz;
    }

    for (int k = 0; k < a1; k++) {
        float min = FLT_MAX;
        int idx = -1;
        for (int i = 0; i < n; i++) {
            if (dist[i] < min) {
                min = dist[i];
                idx = i;
            }
        }
        if (idx != -1) {
            result[k] = list[idx];
            dist[idx] = FLT_MAX;
            list[idx] = 0;
        }
    }
    for (int k = 0; k < a1; k++) {
        if (result[k] == a0)
            return true;
    }
    return false;
}

// 0x57be20
void CWanted::RemovePursuitCop(CPed* cop) {
    CPed** list = m_CopsInPursuit;
    for (int i = 0; i < 10; i++)
        if (list[i] == cop) {
            list[i] = 0;
            m_NumCopsInPursuit--;
            return;
        }
}

extern short gWeatherRegion;                           // 0xd0d064 (placeholder meaning)
CVector* FindPlayerCoors_560ce0(CVector* out, int player); // 0x560ce0
void CheckRestrictedAreas(char a);                     // 0x444410
void SetStatValue(unsigned short stat, float v);       // 0x570900
void Func_572f40(unsigned short stat, float v);        // 0x572f40
// per-frame update of the wanted state (behavioural)
// 0x57beb0
void CWanted::Func_57beb0() {
    if (this->m_WantedLevel >= 5) {
        if (!this->m_TimeCounting) {
            this->m_CurrentChaseTime = 0;
            this->m_TimeCounting = 1;
            this->m_CurrentChaseTimeCounter = gTimeMs;
        }
        if (this->m_TimeCounting && gTimeMs - this->m_CurrentChaseTimeCounter > 1000) {
            this->m_CurrentChaseTime += 1;
            this->m_CurrentChaseTimeCounter = gTimeMs;
        }
    } else if (this->m_TimeCounting) {
        Func_572f40(0x33, (float)this->m_CurrentChaseTime);
        SetStatValue(0x34, (float)this->m_CurrentChaseTime);
        this->m_TimeCounting = 0;
    }
    if (gTimeMs > this->m_TimeOfParole + 20000) {
        this->m_ChaosLevelBeforeParole = 0;
        this->m_WantedLevelBeforeParole = 0;
    }
    if (gTimeMs - this->m_LastTimeWantedDecreased > 1000) {
        bool calm = gWeatherRegion == 0 || gWeatherRegion == 4;
        if (this->m_WantedLevel <= 1 || calm && !gCurrArea) {
            if (FindPlayerVehicle(-1, false) && ((FindPlayerVehicle(-1, false))->IsLawEnforcementVehicle() || (FindPlayerVehicle(-1, false))->m_nVehicleSubType == 4 || (FindPlayerVehicle(-1, false))->m_nVehicleSubType == 3)) {
                this->m_LastTimeWantedDecreased = gTimeMs;
            } else {
                CVector tmp;
                CVector* p = FindPlayerCoors_560ce0(&tmp, -1);
                if (!Func_57b710(*p, 18.0f)) {
                    this->m_LastTimeWantedDecreased = gTimeMs;
                    if (calm)
                        m_ChaosLevel -= 2;
                    else
                        m_ChaosLevel -= 1;
                    m_ChaosLevel &= (m_ChaosLevel < 0) - 1;
                    UpdateWantedLevel();
                    CheckRestrictedAreas(1);
                }
            }
        } else {
            this->m_LastTimeWantedDecreased = gTimeMs;
        }
        UpdateCrimesQ();
        unsigned char count = 0;
        bool gap = false, broken = false;
        CPed** list = m_CopsInPursuit;
        for (int i = 0; i < 10; i++) {
            if (!list[i])
                gap = true;
            else {
                count++;
                if (gap)
                    broken = true;
            }
        }
        if (count != m_NumCopsInPursuit) {
            printf("CopPursuit total messed up: re-setting\n");
            m_NumCopsInPursuit = count;
        }
        if (broken) {
            printf("CopPursuit pointer list messed up: re-sorting\n");
            bool done = true;
            for (unsigned char i = 0; i < 10; i++) {
                if (list[i])
                    continue;
                unsigned char j;
                for (j = i; j < 10; j++)
                    if (list[j])
                        break;
                if (j < 10) {
                    list[i] = list[j];
                    list[j] = 0;
                    done = false;
                } else if (done)
                    break;
            }
        }
    }
    char hasFlags = (m_Flags & 7) != 0;
    if (this->m_StoredPoliceBackOff != hasFlags) {
        UpdateWantedLevel();
        this->m_StoredPoliceBackOff = (m_Flags & 7) != 0;
    }
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
float g_940878 = 0.0004f; // 0x940878
// 0x89ae00 target: ??__Eg_c0fed4@@YAXXZ
float g_c0fed4 = g_940878 * 10.0; // 0xc0fed4

// 0x57b400
void Func_57b400(CPed* param_1, CPed** param_2, char* param_3) {
    int iVar1;

    iVar1 = 0;
    do {
        if (param_2[iVar1] == param_1) {
            param_2[iVar1] = 0;
            *param_3 = *param_3 + -1;
            return;
        }
        iVar1 = iVar1 + 1;
    } while (iVar1 < 10);
    return;
}

CPed* Func_57bce0(CPlaceable* param_1, CPed** param_2);  // 0x57bce0
void Func_57b400(CPed* param_1, CPed** param_2, char* param_3); // 0x57b400

// 0x57b6c0
void CWanted::ClearWantedLevelAndGoOnParole() {
    CWanted* puVar1;
    CWanted* iVar2;

    IncrementStat_572cd0((unsigned int)(0x84),(float)((float)(int)m_WantedLevel));
    puVar1 = FindPlayerWanted(-1);
    m_ChaosLevelBeforeParole = puVar1->m_ChaosLevel;
    iVar2 = FindPlayerWanted(-1);
    m_WantedLevelBeforeParole = iVar2->m_WantedLevel;
    m_TimeOfParole = gTimeMs;
    m_ChaosLevel = 0;
    m_WantedLevel = 0;
    return;
}

// 0x57be60
void CWanted::RemoveExcessPursuitCops() {
    CPed** iVar1;
    CPed* iVar2;
    int iVar3;

    if (this->m_MaxCopsInPursuit < this->m_NumCopsInPursuit) {
        iVar1 = this->m_CopsInPursuit;
        do {
            iVar2 = Func_57bce0(0, iVar1);
            iVar3 = 0;
            do {
                if (iVar1[iVar3] == iVar2) {
                    iVar1[iVar3] = 0;
                    this->m_NumCopsInPursuit = this->m_NumCopsInPursuit + -1;
                    break;
                }
                iVar3 = iVar3 + 1;
            } while (iVar3 < 10);
        } while (this->m_MaxCopsInPursuit < this->m_NumCopsInPursuit);
    }
    return;
}

// 0x57c160
unsigned int Func_57c160(CPlaceable* param_1, unsigned char param_2, CPed** param_3, unsigned char* param_4) {
    CPed* iVar1;

    if (param_2 == 0) {
        return 0;
    }
    while (true) {
        if (*param_4 < param_2) {
            return 1;
        }
        iVar1 = Func_57bce0(param_1, param_3);
        if (iVar1 == 0) break;
        Func_57b400(iVar1, param_3, (char*)(param_4));
    }
    return 0;
}

// Fields of CWanted used here: +0x18 count, +0x19 limit, +0x1e flags, +0x1f4 int[10] (see Wanted.h).
// 0x57c1b0
bool CWanted::CanCopJoinPursuit(CPed* ped) {
    CPed* copy[10];
    unsigned char flag;
    int i;

    if (m_Flags & 7) return false;
    for (i = 0; i < 10; i++) copy[i] = m_CopsInPursuit[i];
    flag = m_NumCopsInPursuit;
    return Func_57c160((CPlaceable*)ped, m_MaxCopsInPursuit, copy, &flag) != 0;
}

// 0x57c250
bool CWanted::SetPursuitCop(CPlaceable* ped) {
    CPed** arr = m_CopsInPursuit;
    int i;

    if (!CanCopJoinPursuit((CPed*)ped)) return false;
    while (m_MaxCopsInPursuit <= m_NumCopsInPursuit) {
        CPed* victim = Func_57bce0(ped, arr);
        for (i = 0; i < 10; i++) {
            if (arr[i] == victim) {
                arr[i] = 0;
                m_NumCopsInPursuit--;
                break;
            }
        }
    }
    for (i = 0; i < 10; i++) {
        if (arr[i] == 0) {
            m_NumCopsInPursuit++;
            arr[i] = (CPed*)ped;
            return true;
        }
    }
    return true;
}


// 0x57bce0
CPed* Func_57bce0(CPlaceable* param_1, CPed** param_2) {
    CPed* iVar1;
    float fVar2;
    CPlaceable* uVar3;
    float* pfVar4;
    float* pfVar5;
    int iVar6;
    CPed* local_c;
    float local_8;

    local_8 = 1.0;
    local_c = 0;
    if (param_1 != 0) {
        pfVar5 = &param_1->m_matrix->pos.x;
        if (param_1->m_matrix == 0) {
            pfVar5 = &param_1->m_placement.x;
        }
        uVar3 = (CPlaceable*)FindPlayerPed(-1);
        if (uVar3->m_matrix == 0) {
            pfVar4 = &uVar3->m_placement.x;
        } else {
            pfVar4 = &uVar3->m_matrix->pos.x;
        }
        local_8 = (pfVar4[2] - pfVar5[2]) * (pfVar4[2] - pfVar5[2]) +
                  (*pfVar4 - *pfVar5) * (*pfVar4 - *pfVar5) +
                  (pfVar4[1] - pfVar5[1]) * (pfVar4[1] - pfVar5[1]);
        if (local_8 < 1.0) {
            local_8 = 1.0;
        }
    }
    iVar6 = 0;
    do {
        iVar1 = param_2[iVar6];
        if (iVar1 != 0) {
            bool alive = ((iVar1))->IsAlive();
            iVar1 = param_2[iVar6];
            if (!alive) {
                return iVar1;
            }
            pfVar5 = &iVar1->m_matrix->pos.x;
            if (iVar1->m_matrix == 0) {
                pfVar5 = &iVar1->m_placement.x;
            }
            uVar3 = (CPlaceable*)FindPlayerPed(-1);
            if (uVar3->m_matrix == 0) {
                pfVar4 = &uVar3->m_placement.x;
            } else {
                pfVar4 = &uVar3->m_matrix->pos.x;
            }
            fVar2 = (pfVar4[2] - pfVar5[2]) * (pfVar4[2] - pfVar5[2]) +
                    (pfVar4[1] - pfVar5[1]) * (pfVar4[1] - pfVar5[1]) +
                    (*pfVar4 - *pfVar5) * (*pfVar4 - *pfVar5);
            if (local_8 < fVar2) {
                local_c = param_2[iVar6];
                local_8 = fVar2;
            }
        }
        iVar6 = iVar6 + 1;
    } while (iVar6 < 10);
    return local_c;
}


// 0x57b580
void CWanted::Func_57b580(int param_2) {
    CCrimeBeingQd* puVar1;
    int iVar2;

    if (gCheatActive[65] == '\0') {
        if (g_940880 < param_2) {
            param_2 = g_940880;
        }
        puVar1 = m_crimes;
        iVar2 = 0x10;
        do {
            puVar1->type = 0;
            puVar1++;
            iVar2 = iVar2 + -1;
        } while (iVar2 != 0);
        switch (param_2) {
            case 0:
                m_ChaosLevel = 0;
                break;
            case 1:
                m_ChaosLevel =0x46;
                UpdateWantedLevel();
                return;
            case 2:
                m_ChaosLevel =200;
                UpdateWantedLevel();
                return;
            case 3:
                m_ChaosLevel =0x23a;
                UpdateWantedLevel();
                return;
            case 4:
                m_ChaosLevel =0x4c4;
                UpdateWantedLevel();
                return;
            case 5:
                m_ChaosLevel =0x974;
                UpdateWantedLevel();
                return;
            case 6:
                m_ChaosLevel =0x120c;
                UpdateWantedLevel();
                return;
        }
        UpdateWantedLevel();
    }
    return;
}

extern "C" __declspec(noreturn) void __cdecl gta_missing_at(unsigned addr, const char* what);
int GangWarFightingGoingOn();             // 0x446950

// 0x57b160
int CWanted::AddCrimeToQ(int a2, CPed* victim, CVector* pos, int seen, unsigned char policeVictim) {
    CPed* a3 = victim;
    char a5 = seen;
    unsigned char a6 = policeVictim;
    CCrimeBeingQd* recs = m_crimes;
    int i;

    for (i = 0; i < 16; i++) {
        if (recs[i].type == a2 && recs[i].key1 == a3) {
            if (recs[i].reported != 0) return 1;
            if (a5 != 0) recs[i].reported = a5;
            return 0;
        }
    }
    // first free record (key0 == 0)
    for (i = 0; i < 16 && recs[i].type != 0; i++) {}
    if (i >= 16) return 0;
    recs[i].type = a2;
    recs[i].key1 = a3;
    recs[i].startTime = gTimeMs;
    recs[i].pos.x = pos->x;
    recs[i].pos.y = pos->y;
    recs[i].pos.z = pos->z;
    recs[i].reported = a5;
    recs[i].flag2 = a6;
    return 0;
}

// a crime of type crime: the chaos (+0) rises by the base (+0x14, scaled 0.3 while 0x9e21f4 == 1, none at
// 0 or below or while 0x446950) times the crime's weight (a third when seenOnly), at least to +0x4; the
// level is recomputed (0x57adf0) and a level rise is reported to the police scanner (+0x21c)
// 0x57b240
void CWanted::ReportCrimeNow(int crime_, CVector* pos, int seenOnly) {
    unsigned int crime = crime_;
    int oldLevel = m_WantedLevel;
    if (gCheatActive[65])
        return;
    float base = m_Multiplier;
    if (CDarkel::Status == 1) // (1: crimes count 0.3 of the base)
        base = (float)(base * 0.30000001192092896);
    if (!(base > 0.0))
        base = 0.0f;
    if ((char)GangWarFightingGoingOn())
        base = 0.0f;
    if ((char)seenOnly)
        base = (float)(base * 0.3330000042915344);
    if ((char)GangWarFightingGoingOn())
        base = 0.0f;
    double k;
    switch (crime) {
        case 2:
        case 8:
        case 9: k = 5.0; break;
        case 3: k = 45.0; break;
        case 0x12: k = 35.0; break;
        case 0x13: k = 100.0; break;
        case 4: k = 30.0; break;
        case 5:
        case 0xb:
        case 0xe: k = 80.0; break;
        case 6: k = 15.0; break;
        case 7: k = 10.0; break;
        case 0xa: k = 18.0; break;
        case 0xc:
        case 0x10: k = 400.0; break;
        case 0x14: k = 70.0; break;
        case 0xd:
        case 0xf: k = 20.0; break;
        case 0x11: k = 25.0; break;
        case 0x15:
        case 0x16: k = 2.0; break;
        default: goto clamp;
    }
    m_ChaosLevel = (int)(base * k + m_ChaosLevel);
clamp:
    if (m_ChaosLevel <= m_ChaosLevelBeforeParole)
        m_ChaosLevel = m_ChaosLevelBeforeParole;
    UpdateWantedLevel();
    // the police scanner audio entity (0x7c bytes, with a ctor / dtor: as a member it would change CWanted's ctor
    // and dtor, so it stays a raw offset; the first pass had +0x87 here, the original passes this + 0x21c, 0x57b396)
    CWanted* w = this;
    if (m_WantedLevel > oldLevel)
        (&w->m_policeScanner)->AddAudioEvent_4f2460(0xa4, crime, pos);
}

// 0x57b540
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void CWanted::Func_57b540(int param_2, CVector* param_3, CPed* param_4, unsigned int param_5) {
    unsigned int uVar1;

    uVar1 = AddCrimeToQ((int)(param_2), param_4, param_3, (char)('\x01'), (unsigned char)((unsigned char)param_5));
    if ((char)uVar1 == '\0') {
        ReportCrimeNow((unsigned int)param_2, param_3, (int)param_5);
    }
    return;
}
