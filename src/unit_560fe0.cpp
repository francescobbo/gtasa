#include "Vector.h"
#include "Darkel.h"
#include "Wanted.h"
#include "Object.h"
#include "Clothes.h"
#include "AEAudioEntity.h"
#include "PlayerData.h"
#include "PlayerPedData.h"
#include "PathFind.h"
#include "FireMgr.h"
#include "Text.h"
#include "EventGroup.h"
#include "Camera.h"
#include "Pad.h"
#include <windows.h>
#include "PlayerPed.h"
#include "Vehicle.h"
#include "PlayerInfo.h"
#include "Pool.h"
#include <stdio.h>
#include <new>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "PS2Keyboard.h"
#include "RunningScript.h"
#include "Task.h"
#include "tasks/TaskComplexClasses.h"
#include "tasks/TaskSimpleClasses.h"
#include "events/EventClasses.h"
#include "PedIntelligence.h"
#include "Timer.h"
#include "Sector.h"
#include "Crosshair.h"
#include "Zone.h"
#include "AEAudioGameState.h"
#include "Pools.h"
#include "PointRoute.h"
#include "PatrolRoute.h"
#include "TaskAllocator.h"
#include "PedAttractor.h"
#include "PoolClasses.h"

// Unit 0x560fe0-0x566000 (split from unit_56061a.cpp; start: low objmap boundary): player info (clear, skin, data).

extern char g_9e0c01;        // 0x9e0c01

static const CVector* MapEntityPosition(char* entity) {
    char* matrix = *(char**)(entity + 0x14);
    return (const CVector*)(matrix ? matrix + 0x30 : entity + 4);
}

extern CVector gMapFallbackPosition; // 0xc0187c

// 0x560fe0
const CVector* FindMapPlayerPosition(int player) {
    if (g_9e0c01)
        return (gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos());
    char* entity = (char*)gPlayerInfos[player].m_pRemoteVehicle;
    if (entity)
        return MapEntityPosition(entity);
    const int index = player < 0 ? (unsigned char)gPlayerIndex : player;
    CPlayerPed* ped = gPlayerInfos[index].m_ped;
    if (ped && (ped->m_nPedFlags & 0x100)) {
        CVehicle* vehicle = ped->m_pVehicle;
        if (vehicle)
            return MapEntityPosition((char*)vehicle);
    }
    ped = gPlayerInfos[player].m_ped;
    return ped ? MapEntityPosition(((char*)ped)) : &gMapFallbackPosition;
}

int CGameLogic_IsCoopGameGoingOn();                // 0x444000
void SetModelIsDeletable_40a060(int id); // 0x40a060

// 0x561d40
void CPlayerInfo::Func_561d40(int) {
    // The caller passes the aiming overlay at player-info +0x158.
    if (*(const unsigned char*)this)
        gta_missing_at(0x561d52, "draw the enabled player aiming overlay");
}

// 0x561250
char CPlayerInfo::IsWasted() { return m_nPlayerState == 1; }

// 0x561260
char CPlayerInfo::IsBusted() { return m_nPlayerState == 2; }

extern char g_9e0c9c;                                 // 0x9e0c9c
extern char g_c3647b;                                 // 0xc3647b
extern char g_bd6f3d;                                 // 0xbd6f3d
extern unsigned char gClockHours;                     // 0xbfd4c7 (the clock hour, judging by the once-per-change counter)
extern char g_c017fc;                                 // 0xc017fc
extern unsigned char g_c017fd;                        // 0xc017fd
extern CText gText;                                   // 0x949960
void SetHelpMessage(const char* text, int, int, int); // 0x594cb0
float Func_56f540(unsigned short a0);                // 0x56f540
void DecrementStat(int stat, float v);                // 0x570810
void DisplayStatUpdate(int how, int stat, float v);   // 0x572370
// once per hour change while the player walks free: a counter (+0x144); past 48 it burns fat (stat 0x15)
// or muscle (0x17), else health (ped +0x540), with a one-time "NOTEAT" message
// 0x561310
void CPlayerInfo::WorkOutEnergyFromHunger() {
    if (g_9e0c9c)
        return;
    static unsigned char lastHour = gClockHours; // 0xc017fe
    field_146 = 0;
    if ((CPad::GetPad(0))->field_10e || g_c3647b || gCameraWideScreenOn || g_bd6f3d || CGameLogic_IsCoopGameGoingOn() || m_pRemoteVehicle)
        return;
    CPed* ped = (CPed*)m_ped;
    if (!ped || ped->m_attachedTo)
        return;
    short& n = m_nNumHoursDidntEat;
    if (gClockHours != lastHour) {
        if (n == 0)
            g_c017fd = 0;
        n++;
    }
    if (n <= 0x30)
        g_c017fc = 0;
    else {
        if (gClockHours == lastHour)
            return;
        ped->Say(0x151, 0, 1.0f, 0, 0, 0);
        CPad::GetPad(0)->StartShake(400, 0x6e, 0);
        field_146 = 1;
        if (!g_c017fc) {
            SetHelpMessage(gText.Get("NOTEAT"), 1, 0, 1);
            g_c017fc = 1;
        } else {
            bool burnt = false;
            if (Func_56f540(0x15) > 0.0f) {
                DecrementStat(0x15, 25.0f);
                DisplayStatUpdate(0, 0x15, 25.0f);
                burnt = true;
                if (!g_c017fd)
                    g_c017fd = (unsigned char)(n + 0x18);
            }
            if (Func_56f540(0x17) > 0.0f && (n > g_c017fd || !g_c017fd)) {
                DecrementStat(0x17, 25.0f);
                DisplayStatUpdate(0, 0x17, 25.0f);
            } else if (!burnt)
                ped->m_fHealth = (float)(ped->m_fHealth - 2.0);
        }
    }
    if (gClockHours != lastHour)
        lastHour = gClockHours;
}

// 0x561580
void CPlayerInfo::Func_561580(char* v) {}

extern CFireMgr gFireManager;                              // 0xbff250
void Func_57fea0();                                        // 0x57fea0
void Func_552b40();                                        // 0x552b40
void Func_57fb50(bool on);                                 // 0x57fb50
void Func_57fba0(float x, float y, float z, float radius); // 0x57fba0
void Func_7697b0(float x, float y, float z, float r);      // 0x7697b0
void Func_76cc60();                                        // 0x76cc60
void Func_45f6b0();                                        // 0x45f6b0
void Func_45f6c0();                                        // 0x45f6c0
// the player's (vehicle's) position
static inline CVector* PlayerPos_561(CPed* p) {
    CEntity* e = p;
    if ((p->m_nPedFlags & 0x100) && p->m_pVehicle)
        e = (CEntity*)p->m_pVehicle;
    return e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
}
// switches the player's control mode on (clears the area around the player within radius) or off;
// flag names unknown, the bit pattern is the asm's
// 0x561590
void CPlayerInfo::MakePlayerSafe(char on, float radius) {
    CPlayerPed* ped = (CPlayerPed*)m_ped;
    CPad* pad = ped->GetPad();
    CWanted* p1 = m_PlayerData.m_pWanted;
    if (on) {
        ((char*)p1)[0x1e] |= 4;
        Func_57fea0();
        pad->field_10e |= 0x20;
        Func_552b40();
        ((CPed*)m_ped)->m_physicalFlags |= 0x400000;
        ((CPed*)m_ped)->m_physicalFlags |= 0x40000;
        ((CPed*)m_ped)->m_physicalFlags |= 0x80000;
        ((CPed*)m_ped)->m_physicalFlags |= 0x800000;
        ((CPed*)m_ped)->m_physicalFlags |= 0x100000;
        ((CPed*)m_ped)->m_physicalFlags |= 0x200000;
        (((CPed*)m_ped)->m_playerData)->m_nPlayerFlags &= ~0x10u;
        ((CPlayerPed*)m_ped)->ClearAdrenaline();
        if (m_PlayerData.m_fTimeCanRun < 0.0f)
            m_PlayerData.m_fTimeCanRun = 0.0f;
        ((CPedIntelligence*)((CPed*)m_ped)->m_intelligence)->ClearTasks(1, 0);
        CVector* v = PlayerPos_561((CPed*)m_ped);
        gFireManager.ExtinguishPoint(v->x, v->y, v->z, radius);
        v = PlayerPos_561((CPed*)m_ped);
        Func_7697b0(v->x, v->y, v->z, 4000.0f);
        Func_76cc60();
        Func_57fb50(0);
        v = PlayerPos_561((CPed*)m_ped);
        Func_57fba0(v->x, v->y, v->z, radius);
        Func_45f6b0();
        ((CPlayerPed*)m_ped)->ClearWeaponTarget();
        return;
    }
    ((char*)p1)[0x1e] &= ~4;
    pad->field_10e &= 0xffdf;
    ((CPed*)m_ped)->m_physicalFlags &= ~0x400000u;
    ((CPed*)m_ped)->m_physicalFlags &= ~0x40000u;
    ((CPed*)m_ped)->m_physicalFlags &= ~0x80000u;
    ((CPed*)m_ped)->m_physicalFlags &= ~0x800000u;
    ((CPed*)m_ped)->m_physicalFlags &= ~0x100000u;
    ((CPed*)m_ped)->m_physicalFlags &= ~0x200000u;
    (((CPed*)m_ped)->m_playerData)->m_nPlayerFlags |= 0x10;
    Func_57fb50(1);
    Func_45f6c0();
}

extern float gTimeStep;                  // 0xc0fd50
extern char g_c007a2;                    // 0xc007a2
extern float g_ccef30;                   // 0xccef30
void Func_517000(CCamera* cam, float f); // 0x517000
// a crosshair moved by the pad; on fire, a camera weapon (type 0x1f, 5000 shots) fires from the
// camera through it (the ped's +0x470 bit 25 is cleared meanwhile)
unsigned Func_41cbe0();               // 0x41cbe0
void RequestModel_408b00(int id, int flags); // 0x408b00
// model 0x173 (requested) while the player is in a vehicle of +0x594 type 3 / 4 high enough above 0x521af0,
// with a 5 s hold in +0x18c; removed again otherwise
void RwTextureDestroy(void* tex); // 0x828060

// 0x561830
void CPlayerInfo::DestroyTexture() {
    void*& texture = this->m_pSkinTexture;
    if (texture) {
        RwTextureDestroy(texture);
        texture = 0;
    }
}

// 0x5618d0
void CPlayerInfo::StreamParachuteWeapon(int a) {
    if (!CGameLogic_IsCoopGameGoingOn()) {
        if ((char)a) {
            CPlayerPed* p = m_ped;
            CVehicle* v;
            if (p && (p->m_nPedFlags & 0x100) && (v = p->m_pVehicle) != 0 && (v->m_nVehicleSubType == 4 || v->m_nVehicleSubType == 3)) {
                unsigned dt = Func_41cbe0();
                if (dt < (unsigned)m_nRequireParachuteTimer)
                    m_nRequireParachuteTimer -= dt;
                else {
                    float* pos = v->m_matrix ? &v->m_matrix->pos.x : &v->m_placement.x;
                    double z = pos[2];
                    if (z - gCamera.CalculateGroundHeight(0) <= 50.0)
                        m_nRequireParachuteTimer = 0;
                    else
                        m_nRequireParachuteTimer = 5000;
                }
            }
            if (m_nRequireParachuteTimer) {
                RequestModel_408b00(0x173, 4);
                m_bParachuteReferenced = 1;
                return;
            }
        }
    } else if ((char)a)
        return;
    if (m_bParachuteReferenced) {
        SetModelIsDeletable_40a060(0x173);
        m_bParachuteReferenced = 0;
        m_nRequireParachuteTimer = 0;
    }
}

extern char g_95e5ac_561; // 0x95e5ac
// with the +0x18c field set and 0x95e5ac == 1: weapon 0x2e (1 round) for the ped, also stored at ped +0x70c
// 0x5619e0
void CPlayerInfo::GivePlayerParachute() {
    if ((unsigned)m_nRequireParachuteTimer > 0 && g_95e5ac_561 == 1) {
        CPed* ped = (CPed*)m_ped;
        ped->GiveWeapon(0x2e, 1, 1);
        ((CPed*)m_ped)->m_nSavedWeapon = 0x2e;
    }
}

// 0x561a10
void CCrosshair::Func_561a10(int player, CPad* pad) {
    if (!on)
        return;
    float step = gTimeStep;
    x = pad->GetSteeringLeftRight() * step / 3000.0 + x;
    step = gTimeStep;
    if (g_c007a2)
        y = pad->Func_550590() * step / 3000.0 + y;
    else {
        double old = y;
        y = (float)(old - pad->Func_550590() * step / 3000.0);
    }
    if (0.9 < x)
        x = 0.9f;
    if (x < -0.9)
        x = -0.9f;
    if (0.9 < y)
        y = 0.9f;
    if (y < -0.9)
        y = -0.9f;
    if (!pad->Func_5509a0())
        return;
    Func_517000(&gCamera, 0.2f);
    float t = tanf((float)(gCamera.FindCamFOV() * 0.0174532924 * 0.5));
    float s = t * y / g_ccef30;
    CVector up = {s * gAudioCameraMatrix.at.x, gAudioCameraMatrix.at.y * s, s * gAudioCameraMatrix.at.z};
    t = tanf((float)(gCamera.FindCamFOV() * 0.0174532924 * 0.5));
    float xx = x;
    CVector r = {xx * gAudioCameraMatrix.right.x, gAudioCameraMatrix.right.y * xx, xx * gAudioCameraMatrix.right.z};
    CVector r2 = {r.x * t, r.y * t, t * r.z};
    CVector f = {gAudioCameraMatrix.up.x - r2.x, gAudioCameraMatrix.up.y - r2.y, gAudioCameraMatrix.up.z - r2.z};
    CVector dir = {f.x - up.x, f.y - up.y, f.z - up.z};
    CVector target = {(float)(dir.x * 200.0) + gAudioCameraMatrix.pos.x, (float)(dir.y * 200.0) + gAudioCameraMatrix.pos.y,
                      gAudioCameraMatrix.pos.z + (float)(dir.z * 200.0)};
    CWeapon w(0x1f, 5000);
    CVector src = *(gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos());
    CPlayerPed* ped = gPlayerInfos[player].m_ped;
    unsigned saved = ped->field_470;
    ped->field_470 = saved & 0xfdffffff;
    w.Func_772e30((CEntity*)gPlayerInfos[player].m_ped, &src, &src, 0, &target, 0, 1, 1);
    ped = gPlayerInfos[player].m_ped;
    ped->field_470 ^= ((((saved >> 25) & 1) << 25) ^ ped->field_470) & 0x2000000;
}

float GetStatModifier(int which); // 0x570260
// resets the player ped data (CPed +0x480; a copy lives at CPlayerInfo +4; two values from the stat modifiers 7 and 8)
// 0x562070
void CPlayerData::Func_562070() {
    CPlayerPedData* d = (CPlayerPedData*)this; // sic: CPlayerData is the same class as CPlayerPedData (PlayerPedData.h)
    d->m_pArrestingCop = 0;
    d->m_vecFightMovementX = 0.0f;
    d->m_vecFightMovementY = 0.0f;
    d->m_fMoveBlendRatio = 0.0f;
    d->m_nStandStillTimer = 0;
    d->m_fAttackButtonCounter = 0.0f;
    *(short*)((char*)d + 0x20) = 0; // two bytes: m_nChosenWeapon, m_nCarDangerCounter
    d->m_fFPSMoveHeading = 0.0f;
    d->m_pDangerCar = 0;
    d->m_fLookPitch = 0.0f;
    d->m_nHitAnimDelayTimer = 0;
    d->m_fSkateBoardSpeed = 0.0f;
    d->m_nAdrenalineEndTime = 0;
    d->m_fGunSpinSpeed = 0.0f;
    *(unsigned*)((char*)d + 0x40) = 0x63000000; // four bytes: m_nDrunkenness .. m_nScriptLimitToGangSize
    d->m_fGunSpinAngle = 0.0f;
    d->m_nLastTimeFiring = 0;
    CVector zero = {0.0f, 0.0f, 0.0f};
    *(CVector*)d->m_vecTargetBoneOffset = zero;
    d->m_nTargetBone = 0;
    d->m_nBusFaresCollected = 0;
    *(short*)((char*)d + 0x84) = 0; // two bytes: m_bPlayerSprintDisabled, m_bDontAllowWeaponChange
    d->m_bForceInteriorLighting = 0;
    *(int*)((char*)d + 0x88) = 0; // two shorts: m_nPadDownPressedInMilliseconds, m_nPadUpPressedInMilliseconds
    d->m_nPlayerFlags = d->m_nPlayerFlags & 0xfffff7b0 | 0x1010;
    *(short*)((char*)d + 0x8c) = 0x100; // two bytes: m_nWetness, m_bPlayersGangActive
    d->m_fTimeCanRun = GetStatModifier(7);
    d->m_fMoveSpeed = 0.0f;
    d->m_fBreath = GetStatModifier(8);
    d->m_nPlayerFlags &= ~0x80u;
    d->m_nFireHSMissilePressedTime = 0;
    d->m_LastHSMissileTarget = 0;
    d->m_pCurrentProstitutePed = 0;
    d->m_pLastProstituteShagged = 0;
    d->m_nLastHSMissileLOSBits = 0x80000000;
    d->m_nModelIndexOfLastBuildingShot = -1;
}

// resets the player info (ped, vehicle, money, stats, timers); a loaded parachute model goes away
// 0x562170
void CPlayerInfo::Clear() {
    int* d = (int*)this;
    m_ped = 0;
    m_pRemoteVehicle = 0;
    if (field_b4) {
        field_b4->m_physicalFlags &= 0xfbffffff;
        field_b4 = 0;
    }
    m_fRoadDensityAroundPlayer = 1.0f;
    m_nDisplayMoney = 0;
    m_nMoney = 0;
    m_nCarDensityForCurrentZone = 0;
    d[0x37] = 0; // kept raw: one dword store clears m_nPlayerState..m_bFadeAfterRemoteVehicleExplosion (4 byte fields)
    field_d4 = field_d5 = 0;
    field_cc = 0;
    field_fc = 0;
    field_108 = 0;
    m_nVehicleTimeCounter = gTimeMs;
    field_110 = 0;
    m_nCollectablesPickedUp = 0;
    m_fBestCarTwoWheelsDistM = 0;
    m_nTotalNumCollectables = 3;
    m_fBestBikeWheelieDistM = 0;
    m_nLastTimeEnergyLost = 0;
    m_fBestBikeStoppieDistM = 0;
    m_nLastTimeArmourLost = 0;
    field_ec = 0;
    field_f4 = 0;
    field_f0 = 0;
    field_f8 = 0;
    m_nCarLess3WheelCounter = 0;
    field_104 = 0;
    field_10c = 0;
    field_114 = 0;
    m_nBestCarTwoWheelsTimeMs = 0;
    m_nBestBikeWheelieTimeMs = 0;
    m_nBestBikeStoppieTimeMs = 0;
    m_bDoesNotGetTired = m_bFastReload = 0;
    m_bFireProof = 0;
    *(int*)((char*)this + 0x14f) = 0x6464; // kept raw: one dword store over m_nMaxHealth, m_nMaxArmour, m_bGetOutOfJailFree, m_bFreeHealthCare
    m_bCanDoDriveBy = 1;
    field_138 = 0;
    field_13c = 0;
    m_nHavocCaused = 0;
    gPlayerInfos[(unsigned char)gPlayerIndex].m_nNumHoursDidntEat = 0;
    m_fCurrentChaseValue = 0;
    m_nLastBustMessageNumber = 1;
    m_nBustedAudioStatus = 0;
    m_crosshair.on = 0;
    m_nRequireParachuteTimer = 0;
    if (m_bParachuteReferenced) {
        CGameLogic_IsCoopGameGoingOn();
        if (m_bParachuteReferenced) {
            SetModelIsDeletable_40a060(0x173);
            m_bParachuteReferenced = 0;
            m_nRequireParachuteTimer = 0;
        }
    }
}

extern unsigned short gScanCode;                                           // 0xc100c0
void IncrementScanCode();                                                  // 0x4074a0
bool Func_678d90(CPed* ped, CVehicle* veh, CVector* outPos, int* outDoor); // 0x678d90 (unwritten)
bool Func_60f700(CEntity* ped, CVector* p, CEntity* e);                    // 0x60f700
bool Func_6f52f0();                                                        // 0x6f52f0 (always false; the original passes the vehicle)
static inline CVector* PosOf_562(char* e) {
    return *(char**)(e + 0x14) ? (CVector*)(*(char**)(e + 0x14) + 0x30) : (CVector*)(e + 4);
}
// the vehicles of one sector list the ped could enter: upright (or bikes), at the ped's height
// (planes 0x241 by their door, boats from above or the ped's +0x584 one), with a reachable door
// within 10 m; each one is scored by 0x5607a0. x0..y1 are unused.
// 0x5622f0
void CPlayerInfo::Func_5622f0(CPtrNode** list, CPed* ped, float x0, float y0, float x1, float y1,
                                  float* bestScore, CVehicle** best) {
    for (CPtrNode* n = *list; n;) {
        char* v = (char*)n->item;
        CEntity* veh = (CEntity*)v;
        n = n->next;
        if (*(unsigned short*)(v + 0x2c) == gScanCode || !(*(unsigned char*)(v + 0x1c) & 1) || (v[0x36] & 7) != 2)
            continue;
        unsigned char status = (unsigned char)v[0x36] >> 3;
        *(unsigned short*)(v + 0x2c) = gScanCode;
        if (status == 5 || status == 6)
            continue;
        if (!veh->m_matrix) {
            veh->AllocateMatrix();
            veh->m_placement.UpdateMatrix((CMatrix*)veh->m_matrix);
        }
        if (!(0.3f < veh->m_matrix->at.z) && ((v[0x36] & 7) != 2 || *(int*)(v + 0x590) != 9))
            continue;
        CVector centre;
        veh->GetBoundCentre(&centre); // sic: overwritten by the position
        centre = *PosOf_562(v);
        double z = centre.z;
        centre.z = (float)(z - ((CVehicle*)veh)->GetHeightAboveRoad() + 1.0);
        CVector* pp = ped->GetPosition();
        CVector d;
        d.x = pp->x - centre.x;
        d.y = pp->y - centre.y;
        d.z = pp->z - centre.z;
        float dz = d.x * 0.0f + d.y * 0.0f + d.z;
        CVector doorPos;
        int door;
        if (*(short*)(v + 0x22) == 0x241) {
            door = 0;
            if (Func_678d90(ped, (CVehicle*)veh, &doorPos, &door)) {
                dz = fabsf(ped->GetPosition()->z - doorPos.z); // sic: replaces the height difference below
                if (dz < 1.0f)
                    goto reachable;
            }
        }
        dz = fabsf(dz);
        if (!(dz < 2.0f)) {
            int type = *(int*)(v + 0x590);
            if (type != 5)
                continue;
            double cz = centre.z;
            if (!(ped->GetPosition()->z > cz && ped->GetPosition()->z - 4.0 < cz)) {
                if (type != 5 || (((char*)ped->m_pContactEntity)) != v)
                    continue;
            }
        }
    reachable:
        if (!(*(unsigned char*)(v + 0x42e) & 0x20))
            continue;
        door = 0;
        CVector doorPos2;
        if (!Func_678d90(ped, (CVehicle*)veh, &doorPos2, &door))
            continue;
        CVector* vp = PosOf_562(v);
        pp = ped->GetPosition();
        CVector flat;
        flat.x = pp->x - vp->x;
        flat.y = pp->y - vp->y;
        flat.z = 0.0f;
        float dist = flat.Magnitude();
        if (10.0f < dist && Func_60f700(ped, ped->GetPosition(), veh))
            dist = 10.0f;
        else if (10.0f < dist)
            continue;
        if (Func_6f52f0())
            continue;
        ((CPlayerInfo*)this)->EvaluateCarPosition((CVehicle*)veh, ped, dist, bestScore, best);
    }
}

void RwTextureDestroy(void* t);               // 0x828060
void* GetPlayerSkinTexture(const char* name); // 0x73e970
// the player skin texture from the skin name (+0x164)
// 0x5625d0
void CPlayerInfo::LoadPlayerSkin() {
    void*& t = this->m_pSkinTexture;
    if (t) {
        RwTextureDestroy(t);
        t = 0;
    }
    t = GetPlayerSkinTexture(m_skinName);
}

extern char gPoliceScannerVtbl_8a9000[]; // 0x8a9000: CAEPoliceScannerAudioEntity (RTTI)
// player data: creates the wanted object (0x29c, police scanner audio entity at +0x21c) and the
// clothes description (0x78) if missing, then resets both. Behavioural (no EH frame).
extern char g_9400d8;                                  // 0x9400d8
extern char g_9400d9;                                  // 0x9400d9
extern CVector gLastPos_c0188c;                        // 0xc0188c
void IncrementStat_572cd0(unsigned short stat, float v); // 0x572cd0
bool Func_469de0();                                    // 0x469de0
unsigned char Func_760870();                           // 0x760870
bool Func_760880();                                    // 0x760880
float* FindPlayerCoors_560ce0(float* out, int player); // 0x560ce0
void Func_572f40(unsigned short stat, float value);    // 0x572f40
char* Func_560e30(int player);                         // 0x560e30
void UpdateDrivingStat_562(CVehicle* vehicle);         // 0x5737b0
void UpdateFlyingStat_562(CVehicle* vehicle);          // 0x573960
void UpdateBikeStat_562(CVehicle* vehicle);            // 0x573b00
bool Func_41cb00(int model);                           // 0x41cb00 (always false)
extern char g_9e2366_562;                              // 0x9e2366
static inline CTaskManager* TaskMgr_562(CPed* ped) { return &ped->m_intelligence->m_TaskMgr; }
static inline CPedIntelligence* Intel_562(CPed* ped) { return (CPedIntelligence*)ped->m_intelligence; }
typedef bool(__thiscall* VehPedTest_562)(CVehicle* veh, CPed* ped);
typedef bool(__thiscall* VehIntTest_562)(CVehicle* veh, int a);
// The enter/exit vehicle button part of 0x5626e0 (0x563249..0x563a10; every return rejoins at 0x563a17),
// written out of line.
void CPlayerInfo::EnterExitButton_562(CPed* ped, int player) {
    field_d5 = 0;
    if (ped->m_nPedFlags & 0x100) {
        // 0x56325e: get out
        if (m_pRemoteVehicle)
            return;
        CVehicle* veh = ped->m_pVehicle;
        CEntity* other = veh->m_pEntityWeAreOn;
        if (other && Func_41cb00(other->m_modelIndex))
            return;
        veh = ((CPed*)m_ped)->m_pVehicle;
        unsigned char status = (unsigned char)((char*)veh)[0x36] >> 3;
        if (status == 5 || status == 6 || veh->m_nDoorLock == 4)
            return;
        CTask* active = (CTask*)TaskMgr_562((CPed*)m_ped)->Func_6ad8d0();
        if (active && !active->MakeAbortable((CPed*)m_ped, 1, 0)) {
            field_d5 = 1;
            return;
        }
        CVehicle* car = (CVehicle*)((CPed*)m_ped)->m_pVehicle;
        if (car->m_nVehicleType == 5) {
            CTask* t = new CTaskComplexLeaveCar(((CPed*)m_ped)->m_pVehicle, 0, 0, 1, 0);
            TaskMgr_562((CPed*)m_ped)->SetTask(t, 3, 0);
            ((CPed*)m_ped)->field_470 |= 0x80;
            return;
        }
        if (!((VehIntTest_562)(*(void***)car)[0xe4 / 4])(car, 0)) {
            car = (CVehicle*)((CPed*)m_ped)->m_pVehicle;
            if (!((VehPedTest_562)(*(void***)car)[0xe8 / 4])(car, (CPed*)m_ped)) {
                if (!(*((unsigned char*)((CPed*)m_ped)->m_pVehicle + 0x36) & 0xf8))
                    field_d5 = 1;
                return;
            }
        }
        CTask* t = new CTaskComplexLeaveCar(((CPed*)m_ped)->m_pVehicle, 0, 0, 1, 0);
        TaskMgr_562((CPed*)m_ped)->SetTask(t, 3, 0);
        field_d5 = 1;
        GivePlayerParachute();
        return;
    }

    // 0x563409: on foot
    if (ped->m_attachedTo)
        return;
    CEntity* pickUp = ((CPlayerInfo*)this)->Func_5608f0(ped);
    CTask* simplest = TaskMgr_562((CPed*)m_ped)->GetSimplestActiveTask();
    CTask* t390 = Intel_562((CPed*)m_ped)->GetTaskHold(0);
    if (simplest->GetTaskType() == 0xfe || Intel_562((CPed*)m_ped)->GetTaskFighting())
        return;
    if (t390 && *(int*)((char*)t390 + 8))
        return;
    if (pickUp) {
        CTask* active = (CTask*)TaskMgr_562((CPed*)m_ped)->Func_6ad8d0();
        if (active && !active->MakeAbortable((CPed*)m_ped, 1, 0))
            return;
        CTask* t = new CTaskComplexGoPickUpEntity(pickUp, 0x51);
        CEventScriptCommand ev(3, t, false);
        CPed* cur = (CPed*)gPlayerInfos[(unsigned char)gPlayerIndex].m_ped;
        cur->m_intelligence->GetEventGroup()->Add(&ev, 0);
        return;
    }

    // 0x563528: the best vehicle within 10 m
    float bestScore = 0.0f;
    CVehicle* veh = 0;
    CVector* p = ((CPed*)m_ped)->GetPosition();
    float x0 = (float)(p->x - 10.0);
    float x1 = (float)(p->x + 10.0);
    float y0 = (float)(p->y - 10.0);
    float y1 = (float)(p->y + 10.0);
    int sx0 = (int)(float)floor((float)(x0 / 50.0 + 60.0));
    int sy0 = (int)(float)floor((float)(y0 / 50.0 + 60.0));
    int sx1 = (int)(float)floor((float)(x1 / 50.0 + 60.0));
    int sy1 = (int)(float)floor((float)(y1 / 50.0 + 60.0));
    IncrementScanCode();
    if (sy0 > sy1)
        return;
    for (int y = sy0; y <= sy1; y++)
        for (int x = sx0; x <= sx1; x++)
            Func_5622f0(&gRepeatSectors[(y & 0xf) * 16 + (x & 0xf)].lists[0].AsPtrList()->head, (CPed*)m_ped, x0, y0, x1, y1,
                        &bestScore, &veh);
    if (!veh)
        return;
    if (veh->m_nVehicleSubType == 0xb && veh->m_pTowingVehicle)
        veh = veh->m_pTowingVehicle;
    if (!veh || !veh->Func_70f710())
        return;
    if (Intel_562((CPed*)m_ped)->GetTaskJetPack())
        ((CTaskSimpleJetPack*)Intel_562((CPed*)m_ped)->GetTaskJetPack())->DropJetPack((CPed*)m_ped);

    CTask* t;
    if (veh->m_nVehicleType == 5) {
        // 0x56399d: boats, only without a driver
        if (veh->m_driver)
            return;
        CTask* active = (CTask*)TaskMgr_562((CPed*)m_ped)->Func_6ad8d0();
        if (active && !active->MakeAbortable((CPed*)m_ped, 1, 0))
            return;
        t = new CTaskComplexEnterCarAsDriver((CVehicle*)veh);
    } else {
        CTask* active = (CTask*)TaskMgr_562((CPed*)m_ped)->Func_6ad8d0();
        if (active) {
            bool redirected = false;
            if (active->GetTaskType() == 0x10c && Intel_562((CPed*)m_ped)->GetTaskSwim()) {
                short model = veh->m_modelIndex;
                if (model == 0x1cc || model == 0x21b || model == 0x1bf || model == 0x1a1) {
                    int door = 0;
                    CVector doorPos;
                    if (Func_678d90((CPed*)m_ped, veh, &doorPos, &door)) {
                        CTask* jt = Intel_562((CPed*)m_ped)->GetTaskSwim();
                        *(CVector*)((char*)jt + 0x14) = doorPos;
                        *(int*)((char*)jt + 0x58) = 5000;
                        redirected = true;
                    }
                }
            }
            if (!redirected && !active->MakeAbortable((CPed*)m_ped, 1, 0))
                return;
        }
        // 0x5637ff
        if (!gPlayerInfos[1].m_ped || g_9e2366_562) {
            t = new CTaskComplexEnterCarAsDriver((CVehicle*)veh);
        } else {
            // two players: drive what the other one is entering / driving as passenger, and the reverse
            CPlayerInfo* otherPed = gPlayerInfos + (player + 1) % 2;
            char* otherIntel = *(char**)(*(char**)otherPed + 0x47c);
            CTask* t14 = *(CTask**)(otherIntel + 0x14);
            CTask* t10 = *(CTask**)(otherIntel + 0x10);
            char* driving = 0;
            char* passenger = 0;
            int type14 = 0, type10 = 0;
            if (t14)
                type14 = t14->GetTaskType();
            if (t10) {
                type10 = t10->GetTaskType();
                if (type10 == 0x2bd || type10 == 0x2be || type10 == 0x2bf || type10 == 0x2cb)
                    driving = *(char**)((char*)t10 + 0xc);
            }
            if (type14 == 1 || type10 == 1 || type14 == 0x2c5 || type10 == 0x2c5) {
                char* op = *(char**)otherPed;
                char* ov = *(char**)(op + 0x58c);
                if (*(char**)(ov + 0x460) == op)
                    driving = ov;
                else
                    passenger = ov;
            }
            if (type10 == 0x2bc)
                passenger = (char*)((CTaskComplexEnterCarAsPassenger*)t10)->m_Car; // task type 700
            if (driving == (char*)veh) {
                t = new CTaskComplexEnterCarAsPassenger((CVehicle*)veh, 0, 0);
            } else {
                if (passenger != (char*)veh && (driving || passenger))
                    return;
                t = new CTaskComplexEnterCarAsDriver((CVehicle*)veh);
            }
        }
    }
    TaskMgr_562((CPed*)m_ped)->SetTask(t, 3, 0);
}

// Per-frame player update.
// 0x5626e0
void CPlayerInfo::Func_5626e0(int player) {
    if (gReplayMode == 1)
        return;
    CPad* pad = CPad::GetPad(player);
    CPed* ped = (CPed*)m_ped;
    CVehicle* veh;
    if (field_d4 && (ped->m_nPedFlags & 0x100) && (veh = ped->m_pVehicle, veh->m_modelIndex == 0x1a4 || veh->m_modelIndex == 0x1b6) && veh->m_driver == ped && veh->m_nNumPassengers > 0) {
        unsigned dt = gTimeMs - field_cc;
        if (dt >= 1000) {
            m_nMoney += dt / 1000;
            field_cc = dt / 1000 * 1000 + field_cc;
        }
    } else
        field_cc = gTimeMs;

    ped = (CPed*)m_ped;
    veh = (ped->m_nPedFlags & 0x100) ? ped->m_pVehicle : 0;
    if (veh && veh->m_nVehicleType == 0) {
        if ((unsigned char)((char*)veh)[0x960] < 3)
            m_nCarLess3WheelCounter += Func_41cbe0();
        else
            m_nCarLess3WheelCounter = 0;
        float* wheels = (float*)((char*)veh + 0x7e4);
        bool firstPairRaised = wheels[0] == 1.0f && wheels[1] == 1.0f;
        bool secondPairRaised = wheels[2] == 1.0f && wheels[3] == 1.0f;
        bool onePairRaised = firstPairRaised || secondPairRaised;
        bool balancing = veh->m_collisionImpulse == 0.0f &&
                         ((secondPairRaised && wheels[0] < 1.0f && wheels[1] < 1.0f) ||
                          (firstPairRaised && wheels[2] < 1.0f && wheels[3] < 1.0f));
        if (balancing) {
            field_f8 += Func_41cbe0();
            field_fc += veh->m_movedDistance;
            float grace = (float)(unsigned)field_114 - Func_41cbe0() * 0.5f;
            field_114 = grace < 0.0f ? 0 : (unsigned)grace;
        } else if (onePairRaised && field_f8 && (unsigned)field_114 < 500) {
            field_114 += Func_41cbe0();
        } else if (onePairRaised || field_f8) {
            unsigned duration = field_f8;
            if (duration >= 2000) {
                m_nBestCarTwoWheelsTimeMs = duration;
                m_fBestCarTwoWheelsDistM = field_fc;
                Func_572f40(0x13, (float)(duration / 1000));
                Func_572f40(0xc, field_fc);
            }
            field_f8 = field_fc = field_114 = 0;
        }
        field_104 = field_10c = 0;
    } else {
        if (veh && veh->m_nVehicleType == 9) {
            // a bike: wheels 0/1 (+0x720) both up = wheelie (+0x104 ms, +0x108 distance), wheels 2/3
            // (+0x728) both up = stoppie (+0x10c, +0x110); 500 ms grace (+0x114) before a stunt ends;
            // a wheelie of 5 s+ records stats 0x11/0xa (+0x120/+0x124), a stoppie of 2 s+ 0x12/0xb
            float* w = (float*)((char*)veh + 0x720);
            float zero = veh->m_collisionImpulse;
            bool ended = false; // the shared tail at 0x562fd2
            if (w[0] == 1.0f && w[1] == 1.0f && field_10c == 0) {
                if (w[2] < 1.0f || (w[3] < 1.0f && zero == 0.0f)) {
                    field_104 += Func_41cbe0();
                    field_108 += veh->m_movedDistance;
                    float grace = (float)(unsigned)field_114 - (float)Func_41cbe0() * 0.2000000029802322;
                    field_f8 = 0;
                    m_nCarLess3WheelCounter = 0;
                    field_114 = grace < 0.0f ? 0 : (unsigned)(__int64)grace;
                } else if (field_104 && (unsigned)field_114 < 500) {
                    field_114 += Func_41cbe0();
                    field_f8 = 0;
                    m_nCarLess3WheelCounter = 0;
                } else
                    ended = true;
            } else if (field_104)
                ended = true;
            else if (w[2] == 1.0f && w[3] == 1.0f) {
                if (w[0] < 1.0f || (w[1] < 1.0f && zero == 0.0f)) {
                    field_10c += Func_41cbe0();
                    field_110 += veh->m_movedDistance;
                    float grace = (float)(unsigned)field_114 - (float)Func_41cbe0() * 0.2000000029802322;
                    field_f8 = 0;
                    m_nCarLess3WheelCounter = 0;
                    field_114 = grace < 0.0f ? 0 : (unsigned)(__int64)grace;
                } else if (field_10c && (unsigned)field_114 < 500) {
                    field_114 += Func_41cbe0();
                    field_f8 = 0;
                    m_nCarLess3WheelCounter = 0;
                } else
                    goto stoppieEnd;
            } else {
            stoppieEnd:
                unsigned t = field_10c;
                if (t >= 2000) {
                    m_fBestBikeStoppieDistM = field_110;
                    m_nBestBikeStoppieTimeMs = t;
                    Func_572f40(0x12, (float)(t / 1000));
                    Func_572f40(0xb, field_110);
                }
                field_110 = 0.0f;
                field_10c = 0;
                field_114 = field_f8 = m_nCarLess3WheelCounter = 0;
            }
            if (ended) {
                unsigned t = field_104;
                if (t >= 5000) {
                    m_fBestBikeWheelieDistM = field_108;
                    m_nBestBikeWheelieTimeMs = t;
                    Func_572f40(0x11, (float)(t / 1000));
                    Func_572f40(0xa, field_108);
                }
                field_108 = 0.0f;
                field_104 = 0;
                field_114 = field_f8 = m_nCarLess3WheelCounter = 0;
            }
        } else
            field_f8 = m_nCarLess3WheelCounter = field_104 = field_10c = field_114 = 0;
    }

    WorkOutEnergyFromHunger();
    if (m_nDisplayMoney != m_nMoney) {
        int diff = m_nMoney - m_nDisplayMoney;
        int a = diff < 0 ? -diff : diff;
        int step;
        if (a > 100000)
            step = 12345;
        else if (a > 10000)
            step = 1234;
        else if (a > 1000)
            step = 123;
        else
            step = a <= 50 ? 1 : 42;
        m_nDisplayMoney = diff < 0 ? m_nDisplayMoney - step : m_nDisplayMoney + step;
    }
    ((CPed*)m_ped)->m_fMaxHealth = GetStatModifier(9);
    m_nMaxHealth = (char)(int)((CPed*)m_ped)->m_fMaxHealth;
    if ((((CPed*)m_ped)->m_nPedFlags & 0x100) && !(Func_56f540(0xdf) < 400.0))
        StreamParachuteWeapon(1);
    else if (m_bParachuteReferenced) {
        CGameLogic_IsCoopGameGoingOn();
        if (m_bParachuteReferenced) {
            SetModelIsDeletable_40a060(0x173);
            m_bParachuteReferenced = 0;
            m_nRequireParachuteTimer = 0;
        }
    }
    if (!(gFrameCounter & 0xf)) {
        CPlayerPed* e = m_ped;
        if (e->m_nPedFlags & 0x100)
            e = (CPlayerPed*)e->m_pVehicle;
        CVector* p = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
        m_fRoadDensityAroundPlayer = gPaths.CalcRoadDensity(p->x, p->y);
    }
    {
        float f = (float)((m_fRoadDensityAroundPlayer - 1.0f) * 0.6000000238418579 + 1.0f);
        m_fRoadDensityAroundPlayer = f;
        if (f < 0.5)
            f = 0.5f;
        m_fRoadDensityAroundPlayer = f;
        if (!(f <= 1.4500000476837158))
            f = 1.45f;
        m_fRoadDensityAroundPlayer = f;
    }

    CPad* padB = (CPad*)pad;
    ped = (CPed*)m_ped;
    if (!padB->GetTarget() && (ped->field_474 & 0x4000000) && !(ped->field_478 & 2) && (padB->ExitVehicleJustDown() || (field_d5 && padB->GetExitVehicle() && (((CPed*)m_ped)->m_nPedFlags & 0x100))))
        EnterExitButton_562((CPed*)m_ped, player);
    else
        field_d5 = 0;

    if (m_bAfterRemoteVehicleExplosion)
        gta_missing_at(0x563a24, "CPlayerInfo 0x5626e0: 0xdd fade/restart part");

    CPlayerPed* cur = gPlayerInfos[(unsigned char)gPlayerIndex].m_ped;
    CVehicle* currentVehicle = cur && (cur->m_nPedFlags & 0x100)
                                   ? cur->m_pVehicle
                                   : 0;
    char* currentCarData = (char*)currentVehicle;
    if (!(gFrameCounter & 0x1f)) {
        if (currentVehicle && (((CPed*)m_ped)->m_nPedFlags & 0x100) &&
            currentVehicle->m_matrix->at.z < 0.0f &&
            ((CVector*)currentVehicle->m_moveSpeed)->Magnitude() < (double)0.05f &&
            (currentVehicle->m_nVehicleType == 0 || currentVehicle->m_nVehicleType == 5) &&
            !(currentVehicle->m_physicalFlags & 0x100)) {
            field_f0 += currentVehicle->m_matrix->at.z < -0.5f ? 2 : 1;
        } else
            field_f0 = 0;
        if ((unsigned)field_f0 > 6 && (((unsigned char*)currentVehicle)[0x42a] & 0x20))
            gta_missing_at(0x563d24, "CPlayerInfo vehicle damage while overturned");
    }
    if (currentVehicle) {
        float distance = currentVehicle->m_movedDistance;
        int subtype = currentVehicle->m_nVehicleSubType;
        int kind = 0;
        if (currentVehicle->m_modelIndex == 0x1c9)
            IncrementStat_572cd0(7, distance);
        else if (subtype == 10)
            IncrementStat_572cd0(0x1b, distance);
        else {
            kind = currentVehicle->Func_70b040();
            static const unsigned short stats[] = {0, 4, 5, 8, 6, 9};
            if (kind)
                IncrementStat_572cd0(stats[kind], distance);
            if ((kind == 3 || kind == 5) &&
                ((CVector*)currentVehicle->m_moveSpeed)->Magnitude() > (double)0.2f)
                IncrementStat_572cd0(0xa9, (float)(gTimeStep * 16.0));
        }
        if (!Func_560e30(-1) &&
            ((CVector*)currentVehicle->m_moveSpeed)->MagnitudeSqrInline() > 0.0f) {
            kind = currentVehicle->Func_70b040();
            switch (kind) {
                case 2:
                    if (subtype != 10)
                        UpdateBikeStat_562(currentVehicle);
                    break;
                case 3:
                case 5:
                    UpdateFlyingStat_562(currentVehicle);
                    break;
                case 4:
                    break;
                default:
                    UpdateDrivingStat_562(currentVehicle);
            }
        }
    } else if (0.0f < cur->m_movedDistance) {
        CPedIntelligence* in = (CPedIntelligence*)((CPed*)m_ped)->m_intelligence;
        if (in->GetTaskSwim()) {
            if (((CPad*)CPad::GetPad(0))->Func_550650() || ((CPad*)CPad::GetPad(0))->GetAccelerate())
                IncrementStat_572cd0(0x1a, gPlayerInfos[(unsigned char)gPlayerIndex].m_ped->m_movedDistance);
        } else if (((CPedIntelligence*)((CPed*)m_ped)->m_intelligence)->GetTaskJetPack())
            IncrementStat_572cd0(0xad, (float)(gTimeStep * 16.0));
        else
            IncrementStat_572cd0(3, gPlayerInfos[(unsigned char)gPlayerIndex].m_ped->m_movedDistance);
    }

    char* pd = ((CPed*)m_ped)->m_playerData ? *(char**)((CPed*)m_ped)->m_playerData : 0;
    if (!*(int*)(pd + 0x2c) || Func_469de0())
        m_fCurrentChaseValue = 0.0f;
    else {
        float target = 0.0f;
        if ((int)gTimeMs / 20000 != gPrevTimeInMs / 20000) {
            CVector p, q;
            FindPlayerCoors_560ce0(&p.x, -1);
            CVector dv = {gLastPos_c0188c.x - p.x, gLastPos_c0188c.y - p.y, gLastPos_c0188c.z - p.z};
            float dist = sqrtf(dv.x * dv.x + dv.y * dv.y + dv.z * dv.z);
            g_9400d9 = 0;
            if (!(dist < 10.0f))
                g_9400d9 = 1;
            gLastPos_c0188c = *(CVector*)FindPlayerCoors_560ce0(&p.x, -1);
            CVector pos = *(CVector*)FindPlayerCoors_560ce0(&q.x, -1);
            CNodeAddress n = gPaths.FindNodeClosestToCoors(pos, 0, 60.0f, 1, 0, 0, 0, 0);
            g_9400d8 = n.m_wAreaId != 0xffff;
        }
        pd = ((CPed*)m_ped)->m_playerData ? *(char**)((CPed*)m_ped)->m_playerData : 0;
        switch (*(int*)(pd + 0x2c)) {
            case 1: target = 31.0f; break;
            case 2: target = 62.0f; break;
            case 3: target = 125.0f; break;
            case 4: target = 250.0f; break;
            case 5: target = 500.0f; break;
            case 6: target = 1000.0f; break;
        }
        float delta = (target - m_fCurrentChaseValue) * (float)(gTimeStep / 10000.0);
        if (delta < 0.0f || (g_9400d9 && g_9400d8 && !Func_760870() && !Func_760880() && gCurrArea == 0))
            m_fCurrentChaseValue += delta;
    }
    m_crosshair.Func_561a10(player, pad);
    if (m_nMoney >= 999999999)
        m_nMoney = 999999999;
    if (m_nDisplayMoney >= 999999999)
        m_nDisplayMoney = 999999999;
}

// 0x564830
void CPlayerPedData::Func_564830() {
    if (!m_pWanted) {
        CWanted* w = (CWanted*)::operator new(0x29c);
        if (w) {
            *(int*)((char*)w + 0x22c) = 0;
            *(char**)((char*)w + 0x21c) = gPoliceScannerVtbl_8a9000;
        }
        m_pWanted = (CWanted*)w;
    }
    m_pWanted->Func_57b490();
    if (!m_pPedClothesDesc) {
        char* c = (char*)::operator new(0x78);
        if (c)
            ::new (c) CClothes();
        m_pPedClothesDesc = (CClothes*)c;
    }
    ((CClothes*)m_pPedClothesDesc)->Init();
}

// the player info ctor: its ped data (+4, the CPlayerPedData ctor 0x562610, inlined in the original) then a few own fields
// 0x5648d0
CPlayerInfo::CPlayerInfo() {
    m_pSkinTexture = 0;
    m_bParachuteReferenced = 0;
    m_nRequireParachuteTimer = 0;
}

// Flag accessors of the pools whose element type is not identified (nothing calls them); one ObjectPool<T>
// instantiation per pool, T named after the pool's first accessor. Each group is IsFreeAt, SetFreeAt, SetIdAt.
struct PoolSlot_564930;
// 0x564930 target: ?IsFreeAt@?$ObjectPool@UPoolSlot_564930@@@@QAE_NH@Z
template bool ObjectPool<PoolSlot_564930>::IsFreeAt(int i);

struct PoolSlot_564970;
// 0x564970 target: ?IsFreeAt@?$ObjectPool@UPoolSlot_564970@@@@QAE_NH@Z
template bool ObjectPool<PoolSlot_564970>::IsFreeAt(int i);
// 0x564990 target: ?SetFreeAt@?$ObjectPool@UPoolSlot_564970@@@@QAEXH_N@Z
template void ObjectPool<PoolSlot_564970>::SetFreeAt(int i, bool v);
// 0x5649c0 target: ?SetIdAt@?$ObjectPool@UPoolSlot_564970@@@@QAEXHE@Z
template void ObjectPool<PoolSlot_564970>::SetIdAt(int i, unsigned char id);

struct PoolSlot_5649e0;
// 0x5649e0 target: ?IsFreeAt@?$ObjectPool@UPoolSlot_5649e0@@@@QAE_NH@Z
template bool ObjectPool<PoolSlot_5649e0>::IsFreeAt(int i);
// 0x564a00 target: ?SetFreeAt@?$ObjectPool@UPoolSlot_5649e0@@@@QAEXH_N@Z
template void ObjectPool<PoolSlot_5649e0>::SetFreeAt(int i, bool v);
// 0x564a30 target: ?SetIdAt@?$ObjectPool@UPoolSlot_5649e0@@@@QAEXHE@Z
template void ObjectPool<PoolSlot_5649e0>::SetIdAt(int i, unsigned char id);

struct PoolSlot_564a50;
// 0x564a50 target: ?IsFreeAt@?$ObjectPool@UPoolSlot_564a50@@@@QAE_NH@Z
template bool ObjectPool<PoolSlot_564a50>::IsFreeAt(int i);
// 0x564a70 target: ?SetFreeAt@?$ObjectPool@UPoolSlot_564a50@@@@QAEXH_N@Z
template void ObjectPool<PoolSlot_564a50>::SetFreeAt(int i, bool v);
// 0x564aa0 target: ?SetIdAt@?$ObjectPool@UPoolSlot_564a50@@@@QAEXHE@Z
template void ObjectPool<PoolSlot_564a50>::SetIdAt(int i, unsigned char id);

struct PoolSlot_564ac0;
// 0x564ac0 target: ?SetFreeAt@?$ObjectPool@UPoolSlot_564ac0@@@@QAEXH_N@Z
template void ObjectPool<PoolSlot_564ac0>::SetFreeAt(int i, bool v);
// 0x564af0 target: ?SetIdAt@?$ObjectPool@UPoolSlot_564ac0@@@@QAEXHE@Z
template void ObjectPool<PoolSlot_564ac0>::SetIdAt(int i, unsigned char id);

struct PoolSlot_564b10;
// 0x564b10 target: ?SetFreeAt@?$ObjectPool@UPoolSlot_564b10@@@@QAEXH_N@Z
template void ObjectPool<PoolSlot_564b10>::SetFreeAt(int i, bool v);
// 0x564b40 target: ?SetIdAt@?$ObjectPool@UPoolSlot_564b10@@@@QAEXHE@Z
template void ObjectPool<PoolSlot_564b10>::SetIdAt(int i, unsigned char id);

struct PoolSlot_564b60;
// 0x564b60 target: ?IsFreeAt@?$ObjectPool@UPoolSlot_564b60@@@@QAE_NH@Z
template bool ObjectPool<PoolSlot_564b60>::IsFreeAt(int i);
// 0x564b80 target: ?SetFreeAt@?$ObjectPool@UPoolSlot_564b60@@@@QAEXH_N@Z
template void ObjectPool<PoolSlot_564b60>::SetFreeAt(int i, bool v);
// 0x564bb0 target: ?SetIdAt@?$ObjectPool@UPoolSlot_564b60@@@@QAEXHE@Z
template void ObjectPool<PoolSlot_564b60>::SetIdAt(int i, unsigned char id);

struct PoolSlot_564bd0;
// 0x564bd0 target: ?IsFreeAt@?$ObjectPool@UPoolSlot_564bd0@@@@QAE_NH@Z
template bool ObjectPool<PoolSlot_564bd0>::IsFreeAt(int i);
// 0x564bf0 target: ?SetFreeAt@?$ObjectPool@UPoolSlot_564bd0@@@@QAEXH_N@Z
template void ObjectPool<PoolSlot_564bd0>::SetFreeAt(int i, bool v);
// 0x564c20 target: ?SetIdAt@?$ObjectPool@UPoolSlot_564bd0@@@@QAEXHE@Z
template void ObjectPool<PoolSlot_564bd0>::SetIdAt(int i, unsigned char id);

struct PoolSlot_564c40;
// 0x564c40 target: ?IsFreeAt@?$ObjectPool@UPoolSlot_564c40@@@@QAE_NH@Z
template bool ObjectPool<PoolSlot_564c40>::IsFreeAt(int i);
// 0x564c60 target: ?SetFreeAt@?$ObjectPool@UPoolSlot_564c40@@@@QAEXH_N@Z
template void ObjectPool<PoolSlot_564c40>::SetFreeAt(int i, bool v);
// 0x564c90 target: ?SetIdAt@?$ObjectPool@UPoolSlot_564c40@@@@QAEXHE@Z
template void ObjectPool<PoolSlot_564c40>::SetIdAt(int i, unsigned char id);

struct PoolSlot_564cb0;
// 0x564cb0 target: ?IsFreeAt@?$ObjectPool@UPoolSlot_564cb0@@@@QAE_NH@Z
template bool ObjectPool<PoolSlot_564cb0>::IsFreeAt(int i);
// 0x564cd0 target: ?SetFreeAt@?$ObjectPool@UPoolSlot_564cb0@@@@QAEXH_N@Z
template void ObjectPool<PoolSlot_564cb0>::SetFreeAt(int i, bool v);
// 0x564d00 target: ?SetIdAt@?$ObjectPool@UPoolSlot_564cb0@@@@QAEXHE@Z
template void ObjectPool<PoolSlot_564cb0>::SetIdAt(int i, unsigned char id);

// 0x564d20 target: ?Flush@?$ObjectPool@UPoolSlot_564d20@@@@QAEXXZ
struct PoolSlot_564d20;
template void ObjectPool<PoolSlot_564d20>::Flush();

// 0x564d60 target: ?Flush@?$ObjectPool@UPoolSlot_564d60@@@@QAEXXZ
struct PoolSlot_564d60;
template void ObjectPool<PoolSlot_564d60>::Flush();

// 0x564da0 target: ?Flush@?$ObjectPool@UPoolSlot_564da0@@@@QAEXXZ
struct PoolSlot_564da0;
template void ObjectPool<PoolSlot_564da0>::Flush();

// 0x564de0 target: ?Flush@?$ObjectPool@UPoolSlot_564de0@@@@QAEXXZ
struct PoolSlot_564de0;
template void ObjectPool<PoolSlot_564de0>::Flush();

// 0x564e20 target: ?Flush@?$ObjectPool@UPoolSlot_564e20@@@@QAEXXZ
struct PoolSlot_564e20;
template void ObjectPool<PoolSlot_564e20>::Flush();

// 0x564e60 target: ?Flush@?$ObjectPool@UPoolSlot_564e60@@@@QAEXXZ
struct PoolSlot_564e60;
template void ObjectPool<PoolSlot_564e60>::Flush();

// 0x564ea0 target: ?Flush@?$ObjectPool@UPoolSlot_564ea0@@@@QAEXXZ
struct PoolSlot_564ea0;
template void ObjectPool<PoolSlot_564ea0>::Flush();

// 0x564ee0 target: ?Flush@?$ObjectPool@UPoolSlot_564ee0@@@@QAEXXZ
struct PoolSlot_564ee0;
template void ObjectPool<PoolSlot_564ee0>::Flush();

// 0x564f20 target: ?Flush@?$ObjectPool@UPoolSlot_564f20@@@@QAEXXZ
struct PoolSlot_564f20;
template void ObjectPool<PoolSlot_564f20>::Flush();

// 0x564f60 target: ?Flush@?$ObjectPool@UPoolSlot_564f60@@@@QAEXXZ
struct PoolSlot_564f60;
template void ObjectPool<PoolSlot_564f60>::Flush();

// 0x564fa0 target: ?Flush@?$ObjectPool@UPoolSlot_564fa0@@@@QAEXXZ
struct PoolSlot_564fa0;
template void ObjectPool<PoolSlot_564fa0>::Flush();

// 0x564fe0 target: ?Flush@?$ObjectPool@UPoolSlot_564fe0@@@@QAEXXZ
struct PoolSlot_564fe0;
template void ObjectPool<PoolSlot_564fe0>::Flush();

// 0x565020 target: ?Flush@?$ObjectPool@UPoolSlot_565020@@@@QAEXXZ
struct PoolSlot_565020;
template void ObjectPool<PoolSlot_565020>::Flush();

// 0x565060 target: ?Flush@?$ObjectPool@UPoolSlot_565060@@@@QAEXXZ
struct PoolSlot_565060;
template void ObjectPool<PoolSlot_565060>::Flush();

// 0x5650a0 target: ?Flush@?$ObjectPool@UPoolSlot_5650a0@@@@QAEXXZ
struct PoolSlot_5650a0;
template void ObjectPool<PoolSlot_5650a0>::Flush();

// 0x5650e0 target: ?Flush@?$ObjectPool@UPoolSlot_5650e0@@@@QAEXXZ
struct PoolSlot_5650e0;
template void ObjectPool<PoolSlot_5650e0>::Flush();

// 0x565120 target: ?Flush@?$ObjectPool@UPoolSlot_565120@@@@QAEXXZ
struct PoolSlot_565120;
template void ObjectPool<PoolSlot_565120>::Flush();

// 0x5656e0 target: ?Flush@?$ObjectPool@UPoolSlot_5656e0@@@@QAEXXZ
struct PoolSlot_5656e0;
template void ObjectPool<PoolSlot_5656e0>::Flush();

// 0x565840 target: ?Flush@?$ObjectPool@UPoolSlot_565840@@@@QAEXXZ
struct PoolSlot_565840;
template void ObjectPool<PoolSlot_565840>::Flush();

// 0x561860
void CPlayerInfo::AddHealth(int a) {
    CPed* ped = (CPed*)m_ped;
    float health = (float)a + ped->m_fHealth;
    float max = (float)m_nMaxHealth;
    float lo = max;
    if (health < max) {
        lo = health;
    }
    if (ped->m_fHealth <= lo) {
        if (max <= health) {
            ped->m_fHealth = max;
            return;
        }
        ped->m_fHealth = health;
        return;
    }
    ped->m_fHealth = ped->m_fHealth;
}

// 0x562610
CPlayerPedData::CPlayerPedData() {
    m_pWanted = 0;
    m_pPedClothesDesc = 0;
    m_nMeleeWeaponAnimReferenced = 0;
    m_nMeleeWeaponAnimReferencedExtra = 0;
    ((CPlayerData*)this)->Func_562070();
    m_pSpecialAtomic = 0;
    m_nFireHSMissilePressedTime = 0;
    m_LastHSMissileTarget = 0;
    m_nLastHSMissileLOSBits = 0x80000000;
}

int GetPlayerSkinTexture(unsigned char*); // 0x73e970

// 0x5647a0
void CPlayerInfo::SetPlayerSkin(char* name) {
    strncpy(m_skinName, name, 0x20);
    if (m_pSkinTexture != 0) {
        RwTextureDestroy((int*)m_pSkinTexture);
        m_pSkinTexture = 0;
    }
    m_pSkinTexture = (void*)(intptr_t)GetPlayerSkinTexture((unsigned char*)m_skinName);
}

void EndGangWar(char);                           // 0x4493d0

// 0x5612d0
void CPlayerInfo::ArrestPlayer() {
    if (m_nPlayerState == 0) {
        m_nPlayerState = 2;
        m_nBustedAudioStatus = 0;
        CDarkel::ResetOnPlayerDeath();
        IncrementStat_572cd0((unsigned short)(0x85), (float)(1.0));
        EndGangWar((char)('\0'));
    }
    return;
}

extern "C" __declspec(noreturn) void __cdecl gta_missing_at(unsigned addr, const char* what);

extern unsigned int Func_852ef2(unsigned int size); // 0x852ef2

// the scalar deleting destructor of CWanted (flag bit 0: delete); the first step destroys its police
// scanner audio entity (+0x21c)
// 0x562650
// Partial reconstruction. Unwritten call paths stop at their original addresses.
CWanted* CWanted::Func_562650(unsigned char flags) {
    ((CAEPoliceScannerAudioEntity*)((char*)this + 0x21c))->CAEPoliceScannerAudioEntity::~CAEPoliceScannerAudioEntity();
    if ((flags & 1) != 0) {
        (gta_missing_at(0x562668, "unwritten call in bulk reconstruction"));
    }
    return this;
}

// 0x5626a0
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void CPlayerPedData::ClearIntelligence() {
    if (m_pWanted != 0) {
        ((CAEPoliceScannerAudioEntity*)((char*)m_pWanted + 0x21c))->CAEPoliceScannerAudioEntity::~CAEPoliceScannerAudioEntity();
        (gta_missing_at(0x5626cc, "unwritten call in bulk reconstruction"));
    }
    m_pWanted = 0;
    if (m_pPedClothesDesc != 0) {
        (gta_missing_at(0x5626cc, "unwritten call in bulk reconstruction"));
    }
    m_pPedClothesDesc = 0;
}

// 0x5647f0
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void CPlayerPedData::Func_5647f0() {
    if (m_pWanted != 0) {
        ((CAEPoliceScannerAudioEntity*)((char*)m_pWanted + 0x21c))->CAEPoliceScannerAudioEntity::~CAEPoliceScannerAudioEntity();
        (gta_missing_at(0x56481c, "unwritten call in bulk reconstruction"));
        m_pWanted = 0;
    }
    if (m_pPedClothesDesc != 0) {
        (gta_missing_at(0x56481c, "unwritten call in bulk reconstruction"));
        m_pPedClothesDesc = 0;
    }
}

// Flush of the pool of 8-byte slots (CPtrNode); the slot type is a placeholder: the real ObjectPool<CPtrNode>
// Flush shares its mangled name with no other address, so the instance gets its own type (as 0x565120 above)
// 0x5653e0 target: ?Flush@?$ObjectPool@UPoolSlot_5653e0@@@@QAEXXZ
struct PoolSlot_5653e0;
template void ObjectPool<PoolSlot_5653e0>::Flush();

// 0x565440
CPtrNodeDoublePool::CPtrNodeDoublePool(unsigned int count, int) {
    unsigned long long n = (unsigned long long)count * sizeof(CPtrNodeDouble);
    objects = (CPtrNodeDouble*)::operator new(n >> 32 ? 0xffffffffu : (unsigned int)n);
    flags = (PoolFlags*)::operator new(count);
    ownsArrays = true;
    size = count;
    firstFree = -1;
    for (int i = 0; i < (int)count; i++) {
        ((unsigned char*)flags)[i] |= 0x80;
        ((unsigned char*)flags)[i] &= 0x80;
    }
}

// Flush of the pool of 0xc-byte slots (placeholder slot type, see 0x5653e0)
// 0x5654a0 target: ?Flush@?$ObjectPool@UPoolSlot_5654a0@@@@QAEXXZ
struct PoolSlot_5654a0;
template void ObjectPool<PoolSlot_5654a0>::Flush();

// 0x565500
CEntryInfoNodePool::CEntryInfoNodePool(unsigned int count, int) {
    unsigned long long n = (unsigned long long)count * sizeof(CEntryInfoNode);
    objects = (CEntryInfoNode*)::operator new(n >> 32 ? 0xffffffffu : (unsigned int)n);
    flags = (PoolFlags*)::operator new(count);
    ownsArrays = true;
    size = count;
    firstFree = -1;
    for (int i = 0; i < (int)count; i++) {
        ((unsigned char*)flags)[i] |= 0x80;
        ((unsigned char*)flags)[i] &= 0x80;
    }
}

// 0x5655c0
CPedEntityPool::CPedEntityPool(unsigned int count, int) {
    unsigned long long n = (unsigned long long)count * sizeof(CPed);
    objects = (CPed*)::operator new(n >> 32 ? 0xffffffffu : (unsigned int)n);
    flags = (PoolFlags*)::operator new(count);
    ownsArrays = true;
    size = count;
    firstFree = -1;
    for (int i = 0; i < (int)count; i++) {
        ((unsigned char*)flags)[i] |= 0x80;
        ((unsigned char*)flags)[i] &= 0x80;
    }
}

// 0x565680
CVehiclePool::CVehiclePool(unsigned int count, int) {
    unsigned long long n = (unsigned long long)count * sizeof(CVehiclePoolSlot);
    objects = (CVehiclePoolSlot*)::operator new(n >> 32 ? 0xffffffffu : (unsigned int)n);
    flags = (PoolFlags*)::operator new(count);
    ownsArrays = true;
    size = count;
    firstFree = -1;
    for (int i = 0; i < (int)count; i++) {
        ((unsigned char*)flags)[i] |= 0x80;
        ((unsigned char*)flags)[i] &= 0x80;
    }
}

// Flushes of the entity pools (placeholder slot types, see 0x5653e0): 0x565560 entry info nodes (0x14),
// 0x565620 peds (0x7c4), 0x565780 buildings (0x38), 0x5658e0 dummies (0x38); each follows the constructor of its
// pool (the vehicle and object pool flushes are 0x5656e0 / 0x565840 above)
// 0x565560 target: ?Flush@?$ObjectPool@UPoolSlot_565560@@@@QAEXXZ
struct PoolSlot_565560;
template void ObjectPool<PoolSlot_565560>::Flush();

// 0x565620 target: ?Flush@?$ObjectPool@UPoolSlot_565620@@@@QAEXXZ
struct PoolSlot_565620;
template void ObjectPool<PoolSlot_565620>::Flush();

// 0x565780 target: ?Flush@?$ObjectPool@UPoolSlot_565780@@@@QAEXXZ
struct PoolSlot_565780;
template void ObjectPool<PoolSlot_565780>::Flush();

// 0x5658e0 target: ?Flush@?$ObjectPool@UPoolSlot_5658e0@@@@QAEXXZ
struct PoolSlot_5658e0;
template void ObjectPool<PoolSlot_5658e0>::Flush();

// Flushes of the pools of the collision models (0x5659a0), tasks (0x565a60), events (0x565b20), point routes
// (0x565be0), patrol routes (0x565ca0) and node routes (0x565d60), each after the constructor of its pool
// 0x5659a0 target: ?Flush@?$ObjectPool@UPoolSlot_5659a0@@@@QAEXXZ
struct PoolSlot_5659a0;
template void ObjectPool<PoolSlot_5659a0>::Flush();

// 0x565a60 target: ?Flush@?$ObjectPool@UPoolSlot_565a60@@@@QAEXXZ
struct PoolSlot_565a60;
template void ObjectPool<PoolSlot_565a60>::Flush();

// 0x565b20 target: ?Flush@?$ObjectPool@UPoolSlot_565b20@@@@QAEXXZ
struct PoolSlot_565b20;
template void ObjectPool<PoolSlot_565b20>::Flush();

// 0x565be0 target: ?Flush@?$ObjectPool@UPoolSlot_565be0@@@@QAEXXZ
struct PoolSlot_565be0;
template void ObjectPool<PoolSlot_565be0>::Flush();

// 0x565ca0 target: ?Flush@?$ObjectPool@UPoolSlot_565ca0@@@@QAEXXZ
struct PoolSlot_565ca0;
template void ObjectPool<PoolSlot_565ca0>::Flush();

// 0x565d60 target: ?Flush@?$ObjectPool@UPoolSlot_565d60@@@@QAEXXZ
struct PoolSlot_565d60;
template void ObjectPool<PoolSlot_565d60>::Flush();

// Flushes of the pools of the task allocators (0x565e20), ped intelligences (0x565ee0) and ped attractors (0x565fa0)
// 0x565e20 target: ?Flush@?$ObjectPool@UPoolSlot_565e20@@@@QAEXXZ
struct PoolSlot_565e20;
template void ObjectPool<PoolSlot_565e20>::Flush();

// 0x565ee0 target: ?Flush@?$ObjectPool@UPoolSlot_565ee0@@@@QAEXXZ
struct PoolSlot_565ee0;
template void ObjectPool<PoolSlot_565ee0>::Flush();

// 0x565fa0 target: ?Flush@?$ObjectPool@UPoolSlot_565fa0@@@@QAEXXZ
struct PoolSlot_565fa0;
template void ObjectPool<PoolSlot_565fa0>::Flush();

// Draft first-pass functions (bring-up). 0x561280 also has the gText/PrintBig/IncrementStat calls.
extern char gStr_8ae8bc[];                               // 0x8ae8bc: text key for the message
void PrintBig(const char* text, int time, int style);    // 0x6ccc90
void IncrementStat_572cd0(unsigned short stat, float v); // 0x572cd0
void Func_45f3e0(unsigned char a);                       // 0x45f3e0

// 0x565160
int GetPedRef(CPed* ped) {
    int* pool = (int*)gPedPool;
    int idx = ((intptr_t)ped - pool[0]) / 0x7c4;
    return ((unsigned char*)pool[1])[idx] + (idx << 8);
}

// 0x561280
void CPlayerInfo::KillPlayer() {
    if (m_nPlayerState)
        return;
    m_nPlayerState = 1;
    CDarkel::ResetOnPlayerDeath();
    char* text = gText.Get(gStr_8ae8bc);
    PrintBig(text, 4000, 2);
    IncrementStat_572cd0(0x87, 1.0f);
    EndGangWar(0);
}

// 0x5617d0
void CPlayerInfo::BlowUpRCBuggy(int a) {
    CEntity* ent = m_pRemoteVehicle;
    if (!ent || (ent->m_flags & 0x800))
        return;
    Func_45f3e0((unsigned char)a);
    if ((char)a) {
        void* player = gPlayerInfos[(unsigned char)gPlayerIndex].m_ped;
        ent = m_pRemoteVehicle;
        void(__thiscall * fn)(void*, int, void*) = (void(__thiscall*)(void*, int, void*))(*(void***)ent)[0xa4 / 4];
        fn(ent, 0, player);
    }
}

// Draft (behavioural-faithful) pool helpers, first pass. Ped pool: 0x7c4 per slot; vehicle pool: 0xa18 per slot.
class CVehicle;

// 0x565190
int GetPed(int handle) {
    int* pool = (int*)gPedPool;
    int idx = handle >> 8;
    if (((char*)pool[1])[idx] == (char)handle)
        return idx * 0x7c4 + pool[0];
    return 0;
}

// 0x5651c0
int GetVehicleRef(CVehicle* v) {
    int* pool = (int*)gVehiclePool;
    int idx = ((intptr_t)v - pool[0]) / 0xa18;
    return ((unsigned char*)pool[1])[idx] + (idx << 8);
}

// 0x5651f0
int GetVehicle(int handle) {
    int* pool = (int*)gVehiclePool;
    int idx = handle >> 8;
    if (((char*)pool[1])[idx] == (char)handle)
        return idx * 0xa18 + pool[0];
    return 0;
}

// Draft pool helpers (object pool, slot size 0x19c), first pass.
class CObject;

// 0x565220
int GetObjectRef(CObject* o) {
    int* pool = (int*)gObjectPool;
    int idx = ((intptr_t)o - pool[0]) / 0x19c;
    return ((unsigned char*)pool[1])[idx] + (idx << 8);
}

// 0x565250
CObject* GetObject(int handle) {
    int* pool = (int*)gObjectPool;
    int idx = handle >> 8;
    if (((char*)pool[1])[idx] == (char)handle)
        return (CObject*)(pool[0] + idx * 0x19c);
    return 0;
}

bool Func_76cd00(char* obj);      // 0x76cd00
void* Func_5b90b0(unsigned size); // 0x5b90b0 CObject::operator new (pool slot)
void WorldRemove(char* e);        // 0x57c480
void WorldAdd(char* e);           // 0x57c410

// 0x565280
// Draft-faithful: a non-free slot in state 3 is deleted; otherwise it is moved into a fresh
// object of the same model (the copy keeps 0x19c bytes), and the old slot is deleted.
void MakeSureSlotInObjectPoolIsEmpty_45a(int slot) {
    int* pool = (int*)gObjectPool;
    if ((signed char)((unsigned char*)pool[1])[slot] < 0)
        return;
    CObject* obj = (CObject*)(pool[0] + slot * 0x19c);
    if (obj->m_objectType == 3) {
        WorldRemove(((char*)obj));
        delete (CObject*)obj;
        return;
    }
    if (Func_76cd00(((char*)obj)))
        return;
    void* mem = Func_5b90b0(0x17c);
    CObject* dst = mem ? ::new (mem) CObject(obj->m_modelIndex, false) : 0;
    WorldRemove(((char*)obj));
    memcpy(((void*)dst), ((char*)obj), 0x19c);
    WorldAdd((char*)dst);
    ((CObject*)obj)->m_rwObject = 0;
    delete (CObject*)obj;
    ((CObject*)dst)->m_references = 0;
}

// 0x565380
CPtrNodePool::CPtrNodePool(unsigned int count, int) {
    unsigned long long n = (unsigned long long)count * sizeof(CPtrNode);
    objects = (CPtrNode*)::operator new(n >> 32 ? 0xffffffffu : (unsigned int)n);
    flags = (PoolFlags*)::operator new(count);
    ownsArrays = true;
    size = count;
    firstFree = -1;
    for (int i = 0; i < (int)count; i++) {
        ((unsigned char*)flags)[i] |= 0x80;
        ((unsigned char*)flags)[i] &= 0x80;
    }
}

// 0x565720
CBuildingPool::CBuildingPool(unsigned int count, int) {
    unsigned long long n = (unsigned long long)count * sizeof(CBuilding);
    objects = (CBuilding*)::operator new(n >> 32 ? 0xffffffffu : (unsigned int)n);
    flags = (PoolFlags*)::operator new(count);
    ownsArrays = true;
    size = count;
    firstFree = -1;
    for (int i = 0; i < (int)count; i++) {
        ((unsigned char*)flags)[i] |= 0x80;
        ((unsigned char*)flags)[i] &= 0x80;
    }
}

// 0x5657e0
CCutsceneObjectPool::CCutsceneObjectPool(unsigned int count, int) {
    unsigned long long n = (unsigned long long)count * sizeof(CCutsceneObject);
    objects = (CCutsceneObject*)::operator new(n >> 32 ? 0xffffffffu : (unsigned int)n);
    flags = (PoolFlags*)::operator new(count);
    ownsArrays = true;
    size = count;
    firstFree = -1;
    for (int i = 0; i < (int)count; i++) {
        ((unsigned char*)flags)[i] |= 0x80;
        ((unsigned char*)flags)[i] &= 0x80;
    }
}

// 0x565880
CDummyPool::CDummyPool(unsigned int count, int) {
    unsigned long long n = (unsigned long long)count * sizeof(CDummy);
    objects = (CDummy*)::operator new(n >> 32 ? 0xffffffffu : (unsigned int)n);
    flags = (PoolFlags*)::operator new(count);
    ownsArrays = true;
    size = count;
    firstFree = -1;
    for (int i = 0; i < (int)count; i++) {
        ((unsigned char*)flags)[i] |= 0x80;
        ((unsigned char*)flags)[i] &= 0x80;
    }
}

// 0x565940
CColModelPool::CColModelPool(unsigned int count, int) {
    unsigned long long n = (unsigned long long)count * sizeof(CColModel);
    objects = (CColModel*)::operator new(n >> 32 ? 0xffffffffu : (unsigned int)n);
    flags = (PoolFlags*)::operator new(count);
    ownsArrays = true;
    size = count;
    firstFree = -1;
    for (int i = 0; i < (int)count; i++) {
        ((unsigned char*)flags)[i] |= 0x80;
        ((unsigned char*)flags)[i] &= 0x80;
    }
}

// 0x565a00
CTaskPool::CTaskPool(unsigned int count, int) {
    unsigned long long n = (unsigned long long)count * sizeof(CTaskPoolSlot);
    objects = (CTaskPoolSlot*)::operator new(n >> 32 ? 0xffffffffu : (unsigned int)n);
    flags = (PoolFlags*)::operator new(count);
    ownsArrays = true;
    size = count;
    firstFree = -1;
    for (int i = 0; i < (int)count; i++) {
        ((unsigned char*)flags)[i] |= 0x80;
        ((unsigned char*)flags)[i] &= 0x80;
    }
}

// 0x565ac0
CEventPool::CEventPool(unsigned int count, int) {
    unsigned long long n = (unsigned long long)count * sizeof(CEventPoolSlot);
    objects = (CEventPoolSlot*)::operator new(n >> 32 ? 0xffffffffu : (unsigned int)n);
    flags = (PoolFlags*)::operator new(count);
    ownsArrays = true;
    size = count;
    firstFree = -1;
    for (int i = 0; i < (int)count; i++) {
        ((unsigned char*)flags)[i] |= 0x80;
        ((unsigned char*)flags)[i] &= 0x80;
    }
}

// Pool constructors (ObjectPool<T>, the derived struct only carries the out-of-line ctor, as in
// src/IplStore.cpp): count elements of the slot size, then count flag bytes set to 0x80. The original
// takes a second stack argument it never reads (ret 0x8; gta-reversed CPool(size, name)).
// Class names after gta-reversed's Pools/*.h (CPointRoutePool ... CPedAttractorPool); the element type
// is the class whose size is the slot stride (gta-reversed names the largest class of each pool).

// 0x565b80
CPointRoutePool::CPointRoutePool(unsigned int count, int) {
    unsigned long long n = (unsigned long long)count * sizeof(CPointRoute);
    objects = (CPointRoute*)::operator new(n >> 32 ? 0xffffffffu : (unsigned int)n);
    flags = (PoolFlags*)::operator new(count);
    ownsArrays = true;
    size = count;
    firstFree = -1;
    for (int i = 0; i < (int)count; i++) {
        ((unsigned char*)flags)[i] |= 0x80;
        ((unsigned char*)flags)[i] &= 0x80;
    }
}

// 0x565c40
CPatrolRoutePool::CPatrolRoutePool(unsigned int count, int) {
    unsigned long long n = (unsigned long long)count * sizeof(CPatrolRoute);
    objects = (CPatrolRoute*)::operator new(n >> 32 ? 0xffffffffu : (unsigned int)n);
    flags = (PoolFlags*)::operator new(count);
    ownsArrays = true;
    size = count;
    firstFree = -1;
    for (int i = 0; i < (int)count; i++) {
        ((unsigned char*)flags)[i] |= 0x80;
        ((unsigned char*)flags)[i] &= 0x80;
    }
}

// 0x565d00
CNodeRoutePool::CNodeRoutePool(unsigned int count, int) {
    unsigned long long n = (unsigned long long)count * sizeof(CNodeRoute);
    objects = (CNodeRoute*)::operator new(n >> 32 ? 0xffffffffu : (unsigned int)n);
    flags = (PoolFlags*)::operator new(count);
    ownsArrays = true;
    size = count;
    firstFree = -1;
    for (int i = 0; i < (int)count; i++) {
        ((unsigned char*)flags)[i] |= 0x80;
        ((unsigned char*)flags)[i] &= 0x80;
    }
}

// 0x565dc0
CTaskAllocatorPool::CTaskAllocatorPool(unsigned int count, int) {
    unsigned long long n = (unsigned long long)count * sizeof(CTaskAllocatorPlayerCommandAttack);
    objects = (CTaskAllocatorPlayerCommandAttack*)::operator new(n >> 32 ? 0xffffffffu : (unsigned int)n);
    flags = (PoolFlags*)::operator new(count);
    ownsArrays = true;
    size = count;
    firstFree = -1;
    for (int i = 0; i < (int)count; i++) {
        ((unsigned char*)flags)[i] |= 0x80;
        ((unsigned char*)flags)[i] &= 0x80;
    }
}

// 0x565e80
CPedIntelligencePool::CPedIntelligencePool(unsigned int count, int) {
    unsigned long long n = (unsigned long long)count * sizeof(CPedIntelligence);
    objects = (CPedIntelligence*)::operator new(n >> 32 ? 0xffffffffu : (unsigned int)n);
    flags = (PoolFlags*)::operator new(count);
    ownsArrays = true;
    size = count;
    firstFree = -1;
    for (int i = 0; i < (int)count; i++) {
        ((unsigned char*)flags)[i] |= 0x80;
        ((unsigned char*)flags)[i] &= 0x80;
    }
}

// 0x565f40
CPedAttractorPool::CPedAttractorPool(unsigned int count, int) {
    unsigned long long n = (unsigned long long)count * sizeof(CPedAttractor);
    objects = (CPedAttractor*)::operator new(n >> 32 ? 0xffffffffu : (unsigned int)n);
    flags = (PoolFlags*)::operator new(count);
    ownsArrays = true;
    size = count;
    firstFree = -1;
    for (int i = 0; i < (int)count; i++) {
        ((unsigned char*)flags)[i] |= 0x80;
        ((unsigned char*)flags)[i] &= 0x80;
    }
}
