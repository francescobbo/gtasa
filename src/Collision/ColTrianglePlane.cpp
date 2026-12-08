// Boundary: unproven: objmap low confidence; CColTrianglePlane::Set, shared-collision free, CTrainNode accessors. Name by class.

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

extern float gFarClip; // 0xccef28 : y range of the view
extern float gNearClip; // 0xccef2c : y range of the view
bool ColAccelIsCached(); // 0x5cd100

// triangle plane (10 bytes), CColData::m_pTrianglePlanes (+0x1c)
// the triangle's plane: normal (shorts of 1/4096) of (c - a) x (b - a), distance (short of 1/128) and the
// projection axis for the 2D inside tests (0/1 x, 2/3 y, 4/5 z by the largest component and its sign)
// 0x41c350
void CColTrianglePlane::Set(const CCompressedVector* verts, const CColTriangle* tri) {
    const CCompressedVector* va = verts + tri->m_vertices[0];
    const CCompressedVector* vb = verts + tri->m_vertices[1];
    const CCompressedVector* vc = verts + tri->m_vertices[2];
    float s = 0.0078125;
    CVector a, b, c;
    a.x = va->x * s;
    a.y = va->y * s;
    a.z = va->z * s;
    b.x = vb->x * s;
    b.y = vb->y * s;
    b.z = vb->z * s;
    c.x = vc->x * s;
    c.y = vc->y * s;
    c.z = vc->z * s;
    CVector ab, ac;
    ab.x = b.x - a.x;
    ab.y = b.y - a.y;
    ab.z = b.z - a.z;
    ac.x = c.x - a.x;
    ac.y = c.y - a.y;
    ac.z = c.z - a.z;
    CVector t, n;
    n = *CrossProduct(&t, &ac, &ab);
    n.Normalise();
    normalX = (short)(n.x * 4096.0);
    normalY = (short)(n.y * 4096.0);
    normalZ = (short)(n.z * 4096.0);
    n.x = normalX * 0.000244140625;
    n.y = normalY * 0.000244140625;
    n.z = normalZ * 0.000244140625;
    float d = a.z * n.z + a.y * n.y + a.x * n.x;
    dist = (short)(d * 128.0);
    float ax = fabs(n.x), ay = fabs(n.y), az = fabs(n.z);
    if (ay < ax && az < ax)
        axis = n.x <= 0.0f ? 1 : 0;
    else if (ay <= az)
        axis = n.z <= 0.0f ? 5 : 4;
    else
        axis = n.y <= 0.0f ? 3 : 2;
}

float PathLengthEstimate(const float* p, const float* q, float ax, float ay, float dx, float dy); // 0x43ef00

// 0x41c650
void FreeSharedCollision() {
    gColModel_9e057c.RemoveCollisionVolumes();
    gColModel_9e0970.RemoveCollisionVolumes();
    gColModel_9e09a0.RemoveCollisionVolumes();
    gColModel_9e09d0.RemoveCollisionVolumes();
    gColModel_9e0a00.RemoveCollisionVolumes();
    gColModel_9e0a30.RemoveCollisionVolumes();
    gColModel_9e0a60.RemoveCollisionVolumes();
    gColModel_9e0a90.RemoveCollisionVolumes();
    gColModel_9e0ac0.RemoveCollisionVolumes();
    gColModel_9e0af0.RemoveCollisionVolumes();
    gColModel_9e0b20.RemoveCollisionVolumes();
    gColModel_9e0b50.RemoveCollisionVolumes();
    for (int i = 0; i < 20; ++i)
        gCutColModels[i].RemoveCollisionVolumes();
}

extern float gTimeStep;  // 0xc0fd50

// Field offsets follow the original object layout.

// 0x41c710
float CTrainNode::Func_41c710() { return x * 0.125; }

// 0x41c730
float CTrainNode::Func_41c730() { return y * 0.125; }
