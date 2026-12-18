#pragma once

class CCollision {
public:
    static bool bCamCollideWithVehicles; // 0x914117
    static bool bCamCollideWithObjects; // 0x91411c
    static bool bCamCollideWithBuildings; // 0x91411d
    static bool bCamCollideWithPeds; // 0x91411e
    static float relVelCamCollisionVehiclesSqr; // 0x914120
};

// Declarations of CollisionTests.cpp's functions that other units call (collision helpers).
class CMatrix;
class CColModel;
class CColPoint;
struct CStoredCollPoly;
struct CVector;

int ProcessColModels(CMatrix* mA, CColModel* cmA, CMatrix* mB, CColModel* cmB, CColPoint* points, CColPoint* linePoints,
                            float* lineDists, bool split); // 0x417140
bool TestLineOfSightColModel(const float* line, const CMatrix* m, const CColModel* cm, char seeThrough, char shootThrough); // 0x415e40
// the line against a col model in matrix m; stored (when set): the triangle hit, in world space
bool ProcessLineOfSightColModel(const float* line, const CMatrix* m, const CColModel* cm, CColPoint* cp, float* minT, char seeThrough,
                                char unused, CStoredCollPoly* stored); // 0x4162c0

extern unsigned char gTopSphereCastTest; // 0x9dd15d
bool RemovePedsFromSweep(const CVector* pos, const CVector* dir, float* nearestDist); // 0x413980
void ClearTempEntities(); // 0x413b90
bool CameraConeCastVsWorldCollision(const float* from, const float* to, float* frac, float a); // 0x4199c0 Android CCollision, called by ConeCastCollisionResolve

// Defined in CollisionTests.cpp
bool TestSphereBox(const float* sphere, const float* box); // 0x4109f0
float DistToLine(const CVector* a, const CVector* b, const CVector* p); // 0x415cd0
float DistToInfiniteLine(const CVector* a, const CVector* b, const CVector* p); // 0x411380 distance of p from the line through a and b
void ColDataGetTrianglePlanes(class CColData*); // 0x4149b0
void ColModelFreePlanes(CColModel* c); // 0x417120
float DistToLine2D(float px, float py, float dx, float dy, float qx, float qy); // 0x411460
void ColModelGetTrianglePlanes(class CColModel* col); // 0x417100
bool ProcessLineSphere(const float* line, const float* sphere, CColPoint* cp, float* minT); // 0x411500
bool ProcessVerticalLineStoredTri(const float* pos, float z, CVector* out, float* tri); // 0x4165f0
float DistAlongLine2D(float px, float py, float dx, float dy, float qx, float qy); // 0x4114d0
