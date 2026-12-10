// Boundary: unproven: objmap low confidence; path-find nodes (CAutoPilotNodeAddress, CPathNode, CPathFind) with camera/timer/vector helpers.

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
float Func_634b00(float a0, float a1); // 0x634b00

extern float gFarClip; // 0xccef28 : y range of the view
extern float gNearClip; // 0xccef2c : y range of the view
bool ColAccelIsCached(); // 0x5cd100

// Empty: a debug printf compiled out (callers pass format strings and arguments).
// resolved from the original unit (declarations of names used by this file)
float Func_634b00(float a0, float a1); // 0x634b00

// 0x421900
void Func_421900(const char* fmt, ...) {}

// 0x421910
float Func_421910(float a) { return atanf(a); } // calls __CIatan (0x854700), same body as 0x4218c0

// 0x421930
float Func_421930(float arg0, float arg1) {
    // atan2 inline: the original calls the CRT atan2 directly here (0x634b00 is the same code as a separate function)
    return atan2(arg0, arg1);
}

// 0x421950
float Max(float a, float b) {
    if (a > b)
        return a;
    return b;
}

// 0x421990
void Func_421990(float* param_1, float* param_2) {
    *param_1 = -*param_2;
    param_1[1] = -param_2[1];
    param_1[2] = -param_2[2];
    return;
}

// 0x4219c0
void CBulkView_41b0e0::Func_4219c0(unsigned int param_2, unsigned int param_3) {
    field_0 = param_2;
    field_4 = param_3;
    return;
}

// 0x4219e0
float CVector2D::Magnitude() { return sqrtf(x * x + y * y); }

// 0x421a50
void CNodeAddress::Func_421a50(unsigned short area, unsigned short node) {
    m_wAreaId = area;
    m_wNodeId = node;
}

// the (area, node) pair methods of CAutoPilotNodeAddress (declared in AutoPilot.h)
// 0x421a90
int CAutoPilotNodeAddress::IsEqual(const void* p) {
    const CAutoPilotNodeAddress* o = (const CAutoPilotNodeAddress*)p;
    if ((short)m_wAreaId == (short)o->m_wAreaId && (short)m_wNodeId == (short)o->m_wNodeId)
        return 1;
    return 0;
}

// 0x421ac0
int CAutoPilotNodeAddress::IsNotEqual(const void* p) {
    const CAutoPilotNodeAddress* o = (const CAutoPilotNodeAddress*)p;
    if ((short)m_wAreaId == (short)o->m_wAreaId && (short)m_wNodeId == (short)o->m_wNodeId)
        return 0;
    return 1;
}

// lexicographic less-than on the two unsigned shorts
// 0x421af0
int CAutoPilotNodeAddress::IsLess(CAutoPilotNodeAddress* p) {
    const CAutoPilotNodeAddress* o = (const CAutoPilotNodeAddress*)p;
    if (m_wAreaId >= (unsigned short)o->m_wAreaId && (m_wAreaId != (unsigned short)o->m_wAreaId || m_wNodeId >= (unsigned short)o->m_wNodeId))
        return 0;
    return 1;
}

// 0x421b40
unsigned short CAutoPilotNodeAddress::Func_421b40(const CAutoPilotNodeAddress* o) {
    return ((unsigned short)(((unsigned short)(unsigned char)((char)(m_wAreaId >> 8)) << 8) | (unsigned char)(m_wAreaId == o->m_wAreaId)));
}

// 0x421b60
unsigned short CAutoPilotNodeAddress::Func_421b60(const CAutoPilotNodeAddress* o) {
    return ((unsigned short)(((unsigned short)(unsigned char)((char)(m_wAreaId >> 8)) << 8) | (unsigned char)(m_wAreaId != o->m_wAreaId)));
}

// 0x421b80
CVector CPathNode::GetPos() {
    CVector v;
    v.x = field_8 * 0.125;
    v.y = field_a * 0.125;
    v.z = field_c * 0.125;
    return v;
}

// the pair as a position (1/8 units), z 0
// 0x421bd0
CVector* CAutoPilotNodeAddress::ToVector(CVector* out) {
    out->x = (short)m_wAreaId * 0.125;
    out->y = (short)m_wNodeId * 0.125;
    out->z = 0.0f;
    return out;
}

// 0x421c10
bool CPathFind::IsAreaNodesAvailable(CNodeAddress node) {
    return m_pPathNodes[node.m_wAreaId] != 0;
}

// 0x421c30
CPathNode* CPathFind::GetPathNode(CNodeAddress address) {
    return m_pPathNodes[address.m_wAreaId] + address.m_wNodeId;
}

// 0x421c60
void Func_421c60(int a0) { srand(a0); }

// 0x421c80 target: ?Set@CVector@@QAEXMMM@Z

// the pitch of the matrix: atan2(right.z, |(right.x, right.y)|), negated when at.z < 0 (name unknown)
// 0x421ca0
float CPlaceable::Func_421ca0() {
    CMatrixLink* p = m_matrix;
    if (p) {
        float t = sqrt(p->right.x * p->right.x + p->right.y * p->right.y);
        if (p->at.z < 0.0f) t *= -1.0; // sic: double constant (0x8a1df8), kept as a multiply
        return atan2(p->right.z, t);
    }
    return 0.0f;
}

// 0x421d10
void CPlaceable::SetPosn(float x, float y, float z) {
    float* p = m_matrix ? &m_matrix->pos.x : &m_placement.x;
    p[0] = x;
    p[1] = y;
    p[2] = z;
}

void* RwV3dTransformPoints(CVector* out, const CVector* in, int n, const void* m); // 0x8225a0 (RenderWare)

// 0x421d50
long double Func_421d50() {
    return (long double)(gTimeStep / (float)50.0);
}

// the sphere (centre in world, transformed by the rw matrix into view space) is inside the view
// frustum: y range, then the four side planes (normals at +0xb24.. of the camera)
// 0x421df0
bool CCamera::IsSphereVisibleM(CVector* c, float r, void* m) {
    CVector p;
    p.x = c->x;
    p.y = c->y;
    p.z = c->z;
    RwV3dTransformPoints(&p, &p, 1, m);
    if (!(p.y + r >= gNearClip))
        return false;
    if (p.y - r > gFarClip)
        return false;
    float* n = &m_avecFrustumNormals[0].x;
    if (r < n[1] * p.y + p.x * n[0])
        return false;
    if (!(p.x * n[3] + n[4] * p.y <= r))
        return false;
    if (p.z * n[8] + n[7] * p.y > r)
        return false;
    if (!(r >= p.z * n[11] + n[10] * p.y))
        return false;
    return true;
}

// the sphere is visible through the camera's main view matrix (+0xa4c) or, when +0x970 is set, the
// second one (+0xa94)
// 0x421f00
bool CCamera::IsSphereVisible(CVector* c, float r) {
    if (IsSphereVisibleM(c, r, &field_a4c))
        return true;
    if (m_bMirrorActive)
        return IsSphereVisibleM(c, r, &field_a94);
    return false;
}

// 0x421f70
void CPhysical::Func_421f70(const CVector* v) { m_vecMoveSpeed = *v; }

// 0x421f90
void CVehicle::Func_421f90(char v) {
    m_vehicleFlagBytes[0] = m_vehicleFlagBytes[0] ^ (v << 5 ^ m_vehicleFlagBytes[0]) & 0x20;
}

// 0x421fc0
void CVehicle::Func_421fc0(float v) { m_gasPedal = v; }

// 0x421fd0
void CVehicle::Func_421fd0(float v) { m_brakePedal = v; }

// 0x421fe0
void CBulkView_41b0e0::Func_421fe0(unsigned int param_2, unsigned int param_3) {
    field_0 = param_2;
    field_4 = param_3;
    this->field_8 = 1;
    return;
}

// a timer (start +0, duration +4, running +8, restart pending +9): started now when pending; true once over
// 0x422000
bool CTimer::IsOutOfTime() {
    if (!set)
        return false;
    if (reset) {
        start = gTimeMs;
        reset = 0;
    }
    return start + length <= gTimeMs;
}

// 0x422030
void CBulkView_41b0e0::Func_422030(unsigned short param_2) {
    this->field_e = param_2;
    return;
}

// Small out-of-line accessors recovered from retail; original owning type is unestablished.
extern float gNearClip; // 0xccef2c
// 0x421d70
float Func_421d70() { return gNearClip; }

extern float gFarClip; // 0xccef28
// 0x421d80
float Func_421d80() { return gFarClip; }


// Retail leaf entries return incoming ECX without accessing storage. The owning
// types are unestablished; fastcall adapters preserve the observed x86 ABI.
// 0x421970
void* __fastcall Func_421970(void* self) { return self; }
