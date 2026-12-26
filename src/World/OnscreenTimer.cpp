// Boundary: unproven: objmap low confidence; split by COnscreenTimer / COnscreenCounterEntry by address (0x450200-0x4507d0).
#include "HudMessages.h"
#include "Common.h"
#include "Maths.h"
#include "Pad.h"
#include "HandlingMgr.h"
#include "World.h"
#include "StaticObjects.h"
#include "DataGlobals.h"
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
#include "ColStore.h"
#include "CollisionTests.h"
#include "EntryExitManager.h"
#include "FindPlayer.h"
#include "Font.h"
#include "Garages.h"
#include "HudDraw.h"
#include "IplStore.h"
#include "MenuRows.h"
#include "PathSteering.h"
#include "Stats.h"
#include "Streaming.h"
#include "TextFunctions.h"
#include "TheScripts.h"
#include "TxdStore.h"
#include "Decision.h"
#include "ScriptManager.h"
#include "TaskComplexUseMobilePhone.h"








// CGarage::Update (0x44dfa0) and what it uses. Garage fields by offset: door position +0x38, timer +0x3c,
// target vehicle +0x40, type +0x4c, state +0x4d, flags +0x4e
void DestroyVehicleAndDriverAndPassengers(CVehicle* v);                                             // 0x70c3a0




static int ClampPathCoordinate_4511(float coordinate);





extern unsigned int _ftol2_sse();                               // 0x853e30
extern float __CIatan2();                                       // 0x8547ea
// 0x468550-0x46ad39: trivial functions
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.





// ---- decision makers singleton (0xc97e78, see 0x5dcab0)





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
