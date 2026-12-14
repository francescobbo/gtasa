#include "DamageMgr.h"
#include "Maths.h"
#include "DataGlobals.h"
#include "RdataConsts.h"
#include "StreamingInfo_407.h"
#include "DamageMgr.h"
#include "Panel.h"
#include <string.h>
#include "Bmx.h"
#include "Boat.h"
#include "MonsterTruck.h"
#include "QuadBike.h"
#include "Trailer.h"
#include "Heli.h"
#include "Plane.h"
#include "Train.h"
#include "HandlingMgr.h"
#include "VehicleModelInfo.h"
#include "ColModel.h"
#include "Camera.h"
#include <math.h>
#include <stdlib.h>
#include "Vector.h"
#include "Matrix.h"
#include "ZoneInfo.h"
#include "Pool.h"
#include "Door.h"
#include "Automobile.h"
#include "Bike.h"
#include "Transmission.h"
#include "Physical.h"
#include "ControllerCameraDrafts.h"
#include "IdList.h"
#include "PathFind.h"
#include "PathNode.h"
#include "Buoyancy.h"
#include "Ped.h"
#include "StaticObjects.h"
#include "CarGenerator.h"
#include "TrainNode.h"
#include "SpecialPlateHandler.h"
#include "BaseModelInfo.h"
#include "Timer.h"
#include "Zone.h"
#include "FxManager.h"
#include "Brains.h"
#include "DataGlobalsC.h"
#include "AEAudioGameState.h"
#include "Pools.h"
#include "AudioEngine.h"
#include "Placeable.h"
#include "World.h"
// Boundary: unproven: car generators, plates, damage, doors, buoyancy and handling (objmap low-medium); split by class.

extern int gCarCounts[7];
extern unsigned char gPlayerIndex;
CVector* FindPlayerCoors_560f20(int player);
CVector* FindPlayerSpeed(int player);
CVehicle* Func_560e30(int player);
bool Func_73e3d0(CVector p, float r);
CVector* FindPlayerCoors_560ce0(CVector* out, int player);
extern unsigned char gClockHours;
extern CIdList gAppropriateCars;
CZoneInfo* GetZoneInfo(float* pos, CZone** zone);
void RequestModel_408b00(int id, int flags);
bool IsBoatModel(int model);
float FindGroundZFor2DCoord(float x, float y);
void WorldAdd(class CEntity* e);
void SetUpCarOccupants(CVehicle* veh, int a, int b, int c, int d, int e);
CPed* AddPed(int type, int model, CVector* p, bool a);
int RandomRange(int lo, int hi);
void SetClumpPluginInt(void* clump, int a);
extern char gCutsceneProcessing;
extern float gTimeStep;
bool GetWaterLevel(float x, float y, float z, float* level, bool waves, CVector* normal);
extern char gVehicleNames[2940];
extern float gWakeLifetime;
bool __stdcall Func_6f5330(int a0, unsigned int* a1, char* a2);
float Draft_54ced0(float x1, float y1, float x2, float y2);
float Func_54c9d0(float param_1);

int AddCarGenerator(float x, float y, float z, float angle, int model, short c1, short c2, unsigned char force, unsigned char alarm, unsigned char lock, unsigned short minDelay, unsigned short maxDelay, unsigned char ipl, unsigned char flag2);
void RemoveCarGeneratorsForIpl(unsigned char ipl);
void InitCarGenerators();
void Process_6f5240();
void InitCranes();
void Func_6f52e0();
bool Func_6f52f0();
bool Func_6f5300(CVehicle*);
bool Func_6f89f0(short a0);
void __stdcall Func_6f8540(tHandlingData* o);
bool __stdcall Func_6f5330(int a0, unsigned int* a1, char* a2);

extern unsigned char gGeneratorsForced;
extern unsigned char gCarGenProcessCounter;
extern CSpecialPlateHandler gSpecialPlateHandler;
extern CCarGenerator gCarGenerators[500];
extern int gNumCarGenerators;
extern unsigned gStaticGuard_cac900;
extern CVector gStaticOffs_cac8f4;
extern float g_94a640;
extern float g_ca8964;
extern float g_ca8968;
extern float g_94a668;
extern float g_cac8f0;
extern float g_94a67c;
extern float g_cac904;
extern float g_94a6ac;
extern float g_cac908;
extern float g_94a6d8;
extern float g_cac90c;
extern float g_94a7b8;
extern float g_cac930;
extern CBuoyancy gBuoyancy;
extern CHandlingMgr gHandlingMgr;
extern float gDamageGroupFactor[7];
extern float gBranchDraft_94a6f0;
extern float g_94b354;
extern float g_94b358_6f3;

float gDoorMaxSpeed_6f5 = 0.5f; // 0x94a6b4
float gDoorOpenThreshold_6f5 = 0.1f; // 0x94a6e0
float g_94a7c4 = 0.1f; // 0x94a7c4 (max length clamp)
float g_94a6c0 = 0.1f; // 0x94a6c0
float g_94a6bc = 0.1f; // 0x94a6bc
float g_94a6c8 = 0.02f; // 0x94a6c8
float gPanelDampingMode2 = 0.98f; // 0x94a6c4
float gPanelDamping = 0.95f; // 0x94a6b8
float g_94a784[13] = {0.7f, 0.9f, 0.7f, 0.95f, 1.0f, 0.95f, 0.6f, 0.7f, 0.6f, 3.5f, 0.0003125f, 0.02f, 27.777779f}; // 0x94a784
float g_94a6f4[18] = {0.75f, 0.9f, 0.75f, 0.95f, 1.0f, 0.95f, 0.4f, 0.7f, 0.4f, 0.9f, 0.3f, 0.9f, 1.0f, 0.5f, 1.0f, 0.95f, 0.4f, 0.95f}; // 0x94a6f4
float g_94a760[9] = {0.65f, 0.85f, 0.65f, 0.85f, 1.1f, 0.85f, 0.65f, 0.95f, 0.65f}; // 0x94a760
float g_94a73c[9] = {0.55f, 0.95f, 0.55f, 0.75f, 1.1f, 0.75f, 0.3f, 0.8f, 0.3f}; // 0x94a73c
float g_94a7c0 = 2.0f; // 0x94a7c0
float g_cac910; // 0xcac910
float g_cac914; // 0xcac914
float g_cac918; // 0xcac918
float g_cac91c; // 0xcac91c
float g_cac920; // 0xcac920
float g_cac924; // 0xcac924
unsigned int g_cac928; // 0xcac928

// 0x6f5330
bool __stdcall Func_6f5330(int a0, unsigned int* a1, char* a2) {
    char c = (char)a0;
    *a2 = -2;
    if (a0 >= 11) {
        *a1 = (a0 >= 16) ? 0 : 5;
        *a2 = c - 11;
        return true;
    }
    if (a0 >= 5) {
        if (a0 == 5) {
            *a1 = 3;
            *a2 = c - 5;
            return true;
        }
        *a1 = (a0 == 6) * 2 + 2;
        *a2 = c - 5;
        return true;
    }
    if (a0 >= 1) {
        *a1 = 1;
        *a2 = c - 1;
        return true;
    }
    if (a0 >= 0) {
        *a1 = 6;
        *a2 = 0;
        return true;
    }
    return false;
}

// 0x6f53d0
void CDamageManager::Reset() {
    m_nEngineStatus = 0;
    memset(m_anWheelsStatus, 0, 10); // wheels and doors: the compiler merges it into dword + dword + word
    m_nLightsStatus = 0;
    m_nPanelsStatus = 0;
}

// 0x6f53f0
void CDamageManager::SetLightStatus(char param_2, int param_3) {
    unsigned char shift = (unsigned char)param_2;
    shift += shift;
    this->m_nLightsStatus = ~(3u << shift) & this->m_nLightsStatus | param_3 << shift;
    return;
}

// 0x6f5420
int CDamageManager::GetLightStatus(int lamp) {
    unsigned char shift = (unsigned char)lamp;
    shift += shift;
    return (m_nLightsStatus >> shift) & 3;
}

// 0x6f5440
void CDamageManager::SetPanelStatus(char param_2, int param_3) {
    unsigned char shift = (unsigned char)param_2;
    shift += shift;
    shift += shift;
    this->m_nPanelsStatus = ~(0xfu << shift) & this->m_nPanelsStatus | param_3 << shift;
    return;
}

// 0x6f5470
unsigned CDamageManager::GetPanelStatus(int part) {
    unsigned char shift = (unsigned char)part;
    shift += shift;
    shift += shift;
    return (m_nPanelsStatus >> shift) & 0xf;
}

// 0x6f5490
void CDamageManager::SetWheelStatus(int wheel, char status) { m_anWheelsStatus[wheel] = status; }

// 0x6f54b0
int CDamageManager::GetWheelStatus(int wheel) { return m_anWheelsStatus[wheel]; }

// 0x6f54c0
void CDamageManager::SetDoorStatus(int a0, char a1) {
    if ((unsigned)a0 <= 5) {
        m_aDoorsStatus[a0] = a1;
    }
}

// 0x6f54e0
void CDamageManager::SetDoorStatus_Component(int door, int state) {
    switch (door) {
        case 10: m_aDoorsStatus[2] = (unsigned char)state; break;
        case 8: m_aDoorsStatus[3] = (unsigned char)state; break;
        case 11: m_aDoorsStatus[4] = (unsigned char)state; break;
        case 9: m_aDoorsStatus[5] = (unsigned char)state; break;
    }
}

// 0x6f5530
int CDamageManager::GetDoorStatus(int door) {
    if ((unsigned)door <= 5)
        return m_aDoorsStatus[door];
    return 4;
}

// 0x6f5550
int CDamageManager::GetDoorStatus_Component(int door) {
    switch (door) {
        case 10: return m_aDoorsStatus[2];
        case 8: return m_aDoorsStatus[3];
        case 11: return m_aDoorsStatus[4];
        case 9: return m_aDoorsStatus[5];
        default: return 4;
    }
}

// 0x6f55a0
void CDamageManager::SetEngineStatus(int state) {
    if ((unsigned)state > 250)
        m_nEngineStatus = 250;
    else
        m_nEngineStatus = (unsigned char)state;
}

// 0x6f55c0
int CDamageManager::GetEngineStatus() { return m_nEngineStatus; }

extern float gTimeStep;              // 0xc0fd50

// 0x6f55d0
void CDamageManager::SetAeroplaneCompStatus(char param_2, int param_3) {
    unsigned char shift = (unsigned char)(param_2 - 0xc);
    shift += shift;
    // The setter reads the panel word as an int and the getter reads it as unsigned. With one type,
    // ProgressAeroplaneDamage (both inlined) keeps the first load in a register; the original loads the word again.
    int* panels = (int*)&this->m_nPanelsStatus;
    *panels = ~(3u << shift) & *panels | param_3 << shift;
    return;
}

// 0x6f5600
unsigned int CDamageManager::GetAeroplaneCompStatus(char param_2) {
    unsigned char shift = (unsigned char)param_2;
    shift -= 0xc;
    shift += shift;
    return this->m_nPanelsStatus >> shift & 3;
}

// 0x6f5620
unsigned int CDamageManager::ProgressDoorDamage(unsigned char param_2, CAutomobile* param_3) {
    CDamageManager* param_1 = this;
    unsigned int uVar1;
    char cVar2;
    unsigned int uVar3;

    uVar3 = (unsigned int)param_2;
    if ((uVar3 < 6) && (cVar2 = (char)param_1->m_aDoorsStatus[uVar3], cVar2 != '\x04')) {
        switch (cVar2) {
            case '\0':
            case '\x01':
                param_3->m_doors[uVar3].Open((float)0.0);
                param_1->m_aDoorsStatus[uVar3] = 2;
                return 1;
            case '\x02':
                param_1->m_aDoorsStatus[uVar3] = 3;
                return 1;
            case '\x03':
                uVar1 = (unsigned int)rand();
                if ((uVar1 & 7) != 0) {
                    return 0;
                }
                cVar2 = '\x04';
        }
        param_1->m_aDoorsStatus[uVar3] = cVar2;
        return 1;
    }
    return 0;
}

// 0x6f56d0
unsigned int CDamageManager::ProgressPanelDamage(char a0) {
    unsigned char s = (unsigned char)(a0 * 4);
    unsigned int* flags = &this->m_nPanelsStatus;
    unsigned char v = (unsigned char)((*flags >> (s & 0x1f)) & 0xf);
    if (v == 2) {
        if (a0 == 4) {
            if ((unsigned int)rand() & 1) return 0;
        } else {
            if ((unsigned int)rand() & 7) return 0;
        }
    } else if (v == 3) {
        return 0;
    }
    *flags = ((unsigned int)(unsigned char)(v + 1) << (s & 0x1f)) | (~(0xfu << (s & 0x1f)) & *flags);
    return 1;
}

// 0x6f5750
bool CDamageManager::ProgressWheelDamage(unsigned char wheel) {
    if (m_anWheelsStatus[wheel] == 2) {
        return false;
    }
    m_anWheelsStatus[wheel] = m_anWheelsStatus[wheel] + 1;
    return true;
}

// 0x6f5780
bool CDamageManager::ProgressAeroplaneDamage(char a0) {
    unsigned char status = GetAeroplaneCompStatus(a0);
    if (status == 2)
        return false;
    SetAeroplaneCompStatus(a0, (unsigned char)(status + 1));
    return true;
}

// 0x6f57d0
unsigned int CDamageManager::ApplyDamage(CAutomobile* vehicle, int comp, float param_4, float unused0) {
    CAutomobile* param_2 = vehicle;
    if (!(param_2->m_autoFlags & 0x10))
        return 0;
    int part = comp;
    char sub;
    Func_6f5330(part, (unsigned int*)&comp, &sub); // the original passes this in ecx too; 0x6f5330 ignores it
    int group = comp;
    float dmg = gDamageGroupFactor[group] * param_4;
    if (part == 0xf)
        dmg = (float)(dmg * 0.6000000238418579);
    // Retail's unordered compare also rejects NaN damage; `150 >= dmg` alone does not.
    if (!(dmg > 150.0f))
        return 0;
    switch (group) {
        case 1:
            this->ProgressWheelDamage((unsigned char)sub);
            return 1;
        case 2:
        case 3:
        case 4:
            if (this->ProgressDoorDamage((unsigned char)sub, param_2) & 0xff)
                param_2->SetDoorDamage((unsigned char)sub, 0);
            return 1;
        case 5:
            this->m_nLightsStatus =
                (this->m_nLightsStatus & ~(3u << ((unsigned char)(sub * 2)))) | (1u << ((unsigned char)(sub * 2)));
            /* fall through */
        case 0:
            if (this->ProgressPanelDamage(sub) & 0xff) {
                if (group == 0)
                    param_2->SetBumperDamage((unsigned char)sub, 0);
                else
                    param_2->SetPanelDamage((unsigned char)sub, 0);
            }
    }
    return 1;
}

// Draft, not matched. __stdcall (ret 0x2c): self, segment start p1..p3, end p4..p6, out vector v[3] (+0x24), flag (+0x30).
// Samples count points along the segment; each point is fed to the fx system and the audio object.
float Draft_54ced0(float x1, float y1, float x2, float y2);         // 0x54ced0 (atan2-like)
float Func_54c9d0(float param_1);                              // 0x54c9d0
// 0x6f5910
void CDamageManager::FuckCarCompletely(bool skip) {
    if (!skip) {
        float f = (float)(rand() & 0xffff) * 0.000030517578125;
        int n = (int)(f * -3.0);
        m_anWheelsStatus[-n] = 2; // sic: the original subtracts the random wheel from this (0x6f5947), not adds it
    }
    for (int k = 0; k < 6; k++)
        m_aDoorsStatus[k] = 4; // the original: one dword and one word store of 0x04040404 (+0x9, +0xd)
    int i = 3;
    do {
        // the draft used m_nLightsStatus (+0x10) in this loop; the original reads and writes +0x14, the panels
        unsigned char bl = (unsigned char)((this->m_nPanelsStatus >> 0x14) & 0xf);
        if (bl == 2) {
            if (rand() & 7) goto skip1;
        } else if (bl == 3) {
            goto skip1;
        }
        this->m_nPanelsStatus = ((unsigned int)(unsigned char)(bl + 1) << 0x14) | (this->m_nPanelsStatus & 0xff0fffff);
    skip1:
        unsigned char bl2 = (unsigned char)((this->m_nPanelsStatus >> 0x18) & 0xf);
        if (bl2 == 2) {
            if (rand() & 7) goto skip2;
        } else if (bl2 == 3) {
            goto skip2;
        }
        this->m_nPanelsStatus = ((unsigned int)(unsigned char)(bl2 + 1) << 0x18) | (this->m_nPanelsStatus & 0xf0ffffff);
    skip2:;
    } while (--i != 0);
    this->m_nLightsStatus = 0;
    this->m_nPanelsStatus = 0;
    this->m_nEngineStatus = 0xfa;
}

// ---- drafts (Haiku workflow): 0x6f64d0, 0x6f6de0, 0x6f7440. Not matched yet. ----
bool GetWaterLevel(float x, float y, float z, float* level, bool waves, CVector* normal); // 0x725b30


// 0x6f59e0
unsigned int CDamageManager::GetCarNodeIndexFromPanel(unsigned int param_1) {
    unsigned int uVar1;

    uVar1 = 0xffffffff;
    switch (param_1) {
        case 0:
            return 0xf;
        case 1:
            return 0xe;
        case 4:
            return 0x12;
        case 5:
            return 0xc;
        case 6:
            uVar1 = 0xd;
    }
    return uVar1;
}

// 0x6f5a40
unsigned int CDamageManager::GetCarNodeIndexFromDoor(unsigned int param_1) {
    unsigned int uVar1;

    uVar1 = 0xffffffff;
    switch (param_1) {
        case 0:
            return 0x10;
        case 1:
            return 0x11;
        case 2:
            return 10;
        case 3:
            return 8;
        case 4:
            return 0xb;
        case 5:
            uVar1 = 9;
    }
    return uVar1;
}
