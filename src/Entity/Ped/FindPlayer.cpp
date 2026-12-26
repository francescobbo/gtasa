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
#include "CarCtrl.h"
#include "Crime.h"
#include "FindPlayer.h"
#include "Font.h"
#include "HudMessages.h"
#include "RwHelpers.h"
#include "SaveFiles.h"
#include "Sprite2d.h"
#include "SpriteDraw.h"
#include "Stats.h"
#include "Timer.h"
CVector gMapFallbackPosition; // 0xc0187c
class CEntity;
class CPed;
struct RwRect;
extern char gInvertControls;            // 0xc007a2
extern char gInvertControls;                    // 0xc007a2
void RwTextureDestroy(void* tex); // 0x828060
void RwTextureDestroy(void* t);               // 0x828060
class CVehicle;
class CObject;
// the aiming overlay: for each of 5 trail levels (colour halved per level) 3 rings x 4 sprites around the
// stored crosshair position; the trail arrays are [player][5] (time, y, x), shifted down each call

static const CVector* MapEntityPosition(CPhysical* entity) {
    CMatrixLink* matrix = entity->m_matrix;
    return matrix ? &matrix->pos : entity->m_placement.GetPos();
}

static inline CVector* PosOf_560a(CPlaceable* e) {
    return e->m_matrix ? &e->m_matrix->pos : e->m_placement.GetPos();
}

// The result buffer is independent of the source position. Keep the two copies in their
// branches so MSVC schedules the output pointer load before the first component.
// 0x560ce0
CVector* FindPlayerCoors(CVector* __restrict out, int player) {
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
    if (veh)
        *out = *PosOf_560a(veh);
    else
        *out = *PosOf_560a(p);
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
CPhysical* FindPlayerEntity(int player) {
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
CVector* FindPlayerCentreOfWorld(int player) {
    unsigned char cur = gPlayerIndex;
    if (player < 0)
        player = cur;
    if (g_9e0c01)
        return PositionOf(&gCamera);
    CPlaceable* e = gPlayerInfos[player].m_pRemoteVehicle;
    if (e)
        return PositionOf(e);
    if (FindPlayerVehicle(-1, false))
        return PositionOf(FindPlayerVehicle(-1, false));
    return PositionOf((CPlaceable*)gPlayerInfos[player].m_ped);
}


// 0x5610d0
float* Func_5610d0(float* out, int player) {
    *(CVector*)out = *FindPlayerCentreOfWorld(player);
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
