#pragma once
// CAutoPilot: shared class of the units' copies CAutoPilot_41c7, CAutoPilot_42f (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
#include "Vector.h"
#include <string.h>
class CVehicle;
class CEntity;
struct CAutoPilotNodeAddress;
struct CAutoPilotNodeAddress {
    unsigned short m_wAreaId, m_wNodeId;
    unsigned Raw() const { unsigned v; memcpy(&v, this, 4); return v; }  // the address as the one dword the original copies and compares (area | node << 16), no pun
    void SetRaw(unsigned v) { memcpy(this, &v, 4); }
    int IsEqual(const void* o);      // 0x421a90 same (area, node) shorts
    int IsNotEqual(const void* o);   // 0x421ac0
    int IsLess(CAutoPilotNodeAddress* o);       // 0x421af0
    CVector ToVector(); // 0x421bd0 by value
    bool HasSameArea(const CAutoPilotNodeAddress& other) const; // 0x421b40
    bool HasDifferentArea(const CAutoPilotNodeAddress& other) const; // 0x421b60
}; // the POD form of the path node address (NodeAddress.h has a ctor: that one is returned by hidden pointer); CAutoPilot holds arrays of it
class CAutoPilot {
public:
    CAutoPilot(); // 0x710090
    void AdvanceRoute();      // 0x41c7a0  (from Collision/ColStore.cpp)
    void ModifySpeed(float s); // 0x41c7d0  (from Collision/ColStore.cpp)
    // Layout: CAutoPilot (size 0x98 = vehicle +0x390..+0x428); each offset below is
    // confirmed by the matched code that reads/writes it (CVehicle::pad_390/pad_3cc users, 0x41c7a0, 0x41c7d0, 0x710090 ctor).
    CAutoPilotNodeAddress m_currentAddress;        // +0x0 (area u16, node u16; area 0xffff = none)
    CAutoPilotNodeAddress m_startingRouteNode;     // +0x4
    CAutoPilotNodeAddress m_endingRouteNode;       // +0x8
    unsigned int field_c;                          // +0xc  link start time (gTimeMs, compared unsigned)
    int field_10;                                  // +0x10 link duration
    unsigned short m_nCurrentPathNodeInfo;         // +0x14 current path link
    unsigned short m_nNextPathNodeInfo;            // +0x16 next path link
    unsigned short m_nPreviousPathNodeInfo;        // +0x18
    char field_1a[2];                              // +0x1a
    unsigned m_nTimeToStartMission;                // +0x1c
    unsigned m_nTimeSwitchedToRealPhysics;         // +0x20
    signed char field_24;                          // +0x24
    signed char field_25;                          // +0x25
    signed char field_26;                          // +0x26
    signed char m_nCurrentLane;                    // +0x27 current lane
    signed char m_nNextLane;                       // +0x28 next lane
    unsigned char m_nCarDrivingStyle;              // +0x29
    unsigned char m_nCarMission;                   // +0x2a (0x3a: the swat rope task lets go, 0x681b50)
    unsigned char m_nTempAction;                   // +0x2b a temp action (0x66a250)
    unsigned m_nTempActionTime;                    // +0x2c its end time (0x66a250)
    unsigned m_LastUpdateTimeMs;                   // +0x30
    unsigned char m_ucTempActionMode;              // +0x34
    unsigned char m_ucCarMissionModeCounter;       // +0x35
    char field_36[2];                              // +0x36
    float m_speed;                                 // +0x38 cruise speed (the vehicle's "autopilot current speed")
    float m_fMaxTrafficSpeed;                      // +0x3c
    unsigned char m_nCruiseSpeed;                  // +0x40
    char field_41;                                 // +0x41
    char field_42[2];                              // +0x42
    float m_SpeedMult;                             // +0x44
    unsigned char m_ucHeliTargetDist;              // +0x48
    unsigned char m_ucHeliSpeedMult;               // +0x49
    char field_4a;                                 // +0x4a
    union {
        unsigned char m_nCarCtrlFlags; // +0x4b
        struct {
            unsigned char bHonkAtCar : 1;
            unsigned char bHonkAtPed : 1;
            unsigned char bAvoidLevelTransitions : 1;
            unsigned char bStayInFastLane : 1;
            unsigned char bStayInSlowLane : 1;
            unsigned char bDoTargetCatchupCheck : 1;
            unsigned char bCantGoAgainstTraffic : 1;
            unsigned char bHeliFollowTarget : 1;
        };
    };
    union {
        unsigned char m_nMovementFlags; // +0x4c
        struct {
            unsigned char bIsStopped : 1; // (cleared with bIsParked by the ctor, 0x710090)
            unsigned char bIsParked : 1;
        };
    };
    unsigned char m_nStraightLineDistance;         // +0x4d
    unsigned char m_ucCarFollowDist;               // +0x4e
    unsigned char m_ucHeliTargetDist2;             // +0x4f
    char field_50;                                 // +0x50
    char field_51;                                 // +0x51
    char field_52[10];                             // +0x52
    CVector m_vecDestinationCoors;                 // +0x5c
    CAutoPilotNodeAddress m_aPathFindNodesInfo[8]; // +0x68 route nodes
    short m_nPathFindNodesCount;                   // +0x88 route node count (signed: 0x41c7a0 compares it with a short)
    char field_8a[2];                              // +0x8a
    CEntity* m_TargetEntity;                       // +0x8c (the heli's police/ped mission stores a ped: Heli.cpp, Scripts/Brains.cpp "sic"; registered reference)
    void* m_ObstructingEntity;                     // +0x90
    signed char m_vehicleRecordingId;              // +0x94
    char m_bPlaneDogfightSomething;                // +0x95
    short field_96;                                // +0x96
};
typedef char CAutoPilot_size_check[sizeof(CAutoPilot) == 0x98 || sizeof(void*) != 4 ? 1 : -1];

// Defined in AutoPilot.cpp
float Sin(float a); // 0x41cb50 (out-of-line sin, AutoPilot.cpp)
float Cos(float a); // 0x41cb70 (out-of-line cos, AutoPilot.cpp)
unsigned GetTimeElapsedInMilliseconds(); // 0x41cbe0
float GetTimeStepOutOfLine(); // 0x41cc20 (returns gTimeStep, AutoPilot.cpp)
float RandomFloat(float lo, float hi); // 0x41cc40
// declared for the units that call them (tools/declhome.py --move)
void Func_41cac0();                             // 0x41cac0
void Func_41cad0();                          // 0x41cad0
unsigned char Func_41cae0(); // 0x41cae0 (returns false)
bool Func_41cb00(int model);                           // 0x41cb00 (always false)
