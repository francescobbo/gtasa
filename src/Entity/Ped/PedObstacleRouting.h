#pragma once
// Declarations of PedObstacleRouting.cpp's free functions that other units call.
// The overloads have distinct names here.
class CColSphere;
class CEntity;
class CPed;
class CPhysical;
class CPointRoute;
class CVehicle;
struct CVector;

extern float gArse1; // 0x945314 0.35 (defined in EvasiveAndHitWithCarTasks.cpp)

bool CanPedJumpObstacleAhead(CEntity* ped, CEntity* entity);                          // 0x60d900
bool IsPedInAir(CPed* ped);                                                           // 0x60dae0
bool CanPedJumpObstacle(CEntity* ped, CEntity* building, CVector* n, CVector* b);     // 0x60f140
int ComputePedHitSide(CPed* ped, CPhysical* physical);                                // 0x60f510
int ComputePedHitSideFromVelocity(CPhysical* ped, CVector* hitVel);                   // 0x60dca0
int ComputePedShotSide(CPed* ped, CVector* shotOrigin);                               // 0x60d170
bool CanPedTargetPoint(CEntity* ped, CVector* target, char useDirectionTest);         // 0x60d970
bool CanPedTargetPed(CEntity* targetter, CPed* targettee, char useDirectionTest);     // 0x60da60
int ComputeBuildingHitPoints(CVector* start, CVector* target);                        // 0x60dc60
bool GetIsLineOfSightClear(CVector* start, CVector* target, CEntity* entity);         // 0x60ed80
bool GetIsLineOfSightClearForPed(CEntity* ped, CVector* target, CEntity* entity, float* intersectionLength); // 0x610fd0
int IsWanderPathClear(CVector* start, CVector* end, float maxHeightChange, int maxNoOfSamples); // 0x60edf0
CPed* GetNearestPed(CVector* pos);                                                    // 0x60f450
void ComputeClearTarget(CPed* ped, CVector* target, CVector* clearTarget);            // 0x611320
bool LiesInsideBoundingBox(CEntity* ped, CVector* pos, CEntity* entity);              // 0x60f700
bool IsEntityBlockingTarget(CEntity* entity, CVector* pos, float radius);             // 0x60f820
void ComputeMoveDirToAvoidEntity(CEntity* ped, CEntity* entity, CVector* moveDir);    // 0x60f5f0
bool FindSphereDetour(CEntity* e, CColSphere* s, CVector* from, CVector* target, CVector* clipped, CVector* out); // 0x60d670
unsigned char ComputeRouteRoundEntityBoundingBox(CEntity* ped, const CVector* from, CEntity* obstacle, const CVector* to,
                                                 CPointRoute* route, int direction); // 0x60fd00
unsigned char BuildObjectDetour(CPed* ped, CEntity* obstacle, void* to, void* route, int direction); // 0x611710

// the entity's outline: 4 corners at a height, the side planes and the dirs of the entity
bool ComputeEntityBoundingBoxCornersUncached(float height, CEntity* entity, CVector* corners);              // 0x60ddc0
bool ComputeEntityBoundingBoxCorners(float height, CVehicle* entity, CVector* corners);                     // 0x60f530
void ComputeEntityBoundingBoxCentreUncached(float height, CVector* corners, CVector* centre);               // 0x60d3c0
void ComputeEntityBoundingBoxCentre(float height, CEntity* entity, CVector* centre);                        // 0x60f9b0
void ComputeEntityBoundingBoxCentreUncachedAll(float height, CEntity* entity, CVector* centre);             // 0x60fa90
void ComputeEntityBoundingBoxPlanesUncached(float height, CVector* corners, CVector* normals, float* ds);  // 0x60d430
void ComputeEntityBoundingBoxPlanesUncachedAll(float height, CEntity* entity, CVector* normals, float* ds); // 0x60e940
void ComputeEntityBoundingBoxPlanes(float height, CEntity* entity, CVector* normals, float* ds);           // 0x60f550
CVector* ComputeEntityBoundingBoxSegmentPlanesUncached(const CVector* corners, const CVector* centre, CVector* normals, float* ds); // 0x60d500
CVector* ComputeEntityBoundingBoxSegmentPlanesUncachedAll(float height, CEntity* entity, CVector* normals, float* ds);              // 0x60e980
CVector* ComputeEntityBoundingBoxSegmentPlanes(float height, CEntity* entity, CVector* normals, float* ds);                         // 0x60f590
void ComputeEntityDirs(CPhysical* entity, CVector* dirs);                                                   // 0x60d2d0
int ComputeEntityHitSideFromPlanes(const CVector* pos, const CVector* normals, const float* ds);            // 0x60d200
int ComputeEntityHitSideOfPed(CPed* ped, CPhysical* entity);                                                // 0x60fa40
void ComputeEntityBoundingSphere(CEntity* ped, CEntity* entity, CColSphere* sphere);                        // 0x60fad0
bool ComputeClosestSurfacePointFromCorners(const CVector* pos, const CVector* corners, CVector* closestPoint); // 0x60ea20

// declared for the units that call them (tools/declhome.py --move)
int FindObjectOutlineSide(const CVector* point, CEntity* entity);                 // 0x60f970
bool NearestObjectOutlinePointToPed(CEntity* ped, CEntity* entity, CVector* out); // 0x60f9f0

// declared for the units that call them (tools/declhome.py --move)
bool NearestObjectOutlinePoint(const CVector* point, CEntity* entity, CVector* out); // 0x60f5b0
