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
bool CameraConeCastVsWorldCollision(const float* from, const float* to, float* frac, float a); // 0x4199c0 called by ConeCastCollisionResolve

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

// declared for the units that call them (tools/declhome.py --move)
class CColTrianglePlane;
struct CColBox;
struct CColTriangle;
struct CCompressedVector;
struct CSphereSweepCandidate;
extern int g_9dd108; // 0x9dd108
extern int g_9dd10c; // 0x9dd10c
extern int g_9dd110; // 0x9dd110
extern int g_9dd114; // 0x9dd114
extern int gNumLineSphereTests;     // 0x9dd148 (placeholder meaning)
extern int gSweepListCount;                                              // 0x9dd150
extern char g_9dd15c_4196;                                             // 0x9dd15c
float DistSqPointSegment(const CVector& a, const CVector& b, const CVector& p); // 0x411230
void Func_410780();                             // 0x410780
void Func_410850(const float* box, const float* line, CColPoint* cp); // 0x410850: choose the nearest face for a centre inside the box
void Func_414940(); // 0x414940
void LoadCollisionAroundCamera();   // 0x410790
void LoadSceneCollision(CVector* pos);                                  // 0x40ff50
bool ProcessLineOfSightColModel2(const float* line, const CMatrix* m, const CColModel* col, CColPoint* colPoint, float* dist, char a5, char a6); // 0x416040
void ShutdownCollision();           // 0x414960
bool SphereCastVsEntity(void* a, void* b, CEntity* e); // 0x418950
bool TestLineBox(const float*, const float*); // 0x411720
bool TestLineSphere(const float* line, const float* sphere); // 0x415ae0
bool TestSegments2D(float px, float py, float dx, float dy, float qx, float qy, float ex, float ey); // 0x412340
void UncompressVector(CVector* out, const short* in); // 0x4101a0

// declared for the units that call them (tools/declhome.py --move)
extern CSphereSweepCandidate* gColBufB_9dd144; // 0x9dd144
bool ProcessLineBox(const float* line, const CColBox* box, CColPoint* cp, float* minT);                                                       // 0x411bd0
bool ProcessLineTriangle(const float* line, const CCompressedVector* verts, const CColTriangle* tri, const char* plane, CColPoint* cp, float* minT, CStoredCollPoly* stored); // 0x412b10
bool ProcessSphereBox(const float* s, const CColBox* box, CColPoint* cp, float* minDistSq);        // 0x410a70
bool TestSphereTriangle(const float* s, const CCompressedVector* verts, const CColTriangle* tri, const CColTrianglePlane* plane); // 0x414c50
