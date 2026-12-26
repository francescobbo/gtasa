// Boundary: unproven: objmap low confidence; split by CStuckCarCheck and CUpsideDownCarCheck (mangled names).
#include "PlayerInfo.h"
#include "Common.h"
#include "Pad.h"
#include "ScriptParam.h"
#include "RunningScript.h"
#include "Matrix.h"
#include "UpsideDownCarCheck.h"
#include "StuckCarCheck.h"
#include "StaticObjects.h"
#include "PedGroupMembers.h"
#include "PedGroup.h"
#include "StreamedScripts.h"
#include "Camera.h"
#include "Vehicle.h"
#include "Automobile.h"
#include "Bike.h"
#include "Physical.h"
#include "Ped.h"
#include <math.h>
#include <string.h>
#include "tasks/TaskSimpleClasses.h"
#include "Vector.h"
#include "BaseModelInfo.h"
#include "ColModel.h"
#include "Object.h"
#include "Timer.h"
#include "TxdPool.h"
#include "MenuMgr.h"
#include "PathFind.h"
#include "DataGlobalsC.h"
#include "Pools.h"
#include "DecisionMakers.h"
#include "MissionCleanup.h"
#include "RGBA.h"
#include "Rect.h"
#include "Sprite2d.h"
#include "TheScriptsData.h"
#include "ColStore.h"
#include "EntryExitManager.h"
#include "IplStore.h"
#include "PathSteering.h"
#include "TheScripts.h"
#include "TxdStore.h"
#include "World.h"
#include "Decision.h"
#include "ScriptManager.h"
#include "TaskComplexUseMobilePhone.h"
// 0x468550-0x46ad39: trivial functions.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.





// ---- decision makers singleton (0xc97e78, see 0x5dcab0)






// vehicle from a pool handle (index << 8 | generation), or 0
static CVehicle* GetVehicle_46a(int h) {
    int i = h >> 8;
    if ((char)gVehiclePool->GetFlagsByte(i) != (char)h)
        return 0;
    return &gVehiclePool->objects[i];
}
static CVector* EntityPos_46a(CEntity* e) {
    return e->m_matrix ? &e->m_matrix->pos : e->m_placement.GetPos();
}

// Check the vehicle's up vector and number of wheels on the ground.
// 0x468750
bool CUpsideDownCarCheck::IsCarUpsideDown(CVehicle* veh) {
    unsigned int wheels = 0;
    if (veh->m_nVehicleType == 0)
        wheels = ((CAutomobile*)veh)->m_nNumContactWheels;
    else if (veh->m_nVehicleType == 9)
        wheels = ((CBike*)veh)->m_nNoOfContactWheels;
    CMatrix* m = veh->m_matrix;
    if ((m->at.z < 0.3f && wheels < 4) || m->at.z < 0.0f) {
        if (veh->CanPedStepOutCar(0))
            return true;
    }
    return false;
}

// 0x4687f0
void CUpsideDownCarCheck::Add(int handle) {
    unsigned short i;
    for (i = 0; i < 6; ++i)
        if (m_aUpsideDownCars[i].m_nHandle < 0)
            break;

    if (i < 6) {
        UpsideDownCar* entry = &m_aUpsideDownCars[i];
        entry->m_nHandle = handle;
        entry->m_nTime = 0;
    }
}

// 0x468830
void CUpsideDownCarCheck::Remove(int handle) {
    UpsideDownCar* entry = m_aUpsideDownCars;
    int i = 6;
    do {
        if (entry->m_nHandle == handle) {
            entry->m_nHandle = -1;
            entry->m_nTime = 0;
        }
        entry++;
    } while (--i);
}

// 0x468860
char CUpsideDownCarCheck::HasBeenUpsideDown(int handle) {
    for (unsigned short i = 0; i < 6; ++i)
        if (m_aUpsideDownCars[i].m_nHandle == handle)
            return m_aUpsideDownCars[i].m_nTime > 2000;
    return 0;
}


// 0x4688a0
tStuckCar* CStuckCarCheck::ResetArrayElement(unsigned short index) {
    tStuckCar* e = &m_aStuckCars[index];
    e->m_CarHandle = -1;
    e->m_LastPos = CVector(-5000.0f, -5000.0f, -5000.0f);
    e->m_LastChecked = -1;
    e->m_StuckRadius = 0.0f;
    e->m_CheckTime = 0;
    e->m_CarStuck = 0;
    e->m_WarpCar = 0;
    e->m_WarpIfStuck = 0;
    e->m_WarpIfFlipped = 0;
    e->m_WarpIfInWater = 0;
    e->m_NumberOfNodesToCheck = 0;
    return e;
}

// 0x468900
void CStuckCarCheck::Init() {
    unsigned short i;
    for (i = 0; i < 16; i++)
        ResetArrayElement(i);
}

// 0x468960
bool CStuckCarCheck::AttemptToWarpVehicle(CVehicle* v,CVector* pos, float heading) {
    if (!gCamera.IsSphereVisibleM(pos, 4.0f, &gCamera.m_matInverse)) {
        if (gCamera.m_bMirrorActive != 0 && gCamera.IsSphereVisibleM(pos, 4.0f, &gCamera.m_matMirrorInverse))
            return false;
        CVector maxPos;
        maxPos.x = pos->x + 4.0;
        maxPos.y = pos->y + 4.0;
        maxPos.z = pos->z + 4.0;
        CVector minPos = CVector(pos->x - 4.0, pos->y - 4.0, pos->z - 4.0);
        short count;
        Func_5825a0(&minPos, &maxPos, &count, 2, 0, 1, 1, 1);
        if (count == 0) {
            SetCarCoordinates(v, pos->x, pos->y, pos->z, 1, 1);
            float angle = (float)(heading * 3.1415927410125732 / 180.0);
            CMatrix* mat = v->m_matrix;
            if (mat)
                mat->SetRotateZOnly(angle);
            else
                v->m_placement.heading = angle;
            return true;
        }
    }
    return false;
}

// 0x468a80
void CStuckCarCheck::RemoveCarFromCheck(int handle) {
    unsigned short i; // a 16-bit counter and the inline reset
    for (i = 0; i < 16; i++) {
        if (m_aStuckCars[i].m_CarHandle == handle)
            ResetArrayElement(i);
    }
}

// 0x468af0
char CStuckCarCheck::HasCarBeenStuckForAWhile(int handle) {
    for (unsigned short i = 0; i < 16; ++i)
        if (m_aStuckCars[i].m_CarHandle == handle)
            return m_aStuckCars[i].m_CarStuck != 0;
    return 0;
}

// 0x468b30
void CStuckCarCheck::ClearStuckFlagForCar(int handle) {
    tStuckCar* entry = m_aStuckCars;
    int i = 16;
    do {
        if (entry->m_CarHandle == handle)
            entry->m_CarStuck = 0;
        entry++;
    } while (--i);
}

// 0x468b60
char CStuckCarCheck::IsCarInStuckCarArray(int handle) {
    for (unsigned short i = 0; i < 16; ++i)
        if (m_aStuckCars[i].m_CarHandle == handle)
            return 1;
    return 0;
}

// 0x46a650
bool CUpsideDownCarCheck::IsCarUpsideDownByHandle_46a650(int handle) {
    return IsCarUpsideDown((CVehicle*)gVehiclePool->GetAtRef(handle));
}

// upside-down car check (6 slots {vehicle handle, ms}): timer runs while the car is upside down
// 0x46a690
void CUpsideDownCarCheck::UpdateTimers() {
    unsigned ms = (unsigned)(gTimeStep / 50.0 * 1000.0);
    UpsideDownCar* e = m_aUpsideDownCars;
    for (int k = 6; k != 0; k--, e++) {
        CVehicle* v = GetVehicle_46a(e->m_nHandle);
        if (!v) {
            e->m_nHandle = -1;
            e->m_nTime = 0;
            continue;
        }
        int type = v->m_nVehicleType;
        unsigned wheels = 0;
        if (type == 0)
            wheels = ((CAutomobile*)v)->m_nNumContactWheels; // type 0: car
        else if (type == 9)
            wheels = ((CBike*)v)->m_nNoOfContactWheels; // type 9: bike
        float upZ = v->m_matrix->at.z; // +0x28: at.z, as the original reads it
        if (((0.3f <= upZ || wheels >= 4) && upZ >= 0.0f) || !v->CanPedStepOutCar(0))
            e->m_nTime = 0;
        else
            e->m_nTime += ms;
    }
}
// stuck car check, 16 slots (0x24): vehicle handle, last position / time, radius, interval, stuck,
// warp flags (when stuck / upside down / in water) and path-node attempts; stuck cars off screen are
// warped to a road node
// 0x46a790
void CStuckCarCheck::Process() {
    unsigned now = gTimeMs;
    CVector diff;
    CVector pos;
    float heading;
    for (unsigned k = 0; k < 0x10; k++) {
        tStuckCar* e = &m_aStuckCars[k];
        int h = e->m_CarHandle;
        if (h < 0)
            continue;
        CVehicle* v = (CVehicle*)gVehiclePool->GetAtRef(h);
        if (v) {
            if (v->m_driver) {
                if (now > e->m_CheckTime + e->m_LastChecked) {
                    CVector* p = EntityPos_46a(v);
                    diff = *p - e->m_LastPos;
                    float d = diff.Magnitude();
                    if (d < e->m_StuckRadius)
                        e->m_CarStuck = 1;
                    else
                        e->m_CarStuck = 0;
                    e->m_LastPos = *p;
                    e->m_LastChecked = now;
                }
                if (!e->m_WarpCar)
                    continue;
                bool warp = false;
                if (e->m_WarpIfStuck && e->m_CarStuck)
                    warp = true;
                if (e->m_WarpIfFlipped && gScrB.IsCarUpsideDown(v))
                    warp = true;
                if (!(e->m_WarpIfInWater && (v->m_physicalFlags & 0x100)) && !warp)
                    continue;
                float r = gModelInfos[v->m_modelIndex]->m_pColModel->m_boundSphere.m_radius;
                CVector c;
                if (gCamera.IsSphereVisible(((CEntity*)v)->GetBoundCentre(&c), r))
                    continue;
                signed char tries = e->m_NumberOfNodesToCheck;
                if (tries < 0) {
                    CAutoPilotNodeAddress oldNode = v->m_autoPilot.m_currentAddress;
                    CAutoPilotNodeAddress newNode = v->m_autoPilot.m_startingRouteNode;
                    unsigned char found;
                    CVector t;
                    // Both path queries return their own output slot. Mark it disjoint from pos
                    // so MSVC loads all three components before the first store, as in Steam.
                    const CVector* __restrict value = gPaths.Func_4542d0(&t, oldNode.Raw(), newNode.Raw(), &heading, &found);
                    pos = *value;
                    if (found)
                        AttemptToWarpVehicle(v, &pos, heading);
                    continue;
                }
                unsigned char n = 0;
                bool done = false;
                // The separate entry guard keeps the original register order at the loop test.
                if (tries > 0) {
                    do {
                        if (done)
                            break;
                        unsigned result;
                        CVector t;
                        bool ok;
                        unsigned node = *gPaths.Func_4533f0(&result, *v->GetPosition(), 0, 999999.875f, 0, 1, n, 0, 0, 0);
                        const CVector* __restrict value = gPaths.NodeCoors_454110(&t, node, &ok);
                        pos = *value;
                        if (ok) {
                            heading = gPaths.NodeHeading(node);
                            if (AttemptToWarpVehicle(v, &pos, heading))
                                done = true;
                            else
                                ++n;
                        } else {
                            ++n;
                        }
                    } while (n < e->m_NumberOfNodesToCheck);
                }
            } else {
                e->m_LastPos = *EntityPos_46a(v);
                e->m_LastChecked = now;
            }
        } else {
            ResetArrayElement((unsigned short)k);
        }
    }
}

// 0x46aad0
void CStuckCarCheck::AddCarToCheck(int handle, float minDist, unsigned int time, char a5, char a6, char a7, char a8, signed char a9) {
    CVehicle* v = GetVehicle_46a(handle);
    if (!v)
        return;
    unsigned short i;
    for (i = 0; i < 16; i++)
        if (m_aStuckCars[i].m_CarHandle < 0)
            break;
    if (i < 16) {
        tStuckCar* entry = &m_aStuckCars[i];
        entry->m_CarHandle = handle;
        CVector* pos = EntityPos_46a((CEntity*)v);
        entry->m_LastPos = *pos;
        entry->m_LastChecked = gTimeMs;
        entry->m_StuckRadius = minDist;
        entry->m_CheckTime = time;
        entry->m_CarStuck = 0;
        entry->m_WarpCar = a5;
        entry->m_WarpIfStuck = a6;
        entry->m_WarpIfFlipped = a7;
        entry->m_WarpIfInWater = a8;
        entry->m_NumberOfNodesToCheck = a9;
    }
}
