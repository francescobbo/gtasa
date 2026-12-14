// Boundary: proven by include/LoadMonitor.h: CLoadMonitor functions at 0x54d100-0x54d210 and its global
#include "Common.h"
#include "ShadowLights.h"
#include "ColourSet_577.h"
#include "RwFileFunctions.h"
#include "CColFileHeader.h"
#include "ColPoint.h"
#include "Maths.h"
#include "Rect.h"
#include "Pickups.h"
#include "Darkel.h"
#include "TheScriptsData.h"
#include "Sprite2d.h"
#include "DataGlobals.h"
#include "RdataConsts.h"
#include "AudioZones.h"
#include "RealTimeShadowManager.h"
#include "App.h"
#include "Text.h"
#include "Pad.h"
#include "AudioEngine.h"
#include "TaskManager.h"
#include "PedIntelligence.h"
#include "AudioEngine.h"
#include "Camera.h"
#include "Ped.h"
#include "Physical.h"
#include "Vehicle.h"
#include "PlayerPed.h"
#include "Automobile.h"
#include <new>
#include "Task.h"
#include "RGBA.h"
#include "PathFind.h"
#include "FxManager.h"
#include "BreakManager.h"
#include "InteriorMgr.h"
#include "ProcObjMan.h"
#include "WaterCreatureManager.h"
#include "Object.h"
#include "ColModel.h"
#include "ColData.h"
#include "Vector2D.h"
#include "Fire.h"
#include "VehicleModelInfo.h"
#include "EntryInfoNode.h"
#include "EntryInfoList.h"
#include "FireMgr.h"
#include "Vector.h"
#include "World.h"
#include "Fx.h"
#include "RpAtomic.h"
#include "ColData.h"
#include "DamageMgr.h"
#include "PedIntelligence.h"
#include "TaskManager.h"
#include "Pad.h"
#include "Cam.h"
#include "PtrVec.h"
#include "LoadMonitor.h"
#include <math.h>
#include <string.h>
#include <direct.h>
#include <stdio.h>
#include <ctype.h>
#include <windows.h>
#include <d3d9.h>
#include <dinput.h>
#include "RwGlobals.h"
#include "BaseModelInfo.h"
#include "StaticObjects.h"
#include "RwCamera.h"
#include "Timer.h"
#include "Zone.h"
#include "TimeInfo.h"
#include "IkMgr.h"
#include "MenuMgr.h"
#include "InterestingEvents.h"
#include "Im3DVertex.h"
#include "DataGlobalsC.h"
#include "OnscreenTimer.h"
#include "AEAudioGameState.h"
#include "List.h"
#include "Pools.h"
#include "PlayerInfo.h"
#include "PsGlobal.h"
#include "KeyboardState.h"
#include "MouseState.h"
#include "FileObjectInstance.h"
#include "ColPool.h"
#include "ControllerState.h"
#include "ControllerConfig.h"
#include "IKBone.h"
#include <vector>
#include "PtrListDouble.h"
#include "ControllerCameraDrafts.h"
#include "rw_api.h"
#include "TextFunctions.h"
#include "RwHelpers.h"
class CEntity;
class CPed;
extern float gLODDistance;                                   // 0xccef24
DWORD TimerRead();                                       // 0x57a890
unsigned TimerFreq();                                    // 0x57a840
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
extern int gScreenH;             // 0xca3db4
extern float gLODDistance;           // 0xccef24


struct RwRect;



// 0x54d100
CLoadMonitor::CLoadMonitor() {
    m_bUseLoadMonitor = 1;
    m_bEnableAmbientCrime = 1;
    m_bInFrame = 0;
    m_eProcLevel = 0;
    m_LastTime = gTimeMs;
    m_NumFramesThisSec = 0;
    m_FPS = 0;
    for (int i = 0; i < 4; i++) {
        m_iMaxCycles[i] = 0;
        m_fAveragedCyclesThisSecond[i] = 0.0f;
        for (int j = 0; j < 8; j++)
            m_iCyclesHistory[i][j] = 0;
    }
    m_DisplayType = 0;
    m_fPeakLevels[0] = 15.0f;
    m_VarConsoleDisplayType = 0;
    m_fPeakLevels[1] = 20.0f;
    m_fPeakLevels[2] = 10.0f;
    m_fPeakLevels[3] = 50.0f;
}

// 0x54d1a0
void CLoadMonitor::BeginFrame() {
    m_iCyclesThisFrame[0] = 0;
    m_iCyclesThisFrame[1] = 0;
    m_iCyclesThisFrame[2] = 0;
    m_iCyclesThisFrame[3] = 0;
    m_bInFrame = 1;
}

// 0x54d1c0
void CLoadMonitor::StartTimer(int i) { m_iStartTimes[i] = TimerRead(); }

// 0x54d1e0
void CLoadMonitor::EndTimer(int i) { m_iCyclesThisFrame[i] += TimerRead() - m_iStartTimes[i]; }

// Once a second: averages of the four counters (+0x3c: three timing brackets and the player's
// speed * 50), an 8-entry history, peaks (+0x4c), and the load level +0x14 (0..2) from the
// ratios to the limits +0x6c (above 2/3: 2, above 1/3: 1)
// 0x54d210
void CLoadMonitor::EndFrame() {
    CPlayerPed* ped = FindPlayerPed(-1);
    if (ped) {
        float* v = &ped->m_vecMoveSpeed.x;
        if (ped->m_nPedFlags & 0x100) {
            CVehicle* veh = ped->m_pVehicle;
            if (veh)
                v = &veh->m_vecMoveSpeed.x;
        }
        float x = v[0] * 50.0f, y = v[1] * 50.0f, z = v[2] * 50.0f;
        m_iCyclesThisFrame[3] = (int)sqrt(y * y + x * x + z * z);
    }
    for (int i = 0; i < 4; i++) {
        if ((unsigned)m_iCyclesThisFrame[i] > (unsigned)m_iMaxCycles[i])
            m_iMaxCycles[i] = m_iCyclesThisFrame[i];
        m_fAveragedCyclesThisSecond[i] += (float)(unsigned)m_iCyclesThisFrame[i];
    }
    unsigned dt = gTimeMs - m_LastTime;
    if (dt > 2000) {
        m_NumFramesThisSec = 0;
        m_LastTime = gTimeMs;
        return;
    }
    if (dt < 1000)
        m_NumFramesThisSec++;
    else {
        m_FPS = m_NumFramesThisSec;
        m_LastTime = gTimeMs;
        if (m_NumFramesThisSec == 0)
            m_NumFramesThisSec = 1;
        float inv = 1.0f / (float)(unsigned)m_NumFramesThisSec;
        for (int i = 0; i < 4; i++)
            m_fAveragedCyclesThisSecond[i] *= inv;
        m_NumFramesThisSec = 0;
        for (int i = 0; i < 4; i++) {
            for (int k = 7; k > 0; k--)
                m_iCyclesHistory[i][k] = m_iCyclesHistory[i][k - 1];
            m_iCyclesHistory[i][0] = (int)m_fAveragedCyclesThisSecond[i];
            m_fAveragedCyclesThisSecond[i] = 0.0f;
        }
        m_eProcLevel = 0;
        for (int i = 0; i < 4; i++) {
            if (m_iMaxCycles[i]) {
                float sum = 0.0f;
                for (int k = 0; k < 8; k++)
                    sum = (float)(sum + (double)(float)(unsigned)m_iCyclesHistory[i][k]);
                float avg = (float)(sum * 0.125);
                float m = (float)(unsigned)m_iMaxCycles[i];
                m_fSmoothedValues[i] = (m > avg) ? avg : m;
            } else
                m_fSmoothedValues[i] = 0.0f;
            float x;
            if (i == 3)
                x = m_fSmoothedValues[3];
            else if (i == 2)
                x = m_fSmoothedValues[2];
            else
                x = (float)(m_fSmoothedValues[i] / (double)TimerFreq());
            float r = x / m_fPeakLevels[i];
            if (r > 0.66666f) {
                if (m_eProcLevel < 2)
                    m_eProcLevel = 2;
            } else if (r > 0.33333f) {
                if (m_eProcLevel < 1)
                    m_eProcLevel = 1;
            }
            m_fNormalizedPeakRangeValues[i] = r;
            m_fSmoothedValues[i] = m_fSmoothedValues[i] / (float)(unsigned)m_iMaxCycles[i];
        }
    }
    if (m_bForceProcLevel)
        m_eProcLevel = m_eProcLevelToForce;
}

// 0x89aba0 target: ??__Eg_bffc28@@YAXXZ
// 0x89d6a0 target: ??__Fg_bffc28@@YAXXZ
CLoadMonitor g_bffc28; // 0xbffc28

