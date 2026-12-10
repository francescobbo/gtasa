#define DIRECTINPUT_VERSION 0x0800
#include "Common.h"
#include "ColourSet_577.h"
#include "ColPoint.h"
#include "Maths.h"
#include "tasks/TaskSimpleClasses.h"
#include "AEAudioPlatform.h"
#include "AEAudioData.h"
#include "DataGlobals.h"
#include "RdataConsts.h"
#include "IkMgr.h"
#include "tasks/TaskComplexClasses.h"
#include <stdio.h>
#include "PedIntelligence.h"
#include "RwCamera.h"
#include "Cam.h"
#include "Sprite2d.h"
#include "IdleCam.h"
#include "PedModelInfo.h"
#include "ColModel.h"
#include "Text.h"
#include "AudioEngine.h"
#include "Task.h"
#include "Pad.h"
#include "CCamAimRecord.h"
#include "KeyboardState.h"
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <new>
#include <windows.h>
#include <dinput.h>
#include "Matrix.h"
#include "Ped.h"
#include "Vehicle.h"
#include "RwGlobals.h"
#include "BaseModelInfo.h"
#include "StaticObjects.h"
#include "Camera.h"
#include "CCamSettings.h"
#include "ControllerCameraDrafts.h"
#include "RecordBuffer.h"
#include "PlayerInfo.h"
#include "Weapon.h"
#include "Clothes.h"
#include "Bike.h"
#include "Automobile.h"
#include "Directory.h"
#include "DirEntry.h"
#include "Wanted.h"
#include "ColSphere.h"
#include "ColData.h"
#include "Garage.h"
#include "CullZone.h"
#include "TaskManager.h"
#include "PlayerPed.h"
#include "ControllerConfig.h"
#include "MouseState.h"
#include "Timer.h"
#include "Zone.h"
#include "InterestingEvents.h"
#include "Im3DVertex.h"
#include "DataGlobalsC.h"
#include "AEAudioGameState.h"
#include "Pools.h"
#include "World.h"
#include "PsGlobal.h"
#include "rw_api.h"
#include "MenuMgr.h"
#include "Vector.h"
#include "HandlingMgr.h"
#include "BugstarInterface.h"
#include "BugstarMessage.h"
#include "VehicleModelInfo.h"
#include "AccidentManager.h"

// Boundary: unproven: ReportCrime (0x541920) and its neighbours 0x5418d0, 0x541b50-0x541b70; the run between the controller config and the directory.
extern CText gText;  // 0x949960
short g_bfe848; // 0xbfe848
bool Func_625400(int pedType);                        // 0x625400 (used as a bool)
bool IsPedPointerValid(CPed* ped);                    // 0x604f30
int Func_57b710(CVector pos, float radius);           // 0x57b710
bool Func_54d720();                                   // 0x54d720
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
        policeVictim = Func_625400(((CPed*)victim)->m_pedType);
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
        if (!Func_57b710(*PosOf_541(by), Func_5418d0(type)) && !((type == 4 || type == 5 || type == 0xd || type == 0xe) && Func_54d720())) {
            CPed* player = FindPlayerPed(-1);
            player->m_playerData->m_pWanted->RegisterCrime(type, &pos, (CPed*)victim, policeVictim);
        } else {
            CPed* player = FindPlayerPed(-1);
            player->m_playerData->m_pWanted->Func_57b540(type, &pos, (CPed*)victim, policeVictim);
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
