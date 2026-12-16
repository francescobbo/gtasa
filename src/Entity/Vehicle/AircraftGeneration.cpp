// Boundary: unproven: objmap low confidence (between CPlane and CQuadBike). Ambient plane / police helicopter
// generation (PlaneGeneration at 0x702200). Placeholder names; globals and layouts by offset.
#include <stdlib.h>
#include "RdataConsts.h"
#include "StreamingInfo_407.h"
#include "EventGroup.h"
#include "events/EventClasses.h"
#include <math.h>
#include "Vector.h"
#include "Common.h"
#include "Ped.h"
#include "PlayerPed.h"
#include "Vehicle.h"
#include "Plane.h"
#include "Automobile.h"
#include "Heli.h"
#include "PedIntelligence.h"
#include "ColSphere.h"
#include "PedGroup.h"
#include "Pools.h"
#include "Placeable.h"
#include "Physical.h"
#include "Timer.h"
#include "Zone.h"
#include "DataGlobalsC.h"
#include "World.h"
#include "Camera.h"
unsigned int CPlane::GenPlane_LastTimeGenerated; // 0xcb918c name: Android CPlane::GenPlane_LastTimeGenerated (data layout order)

int CPlane::GenPlane_Status; // 0xcb9188 (1: a model is chosen, create when loaded) name: Android CPlane::GenPlane_Status (data layout order)
int CPlane::GenPlane_ModelIndex; // 0xcb9184 name: Android CPlane::GenPlane_ModelIndex (data layout order)
extern char gCutsceneProcessing;                              // 0xbd6f3e
extern char gZoneGangStrengthSum; // 0xc98fcc
extern short gWeatherRegion;                       // 0xd0d064
int CountAircraft();                        // 0x7018c0
bool AreWeInNoPlaneZone();                                // 0x701910
bool AreWeInNoBigPlaneZone();                                // 0x701a30
bool Func_469de0();                                // 0x469de0
bool IsPlayerInSpecialArea();                      // 0x4449a0
void RequestModel(int id, int flags);       // 0x408b00

// creation callees
void FindPlaneCreationCoors_702(CVector* pos, CVector* dir, float* angle, float* speed, bool military); // 0x701f90
void JoinCarWithRoadSystem(CVehicle* v);            // 0x4314d0
void WorldAdd(CEntity* e);                        // 0x57c410
CVector* FindPlayerCoors(CVector* out, int n); // 0x560ce0
void SetModelIsDeletable(int id); // 0x40a060
void SetModelTxdIsDeletable(int id); // 0x40a0c0
static __forceinline CVector EntPos_702(CHeli* e) { return *(e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement); }

// 0x8a8c68 / 0x8a36c8 (military) or 0x8b0050 / 0x8a2454 (civil) are the scale / base floats
extern unsigned short gScanCode;                                                                         // 0xc100c0
void ClearScanCodes();                                                                                   // 0x57c660
float GetATanOfXY(float x, float y);                                                                     // 0x54cbd0
bool TestSphereSectorBuildings(int x, int y, void* unused, const float* sphere, void* a, void* b); // 0x419230 cdecl (the asm pushes the sphere three times)

// 0x701f90
void FindPlaneCreationCoors_702(CVector* pos, CVector* dir, float* angle, float* speed, bool military) {
    float* p = &pos->x;
    float* q = &dir->x;
    float scale = military ? 340.0f : 140.0f;
    float base = military ? 200.0f : 25.0f;
    for (int i = 0; i < 500; i += 10) {
        float t = (float)((double)(rand() % 360) * 3.1415927410125732 / 180.0);
        CVector buf1;
        CVector* src = FindPlayerCoors(&buf1, -1);
        p[0] = src->x;
        p[1] = src->y;
        p[2] = src->z;
        *speed = (float)(rand() & 0xf) + base + (float)i;
        p[0] += cos(t) * scale; // _CIcos
        float t2 = sin(t);      // _CIsin
        p[1] += t2 * scale;
        p[2] += *speed;
        CVector buf2;
        src = FindPlayerCoors(&buf2, -1);
        q[0] = src->x;
        q[1] = src->y;
        q[2] = src->z;
        float t3 = (float)((double)(rand() & 0x1f) + 20.0);
        float o0 = t3 * gCamera.m_cameraMatrix.up.x;
        float o1 = gCamera.m_cameraMatrix.up.y * t3;
        float o2 = t3 * gCamera.m_cameraMatrix.up.z;
        q[0] = q[0] + o0;
        q[1] = q[1] + o1;
        q[2] = q[2] + o2 + *speed;
        *angle = GetATanOfXY(q[0] - p[0], q[1] - p[1]);
        float d[3], far[3];
        for (int k = 0; k < 3; k++) {
            d[k] = q[k] - p[k];
            far[k] = q[k] + d[k];
        }
        if (gScanCode < 0xffff) {
            gScanCode++;
        } else {
            ClearScanCodes();
            gScanCode = 1;
        }
        CColSphere sphere;
        sphere.Set(15.0f, *pos, 0, 0, 0xff);
        if (IsLineOfSightClear(pos, (CVector*)far, 1, 0, 0, 0, 0, 0, 0)) {
            char b1[28];
            if (!TestSphereSectorBuildings((int)pos->x, (int)pos->y, b1, &sphere.m_center.x, &sphere, &sphere)) // 0x853e30 = _ftol
                break;
        }
    }
    *speed = (float)((double)*speed + 20.0);
    q[2] = (float)((double)q[2] + 20.0);
}

// player vehicle kind (0x70b040) 3 or 5
static __forceinline bool PlayerVehicleKind35_702() {
    if (!FindPlayerVehicle(-1, false))
        return false;
    if (FindPlayerVehicle(-1, false)->GetVehicleAppearance() == 3)
        return true;
    return FindPlayerVehicle(-1, false)->GetVehicleAppearance() == 5;
}

// every 32 frames: creates the chosen aircraft once its model is loaded, or chooses one: a police
// helicopter (497) / 520 for wanted levels, an ambient plane (476 512 511) in regions 0 / 4, 593 / 577
// in other regions (not when flying one, not in bad weather 0x13)
// 0x702200
void PlaneGeneration() {
    if ((CTimer::m_FrameCounter & 0x1f) != 0x1e || !CPlane::GenPlane_Active)
        return;
    int n = CountAircraft();
    if (CPlane::GenPlane_Status != 0) {
        if (CPlane::GenPlane_Status != 1)
            return;
        if (gStreamingInfo[CPlane::GenPlane_ModelIndex].loadState != 1) {
            RequestModel(CPlane::GenPlane_ModelIndex, 8);
            return;
        }
        CVector pos, dir;
        float angle, speed;
        if (CPlane::GenPlane_ModelIndex == 0x1f1) {
            FindPlaneCreationCoors_702(&pos, &dir, &angle, &speed, false);
            CHeli* h = new CHeli(CPlane::GenPlane_ModelIndex, 1);
            ((CPlaceable*)h)->SetPosnV(&pos);
            ((CAutomobile*)h)->SetAircraftHeading(angle);
            JoinCarWithRoadSystem(h);
            h->m_wheelSpeed[1] = 0.22f;
            h->m_typeStatus = ((char)h->m_typeStatus & 7) | 0x18;
            WorldAdd(h);
            h->field_9b4 = angle;
            h->m_autoPilot.m_nCarMission = 0x26;
            h->m_fMaxAltitude = speed;
            h->m_fMinAltitude = speed;
            float sy = (float)(sinf(angle) * 0.6666666865348816);
            float sx = (float)(cosf(angle) * 0.6666666865348816);
            ((CPhysical*)h)->SetMoveSpeed(sx, sy, 0.0f);
            h->m_vehicleLowerFlagBytes[0] |= 0x40;
            h->m_nExtendedRemovalRange = 0xff;
            h->m_autoPilot.m_nCruiseSpeed = 0x32;
            ((CVehicle*)h)->SetEngineOn(1);
            int r = rand() % 2;
            if (r == 0) {
                CVector pp;
                CVector* q = FindPlayerCoors(&pp, -1);
                CVector qv;
                qv.x = q->x;
                qv.y = q->y;
                qv.z = q->z;
                CVector e = EntPos_702(h);
                CEntity* t = (CEntity*)Func_57ff10(e.x, e.y, e.z, qv.x, qv.y, qv.z);
                if (t) {
                    h->m_autoPilot.m_TargetEntity = t;
                    h->m_autoPilot.m_nCarMission = 0x27;
                    t->RegisterReference(&h->m_autoPilot.m_TargetEntity);
                    h->field_988 |= 2;
                    h->m_autoPilot.m_nCarCtrlFlags |= 0xa0;
                }
            } else if (r == 1) {
                CVector pp;
                CVector* q = FindPlayerCoors(&pp, -1);
                CVector qv;
                qv.x = q->x;
                qv.y = q->y;
                qv.z = q->z;
                CVector e = EntPos_702(h);
                CEntity* t = (CEntity*)Func_580060(e.x, e.y, e.z, qv.x, qv.y, qv.z);
                if (t) {
                    h->m_autoPilot.m_nCarMission = 0x27;
                    h->m_autoPilot.m_TargetEntity = t;
                    t->RegisterReference(&h->m_autoPilot.m_TargetEntity);
                    h->field_988 |= 2;
                    h->m_autoPilot.m_nCarCtrlFlags |= 0xa0;
                    CPedGroup* g = FindPedGroupOf((CPed*)t);
                    if (g && g->field_2d0 != 1) {
                        CEventDanger ev((CEntity*)h, 200.0f);
                        ev.field_e = 0x5e1;
                        g->intel.AddEvent(&ev);
                    } else if (!((CPed*)t)->IsPlayer() && ((CPed*)t)->m_createdBy != 2 && ((CPed*)t)->m_pedType != 6) {
                        CEventDanger ev((CEntity*)h, 200.0f);
                        ev.field_e = 0x38f;
                        ((CPed*)t)->m_intelligence->GetEventGroup()->Add(&ev, false);
                    }
                }
            }
        } else {
            bool mil = CPlane::GenPlane_ModelIndex == 0x241 || CPlane::GenPlane_ModelIndex == 0x250;
            FindPlaneCreationCoors_702(&pos, &dir, &angle, &speed, mil);
            CPlane* pl = new CPlane(CPlane::GenPlane_ModelIndex, 1);
            ((CPlaceable*)pl)->SetPosnV(&pos);
            pl->m_planeCreationHeading = angle;
            ((CAutomobile*)pl)->SetAircraftHeading(angle);
            JoinCarWithRoadSystem(pl);
            pl->m_typeStatus = ((char)pl->m_typeStatus & 7) | 0x18;
            WorldAdd(pl);
            pl->field_9b4 = angle;
            pl->field_9b8 = angle;
            pl->m_autoPilot.m_nCarMission = 0x24;
            pl->m_maxAltitude = speed;
            pl->m_minAltitude = speed;
            float sy = (float)(sinf(angle) * 0.6666666865348816);
            float sx = (float)(cosf(angle) * 0.6666666865348816);
            ((CPhysical*)pl)->SetMoveSpeed(sx, sy, 0.0f);
            pl->m_vehicleLowerFlagBytes[0] |= 0x40;
            if (!mil && CPlane::GenPlane_ModelIndex != 0x208)
                pl->m_nExtendedRemovalRange = 0x96;
            else {
                pl->m_nExtendedRemovalRange = 0x168;
                if (mil)
                    pl->m_flags &= ~1u;
            }
            if (CPlane::GenPlane_ModelIndex == 0x208) {
                pl->m_autoPilot.m_nCarMission = 0x3b;
                pl->m_wMiscComponentAngle = 0;
            }
            pl->SetGearUp();
            ((CVehicle*)pl)->SetEngineOn(1);
            SetModelIsDeletable(CPlane::GenPlane_ModelIndex);
            SetModelTxdIsDeletable(CPlane::GenPlane_ModelIndex);
        }
        CPlane::GenPlane_LastTimeGenerated = gTimeMs;
        CPlane::GenPlane_Status = 0;
        return;
    }
    if (gCurrArea != 0 || n >= 5 || AreWeInNoPlaneZone() || gCutsceneProcessing) {
        CPlane::GenPlane_LastTimeGenerated = gTimeMs;
        return;
    }
    if (FindPlayerPed(-1)->GetWantedLevel() > 3 && FindPlayerVehicle(-1, false)) {
        int t = FindPlayerVehicle(-1, false)->m_nVehicleSubType;
        if ((t == 4 || FindPlayerVehicle(-1, false)->m_nVehicleSubType == 3) &&
            FindPlayerVehicle(-1, false)->m_modelIndex != 0x241 &&
            FindPlayerVehicle(-1, false)->m_modelIndex != 0x250 &&
            gTimeMs > CPlane::GenPlane_LastTimeGenerated + 60000) {
            int k = 0;
            for (int i = gVehiclePool->size; i != 0;) {
                i--;
                CVehiclePoolSlot* v = gVehiclePool->GetAt(i);
                if (v && (char)v->m_autoPilot.m_nCarMission == 0x3b)
                    k++;
            }
            if (k < 1 || (k < 2 && FindPlayerPed(-1)->GetWantedLevel() > 4)) {
                CPlane::GenPlane_ModelIndex = 0x208;
                CPlane::GenPlane_Status = 1;
            }
        }
    }
    if (n >= 1 || CPlane::GenPlane_Status != 0)
        return;
    if ((gWeatherRegion == 0 || gWeatherRegion == 4) && gOldWeather != 0x13 && gNewWeather != 0x13) {
        if (!PlayerVehicleKind35_702() && gTimeMs > CPlane::GenPlane_LastTimeGenerated + 120000) {
            switch (rand() & 7) {
                case 0:
                case 1:
                case 2:
                case 7:
                    CPlane::GenPlane_ModelIndex = 0x1dc;
                    CPlane::GenPlane_Status = 1;
                    return;
                case 3:
                case 4:
                    CPlane::GenPlane_ModelIndex = 0x200;
                    CPlane::GenPlane_Status = 1;
                    return;
                case 5:
                case 6:
                    CPlane::GenPlane_ModelIndex = 0x1ff;
            }
            CPlane::GenPlane_Status = 1;
            return;
        }
        if (CPlane::GenPlane_Status != 0)
            return;
    }
    if (gZoneGangStrengthSum) {
        if (!Func_469de0() && gTimeMs > CPlane::GenPlane_LastTimeGenerated + 350000) {
            CPlane::GenPlane_Status = 1;
            CPlane::GenPlane_ModelIndex = 0x1f1;
            return;
        }
        if (CPlane::GenPlane_Status != 0)
            return;
    }
    if (IsPlayerInSpecialArea()) {
        CPlane::GenPlane_Status = 1;
        CPlane::GenPlane_ModelIndex = 0x1f1;
        return;
    }
    if (CPlane::GenPlane_Status != 0 || gWeatherRegion == 0 || gWeatherRegion == 4 || gZoneGangStrengthSum ||
        gOldWeather == 0x13 || gNewWeather == 0x13 || gTimeMs <= CPlane::GenPlane_LastTimeGenerated + 200000 ||
        AreWeInNoBigPlaneZone() || PlayerVehicleKind35_702())
        return;
    if ((rand() & 1) == 0)
        CPlane::GenPlane_ModelIndex = 0x241;
    else {
        CPlane::GenPlane_ModelIndex = 0x250;
        CPlane::GenPlane_Status = 1;
        return;
    }
    CPlane::GenPlane_Status = 1;
}
