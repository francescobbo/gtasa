#define DIRECTINPUT_VERSION 0x0800
#include "Common.h"
#include "tasks/TaskSimpleClasses.h"
#include "AEAudioData.h"
#include "DataGlobals.h"
#include "IkMgr.h"
#include "tasks/TaskComplexClasses.h"
#include "PedIntelligence.h"
#include "Cam.h"
#include "IdleCam.h"
#include "Text.h"
#include "AudioEngine.h"
#include "Task.h"
#include "Pad.h"
#include <math.h>
#include <windows.h>
#include <dinput.h>
#include "Ped.h"
#include "Camera.h"
#include "ControllerCameraDrafts.h"
#include "PlayerInfo.h"
#include "Weapon.h"
#include "Wanted.h"
#include "ColData.h"
#include "Garage.h"
#include "TaskManager.h"
#include "PlayerPed.h"
#include "InterestingEvents.h"
#include "AEAudioGameState.h"
#include "World.h"
#include "Vector.h"
#include "AccidentManager.h"

// Boundary: unproven: ReportCrime (0x541920) and its neighbours 0x5418d0, 0x541b50-0x541b70; the run between the controller config and the directory.
extern CText gText;  // 0x949960
short g_bfe848; // 0xbfe848
bool PoliceDontCareAboutCrimesAgainstPedType(int pedType);                        // 0x625400 (used as a bool)
bool IsPedPointerValid(CPed* ped);                    // 0x604f30
int WorkOutPolicePresence(CVector pos, float radius);           // 0x57b710
bool GermanGame();                                   // 0x54d720
extern unsigned char gPlayerIndex;  // 0xc100bc
float GetATanOfXY(float x, float y); // 0x54cbd0 (the angle of (x, y))

// CPlaceable::GetPosition (0x404b30), inlined here
static inline CVector* PosOf_541(CPlaceable* e) { return e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement; }

// Radius for reporting crime type (0x541920): 60 for 12, 16, 17; 30 for 20; else 14.
// 0x5418d0
float Func_5418d0(int type) {
    switch (type) {
        case 12:
        case 16:
        case 17:
            return 60.0f;
        case 20:
            return 30.0f;
    }
    return 14.0f;
}

// Crime of the given type committed by `by` (only player peds, ped type +0x598 0 or 1) against victim.
// Type 2 against a valid ped with flag 0x800000 at +0x46c while not wanted (+0x2c): "GOODBOY" message and
// +50 for the player (not when the victim's state is 0x36/0x37). Type 0 does nothing.
// 0x541920
void ReportCrime(int type, CEntity* victim, CPed* by) {
    bool policeVictim = false;
    if (!by)
        return;
    if (by->m_pedType != 0 && by->m_pedType != 1)
        return;
    if (victim && ((char)victim->m_typeStatus & 7) == 3)
        policeVictim = PoliceDontCareAboutCrimesAgainstPedType(((CPed*)victim)->m_pedType);
    if (type == 2) {
        if (((char)victim->m_typeStatus & 7) == 3 && IsPedPointerValid((CPed*)victim)) {
            CWanted* w = by->m_playerData ? by->m_playerData->m_pWanted : 0;
            if (w->m_WantedLevel == 0 && (((CPed*)victim)->m_nPedFlags & 0x800000)) {
                if (((CPed*)victim)->m_pedState == 0x36 || ((CPed*)victim)->m_pedState == 0x37)
                    return;
                PrintBig(gText.Get("GOODBOY"), 5000, 0);
                gPlayerInfos[gPlayerIndex].m_nMoney += 50;
                return;
            }
        }
    } else if (type == 0)
        return;
    CVector pos = *PosOf_541(by);
    if (FindPlayerPed(-1)->m_playerData->m_pWanted->m_Multiplier >= 0.0f) {
        if (!WorkOutPolicePresence(*PosOf_541(by), Func_5418d0(type)) && !((type == 4 || type == 5 || type == 0xd || type == 0xe) && GermanGame())) {
            CPed* player = FindPlayerPed(-1);
            player->m_playerData->m_pWanted->RegisterCrime(type, &pos, (CPed*)victim, policeVictim);
        } else {
            CPed* player = FindPlayerPed(-1);
            player->m_playerData->m_pWanted->RegisterCrime_Immediately(type, &pos, (CPed*)victim, policeVictim);
            FindPlayerPed(-1)->m_playerData->m_pWanted->SetWantedLevelNoDrop(1);
        }
    }
    if (type == 3)
        FindPlayerPed(-1)->RaiseWantedLevel(1);
    else if (type == 5 || type == 0x13)
        FindPlayerPed(-1)->RaiseWantedLevel(2);
}

// 0x541b50
int Func_541b50() {
    g_bfe848 = 0;
    return 0;
}

// 0x541b60
void Func_541b60(const char* str) {} // str: the callers push 0xbfffd0; not read

// 0x541b70
void Func_541b70() {}

// Constant-return routines retained by retail; original owning type is unestablished.
// 0x541b80
unsigned Func_541b80() { return 0; }

// 0x541b90
unsigned Func_541b90() { return 0; }
