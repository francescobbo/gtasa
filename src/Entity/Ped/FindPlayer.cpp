// Boundary: unproven: objmap low; the FindPlayer* helpers (player index to coords, speed, vehicle, ped, wanted) at 0x560ce0-0x561100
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
static const CVector* MapEntityPosition(CPhysical* entity) {
    CMatrixLink* matrix = entity->m_matrix;
    return matrix ? &matrix->pos : entity->m_placement.GetPos();
}
void SetHelpMessage(const char* text, char quick, bool permanent, bool addToBrief); // 0x594cb0
void SetBigMessage(char* text, unsigned short slot);                               // 0x5950f0
int Func_56f630();                                            // 0x56f630
const char* Func_570ae0();                                    // 0x570ae0 the criminal rating text
void DisplayStatUpdate(int how, unsigned stat, float value); // 0x572370 the stat-change message
CVector gMapFallbackPosition; // 0xc0187c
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
extern char gCutsceneRunning;                                 // 0xbd6f3d
extern float gTimeStep;                  // 0xc0fd50
extern char gInvertControls;                    // 0xc007a2
extern float gAspectRatio;                   // 0xccef30
void RwTextureDestroy(void* tex); // 0x828060
void RwTextureDestroy(void* t);               // 0x828060
CVector* FindPlayerCoors_560ce0(CVector* out, int player); // 0x560ce0
CVehicle* Func_560e30(int player);                         // 0x560e30
void StreamingDisableTimer();             // 0x57a8b0
void StreamingEnableTimer();              // 0x57a920
class CVehicle;
class CObject;

extern unsigned char gPlayerIndex; // 0xc100bc: current player index
static inline CVector* PosOf_560a(CPlaceable* e) {
    return e->m_matrix ? &e->m_matrix->pos : e->m_placement.GetPos();
}

// 0x560ce0
CVector* FindPlayerCoors_560ce0(CVector* out, int player) {
    if (player < 0)
        player = gPlayerIndex;
    CPlayerPed* p = gPlayerInfos[player].m_ped;
    if (!p) {
        out->z = out->y = out->x = 0;
        return out;
    }
    CVehicle* veh = 0;
    if (p->m_nPedFlags & 0x100)
        veh = p->m_pVehicle;
    CVector* v = veh ? PosOf_560a(veh) : PosOf_560a(p);
    *out = *v;
    return out;
}

// the player's move speed (its vehicle's when in one)
// 0x560d60
CVector* FindPlayerSpeed(int player) {
    if (player < 0)
        player = gPlayerIndex;
    CPlayerPed* p = gPlayerInfos[player].m_ped;
    if ((p->m_nPedFlags & 0x100) && p->m_pVehicle)
        return &p->m_pVehicle->m_vecMoveSpeed;
    return &p->m_vecMoveSpeed;
}

// The vehicle of player i (current if < 0): ped (+0) whose flags +0x46c has 0x100 (in a vehicle)
// give its +0x58c; with b set the record's +0xb0 is preferred. NULL otherwise. Names from behaviour
// would need more evidence: placeholders.
// 0x560da0
CVehicle* FindPlayerVehicle(int i, bool b) {
    if (i < 0)
        i = gPlayerIndex;
    CPlayerPed* ped = gPlayerInfos[i].m_ped;
    if (!ped || !(ped->m_nPedFlags & 0x100))
        return 0;
    if (b && gPlayerInfos[i].m_pRemoteVehicle)
        return gPlayerInfos[i].m_pRemoteVehicle;
    return ped->m_pVehicle;
}

// Returns the player's current vehicle when occupied, otherwise the player ped.
// 0x560df0
CPhysical* Func_560df0_41e(int player) {
    if (player < 0)
        player = gPlayerIndex;
    CPlayerPed* ped = gPlayerInfos[player].m_ped;
    CVehicle* vehicle;
    if ((ped->m_nPedFlags & 0x100) && (vehicle = ped->m_pVehicle))
        return (CPhysical*)vehicle;
    return (CPhysical*)ped;
}

// the player's vehicle when its +0x590 type is 6, else 0
// 0x560e30
CVehicle* Func_560e30(int player) {
    unsigned char cur = gPlayerIndex;
    if (player < 0)
        player = cur;
    CPlayerPed* p = gPlayerInfos[player < 0 ? cur : player].m_ped;
    if (p && (p->m_nPedFlags & 0x100) && p->m_pVehicle) {
        p = gPlayerInfos[player < 0 ? cur : player].m_ped;
        CVehicle* v = p && (p->m_nPedFlags & 0x100) ? p->m_pVehicle : 0;
        if (v->m_nVehicleType == 6) {
            p = gPlayerInfos[player < 0 ? cur : player].m_ped;
            if (p && (p->m_nPedFlags & 0x100))
                return p->m_pVehicle;
        }
    }
    return 0;
}

// player's ped (player -1: the current player)
// 0x560ee0
CPlayerPed* FindPlayerPed(int player) {
    if (player < 0)
        player = gPlayerIndex;
    return gPlayerInfos[player].m_ped;
}

// ped (+4) of player i (current if < 0)
// 0x560f00
CWanted* FindPlayerWanted(int i) {
    if (i < 0)
        i = gPlayerIndex;
    return gPlayerInfos[i].m_PlayerData.m_pWanted;
}

extern char g_9e0c01; // 0x9e0c01
// the vehicle of the current player (inline FindPlayerVehicle(-1) pattern)
static inline CVehicle* CurrentPlayerVehicle_560f() {
    CPlayerPed* p = gPlayerInfos[gPlayerIndex].m_ped;
    return p && (p->m_nPedFlags & 0x100) ? p->m_pVehicle : 0;
}
// the placeable's position, inlined in the original (its matrix's, else the placement's)
static inline CVector* PositionOf(CPlaceable* e) {
    return e->m_matrix ? &e->m_matrix->pos : e->m_placement.GetPos();
}
// position of the record's +0xb0 entity, else the current player's vehicle, else player's ped
// 0x560f20
CVector* FindPlayerCoors_560f20(int player) {
    unsigned char cur = gPlayerIndex;
    if (player < 0)
        player = cur;
    if (g_9e0c01)
        return PositionOf(&gCamera);
    CPlaceable* e = gPlayerInfos[player].m_pRemoteVehicle;
    if (e)
        return PositionOf(e);
    CPlayerPed* p = gPlayerInfos[cur].m_ped;
    if (p && (p->m_nPedFlags & 0x100) && p->m_pVehicle)
        return PositionOf(gPlayerInfos[cur].m_ped->m_pVehicle);
    return PositionOf((CPlaceable*)gPlayerInfos[player].m_ped);
}


// 0x5610d0
float* Func_5610d0(float* out, int player) {
    *(CVector*)out = *FindPlayerCoors_560f20(player);
    TransformEntryExitPosition((CVector*)out);
    return out;
}

// the heading of the subject: its matrix's, else its placement's. Inlined at each of the three
// candidate sources: the original repeats this tail per source (three atan2 call sites).
static __forceinline float SubjectHeading_561100(CEntity* subject) {
    if (subject->m_matrix)
        return atan2f(-subject->m_matrix->up.x, subject->m_matrix->up.y);
    return subject->m_placement.heading;
}

// 0x561100
float Func_561100(int player) {
    CEntity* subject = (CEntity*)gPlayerInfos[player].m_pRemoteVehicle;
    if (subject)
        return SubjectHeading_561100(subject);
    int index = player < 0 ? gPlayerIndex : player;
    CPed* ped = (CPed*)gPlayerInfos[index].m_ped;
    subject = ped && (ped->m_nPedFlags & 0x100) ? (CEntity*)ped->m_pVehicle : 0;
    if (subject)
        return SubjectHeading_561100(subject);
    return SubjectHeading_561100((CEntity*)gPlayerInfos[player].m_ped);
}

// 0x560fe0
const CVector* FindMapPlayerPosition(int player) {
    if (g_9e0c01)
        return (gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos());
    CVehicle* entity = gPlayerInfos[player].m_pRemoteVehicle;
    if (entity)
        return MapEntityPosition((CPhysical*)entity);
    const int index = player < 0 ? gPlayerIndex : player;
    CPlayerPed* ped = gPlayerInfos[index].m_ped;
    if (ped && (ped->m_nPedFlags & 0x100)) {
        CVehicle* vehicle = ped->m_pVehicle;
        if (vehicle)
            return MapEntityPosition((CPhysical*)vehicle);
    }
    ped = gPlayerInfos[player].m_ped;
    return ped ? MapEntityPosition((CPhysical*)ped) : &gMapFallbackPosition;
}


// the aiming overlay: for each of 5 trail levels (colour halved per level) 3 rings x 4 sprites around the
// stored crosshair position; the trail arrays are [player][5] (time, y, x), shifted down each call
extern int gScreenH;              // 0xca3db4
void DrawSpriteRotated(float x, float y, float z, float w, float h, unsigned char r, unsigned char g,
                       unsigned char b, short intensity, float recipz, float angle, unsigned char a); // 0x754260
