// Boundary: unproven: objmap low confidence; split by COnscreenTimer / COnscreenCounterEntry by address (0x450200-0x4507d0). gta-reversed addresses and names were not used as proof.
#include "HudMessages.h"
#include "Common.h"
#include "Maths.h"
#include "Pad.h"
#include "HandlingMgr.h"
#include "World.h"
#include "StaticObjects.h"
#include "DataGlobals.h"
#include "RdataConsts.h"
#include "StreamingInfo_407.h"
#include "PathNode.h"
#include "NodeAddress.h"
#include "PathIntersectionInfo.h"
#include "PhoneBooth.h"
#include "Garage.h"
#include "HandlingData.h"
#include "VehicleModelInfo.h"
#include "Weapon.h"
#include "AnimBlendAssoc.h"
#include "AnimManager.h"
#include "Vector2D.h"
#include "Pickup.h"
#include "Automobile.h"
#include "Bike.h"
#include "Bmx.h"
#include "Boat.h"
#include "Heli.h"
#include "Plane.h"
#include "MonsterTruck.h"
#include "QuadBike.h"
#include "Trailer.h"
#include "AudioEngine.h"
#include "Fx.h"
#include "FxManager.h"
#include "HudColours.h"
#include "TaskManager.h"
#include "Wanted.h"
#include "PathFind.h"
#include "PointRoute.h"
#include "AutoPilot.h"
#include "CarPathLink.h"
#include "StoredCar.h"
#include "PlayerInfo.h"
#include "Text.h"
#include "Camera.h"
#include "Ped.h"
#include "Vehicle.h"
#include "Object.h"
#include <stddef.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <stdio.h>
#include "HashSlotAccessors.h"
#include "RGBA.h"
#include "DamageMgr.h"
#include "Entity.h"
#include "BaseModelInfo.h"
#include "ColModel.h"
#include "ColData.h"
#include "PlayerPed.h"
#include "PedIntelligence.h"
#include "Timer.h"
#include "Sector.h"
#include "DataGlobalsC.h"
#include "AEAudioGameState.h"
#include "Pool.h"
#include "Building.h"
#include "Pools.h"
#include "OnscreenTimer.h"
#include "SearchGridCell.h"
#include "CIntList8.h"
#include "rw_api.h"
#include "CPathSearchLink.h"
#include "RunningScript.h"
#include "ScriptParam.h"
#include "Matrix.h"
#include "UpsideDownCarCheck.h"
#include "StuckCarCheck.h"
#include "PedGroupMembers.h"
#include "PedGroup.h"
#include "StreamedScripts.h"
#include "Physical.h"
#include "tasks/TaskSimpleClasses.h"
#include "Vector.h"
#include "TxdPool.h"
#include "MenuMgr.h"
#include "DecisionMakers.h"
#include "MissionCleanup.h"
#include "Rect.h"
#include "Sprite2d.h"
#include "TheScriptsData.h"
#include "GameLogic.h"

extern int gScreenW;                                                                    // 0xca3db0
extern int gScreenH;                                                                    // 0xca3db4
extern CNodeAddress gS_9ef5bc[8];                                                       // 0x9ef5bc (defined below); also read as dwords
extern int gCarsCollected;                                                                // 0x9e3a94
extern int gBankVansCollected;                                                                // 0x9e3a90
extern int gPoliceCarsCollected;                                                                // 0x9e3a8c
extern int gCarTypesCollected[4];                                                             // 0x9e3a7c
extern CStoredCar gStoredCars[20][4];                                                   // 0x9e2668 (defined below)
extern unsigned gGarageMsgStart;                                                        // 0x9e3ab0
extern unsigned gGarageMsgEnd;                                                          // 0x9e3aac
extern CText gText;                                                                     // 0x949960
void FontSetScale(float w, float h);                                                    // 0x736c00
void FontSetCentreSize(float a);                                                              // 0x736d80
void FontSetColor(CRGBA c);                                                             // 0x736ca0
void FontSetDropColor(CRGBA c);                                                              // 0x736db0
void InsertNumbers(const char* s, int a, int b, int c, int d, int e, int f, char* out); // 0x6cb9c0
void PrintString(float x, float y, const char* s);                                      // 0x738180

extern char gMsg[8];             // 0x9e3aa4 key
extern unsigned gGarageMsgStart; // 0x9e3ab0
extern unsigned gGarageMsgEnd;   // 0x9e3aac
extern int gMsgNum1;             // 0x9e3aa0
extern int gMsgNum2;             // 0x9e3a9c

void WorldAdd(class CEntity* e);               // 0x57c410
void RequestModel(int id, int flags);   // 0x408b00
void RequestVehicleUpgrade(int id, int flags); // 0x409010
bool HasVehicleUpgradeLoaded(int id);          // 0x407a30

extern char gNoResprays; // 0x9e3a75

extern float gTimeStep; // 0xc0fd50

extern unsigned char gPlayerIndex; // 0xc100bc

int FindGarageForObject_44d5a0(CEntity* obj); // 0x44d5a0 (alias against same-unit inlining)

// CGarage::Update (0x44dfa0) and what it uses. Garage fields by offset: door position +0x38, timer +0x3c,
// target vehicle +0x40, type +0x4c, state +0x4d, flags +0x4e
extern char gCamShouldBeOutside;                                                                  // 0x9e3a74
extern char gNoBombCharge;                                                             // 0x9e3a77 (bomb shops don't charge)
extern char gRespraysAreFree;                                                   // 0x9e3a76 (resprays don't charge)
extern char gNoResprays;                                                                  // 0x9e3a75
extern int gLastResprayGarage;                                                         // 0x9e3a6c
extern unsigned char gPlayerIndex;                                                     // 0xc100bc
extern unsigned gCarColours[128];                                                      // 0xbc5bc0 (RGBA)
CVector* FindPlayerCoors(CVector* out, int player);                             // 0x560ce0
void IncrementStat(unsigned short stat, float v);                               // 0x572cd0
float GetStatValue(unsigned short stat);                                                // 0x56f540
void SetStatValue(unsigned short stat, float v);                                       // 0x570900
void RequestModel(int id, int flags);                                           // 0x408b00
float RandomFloat(float lo, float hi);                                                 // 0x41cc40
void Func_57fcb0(float x0, float y0, float x1, float y1);                              // 0x57fcb0
void DestroyVehicleAndDriverAndPassengers(CVehicle* v);                                             // 0x70c3a0
bool CanBeResprayed_44a890(CVehicle* v);                                               // 0x44a890
void ShowGarageMessage(const char* key, short a, unsigned short time, short b); // 0x44aa80
void GiveDetonator_44b530();                                                           // 0x44b530
int StoredCarsIndex_44b9c0(int type);                                                  // 0x44b9c0
int Func_44d460(char type);                                                            // 0x44d460

void FindObjectsIntersectingCube(CVector* mn, CVector* mx, short* count, short max, CEntity** out, bool buildings, bool vehicles,
                                 bool peds, bool objects, bool dummies); // 0x582110 (World.cpp)

extern char gCamShouldBeOutside;               // 0x9e3a74

extern float gTimeStep; // 0xc0fd50

extern char gPathAreaRequested_9e6a28[8][8]; // 0x9e6a28
void RequestModel(int id, int flags); // 0x408b00
static int ClampPathCoordinate_4511(float coordinate);

void StreamingRemoveModel(int id);                                                // 0x408cd0
extern char g_9e6a6f;                                                           // 0x9e6a6f: extra position pending
extern unsigned gPrevTimeInMs;                                                  // 0xc0fd6c
extern unsigned gTimeMs;                                                        // 0xc0fd74
CVector* FindPlayerCoors(CVector* out, int player);                      // 0x560ce0
void RequestModel(int id, int flags);                                    // 0x408b00
void StreamingRemoveModel(int id);                                                // 0x408cd0
float DistSqPointSegment(const CVector& a, const CVector& b, const CVector& p); // 0x411230
float GroundZ(float x, float y, float z, bool* found, CEntity** hit);           // 0x582a50 (World.cpp)

extern CNodeAddress g_9ea710[5000];                                        // 0x9ea710 (defined below) nodes whose distance (+0xe) to reset to 0x7ffe
void PrintMessageNow(const char* text, int time, short style, char brief); // 0x6ccaa0

extern unsigned int gGarageMsgEnd;   // 0x9e3aac
extern unsigned int gGarageMsgStart; // 0x9e3ab0

extern ObjectPool<CBuilding>* gBuildingPool; // 0xc018b0 (0x38-byte slots; include/Pools.h declares it with the other pools)
extern unsigned int g_9e69e4;                // 0x9e69e4
extern char gStatNameBuf[356];               // 0xbfe9b0
extern unsigned int g_9ef5f4;                // 0x9ef5f4

extern unsigned int _ftol2_sse();                               // 0x853e30
extern float __CIatan2();                                       // 0x8547ea
void SuspendCounter();                                          // 0x57a7e0
void ResumeCounter();                                           // 0x57a810
CAnimBlendAssociation* GetAssociation(RwObject* clump, int id); // 0x4e07c0
void PhoneAnimFinishCB(CAnimBlendAssociation* param_1, void* data);   // 0x458260
void Func_458160(CAnimBlendAssociation* param_1, void* data);   // 0x458160
extern float GetATanOfXY(float a0, float a1);                   // 0x54cbd0
extern int gOnAMissionFlag;                                     // 0xabf01c
// units.txt row 0x468550-0x46ad39: trivial functions (generated by build/lowhang/).
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
CRunningScript* StartNewScript_469cb0(char* ip); // 0x469cb0
extern char gEntryExitsDisabled;                            // 0x9e2212

extern CSprite2d gScriptSprites[0x80]; // 0xb0c4c0

extern CRunningScript gScriptsArray[0x60]; // 0xb02da0: 0x60 running scripts of 0xe0

float FindGroundZFor2DCoord(float x, float y);                          // 0x5829f0
void ClearSpaceForMissionEntity(const CVector* pos, CEntity* e); // 0x48bfe0

extern char gFadeInAfterMission; // 0xabb8f7

// ---- decision makers singleton (0xc97e78, see 0x5dcab0)
extern unsigned char gDecisionMakerTypes[20];             // 0xc97e28
bool HasCollisionLoaded(float* pos, int area); // 0x41baa0 (Collision/ColStore.cpp)
bool HasIplLoaded(float* pos, int area);       // 0x4056f0 (IplStore.cpp)

extern float gTimeStep; // 0xc0fd50: frame time step (50 = 1 s)

extern CUpsideDownCarCheck gScrB; // 0xac029c

extern CStreamedScripts gStreamedScripts;           // 0xabf4d0
CTask* SetScriptedBrainTask(CPed* ped, void* task); // 0x657c60

int FindTxdSlot(const char* name); // 0x765ea0
void RemoveTxd(int slot);          // 0x7664d0

void Func_5825a0(CVector* mn, CVector* mx, short* count, short max, CEntity** out, bool vehicles, bool peds, bool objects); // 0x5825a0 (World.cpp)
void SetCarCoordinates(CVehicle* veh, float x, float y, float z, int a5, char a6);                                          // 0x4367a0
extern char gReplayMode;
char gScriptSpace[0x41ac8]; // 0xac12d0

// 0x450200
void COnscreenCounterEntry::ProcessForDisplayCounter(unsigned int param_2) {
    int val = *(int*)(gScriptSpace + m_nVarId);
    unsigned int uVar1 = (val < 0) ? 0u : (unsigned int)val;
    unsigned short hw = (unsigned short)param_2;
    unsigned int uVar2;
    if (hw == 2) {
        uVar2 = *(unsigned int*)(gScriptSpace + m_nMaxVarValue);
    } else {
        uVar2 = param_2;
    }
    int w = hw;
    if (w < 0) return;
    if (w > 1) {
        if (w == 2) sprintf(m_szDisplayedText, "%d / %d", uVar1, uVar2);
    } else {
        sprintf(m_szDisplayedText, "%d", uVar1);
    }
}

// 0x450270
void COnscreenCounterEntry::SetColourID(char a0) { m_nColourId = a0; }

// 0x450280
void COnscreenTimerEntry::Process() {
    int iVar1 = m_nVarId;
    if (iVar1 != 0) {
        int iVar2 = *(int*)(gScriptSpace + iVar1);
        int local_10 = (int)(long long)(gTimeStep / 50.0 * 1000.0);
        if (m_nTimerDirection == '\0') {
            *(int*)(gScriptSpace + iVar1) = iVar2 + local_10;
        } else {
            *(int*)(gScriptSpace + iVar1) = iVar2 - local_10;
            if (*(int*)(gScriptSpace + m_nVarId) < 0) {
                *(unsigned int*)(gScriptSpace + m_nVarId) = 0;
                m_nVarId = 0;
                this->m_szDescriptionTextKey[0] = 0;
                this->m_bEnabled = 0; // the original clears the enabled byte (+0x38), not the displayed text (0x450306)
                return;
            }
            if (((unsigned int)(iVar2 / 1000) < m_nClockBeepCountdownSecs) && (gCamera.m_WideScreenOn == '\0')) {
                AudioEngine.ReportFrontendAudioEvent(0x21, 0.0f, 1.0f);
                return;
            }
        }
    }
}

// 0x450350
void COnscreenTimer::Init() {
    m_bPaused = 0;
    for (unsigned short i = 0; i < 4; i++) {
        m_aCounters[i].m_nVarId = 0;
        m_aCounters[i].m_nMaxVarValue = 0;
        memset(m_aCounters[i].m_szDescriptionTextKey, 0, 10);
        m_aCounters[i].m_nType = 0;
        m_aCounters[i].m_bEnabled = 0;
        m_aCounters[i].m_bFlashWhenFirstDisplayed = 1;
    }
    m_Clock.m_nVarId = 0;
    memset(m_Clock.m_szDescriptionTextKey, 0, 10);
    m_Clock.m_bEnabled = 0;
    m_Clock.m_nTimerDirection = 1;
    m_Clock.m_nClockBeepCountdownSecs = 0xc;
}
// an on-screen script timer (+0 variable offset, +0x39 counts down, +0x3c beep below n seconds, +0x151
// paused): the variable moves by the frame time in ms; a countdown stops at 0 and beeps near its end
// the on-screen timer / counters: the timer's text ("mm:ss" of its script variable +0, text +0xe,
// shown +0x38) and 4 counters (0x44 each from +0x40: variable +0, second variable +4, type +0x12, text
// +0x14, shown +0x3e); +0x150 something is shown
// 0x4503a0
void COnscreenTimer::ProcessForDisplay() {
    int max;
    int n;
    if (!CHud::m_Wants_To_Draw_Hud)
        return;
    m_bDisplay = 0;
    m_Clock.m_bEnabled = 0;
    if (m_Clock.m_nVarId) {
        int ms = *(int*)(gScriptSpace + m_Clock.m_nVarId);
        int s = ms / 1000;
        sprintf(m_Clock.m_szDisplayedText, "%02d:%02d", s / 60 % 100, s % 60);
        m_Clock.m_bEnabled = 1;
        m_bDisplay = 1;
    }
    COnscreenCounterEntry* c = m_aCounters;
    for (n = 4; n; n--, c++) {
        c->m_bEnabled = 0;
        if (!c->m_nVarId)
            continue;
        int v = *(int*)(gScriptSpace + c->m_nVarId);
        v = v < 0 ? 0 : v;
        int type = c->m_nType;
        if (type == 2)
            max = *(int*)(gScriptSpace + c->m_nMaxVarValue);
        switch (type) {
            case 0:
            case 1:
                sprintf(c->m_szDisplayedText, "%d", v);
                break;
            case 2:
                sprintf(c->m_szDisplayedText, "%d / %d", v, max);
                break;
        }
        c->m_bEnabled = 1;
        m_bDisplay = 1;
    }
}

// 0x4504d0
void COnscreenTimer::Process() {
    if (gReplayMode == 1 || m_bPaused)
        return;
    int off = m_Clock.m_nVarId;
    if (!off)
        return;
    int old = *(int*)(gScriptSpace + off);
    int dt = (int)(unsigned)(gTimeStep / 50.0 * 1000.0);
    unsigned secs = old / 1000;
    if (!m_Clock.m_nTimerDirection) {
        *(int*)(gScriptSpace + off) = old + dt;
        return;
    }
    *(int*)(gScriptSpace + off) = old - dt;
    if (*(int*)(gScriptSpace + m_Clock.m_nVarId) < 0) {
        *(int*)(gScriptSpace + m_Clock.m_nVarId) = 0;
        m_Clock.m_nVarId = 0;
        m_Clock.m_szDescriptionTextKey[0] = 0;
        m_Clock.m_bEnabled = 0;
        return;
    }
    if (secs < this->m_Clock.m_nClockBeepCountdownSecs && !gCamera.m_WideScreenOn)
        AudioEngine.ReportFrontendAudioEvent(0x21, 0.0f, 1.0f);
}

// the timer (one) on script variable var with a text label, counting down when down; nothing if one is on
// 0x4505c0
void COnscreenTimer::AddClock(int var, const char* label, bool down) {
    unsigned short i = 0;
    COnscreenTimerEntry* t = &m_Clock;
    do {
        if (t->m_nVarId == 0) {
            t->m_nVarId = var;
            t->m_nTimerDirection = down;
            if (label)
                strncpy(t->m_szDescriptionTextKey, label, 10);
            else
                t->m_szDescriptionTextKey[0] = 0;
            return;
        }
        i++;
        t++;
    } while (i < 1);
}

// counter slot (var, display type, text label) unless the slot is in use
// 0x450610
void COnscreenTimer::AddCounter(int var, int type, const char* label, int slot) {
    COnscreenCounterEntry* c = &m_aCounters[(unsigned short)slot];
    if (c->m_nVarId)
        return;
    c->m_nVarId = var;
    if (label)
        strncpy(c->m_szDescriptionTextKey, label, 10);
    else
        c->m_szDescriptionTextKey[0] = 0;
    c->m_nMaxVarValue = 0;
    c->m_nType = (short)type;
    c->m_bFlashWhenFirstDisplayed = 1;
    c->m_nColourId = 3;
}

// 0x450670
void COnscreenTimer::AddCounterCounter(unsigned varId, unsigned maxValue, char* gxt, unsigned short counterIndex) {
    COnscreenCounterEntry* c = &m_aCounters[counterIndex];
    if (c->m_nVarId == 0) {
        c->m_nVarId = varId;
        c->m_nMaxVarValue = maxValue;
        if (gxt)
            strncpy(c->m_szDescriptionTextKey, gxt, 10);
        else
            c->m_szDescriptionTextKey[0] = 0;
        c->m_nType = 2;
        c->m_bFlashWhenFirstDisplayed = 1;
    }
}

// the timer on var cleared
// 0x4506e0
void COnscreenTimer::ClearClock(int var) {
    if (m_Clock.m_nVarId != var)
        return;
    struct {
        int v;
    } zero = {};
    m_Clock.m_nVarId = zero.v;
    m_Clock.m_szDescriptionTextKey[0] = (char)zero.v;
    m_Clock.m_bEnabled = 0;
    m_Clock.m_nTimerDirection = 1;
}

// every counter on var cleared
// 0x450700
void COnscreenTimer::ClearCounter(int var) {
    COnscreenCounterEntry* c = m_aCounters;
    for (int n = 4; n; n--) {
        if (c->m_nVarId == var) {
            c->m_nVarId = 0;
            c->m_nMaxVarValue = 0;
            c->m_szDescriptionTextKey[0] = 0;
            c->m_nType = 0;
            c->m_bEnabled = 0;
        }
        c++;
    }
}

// 0x450740
void COnscreenTimer::SetCounterFlashWhenFirstDisplayed(int var, char value) {
    unsigned short loop;
    for (loop = 0; loop < 4; loop++) {
        if (m_aCounters[loop].m_nVarId == var)
            m_aCounters[loop].m_bFlashWhenFirstDisplayed = value;
    }
}

// 0x450770
void COnscreenTimer::SetClockBeepCountdownSecs(int var, int value) {
    // sic: walks four 0x40-byte entries from the clock, i.e. over the first counters too
    COnscreenTimerEntry* t = &m_Clock;
    for (int n = 4; n; --n, t++)
        if (t->m_nVarId == var)
            t->m_nClockBeepCountdownSecs = value;
}

// 0x4507a0
void COnscreenTimer::SetCounterColourID(int var, char value) {
    unsigned short loop;
    for (loop = 0; loop < 4; loop++) {
        if (m_aCounters[loop].m_nVarId == var)
            m_aCounters[loop].SetColourID(value);
    }
}
