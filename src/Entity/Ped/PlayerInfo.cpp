// Boundary: unproven: objmap low at 0x560fe0 (the unit boundary inside the CPlayerInfo methods); CPlayerInfo and CPositionTargetSetter functions at 0x560710-0x5608f0 and 0x5606d0-0x560c80
#include "Vector.h"
#include "Maths.h"
#include <windows.h>
#include "Ped.h"
#include "Vehicle.h"
#include "Pool.h"
#include <stdio.h>
#include <new>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "PS2Keyboard.h"
#include "PlayerInfo.h"
#include "Camera.h"
#include "Sector.h"
#include "Common.h"
#include "PlayerPed.h"
#include "Wanted.h"
#include "Object.h"
#include "EntryExitManager.h"
#include "AudioEngine.h"
#include "Darkel.h"
#include "Clothes.h"
#include "PlayerData.h"
#include "PlayerPedData.h"
#include "PathFind.h"
#include "FireMgr.h"
#include "Text.h"
#include "EventGroup.h"
#include "Pad.h"
#include "Automobile.h"
#include "Bike.h"
#include "RunningScript.h"
#include "Task.h"
#include "tasks/TaskComplexClasses.h"
#include "tasks/TaskSimpleClasses.h"
#include "events/EventClasses.h"
#include "PedIntelligence.h"
#include "Timer.h"
#include "RwGlobals.h"
#include "Crosshair.h"
#include "Zone.h"
#include "AEAudioGameState.h"
#include "Pools.h"
#include "PointRoute.h"
#include "PatrolRoute.h"
#include "TaskAllocator.h"
#include "PedAttractor.h"
#include "PoolClasses.h"
#include "StreamingInfo_407.h"
#include "GameLogic.h"
void SetHelpMessage(const char* text, char quick, bool permanent, bool addToBrief); // 0x594cb0
void SetBigMessage(char* text, unsigned short slot);                               // 0x5950f0
int Func_56f630();                                            // 0x56f630
const char* Func_570ae0();                                    // 0x570ae0 the criminal rating text
void DisplayStatUpdate(int how, unsigned stat, float value); // 0x572370 the stat-change message
class CEntity;
class CPed;
struct RwRect;
extern float gLODDistance;                                   // 0xccef24
float Func_734240();                                   // 0x734240
extern float gAspectRatio;                                 // 0xccef30
int RsCameraBeginUpdate(RwCamera* cam);                    // 0x6372a0
void Sprite2dInitPerFrame();                                           // 0x756aa0
void Func_541b70();                                                    // 0x541b70
void Func_761290();                                                    // 0x761290
void ShowFrame(RwCamera* cam);                                           // 0x637290
extern int gScreenH;                                                   // 0xca3db4
void Func_7612a0();         // 0x7612a0
float Func_734240();         // 0x734240
void StreamingEnableTimer(); // 0x57a920
void Sprite2dInitPerFrame(); // 0x756aa0
extern CAudioEngine AudioEngine;               // 0x93c998
int RsCameraBeginUpdate(RwCamera* cam);                    // 0x6372a0: begin frame
void Func_7612a0();                                    // 0x7612a0
void FontRender();                                     // 0x737b80
void Func_541b70();                                    // 0x541b70
void Func_761290();                                    // 0x761290
void ShowFrame(RwCamera* cam);                           // 0x637290: show raster
extern float gAspectRatio;                                 // 0xccef30: aspect ratio
extern int gScreenH;                                             // 0xca3db4
extern CAudioEngine AudioEngine;                          // 0x93c998
extern int gScreenH;                         // 0xca3db4
void FontRender();                        // 0x737b80
extern char gCutsceneRunning;               // 0xbd6f3d
extern float gTimeStep; // 0xc0fd50
extern float gTimeStep;        // 0xc0fd50
extern char gCutsceneRunning;            // 0xbd6f3d
extern char gInvertControls;            // 0xc007a2
extern int gScreenH;             // 0xca3db4
extern float gLODDistance;           // 0xccef24
void StreamingDisableTimer();              // 0x57a8b0
void SetModelIsDeletable(int id); // 0x40a060
extern int gScreenH;              // 0xca3db4
float GetStatModifier(int which); // 0x570260
void PrintBig(const char* text, unsigned time, unsigned short style); // 0x6ccc90
void Func_45f3e0(unsigned char a);                       // 0x45f3e0
class CObject;

extern unsigned char gPlayerIndex; // 0xc100bc: current player index
static inline CVector* PosOf_560a(CPlaceable* e) {
    return e->m_matrix ? &e->m_matrix->pos : e->m_placement.GetPos();
}

// 0x560710
void CPositionTargetSetter::Func_560710(CPositionTargetSetter* p0, int a1) {
    field_14 = p0->field_0;
    field_18 = p0->field_4;
    field_1c = p0->field_8;
    field_58 = a1;
}

// 0x560750
void CPlayerInfo::SetLastTargetVehicle(CVehicle* e) {
    CVehicle** slot = &m_pLastTargetVehicle;
    if (*slot)
        (*slot)->CleanUpOldReference((CEntity**)slot);
    *slot = e;
    if (e)
        e->RegisterReference((CEntity**)slot);
}

// 0x560780
char CPlayerInfo::IsPlayerInRemoteMode() {
    if (m_pRemoteVehicle) {
        return 1;
    }
    return m_bAfterRemoteVehicleExplosion != 0;
}

float GetATanOfXY(float x, float y); // 0x54cbd0
// keeps the vehicle with the best score: facing it (ped heading vs direction to it) times
// closeness (10 - dist); ties go to the later one
// 0x5607a0
void CPlayerInfo::EvaluateCarPosition(CVehicle* veh, CPed* ped, float dist, float* bestScore, CVehicle** best) {
    CMatrix* pm = ped->m_matrix;
    float heading = GetATanOfXY(pm->up.x, pm->up.y);
    float diff = (double)heading - GetATanOfXY(PosOf_560a(veh)->x - PosOf_560a(ped)->x, PosOf_560a(veh)->y - PosOf_560a(ped)->y);
    while (diff > PI)
        diff -= TWO_PI;
    while (diff < -PI)
        diff += TWO_PI;
    if (diff < 0.0f)
        diff = -diff;
    float score = (float)((1.0 - diff / TWO_PI) * (10.0 - dist));
    if (score >= *bestScore) {
        *bestScore = score;
        *best = veh;
    }
}

extern unsigned short gScanCode;                 // 0xc100c0
void ClearScanCodes();                           // 0x57c660
// an object (flag 0x2000 at +0x140, scan code not current) within 4.5 m (squared) of a point 1.5 m in
// front of the ped, scored by its sideways and forward offsets: the last one scoring under 1000
// (the scan code is bumped but not stored on the objects)
// 0x5608f0
CEntity* CPlayerInfo::Func_5608f0(CPed* ped) {
    CMatrix* m = ped->m_matrix;
    CVector half;
    half.x = (float)(m->up.x * 0.5);
    half.y = (float)(m->up.y * 0.5);
    half.z = (float)(m->up.z * 0.5);
    CVector off;
    off.x = (float)(half.x * 3.0);
    off.y = (float)(half.y * 3.0);
    off.z = (float)(half.z * 3.0);
    CEntity* found = 0;
    CVector* p = PosOf_560a(ped);
    CVector c;
    c.x = p->x + off.x;
    c.y = p->y + off.y;
    c.z = p->z + off.z;
    float cx = c.x, cy = c.y, cz = c.z;
    int x0 = (int)floor((float)((cx - 3.0) / 50.0 + 60.0));
    x0 = x0 > 0 ? x0 : 0;
    int y0 = (int)floor((float)((cy - 3.0) / 50.0 + 60.0));
    y0 = y0 > 0 ? y0 : 0;
    int x1 = (int)floor((float)((cx + 3.0) / 50.0 + 60.0));
    if (x1 >= 0x77)
        x1 = 0x77;
    int y1 = (int)floor((float)((cy + 3.0) / 50.0 + 60.0));
    if (y1 >= 0x77)
        y1 = 0x77;
    if (gScanCode < 0xffff)
        gScanCode++;
    else {
        ClearScanCodes();
        gScanCode = 1;
    }
    if (y0 > y1)
        return 0;
    for (int y = y0; y <= y1; y++) {
        for (int x = x0; x <= x1; x++) {
            for (CPtrNode* n = gRepeatSectors[(y & 0xf) * 16 + (x & 0xf)].lists[2].AsPtrList()->head; n;) {
                CObject* e = (CObject*)n->item; // lists[2] is the objects list (REPEATSECTOR_OBJECTS)
                n = n->next;
                CVector* ep = PosOf_560a((CPlaceable*)e);
                float dx = ep->x - cx;
                float dy = ep->y - cy;
                float dz = ep->z - cz;
                if (!(e->m_objectFlags & 0x2000) || e->m_ScanCode == gScanCode)
                    continue;
                if (!(dx * dx + dy * dy + dz * dz < 4.5f))
                    continue;
                float fwd = dz * m->up.z + dy * m->up.y + m->up.x * dx;
                if (m->up.z * dz + m->up.x * dx + m->up.y * dy < 0.0)
                    fwd = (float)(10.0 - fwd);
                float side = (float)(fabsf(m->right.z * dz + m->right.x * dx + m->right.y * dy) * 3.0);
                if (fwd + side < 1000.0)
                    found = (CEntity*)e;
            }
        }
    }
    return found;
}

extern unsigned char gPlayerIndex; // 0xc100bc
// the player's position (its vehicle's when in one)
// 0x5606d0
void CPed::Func_5606d0(unsigned char param_2) {
    unsigned int* puVar1;

    puVar1 = &this->m_playerData->m_nPlayerFlags;
    *puVar1 = *puVar1 ^ ((unsigned int)param_2 << 4 ^ this->m_playerData->m_nPlayerFlags) & 0x10;
    return;
}

// 0x560c30
void CPlayerInfo::GetSpeed_Hook(unsigned int* param_2) {
    CPlayerPed* ped = m_ped;
    if ((ped->m_nPedFlags & 0x100) != 0) {
        CVehicle* veh = ped->m_pVehicle;
        if (veh) {
            unsigned int* sp = (unsigned int*)(&veh->m_vecMoveSpeed.x);
            *param_2 = sp[0];
            unsigned int y = sp[1];
            unsigned int z = sp[2];
            param_2[1] = y;
            param_2[2] = z;
            return;
        }
    }
    unsigned int* sp = (unsigned int*)(&ped->m_vecMoveSpeed.x);
    *param_2 = sp[0];
    unsigned int y = sp[1];
    unsigned int z = sp[2];
    param_2[1] = y;
    param_2[2] = z;
}

// The original is `CVector GetPos()` (by-value return, Android Core/player.cpp): the result buffer does not
// alias the position. The header and the callers in other units still use the out-pointer spelling
// (same ABI), so `__restrict` stands in for the by-value return here.
// 0x560c80
CVector* CPlayerInfo::GetPos(CVector* __restrict out) {
    if ((m_ped->m_nPedFlags & 0x100) && m_ped->m_pVehicle) {
        *out = *PosOf_560a(m_ped->m_pVehicle);
        return out;
    }
    *out = *PosOf_560a(m_ped);
    return out;
}

// 0x561250
char CPlayerInfo::IsWasted() { return m_nPlayerState == 1; }

// 0x561260
char CPlayerInfo::IsBusted() { return m_nPlayerState == 2; }

extern char gNumMenusInUse;                                 // 0xc3647b
extern char gCutsceneRunning;                                 // 0xbd6f3d
extern unsigned char gClockHours;                     // 0xbfd4c7 (the clock hour, judging by the once-per-change counter)
char g_c017fc; // 0xc017fc
unsigned char g_c017fd; // 0xc017fd
extern CText gText;                                   // 0x949960
float Func_56f540(unsigned short a0);                // 0x56f540
void DecrementStat(unsigned short stat, float v);                // 0x570810
// once per hour change while the player walks free: a counter (+0x144); past 48 it burns fat (stat 0x15)
// or muscle (0x17), else health (ped +0x540), with a one-time "NOTEAT" message
// 0x561310
void CPlayerInfo::WorkOutEnergyFromHunger() {
    if (gCheatActive[68])
        return;
    static unsigned char lastHour = gClockHours; // 0xc017fe
    field_146 = 0;
    if (CPad::GetPad(0)->DisablePlayerControls || gNumMenusInUse || gCamera.m_WideScreenOn || gCutsceneRunning || (CGameLogic::IsCoopGameGoingOn() & 0xff) || m_pRemoteVehicle)
        return;
    CPed* ped = (CPed*)m_ped;
    if (!ped || ped->m_attachedTo)
        return;
    if (gClockHours != lastHour) {
        short n = m_nNumHoursDidntEat;
        if (n == 0)
            g_c017fd = 0;
        m_nNumHoursDidntEat = n + 1;
    }
    if (m_nNumHoursDidntEat > 0x30) {
        if (gClockHours == lastHour)
            return;
        ped->Say(0x151, 0, 1.0f, 0, 0, 0);
        CPad::GetPad(0)->StartShake(400, 0x6e, 0);
        if (!g_c017fc) {
            field_146 = 1;
            SetHelpMessage(gText.Get("NOTEAT"), 1, 0, 1);
            g_c017fc = 1;
        } else {
            field_146 = 1;
            bool burnt = false;
            if (Func_56f540(0x15) > 0.0f) {
                DecrementStat(0x15, 25.0f);
                DisplayStatUpdate(0, 0x15, 25.0f);
                burnt = true;
                if (!g_c017fd)
                    g_c017fd = (unsigned char)(m_nNumHoursDidntEat + 0x18);
            }
            if (Func_56f540(0x17) > 0.0f && (m_nNumHoursDidntEat > g_c017fd || !g_c017fd)) {
                DecrementStat(0x17, 25.0f);
                DisplayStatUpdate(0, 0x17, 25.0f);
            } else if (!burnt)
                m_ped->m_fHealth = (float)(m_ped->m_fHealth - 2.0);
        }
    } else
        g_c017fc = 0;
    if (gClockHours != lastHour)
        lastHour = gClockHours;
}

// 0x561580
void CPlayerInfo::Func_561580(CEntity* v) {}

extern CFireMgr gFireManager;                              // 0xbff250
void Func_57fea0();                                        // 0x57fea0
void StopPadsShaking();                                        // 0x552b40
void Func_57fb50(bool on);                                 // 0x57fb50
void Func_57fba0(float x, float y, float z, float radius); // 0x57fba0
void Func_7697b0(float x, float y, float z, float r);      // 0x7697b0
void RemoveAllProjectiles();                                        // 0x76cc60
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
    CPlayerPed* ped = m_ped;
    CPad* pad = ped->GetPad();
    CWanted* p1 = m_PlayerData.m_pWanted;
    if (on) {
        p1->m_Flags |= 4;
        Func_57fea0();
        pad->DisablePlayerControls |= 0x20;
        StopPadsShaking();
        ((CPed*)m_ped)->m_physicalFlags |= 0x400000;
        ((CPed*)m_ped)->m_physicalFlags |= 0x40000;
        ((CPed*)m_ped)->m_physicalFlags |= 0x80000;
        ((CPed*)m_ped)->m_physicalFlags |= 0x800000;
        ((CPed*)m_ped)->m_physicalFlags |= 0x100000;
        ((CPed*)m_ped)->m_physicalFlags |= 0x200000;
        ((CPed*)m_ped)->m_playerData->m_nPlayerFlags &= ~0x10u;
        m_ped->ClearAdrenaline();
        if (m_PlayerData.m_fTimeCanRun < 0.0f)
            m_PlayerData.m_fTimeCanRun = 0.0f;
        ((CPed*)m_ped)->m_intelligence->ClearTasks(1, 0);
        CVector* v = PlayerPos_561((CPed*)m_ped);
        gFireManager.ExtinguishPoint(v->x, v->y, v->z, radius);
        v = PlayerPos_561((CPed*)m_ped);
        Func_7697b0(v->x, v->y, v->z, 4000.0f);
        RemoveAllProjectiles();
        Func_57fb50(0);
        v = PlayerPos_561((CPed*)m_ped);
        Func_57fba0(v->x, v->y, v->z, radius);
        Func_45f6b0();
        m_ped->ClearWeaponTarget();
        return;
    }
    p1->m_Flags &= ~4;
    pad->DisablePlayerControls &= 0xffdf;
    ((CPed*)m_ped)->m_physicalFlags &= ~0x400000u;
    ((CPed*)m_ped)->m_physicalFlags &= ~0x40000u;
    ((CPed*)m_ped)->m_physicalFlags &= ~0x80000u;
    ((CPed*)m_ped)->m_physicalFlags &= ~0x800000u;
    ((CPed*)m_ped)->m_physicalFlags &= ~0x100000u;
    ((CPed*)m_ped)->m_physicalFlags &= ~0x200000u;
    ((CPed*)m_ped)->m_playerData->m_nPlayerFlags |= 0x10;
    Func_57fb50(1);
    Func_45f6c0();
}

extern float gTimeStep;                  // 0xc0fd50
extern char gInvertControls;                    // 0xc007a2
extern float gAspectRatio;                   // 0xccef30
// a crosshair moved by the pad; on fire, a camera weapon (type 0x1f, 5000 shots) fires from the
// camera through it (the ped's +0x470 bit 25 is cleared meanwhile)
unsigned GetTimeElapsedInMilliseconds();               // 0x41cbe0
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
    if (!(CGameLogic::IsCoopGameGoingOn() & 0xff)) {
        if ((char)a) {
            CPlayerPed* p = m_ped;
            CVehicle* v;
            if (p && (p->m_nPedFlags & 0x100) && (v = p->m_pVehicle) != 0 && (v->m_nVehicleSubType == 4 || v->m_nVehicleSubType == 3)) {
                unsigned dt = GetTimeElapsedInMilliseconds();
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
        SetModelIsDeletable(0x173);
        m_bParachuteReferenced = 0;
        m_nRequireParachuteTimer = 0;
    }
}

// with the +0x18c field set and 0x95e5ac == 1: weapon 0x2e (1 round) for the ped, also stored at ped +0x70c
// 0x5619e0
void CPlayerInfo::GivePlayerParachute() {
    if ((unsigned)m_nRequireParachuteTimer > 0 && gStreamingInfo[371].loadState == 1) {
        CPed* ped = (CPed*)m_ped;
        ped->GiveWeapon(0x2e, 1, 1);
        ((CPed*)m_ped)->m_nSavedWeapon = 0x2e;
    }
}

// 0x562070
void CPlayerData::Func_562070() {
    CPlayerPedData* d = (CPlayerPedData*)this; // sic: CPlayerData is the same class as CPlayerPedData (PlayerPedData.h)
    d->m_pArrestingCop = 0;
    d->m_vecFightMovementX = 0.0f;
    d->m_vecFightMovementY = 0.0f;
    d->m_fMoveBlendRatio = 0.0f;
    d->m_nStandStillTimer = 0;
    d->m_fAttackButtonCounter = 0.0f;
    d->m_nChosenWeapon = 0;
    d->m_nCarDangerCounter = 0;
    d->m_fFPSMoveHeading = 0.0f;
    d->m_pDangerCar = 0;
    d->m_fLookPitch = 0.0f;
    d->m_nHitAnimDelayTimer = 0;
    d->m_fSkateBoardSpeed = 0.0f;
    d->m_nAdrenalineEndTime = 0;
    d->m_fGunSpinSpeed = 0.0f;
    d->m_nDrunkenness = 0;
    d->m_nFadeDrunkenness = 0;
    d->m_nDrugLevel = 0;
    d->m_nScriptLimitToGangSize = 0x63;
    d->m_fGunSpinAngle = 0.0f;
    d->m_nLastTimeFiring = 0;
    CVector zero = CVector(0.0f, 0.0f, 0.0f);
    *(CVector*)d->m_vecTargetBoneOffset = zero;
    d->m_nTargetBone = 0;
    d->m_nBusFaresCollected = 0;
    d->m_bPlayerSprintDisabled = 0;
    d->m_bDontAllowWeaponChange = 0;
    d->m_bForceInteriorLighting = 0;
    d->m_nPadDownPressedInMilliseconds = 0;
    d->m_nPadUpPressedInMilliseconds = 0;
    d->m_nPlayerFlags = d->m_nPlayerFlags & 0xfffff7b0 | 0x1010;
    d->m_nWetness = 0;
    d->m_bPlayersGangActive = 1;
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
    m_ped = 0;
    m_pRemoteVehicle = 0;
    if (pSpecCar) {
        pSpecCar->m_physicalFlags &= 0xfbffffff;
        pSpecCar = 0;
    }
    m_fRoadDensityAroundPlayer = 1.0f;
    m_nDisplayMoney = 0;
    m_nMoney = 0;
    m_nCarDensityForCurrentZone = 0;
    m_nPlayerState = m_bAfterRemoteVehicleExplosion = m_bCreateRemoteVehicleExplosion = m_bFadeAfterRemoteVehicleExplosion = 0; // the asm clears these four byte fields with one dword store
    bTaxiTimerScore = m_enterExitLatch = 0;
    TaxiTimer = 0;
    fCarTwoWheelDist = 0;
    fBikeRearWheelDist = 0;
    m_nVehicleTimeCounter = gTimeMs;
    fBikeFrontWheelDist = 0;
    m_nCollectablesPickedUp = 0;
    m_fBestCarTwoWheelsDistM = 0;
    m_nTotalNumCollectables = 3;
    m_fBestBikeWheelieDistM = 0;
    m_nLastTimeEnergyLost = 0;
    m_fBestBikeStoppieDistM = 0;
    m_nLastTimeArmourLost = 0;
    LastTimeBigGunFired = 0;
    TimesStuckInARow = 0;
    TimesUpsideDownInARow = 0;
    nCarTwoWheelCounter = 0;
    m_nCarLess3WheelCounter = 0;
    nBikeRearWheelCounter = 0;
    nBikeFrontWheelCounter = 0;
    nTempBufferCounter = 0;
    m_nBestCarTwoWheelsTimeMs = 0;
    m_nBestBikeWheelieTimeMs = 0;
    m_nBestBikeStoppieTimeMs = 0;
    m_bDoesNotGetTired = m_bFastReload = 0;
    m_bFireProof = 0;
    *(int*)&m_nMaxHealth = 0x6464; // sic: one dword store over m_nMaxHealth, m_nMaxArmour, m_bGetOutOfJailFree, m_bFreeHealthCare (four byte stores compile to four)
    m_bCanDoDriveBy = 1;
    TimeOfLastCarExplosionCaused = 0;
    ExplosionMultiplier = 0;
    m_nHavocCaused = 0;
    gPlayerInfos[gPlayerIndex].m_nNumHoursDidntEat = 0;
    m_fCurrentChaseValue = 0;
    m_nLastBustMessageNumber = 1;
    m_nBustedAudioStatus = 0;
    m_crosshair.on = 0;
    m_nRequireParachuteTimer = 0;
    if (m_bParachuteReferenced) {
        CGameLogic::IsCoopGameGoingOn();
        if (m_bParachuteReferenced) {
            SetModelIsDeletable(0x173);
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
// the vehicles of one sector list the ped could enter: upright (or bikes), at the ped's height
// (planes 0x241 by their door, boats from above or the ped's +0x584 one), with a reachable door
// within 10 m; each one is scored by 0x5607a0. x0..y1 are unused.
// 0x5622f0
void CPlayerInfo::Func_5622f0(CPtrNode** list, CPed* ped, float x0, float y0, float x1, float y1,
                                  float* bestScore, CVehicle** best) {
    for (CPtrNode* n = *list; n;) {
        CVehicle* v = (CVehicle*)n->item;
        CEntity* veh = (CEntity*)v;
        n = n->next;
        if (v->m_ScanCode == gScanCode || !(v->m_flags & 1) || (v->m_typeStatus & 7) != 2)
            continue;
        unsigned char status = v->m_typeStatus >> 3;
        v->m_ScanCode = gScanCode;
        if (status == 5 || status == 6)
            continue;
        if (!veh->m_matrix) {
            veh->AllocateMatrix();
            veh->m_placement.UpdateMatrix((CMatrix*)veh->m_matrix);
        }
        if (!(0.3f < veh->m_matrix->at.z) && ((v->m_typeStatus & 7) != 2 || v->m_nVehicleType != 9))
            continue;
        CVector centre;
        veh->GetBoundCentre(&centre); // sic: overwritten by the position
        centre = *PLACEABLE_POS(veh);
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
        if (v->m_modelIndex == 0x241) {
            door = 0;
            if (Func_678d90(ped, (CVehicle*)veh, &doorPos, &door)) {
                dz = fabsf(ped->GetPosition()->z - doorPos.z); // sic: replaces the height difference below
                if (dz < 1.0f)
                    goto reachable;
            }
        }
        dz = fabsf(dz);
        if (!(dz < 2.0f)) {
            int type = v->m_nVehicleType;
            if (type != 5)
                continue;
            double cz = centre.z;
            if (!(ped->GetPosition()->z > cz && ped->GetPosition()->z - 4.0 < cz)) {
                if (type != 5 || ped->m_pContactEntity != v)
                    continue;
            }
        }
    reachable:
        if (!(v->m_vehicleLowerFlagBytes[2] & 0x20))
            continue;
        door = 0;
        CVector doorPos2;
        if (!Func_678d90(ped, (CVehicle*)veh, &doorPos2, &door))
            continue;
        CVector* vp = PLACEABLE_POS(veh);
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
        this->EvaluateCarPosition((CVehicle*)veh, ped, dist, bestScore, best);
    }
}

void RwTextureDestroy(void* t);               // 0x828060
struct RwTexture* GetPlayerSkinTexture(const char* name); // 0x73e970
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

// player data: creates the wanted object (0x29c, police scanner audio entity at +0x21c) and the
// clothes description (0x78) if missing, then resets both. Behavioural (no EH frame).
char g_9400d8 = 1; // 0x9400d8
char g_9400d9 = 1; // 0x9400d9
CVector gLastPos_c0188c; // 0xc0188c
void IncrementStat(unsigned short stat, float v); // 0x572cd0
bool Func_469de0();                                    // 0x469de0
unsigned char Func_760870();                           // 0x760870
bool Func_760880();                                    // 0x760880
CVector* FindPlayerCoors(CVector* out, int player); // 0x560ce0
void Func_572f40(unsigned short stat, float value);    // 0x572f40
CVehicle* Func_560e30(int player);                         // 0x560e30
void UpdateDrivingStat_562(CVehicle* vehicle);         // 0x5737b0
void UpdateFlyingStat_562(CVehicle* vehicle);          // 0x573960
void UpdateBikeStat_562(CVehicle* vehicle);            // 0x573b00
bool Func_41cb00(int model);                           // 0x41cb00 (always false)
extern char g_9e2366_562; // 0x9e2366
static inline CTaskManager* TaskMgr_562(CPed* ped) { return &ped->m_intelligence->m_TaskMgr; }
static inline CPedIntelligence* Intel_562(CPed* ped) { return ped->m_intelligence; }
// Per-frame player update.
void Func_56bb20(RwMatrix* m, int flags); // 0x56bb20
void StreamingDisableTimer();             // 0x57a8b0
void StreamingEnableTimer();              // 0x57a920
void LoadAllRequestedModels(bool onlyPriority); // 0x40fc00

// name: Android CPlayerInfo::Process(int)
// 0x5626e0
void CPlayerInfo::Process(int player) {
    if (gReplayMode == 1)
        return;
    CPad* pad = CPad::GetPad(player);
    CPed* ped = (CPed*)m_ped;
    CVehicle* veh;
    if (bTaxiTimerScore && (ped->m_nPedFlags & 0x100) && (veh = ped->m_pVehicle, veh->m_modelIndex == 0x1a4 || veh->m_modelIndex == 0x1b6) && veh->m_driver == ped && veh->m_nNumPassengers > 0) {
        unsigned dt = gTimeMs - TaxiTimer;
        if (dt >= 1000) {
            m_nMoney += dt / 1000;
            TaxiTimer = dt / 1000 * 1000 + TaxiTimer;
        }
    } else
        TaxiTimer = gTimeMs;

    ped = (CPed*)m_ped;
    veh = (ped->m_nPedFlags & 0x100) ? ped->m_pVehicle : 0;
    if (veh && veh->m_nVehicleType == 0) {
        if (((CAutomobile*)veh)->m_nNumContactWheels < 3)
            m_nCarLess3WheelCounter += GetTimeElapsedInMilliseconds();
        else
            m_nCarLess3WheelCounter = 0;
        float* wheels = ((CAutomobile*)veh)->m_fWheelsSuspensionCompressionPrev;
        bool firstPairRaised = wheels[0] == 1.0f && wheels[1] == 1.0f;
        bool secondPairRaised = wheels[2] == 1.0f && wheels[3] == 1.0f;
        bool onePairRaised = firstPairRaised || secondPairRaised;
        bool balancing = veh->m_collisionImpulse == 0.0f &&
                         ((secondPairRaised && wheels[0] < 1.0f && wheels[1] < 1.0f) ||
                          (firstPairRaised && wheels[2] < 1.0f && wheels[3] < 1.0f));
        if (balancing) {
            nCarTwoWheelCounter += GetTimeElapsedInMilliseconds();
            fCarTwoWheelDist += veh->m_movedDistance;
            float grace = (float)nTempBufferCounter - GetTimeElapsedInMilliseconds() * 0.5f;
            nTempBufferCounter = grace < 0.0f ? 0 : (unsigned)grace;
        } else if (onePairRaised && nCarTwoWheelCounter && nTempBufferCounter < 500) {
            nTempBufferCounter += GetTimeElapsedInMilliseconds();
        } else if (onePairRaised || nCarTwoWheelCounter) {
            unsigned duration = nCarTwoWheelCounter;
            if (duration >= 2000) {
                m_nBestCarTwoWheelsTimeMs = duration;
                m_fBestCarTwoWheelsDistM = fCarTwoWheelDist;
                Func_572f40(0x13, (float)(duration / 1000));
                Func_572f40(0xc, fCarTwoWheelDist);
            }
            nCarTwoWheelCounter = fCarTwoWheelDist = nTempBufferCounter = 0;
        }
        nBikeRearWheelCounter = nBikeFrontWheelCounter = 0;
    } else {
        if (veh && veh->m_nVehicleType == 9) {
            // a bike: wheels 0/1 (+0x720) both up = wheelie (+0x104 ms, +0x108 distance), wheels 2/3
            // (+0x728) both up = stoppie (+0x10c, +0x110); 500 ms grace (+0x114) before a stunt ends;
            // a wheelie of 5 s+ records stats 0x11/0xa (+0x120/+0x124), a stoppie of 2 s+ 0x12/0xb
            float* w = ((CBike*)veh)->m_previousCompression;
            float zero = veh->m_collisionImpulse;
            bool ended = false; // the shared tail at 0x562fd2
            if (w[0] == 1.0f && w[1] == 1.0f && nBikeFrontWheelCounter == 0) {
                if (w[2] < 1.0f || (w[3] < 1.0f && zero == 0.0f)) {
                    nBikeRearWheelCounter += GetTimeElapsedInMilliseconds();
                    fBikeRearWheelDist += veh->m_movedDistance;
                    float grace = (float)nTempBufferCounter - (float)GetTimeElapsedInMilliseconds() * 0.2000000029802322f;
                    nCarTwoWheelCounter = 0;
                    m_nCarLess3WheelCounter = 0;
                    nTempBufferCounter = grace < 0.0f ? 0 : (unsigned)(__int64)grace;
                } else if (nBikeRearWheelCounter && nTempBufferCounter < 500) {
                    nTempBufferCounter += GetTimeElapsedInMilliseconds();
                    nCarTwoWheelCounter = 0;
                    m_nCarLess3WheelCounter = 0;
                } else
                    ended = true;
            } else if (nBikeRearWheelCounter)
                ended = true;
            else if (w[2] == 1.0f && w[3] == 1.0f) {
                if (w[0] < 1.0f || (w[1] < 1.0f && zero == 0.0f)) {
                    nBikeFrontWheelCounter += GetTimeElapsedInMilliseconds();
                    fBikeFrontWheelDist += veh->m_movedDistance;
                    float grace = (float)nTempBufferCounter - (float)GetTimeElapsedInMilliseconds() * 0.2000000029802322f;
                    nCarTwoWheelCounter = 0;
                    m_nCarLess3WheelCounter = 0;
                    nTempBufferCounter = grace < 0.0f ? 0 : (unsigned)(__int64)grace;
                } else if (nBikeFrontWheelCounter && nTempBufferCounter < 500) {
                    nTempBufferCounter += GetTimeElapsedInMilliseconds();
                    nCarTwoWheelCounter = 0;
                    m_nCarLess3WheelCounter = 0;
                } else
                    goto stoppieEnd;
            } else {
            stoppieEnd:
                unsigned t = nBikeFrontWheelCounter;
                if (t >= 2000) {
                    m_fBestBikeStoppieDistM = fBikeFrontWheelDist;
                    m_nBestBikeStoppieTimeMs = t;
                    Func_572f40(0x12, (float)(t / 1000));
                    Func_572f40(0xb, fBikeFrontWheelDist);
                }
                fBikeFrontWheelDist = 0.0f;
                nBikeFrontWheelCounter = 0;
                nTempBufferCounter = nCarTwoWheelCounter = m_nCarLess3WheelCounter = 0;
            }
            if (ended) {
                unsigned t = nBikeRearWheelCounter;
                if (t >= 5000) {
                    m_fBestBikeWheelieDistM = fBikeRearWheelDist;
                    m_nBestBikeWheelieTimeMs = t;
                    Func_572f40(0x11, (float)(t / 1000));
                    Func_572f40(0xa, fBikeRearWheelDist);
                }
                fBikeRearWheelDist = 0.0f;
                nBikeRearWheelCounter = 0;
                nTempBufferCounter = nCarTwoWheelCounter = m_nCarLess3WheelCounter = 0;
            }
        } else
            nCarTwoWheelCounter = m_nCarLess3WheelCounter = nBikeRearWheelCounter = nBikeFrontWheelCounter = nTempBufferCounter = 0;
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
        CGameLogic::IsCoopGameGoingOn();
        if (m_bParachuteReferenced) {
            SetModelIsDeletable(0x173);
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

    CPad* padB = pad;
    ped = (CPed*)m_ped;
    // The enter/exit block belongs here; its early exits rejoin at 0x563a17.
    if (!padB->GetTarget() && (ped->m_nThirdPedFlags & 0x4000000) && !(ped->m_nFourthPedFlags & 2) && (padB->ExitVehicleJustDown() || (m_enterExitLatch && padB->GetExitVehicle() && (((CPed*)m_ped)->m_nPedFlags & 0x100))))
    {
        CPed* ped = (CPed*)m_ped;

        m_enterExitLatch = 0;
        if (ped->m_nPedFlags & 0x100) {
            // 0x56325e: get out
            if (m_pRemoteVehicle)
                goto enterExitDone;
            CVehicle* veh = ped->m_pVehicle;
            CEntity* other = veh->m_pEntityWeAreOn;
            if (other && Func_41cb00(other->m_modelIndex))
                goto enterExitDone;
            veh = ((CPed*)m_ped)->m_pVehicle;
            unsigned char status = (unsigned char)(char)veh->m_typeStatus >> 3;
            if (status == 5 || status == 6 || veh->m_nDoorLock == 4)
                goto enterExitDone;
            CTask* active = TaskMgr_562((CPed*)m_ped)->GetActiveTask();
            if (active && !active->MakeAbortable((CPed*)m_ped, 1, 0)) {
                m_enterExitLatch = 1;
                goto enterExitDone;
            }
            CVehicle* car = ((CPed*)m_ped)->m_pVehicle;
            if (car->m_nVehicleType == 5) {
                CTask* t = new CTaskComplexLeaveCar(((CPed*)m_ped)->m_pVehicle, 0, 0, 1, 0);
                TaskMgr_562((CPed*)m_ped)->SetTask(t, 3, 0);
                ((CPed*)m_ped)->m_nSecondPedFlags |= 0x80;
                goto enterExitDone;
            }
            if (!car->CanPedStepOutCar(0)) {
                car = ((CPed*)m_ped)->m_pVehicle;
                if (!car->CanPedJumpOutCar((CPed*)m_ped)) {
                    if (!(((CPed*)m_ped)->m_pVehicle->m_typeStatus & 0xf8))
                        m_enterExitLatch = 1;
                    goto enterExitDone;
                }
            }
            CTask* t = new CTaskComplexLeaveCar(((CPed*)m_ped)->m_pVehicle, 0, 0, 1, 0);
            TaskMgr_562((CPed*)m_ped)->SetTask(t, 3, 0);
            m_enterExitLatch = 1;
            GivePlayerParachute();
            goto enterExitDone;
        }

        // 0x563409: on foot
        if (ped->m_attachedTo)
            goto enterExitDone;
        CEntity* pickUp = this->Func_5608f0(ped);
        CTask* simplest = TaskMgr_562((CPed*)m_ped)->GetSimplestActiveTask();
        CTask* t390 = Intel_562((CPed*)m_ped)->GetTaskHold(0);
        if (simplest->GetTaskType() == 0xfe || Intel_562((CPed*)m_ped)->GetTaskFighting())
            goto enterExitDone;
        if (t390 && ((CTaskComplex*)t390)->m_pSubTask)
            goto enterExitDone;
        if (pickUp) {
            CTask* active = TaskMgr_562((CPed*)m_ped)->GetActiveTask();
            if (active && !active->MakeAbortable((CPed*)m_ped, 1, 0))
                goto enterExitDone;
            CTask* t = new CTaskComplexGoPickUpEntity(pickUp, 0x51);
            CEventScriptCommand ev(3, t, false);
            CPed* cur = (CPed*)gPlayerInfos[gPlayerIndex].m_ped;
            cur->m_intelligence->GetEventGroup()->Add(&ev, 0);
            goto enterExitDone;
        }

        // 0x563528: the best vehicle within 10 m
        float bestScore = 0.0f;
        CVehicle* veh = 0;
        CVector* p = PLACEABLE_POS((CPed*)m_ped); // getter inlined in the original
        float x0 = (float)(p->x - 10.0);
        float x1 = (float)(p->x + 10.0);
        float y0 = (float)(p->y - 10.0);
        float y1 = (float)(p->y + 10.0);
        int sx0 = (int)floor((float)(x0 / 50.0 + 60.0));
        int sy0 = (int)floor((float)(y0 / 50.0 + 60.0));
        int sx1 = (int)floor((float)(x1 / 50.0 + 60.0));
        int sy1 = (int)floor((float)(y1 / 50.0 + 60.0));
        IncrementScanCode();
        if (sy0 > sy1)
            goto enterExitDone;
        for (int y = sy0; y <= sy1; y++)
            for (int x = sx0; x <= sx1; x++)
                Func_5622f0(&gRepeatSectors[(y & 0xf) * 16 + (x & 0xf)].lists[0].AsPtrList()->head, (CPed*)m_ped, x0, y0, x1, y1,
                            &bestScore, &veh);
        if (!veh)
            goto enterExitDone;
        if (veh->m_nVehicleSubType == 0xb && veh->m_pTowingVehicle)
            veh = veh->m_pTowingVehicle;
        if (!veh || !veh->Func_70f710())
            goto enterExitDone;
        if (Intel_562((CPed*)m_ped)->GetTaskJetPack())
            ((CTaskSimpleJetPack*)Intel_562((CPed*)m_ped)->GetTaskJetPack())->DropJetPack((CPed*)m_ped);

        CTask* t;
        if (veh->m_nVehicleType == 5) {
            // 0x56399d: boats, only without a driver
            if (veh->m_driver)
                goto enterExitDone;
            CTask* active = TaskMgr_562((CPed*)m_ped)->GetActiveTask();
            if (active && !active->MakeAbortable((CPed*)m_ped, 1, 0))
                goto enterExitDone;
            t = new CTaskComplexEnterCarAsDriver(veh);
        } else {
            CTask* active = TaskMgr_562((CPed*)m_ped)->GetActiveTask();
            if (active) {
                bool redirected = false;
                if (active->GetTaskType() == 0x10c && Intel_562((CPed*)m_ped)->GetTaskSwim()) {
                    short model = veh->m_modelIndex;
                    if (model == 0x1cc || model == 0x21b || model == 0x1bf || model == 0x1a1) {
                        int door = 0;
                        CVector doorPos;
                        if (Func_678d90((CPed*)m_ped, veh, &doorPos, &door)) {
                            CTaskSimpleSwim* jt = (CTaskSimpleSwim*)Intel_562((CPed*)m_ped)->GetTaskSwim();
                            jt->field_14 = doorPos.x;
                            jt->field_18 = doorPos.y;
                            jt->field_1c = doorPos.z;
                            jt->m_nTimeStep = 5000;
                            redirected = true;
                        }
                    }
                }
                if (!redirected && !active->MakeAbortable((CPed*)m_ped, 1, 0))
                    goto enterExitDone;
            }
            // Internal block at 0x5637ff.
            if (!gPlayerInfos[1].m_ped || g_9e2366_562) {
                t = new CTaskComplexEnterCarAsDriver(veh);
            } else {
                // two players: drive what the other one is entering / driving as passenger, and the reverse
                CPlayerInfo* otherPed = gPlayerInfos + (player + 1) % 2;
                CPedIntelligence* otherIntel = otherPed->m_ped->m_intelligence;
                CTask* t14 = otherIntel->m_TaskMgr.primary[4];
                CTask* t10 = otherIntel->m_TaskMgr.primary[3];
                CVehicle* driving = 0;
                CVehicle* passenger = 0;
                int type14 = 0, type10 = 0;
                if (t14)
                    type14 = t14->GetTaskType();
                if (t10) {
                    type10 = t10->GetTaskType();
                    // the vehicle at +0xc of each of these tasks (the enter-as-driver, steal, drag-out and boat tasks)
                    if (type10 == 0x2bd)
                        driving = ((CTaskComplexEnterCarAsDriver*)t10)->m_Car;
                    else if (type10 == 0x2be)
                        driving = ((CTaskComplexStealCar*)t10)->field_c;
                    else if (type10 == 0x2bf)
                        driving = ((CTaskComplexDragPedFromCar*)t10)->m_Car;
                    else if (type10 == 0x2cb)
                        driving = ((CTaskComplexEnterBoatAsDriver*)t10)->m_EnterInto;
                }
                if (type14 == 1 || type10 == 1 || type14 == 0x2c5 || type10 == 0x2c5) {
                    CPed* op = otherPed->m_ped;
                    CVehicle* ov = op->m_pVehicle;
                    if (ov->m_driver == op)
                        driving = ov;
                    else
                        passenger = ov;
                }
                if (type10 == 0x2bc)
                    passenger = ((CTaskComplexEnterCarAsPassenger*)t10)->m_Car; // task type 700
                if (driving == veh) {
                    t = new CTaskComplexEnterCarAsPassenger(veh, 0, 0);
                } else {
                    if (passenger != veh && (driving || passenger))
                        goto enterExitDone;
                    t = new CTaskComplexEnterCarAsDriver(veh);
                }
            }
        }
        TaskMgr_562((CPed*)m_ped)->SetTask(t, 3, 0);
    }
    else
        m_enterExitLatch = 0;
enterExitDone:

    if (m_bAfterRemoteVehicleExplosion) {
        unsigned sinceBlast = gTimeMs - m_nTimeOfRemoteVehicleExplosion;
        if (gPrevTimeInMs - m_nTimeOfRemoteVehicleExplosion < 1000 && sinceBlast >= 1000 && !m_nPlayerState && m_bFadeAfterRemoteVehicleExplosion) {
            gCamera.SetFadeColour(0, 0, 0);
            gCamera.Fade(1.0f, 0);
        }
        if (sinceBlast > 2000) {
            if (!m_nPlayerState && m_bFadeAfterRemoteVehicleExplosion) {
                gCamera.RestoreWithJumpCut();
                gCamera.SetFadeColour(0, 0, 0);
                gCamera.Fade(1.0f, 1);
                gCamera.Process();
                StreamingDisableTimer();
                Func_56bb20(0, 0);
                LoadAllRequestedModels(0);
                StreamingEnableTimer();
            }
            m_bAfterRemoteVehicleExplosion = 0;
            if (gPlayerInfos[gPlayerIndex].m_pRemoteVehicle)
                gPlayerInfos[gPlayerIndex].m_pRemoteVehicle->m_flags |= 0x800;
            gPlayerInfos[gPlayerIndex].m_pRemoteVehicle = 0;
            CPlayerPed* rp = gPlayerInfos[gPlayerIndex].m_ped;
            if (rp && (rp->m_nPedFlags & 0x100) && rp->m_pVehicle) {
                rp = gPlayerInfos[gPlayerIndex].m_ped;
                // sic: the original dereferences a null vehicle when the ped is not in one
                (rp && (rp->m_nPedFlags & 0x100) ? rp->m_pVehicle : (CVehicle*)0)->m_typeStatus &= 7;
            }
        }
    }

    CPlayerPed* cur = gPlayerInfos[gPlayerIndex].m_ped;
    CVehicle* currentVehicle = cur && (cur->m_nPedFlags & 0x100)
                                   ? cur->m_pVehicle
                                   : 0;
    CVehicle* currentCarData = currentVehicle;
    if (!(gFrameCounter & 0x1f)) {
        if (currentVehicle && (((CPed*)m_ped)->m_nPedFlags & 0x100) &&
            currentVehicle->m_matrix->at.z < 0.0f &&
            ((CVector*)(&currentVehicle->m_vecMoveSpeed.x))->Magnitude() < (double)0.05f &&
            (currentVehicle->m_nVehicleType == 0 || currentVehicle->m_nVehicleType == 5) &&
            !(currentVehicle->m_physicalFlags & 0x100)) {
            TimesUpsideDownInARow += currentVehicle->m_matrix->at.z < -0.5f ? 2 : 1;
        } else
            TimesUpsideDownInARow = 0;
        if (TimesUpsideDownInARow > 6 && (currentVehicle->m_vehicleFlagBytes[2] & 0x20)) {
            CPlayerPed* vp = gPlayerInfos[gPlayerIndex].m_ped;
            CVehicle* v = vp && (vp->m_nPedFlags & 0x100) ? vp->m_pVehicle : 0;
            v->m_fHealth = v->m_fHealth > 249.0 ? 249.0f : v->m_fHealth; // cap at 249 (compiled as a select)
            vp = gPlayerInfos[gPlayerIndex].m_ped;
            v = vp && (vp->m_nPedFlags & 0x100) ? vp->m_pVehicle : 0;
            if (v->m_nVehicleType == 0) {
                ((CAutomobile*)v)->m_damageManager.SetEngineStatus(0xe1);
                ((CAutomobile*)v)->field_928 = 0;
            }
        }
    }
    if (currentVehicle) {
        float distance = currentVehicle->m_movedDistance;
        int subtype = currentVehicle->m_nVehicleSubType;
        int kind = 0;
        if (currentVehicle->m_modelIndex == 0x1c9)
            IncrementStat(7, distance);
        else if (subtype == 10)
            IncrementStat(0x1b, distance);
        else {
            kind = currentVehicle->GetVehicleAppearance();
            static const unsigned short stats[] = {0, 4, 5, 8, 6, 9};
            if (kind)
                IncrementStat(stats[kind], distance);
            if ((kind == 3 || kind == 5) &&
                ((CVector*)(&currentVehicle->m_vecMoveSpeed.x))->Magnitude() > (double)0.2f)
                IncrementStat(0xa9, (float)(gTimeStep * 16.0));
        }
        if (!Func_560e30(-1) &&
            ((CVector*)(&currentVehicle->m_vecMoveSpeed.x))->MagnitudeSqr() > 0.0f) {
            kind = currentVehicle->GetVehicleAppearance();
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
        CPedIntelligence* in = ((CPed*)m_ped)->m_intelligence;
        if (in->GetTaskSwim()) {
            if (CPad::GetPad(0)->GetPedWalkLeftRight() || CPad::GetPad(0)->GetAccelerate())
                IncrementStat(0x1a, gPlayerInfos[gPlayerIndex].m_ped->m_movedDistance);
        } else if (((CPed*)m_ped)->m_intelligence->GetTaskJetPack())
            IncrementStat(0xad, (float)(gTimeStep * 16.0));
        else
            IncrementStat(3, gPlayerInfos[gPlayerIndex].m_ped->m_movedDistance);
    }

    CWanted* pd = ((CPed*)m_ped)->m_playerData ? ((CPed*)m_ped)->m_playerData->m_pWanted : 0;
    if (!pd->m_WantedLevel || Func_469de0())
        m_fCurrentChaseValue = 0.0f;
    else {
        float target = 0.0f;
        if ((int)gTimeMs / 20000 != gPrevTimeInMs / 20000) {
            CVector p, q;
            FindPlayerCoors(&p, -1);
            CVector dv = CVector(gLastPos_c0188c.x - p.x, gLastPos_c0188c.y - p.y, gLastPos_c0188c.z - p.z);
            float dist = sqrtf(dv.x * dv.x + dv.y * dv.y + dv.z * dv.z);
            g_9400d9 = 0;
            if (!(dist < 10.0f))
                g_9400d9 = 1;
            gLastPos_c0188c = *FindPlayerCoors(&p, -1);
            CVector pos = *FindPlayerCoors(&q, -1);
            CNodeAddress n = gPaths.FindNodeClosestToCoors(pos, 0, 60.0f, 1, 0, 0, 0, 0);
            g_9400d8 = n.m_wAreaId != 0xffff;
        }
        pd = ((CPed*)m_ped)->m_playerData ? ((CPed*)m_ped)->m_playerData->m_pWanted : 0;
        switch (pd->m_WantedLevel) {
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


// Flag accessors of the pools whose element type is not identified (nothing calls them); one ObjectPool<T>
// instantiation per pool, T named after the pool's first accessor. Each group is IsFreeAt, SetFreeAt, SetIdAt.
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

// 0x5647a0
void CPlayerInfo::SetPlayerSkin(char* name) {
    strncpy(m_skinName, name, 0x20);
    if (m_pSkinTexture != 0) {
        RwTextureDestroy((int*)m_pSkinTexture);
        m_pSkinTexture = 0;
    }
    m_pSkinTexture = GetPlayerSkinTexture(m_skinName);
}

void EndGangWar(char);                           // 0x4493d0

// 0x5612d0
void CPlayerInfo::ArrestPlayer() {
    if (m_nPlayerState == 0) {
        m_nPlayerState = 2;
        m_nBustedAudioStatus = 0;
        CDarkel::ResetOnPlayerDeath();
        IncrementStat((unsigned short)0x85, (float)1.0);
        EndGangWar('\0');
    }
    return;
}


// the scalar deleting destructor of CWanted (flag bit 0: delete); the first step destroys its police
// scanner audio entity (+0x21c)
// 0x561280
void CPlayerInfo::KillPlayer() {
    if (m_nPlayerState)
        return;
    m_nPlayerState = 1;
    CDarkel::ResetOnPlayerDeath();
    char* text = gText.Get("DEAD");
    PrintBig(text, 4000, 2);
    IncrementStat(0x87, 1.0f);
    EndGangWar(0);
}

static inline CPlayerPed* FindPlayerPedInl_5617d0(int player) {
    if (player < 0) player = gPlayerIndex;
    return gPlayerInfos[player].m_ped;
}
// 0x5617d0
void CPlayerInfo::BlowUpRCBuggy(int a) {
    if (!m_pRemoteVehicle || (m_pRemoteVehicle->m_flags & 0x800))
        return;
    Func_45f3e0((unsigned char)a);
    if ((char)a)
        m_pRemoteVehicle->BlowUpCar(FindPlayerPedInl_5617d0(-1), false);
}

// Draft (behavioural-faithful) pool helpers, first pass. Ped pool: 0x7c4 per slot; vehicle pool: 0xa18 per slot.
class CVehicle;
