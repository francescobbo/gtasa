// Boundary: unproven: objmap low confidence; CAutoPilot (AdvanceRoute, ModifySpeed) with CPathFind and small vehicle helpers.

#include "Common.h"
#include <stdlib.h>
#include "Maths.h"
#include "ColDef.h"
#include "ColPool.h"
#include "ColTrianglePlane.h"
#include "CompressedVector.h"
#include "DataGlobals.h"
#include "RdataConsts.h"
#include "Matrix.h"
#include "Placeable.h"
#include "TrainNode.h"
#include "tasks/TaskSimpleClasses.h"
#include "DraftArg.h"
#include "tasks/TaskComplexClasses.h"
#include "Ped.h"
#include "PlayerPed.h"
#include "Wanted.h"
#include <new>
#include "PedIntelligence.h"
#include "AutoPilot.h"
#include "MenuMgr.h"
#include "CarPathLink.h"
#include "QuadTreeNode.h"
#include "Vehicle.h"
#include "EventGroup.h"
#include "Camera.h"
#include "Entity.h"
#include "Timer.h"
#include "Vector.h"
#include "Vector2D.h"
#include "PathNode.h"
#include <math.h>
#include <windows.h>
#include <string.h>
#include <stdio.h>
#include "Pool.h"
#include "StreamingInfo_407.h"
#include "ColModel.h"
#include "Task.h"
#include "events/EventClasses.h"
#include "BaseModelInfo.h"
#include "VehicleModelInfo.h"
#include "Zone.h"
#include "MissionCleanup.h"
#include "DataGlobalsC.h"
#include "Pools.h"
#include "PathFind.h"
#include "UnidentifiedObjects.h"
#include "ControllerCameraDrafts.h"
float PathLengthEstimate(const float* p, const float* q, float ax, float ay, float dx, float dy); // 0x43ef00

extern float gFarClip; // 0xccef28 : y range of the view
extern float gNearClip; // 0xccef2c : y range of the view
bool ColAccelIsCached(); // 0x5cd100

// 0x41c750
bool CPathFind::Func_41c750(unsigned short link) {
    return m_pPathNodes[link >> 10] != 0;
}

// 0x41c770
CCarPathLink* CPathFind::Func_41c770(unsigned short link) {
    return m_pNaviNodes[link >> 10] + (link & 0x3ff);
}

// 0x41c7a0
void CAutoPilot::AdvanceRoute() {
    short& count = this->m_nPathFindNodesCount;
    --count;
    for (short i = 0; i < count; ++i)
        m_aPathFindNodesInfo[i] = m_aPathFindNodesInfo[i + 1];
}

// a new cruise speed (+0x38, at least 0.01) keeps the progress along the current link: the link time (+0x10)
// is recomputed from the lane positions on the two navi nodes (+0x14 / +0x16) and the start (+0xc) moved
// 0x41c7d0
void CAutoPilot::ModifySpeed(float s) {
    if (s <= 0.0099999998f)
        s = 0.0099999998f;
    float progress = (float)(unsigned)(gTimeMs - this->field_c) / (float)this->field_10;
    unsigned short n1a = this->m_nCurrentPathNodeInfo;
    this->m_speed = s;
    if (!gPaths.m_pPathNodes[n1a >> 10])
        return;
    unsigned short n2a = this->m_nNextPathNodeInfo;
    if (!gPaths.m_pPathNodes[n2a >> 10])
        return;
    CCarPathLink* n1 = gPaths.m_pNaviNodes[n1a >> 10] + (n1a & 0x3ff);
    CCarPathLink* n2 = gPaths.m_pNaviNodes[n2a >> 10] + (n2a & 0x3ff);
    float k = (float)0.009999999776482582;
    float d1x = (signed char)(char)n1->dirX * k * (signed char)field_25, d1y = (signed char)(char)n1->dirY * k * (signed char)field_25;
    float d2x = (signed char)(char)n2->dirX * k * (signed char)field_26, d2y = (signed char)field_26 * (signed char)(char)n2->dirY * k;
    float l1 = (float)(((signed char)m_nCurrentLane + n1->OneWayLaneOffset()) * 5.400000095367432);
    float l2 = (float)(((signed char)m_nNextLane + n2->OneWayLaneOffset()) * 5.400000095367432);
    float p2[3], p1[3];
    p2[0] = l2 * d2y + (float)(n2->x * 0.125);
    p2[1] = (float)(n2->y * 0.125) - d2x * l2;
    p2[2] = 0.0f;
    p1[0] = l1 * d1y + (float)(n1->x * 0.125);
    p1[1] = (float)(n1->y * 0.125) - d1x * l1;
    p1[2] = 0.0f;
    float len = PathLengthEstimate(p1, p2, (signed char)field_25 * (signed char)(char)n1->dirX * k, (signed char)(char)n1->dirY * k * (signed char)field_25,
                                   (signed char)(char)n2->dirX * k * (signed char)field_26, (signed char)(char)n2->dirY * k * (signed char)field_26);
    int t = (int)(1000.0 / this->m_speed * len);
    this->field_10 = t;
    this->field_c = (int)((float)(unsigned)gTimeMs - (float)t * progress);
}

// empty in the shipped game
// 0x41cac0
void Func_41cac0() {}

// 0x41cad0
void Func_41cad0() {}

// 0x41cae0
unsigned char Func_41cae0() {
    return 0;
}

// always false in the shipped game (0x5626e0 asks it about the model of a vehicle's +0x48c entity)
// 0x41cb00
bool Func_41cb00(int model) { return false; }

// 0x41cb10
float Func_41cb10(float arg0) {
    // The original instruction stream and referenced addresses are the same at 0x41cb70.
    return cos(arg0); // the original has its own copy of 0x41cb70 here
}

// 0x41cb30
float Func_41cb30(float arg0) {
    // The original instruction stream and referenced addresses are the same at 0x41cb50.
    return sin(arg0); // the original has its own copy of 0x41cb50 here
}

// 0x41cb50
float Sin_41cb50(float a) { return sin(a); }

// 0x41cb70
float Cos_41cb70(float a) { return cos(a); }

// 0x41cb90
CVector* CMatrix::Func_41cb90() { return &right; }

// 0x41cba0
// out-of-line copy of an inline accessor (used by unoptimised code): &up of a matrix
CVector* CMatrix::Func_41cba0() { return &up; }

extern float gTimeStep; // 0xc0fd50

// 0x41cbb0
void CEntity::Func_41cbb0(char status) { m_typeStatus = status * '\b' | m_typeStatus & 7; }

// the time step in ms
// 0x41cbe0
unsigned Func_41cbe0() { return (unsigned)(gTimeStep / 50.0 * 1000.0); }

// 0x41cc20
float GetTimeStep_41cc20() { return gTimeStep; }

// 0x41cc30
// out-of-line copy of an inline accessor (used by unoptimised code): the raw m_matrix field
CMatrixLink* CPlaceable::Func_41cc30() { return m_matrix; }

// a random float in [lo, hi) from rand() / 32767 (the ecx argument is unused); class unknown
// 0x41cc40
float RandomFloat(float lo, float hi) {
    float r = rand() / 32767.0;
    return (hi - lo) * r + lo;
}

// 0x41cc80
void CVehicle::Func_41cc80(float v) { m_steerAngle = v; }

// 0x41cc90
void CVehicle::Func_41cc90(char param_2) {
    if ((this->m_vehicleLowerFlagBytes[1] & 2) == 0) {
        this->m_vehicleFlagBytes[0] =
            this->m_vehicleFlagBytes[0] ^ (param_2 << 4 ^ this->m_vehicleFlagBytes[0]) & 0x10;
        return;
    }
    this->m_vehicleFlagBytes[0] = this->m_vehicleFlagBytes[0] & 0xef;
    return;
}

// the int at +0x2c of the object behind the ped's +0x480 pointer (the player's wanted level; reads address
// 0x2c when there is none, sic)
// 0x41cd20
int CPed::GetWantedLevel() {
    CWanted* w = m_playerData ? m_playerData->m_pWanted : 0;
    return w->m_WantedLevel;
}
