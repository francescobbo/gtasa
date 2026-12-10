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

// Boundary: CAccidentManager (0x515a10-0x515c20, one run of Cam.cpp; accident objects, global gAccidentManager).
extern float gProbeGroundZ; // 0xbfd3a0 ground z (hit z, or the bbox bottom of a small hit model), >= 0
extern CCamShakeEntry_94 gCamTable_bfc0c0_5235[6];                  // 0xbfc0c0: six CCamShakeEntry_94 entries (see 0x51a240; the static initializer's count)
CAccidentManager* gAccidentManager; // 0xbfc040

// 0x515a10
void CAccidentManager::ReportAccident(CPed* ped) {
    if (ped->m_createdBy != 2 && (ped->m_nPedFlags & 0x80000000)) {
        int freeSlot;
        int i = 0;
        freeSlot = -1;
        for (; i < 16; i++) {
            if (m_Accidents[i].m_pPed == ped)
                return;
            if (!m_Accidents[i].m_pPed && freeSlot == -1)
                freeSlot = i;
        }
        if (freeSlot != -1) {
            CAccident* en = &m_Accidents[freeSlot];
            en->m_pPed = ped;
            en->m_bIsTreated = 0;
            en->m_bIsRevived = 0; // the short store also cleared +0x5
            ped->RegisterReference((CEntity**)&en->m_pPed);
        }
    }
}

// entries with a ped whose +0x40 flag 0x100 is clear and both bytes 0
// 0x515a70
int CAccidentManager::GetNumberOfFreeAccidents() {
    int n = 0;
    for (int i = 0; i < 16; i++)
        if (m_Accidents[i].m_pPed && !m_Accidents[i].m_bIsTreated && !m_Accidents[i].m_bIsRevived && !(m_Accidents[i].m_pPed->m_physicalFlags & 0x100))
            n++;
    return n;
}

// the list, created on first use
// 0x515ab0
CAccidentManager* CAccidentManager::GetInstance() {
    if (!gAccidentManager)
        gAccidentManager = new CAccidentManager;
    return gAccidentManager;
}

// the entry nearest to pos (not exclude; skipping flagged entries and, with notFlag8000, peds with
// +0x46c flag 0x8000)
// 0x515b40
CAccident* CAccidentManager::GetNearestFreeAccidentExceptThisOne(CVector* pos, CAccident* exclude, char notFlag8000) {
    float best = 3.4028234663852886e38f;
    CAccident* found = 0;
    for (int i = 0; i < 16; i++) {
        CAccident* en = &m_Accidents[i];
        CPed* ped = en->m_pPed;
        if (ped && !en->m_bIsTreated && !en->m_bIsRevived && !(ped->m_physicalFlags & 0x100) && (!notFlag8000 || !(ped->m_nPedFlags & 0x8000)) && (!exclude || exclude != en)) {
            CVector* p = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
            float dx = pos->x - p->x, dy = pos->y - p->y, dz = pos->z - p->z;
            float d = dz * dz + dy * dy + dx * dx;
            if (d < best) {
                found = en;
                best = d;
            }
        }
    }
    return found;
}

// 0x515c20
CAccident* CAccidentManager::GetNearestFreeAccident(CVector* pos, int notFlag8000) { return GetNearestFreeAccidentExceptThisOne(pos, 0, notFlag8000); }
