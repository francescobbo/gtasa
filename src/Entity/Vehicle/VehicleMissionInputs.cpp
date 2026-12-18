// Boundary: unproven: objmap low confidence (0x439140-0x43c620 object); vehicle mission steering inputs and DriveBikeAI (address run 0x439140-0x43a770).

#include "Common.h"
#include "Acquaintance.h"
#include "DataGlobals.h"
#include "Pool.h"
#include "Text.h"
#include "Vehicle.h"
#include "Automobile.h"
#include "Plane.h"
#include "Bike.h"
#include "Ped.h"
#include "AEAudioPlatform.h"
#include "events/EventClasses.h"
#include "EventGroup.h"
#include "tasks/TaskSimpleClasses.h"
#include <string.h>
#include <stdlib.h>
#include "PedIntelligence.h"
#include "Clothes.h"
#include "Timer.h"
#include "PathFind.h"
#include "PlayerInfo.h"
#include "PlayerPed.h"
#include "DataGlobalsC.h"
#include "Pools.h"
#include "KeyboardState.h"
#include "ColModel.h"
#include "BaseModelInfo.h"
#include <math.h>
#include "Task.h"
#include "Streaming.h"
#include "PedRelations.h"
#include "Weather.h"
#include "Pickups.h"
#include "Wanted.h"
#include "Maths.h"
#include "Trailer.h"
#include "Darkel.h"
#include "World.h"
#include "TheScripts.h"
#include "MonsterTruck.h"
#include "QuadBike.h"
#include "Boat.h"
#include "Bmx.h"
#include "RdataConsts.h"
#include "StreamingInfo_407.h"
#include "StaticObjects.h"
#include "RGBAEmptyDtor.h"
#include "AudioEngine.h"
#include "Pad.h"
#include "VehicleModelInfo.h"
#include "IkMgr.h"
#include "Conversations.h"
#include "Entity.h"
#include "PedGroup.h"
#include "tasks/TaskComplexClasses.h"
#include "Heli.h"
#include <new>
#include "Cheats.h"
#include "Conversations.h"
// copied from the original unit: file-local helpers used by the functions of this file
// prototypes of the file-local helpers below
static inline CColModel* ColOf_439140(CEntity* e);
static inline float* PosOf_439140(CPlaceable* e);

static inline CColModel* ColOf_439140(CEntity* e) { return gModelInfos[e->m_modelIndex]->m_pColModel; }
static inline float* PosOf_439140(CPlaceable* e) {
    return e->m_matrix ? &e->m_matrix->pos.x : &e->m_placement.x;
}

void SteerTowardDestination(CVehicle* vehicle, CEntity* ignore, float x, float y, float* steer, float* gas, float* brake, char* handbrake); // 0x435500
// declarations of the functions and externs of the original unit (one line each, no member functions)
void BeachPartyCheat();
void FunhouseCheat();
void CountrysideInvasionCheat();
void ReleaseWeather();
extern float gTimeScale;
void UpdateVehicleRoadCollision_423650(CVehicle* vehicle); // 0x423650
void SteerAICarWithPhysicsFollowPath(CVehicle* vehicle, float* steer, float* gas, float* brake, char* handbrake); // 0x436da0
CVector* FindPlayerCoors(CVector* out, int player);
void JoinCarWithRoadAccordingToMission(CVehicle* v);
float FindMaxSteerAngle(CVehicle* v);
extern char gUseCarAI[16];
extern float gTimeStep;
void SteerAIHeliTowardsTargetCoors(CHeli* veh); // 0x42c2f0
void SetPlaneHeadingToDestination(CVehicle* param_1); // 0x424ea0
void GetAIHeliToAttackPlayer(CHeli* veh); // 0x4312e0
void GetAIPlaneToAttackPlayer(CVehicle* param_1); // 0x42b390
void FlyAIPlaneInCertainDirection(CVehicle* obj);
void Func_424f10(CVehicle* param_1); // 0x424f10
void GetAIHeliToFlyInDirection(CHeli* p0); // 0x42c410
void SteerAIHeliToFollowEntity(CHeli* veh);
void SteerAIHeliAsPoliceHeli(CHeli* veh); // 0x42c820
void SteerAIHeliFlyingAwayFromPlayer(CVehicle* param_1); // 0x42ca30
void SteerAIHeliToLand(CHeli* veh); // 0x42cad0
void SteerAIHeliToKeepEntityInView(CHeli* veh); // 0x42cc60
void Func_424fb0(CPlane* p0); // 0x424fb0
void Func_425020(CHeli* p0); // 0x425020
void GetAIPlaneToDoDogFight(CHeli* veh);
void GetAIPlaneToDoDogFightAgainstPlayer(CVehicle* param_1); // 0x431280
void SteerAICarParkPerpendicular(CVehicle* veh, float* steer, float* gas, float* brake, char* handbrake); // 0x4362e0
void SteerAIBoatWithPhysicsHeadingForTarget(CVehicle* veh_, float tx, float ty, float* steer, float* gas, float* brake);
void SteerAIBoatWithPhysicsAttackingPlayer(CVehicle* veh_, float* steer, float* gas, float* brake, char* handbrake);
void SteerAIBoatWithPhysicsCirclingPlayer(CVehicle* veh_, float* steer, float* gas, float* brake, char* handbrake);
void SteerAICarWithPhysicsFollowPath_Racing(CBmx* veh_, float* steer, float* gas, float* brake, char* handbrake); // 0x437e00
void SteerAICarWithPhysicsFollowPreRecordedPath(CVehicle* veh_, float* steer, float* gas, float* brake, char* handbrake); // 0x434f80
void Func_423fc0(CPhysical* p1, unsigned* out0, float* out1, float* out2, char* out3); // 0x423fc0
CVector* FindPlayerSpeed(int player);
CPhysical* FindPlayerEntity(int player);
CVector* MultiplyMatrixWithVector(CVector* out, CMatrix* m, CVector* v);
void SteerAICarParkParallel(CVehicle* veh, float* steer, float* gas, float* brake, char* handbrake); // 0x435f40
extern void (*gCheatFunctions[0x5c])();
extern char gCheatActive[0x5c];
extern char gCutsceneRunning;
extern char gCheated;
unsigned GetUppercaseKey(const char* s);
extern CText gText;
void IncrementStat(unsigned short stat, float v);
void SetPedSlots(int* models);
void EverybodyAttacksPlayerCheat();
void MoreBulkCall_43b160();
void RebuildPlayerClothes(CPed*, char);
void RequestModel(int, int);
void ResortCarLists();
void SetModelIsDeletable(int);
int GetPedTypeBit(int a0);
void SetStatValue(unsigned short stat, float v);
extern char gOnlyCreateRandomGangMembers;
extern float gRain;
extern float gWind;
extern unsigned short gModel_93fe44;
extern CAudioEngine AudioEngine;
void RequestModel(int model, int flags);
void LoadAllRequestedModels(bool onlyPriority);
void SetModelIsDeletable(int model);
void SetModelTxdIsDeletable(int model);
extern int gAwkwardSayStatus;
void ReleasePlayerConversation();
extern unsigned char gClockHours;
float GetStatValue(unsigned short stat);
int RandomRange(int lo, int hi);
bool RequestPlayerConversation(CPed* ped);
void StrUpper(char* key);
extern char gStatNameBuf[356];
extern const unsigned short gYesSuffixWord;
extern const unsigned short gNoSuffixWord;
void ClearScriptTimers();
void PrintMessage(char* text, unsigned duration, short flag, char addToBrief);
void PrintMessageNow(const char* text, int time, short style, char brief);
float DistToLine2D(float px, float py, float dx, float dy, float qx, float qy);


// Complete the steering dispatch as the respective mission modes are reconstructed.
// resolved from the original unit (declarations of names used by this file)
void SteerAICarWithPhysicsTryingToBlockTarget(CVehicle* veh, CEntity* target, float tx, float ty, float vx, float vy,
                  float* steer, float* gas, float* brake, char* handbrake);               // 0x4358d0
void SteerAICarWithPhysicsTryingToBlockTarget_Stop(CVehicle* veh_, float tx, float ty, float vx, float vy,
                  float* steer, float* gas, float* brake, char* handbrake);               // 0x42a420
void SteerAIBoatWithPhysicsHeadingForTarget(CVehicle* veh_, float tx, float ty, float* steer, float* gas, float* brake); // 0x42a680
void SteerAIBoatWithPhysicsAttackingPlayer(CVehicle* veh_, float* steer, float* gas, float* brake, char* handbrake);    // 0x42a8e0
void SteerAIBoatWithPhysicsCirclingPlayer(CVehicle* veh_, float* steer, float* gas, float* brake, char* handbrake);    // 0x42ac00
void SteerAICarTowardsPointInEscort(CVehicle* veh, CPhysical* target, float offX, float offY,
                  float* steer, float* gas, float* brake, char* handbrake);               // 0x4359f0
class CBmx;

void SteerAICarWithPhysicsTryingToBlockTarget_Stop(CVehicle* veh_, float tx, float ty, float vx, float vy,
                  float* steer, float* gas, float* brake, char* handbrake);               // 0x42a420
void SteerAIBoatWithPhysicsHeadingForTarget(CVehicle* veh_, float tx, float ty, float* steer, float* gas, float* brake); // 0x42a680
void SteerAIBoatWithPhysicsAttackingPlayer(CVehicle* veh_, float* steer, float* gas, float* brake, char* handbrake);    // 0x42a8e0
void SteerAIBoatWithPhysicsCirclingPlayer(CVehicle* veh_, float* steer, float* gas, float* brake, char* handbrake);    // 0x42ac00
void SteerAICarTowardsPointInEscort(CVehicle* veh, CPhysical* target, float offX, float offY,
                  float* steer, float* gas, float* brake, char* handbrake);               // 0x4359f0
class CBmx;

void SteerAICarTowardsPointInEscort(CVehicle* veh, CPhysical* target, float offX, float offY,
                  float* steer, float* gas, float* brake, char* handbrake);               // 0x4359f0
class CBmx;

// 0x439140
// name: Android CCarCtrl::SteerAICarWithPhysics_OnlyMission (the mission switch, same arguments)
void SteerAICarWithPhysics_OnlyMission(CVehicle* vehicle, float* steer, float* gas, float* brake, char* handbrake) {
    CVehicle* bytes = vehicle;
    int mission = (signed char)bytes->m_autoPilot.m_nCarMission;
    switch (mission) {
        case 0:
        case 10:
        case 0xb:
            *steer = 0.0f;
            *gas = 0.0f;
            *brake = 0.5f;
            *handbrake = 1;
            return;
        case 1:
        case 2:
        case 4:
        case 8:
        case 0xc:
        case 0xf:
        case 0x11:
        case 0x2b:
        case 0x34:
        case 0x36:
        case 0x3d:
        case 0x41:
        case 0x42:
        case 0x43:
        case 0x44:
            SteerAICarWithPhysicsFollowPath(vehicle, steer, gas, brake, handbrake);
            return;
        case 9:
        case 0xd:
        case 0x18: {
            const CVector& destination = bytes->m_autoPilot.m_vecDestinationCoors;
            SteerTowardDestination(bytes, 0, destination.x, destination.y, steer, gas, brake, handbrake);
            return;
        }
        case 0x10:
        case 0x37: {
            CEntity* target = bytes->m_autoPilot.m_TargetEntity;
            // CPlaceable::GetPosition (0x404b30) inlined by the original: no call
            const CVector& destination = *(target->m_matrix ? &target->m_matrix->pos : (CVector*)&target->m_placement);
            SteerTowardDestination(bytes, target, destination.x, destination.y, steer, gas, brake, handbrake);
            return;
        }
        case 0x19: {
            CVector playerX, playerY;
            float x = FindPlayerCoors(&playerX, -1)->x;
            float y = FindPlayerCoors(&playerY, -1)->y;
            SteerTowardDestination(bytes, 0, x, y, steer, gas, brake, handbrake);
            return;
        }
        case 7:
        case 0x1b:
        case 0x1c:
            return;
        case 0x14: SteerAIHeliTowardsTargetCoors((CHeli*)bytes); return;
        case 0x16: SetPlaneHeadingToDestination(bytes); return;
        case 0x17:
        case 0x38: GetAIHeliToAttackPlayer((CHeli*)bytes); return;
        case 0x23:
        case 0x3b: GetAIPlaneToAttackPlayer(bytes); return;
        case 0x24: FlyAIPlaneInCertainDirection(bytes); return;
        case 0x25: Func_424f10(bytes); return;
        case 0x26: GetAIHeliToFlyInDirection((CHeli*)bytes); return;
        case 0x27:
        case 0x29: SteerAIHeliToFollowEntity((CHeli*)bytes); return;
        case 0x28: SteerAIHeliAsPoliceHeli((CHeli*)bytes); return;
        case 0x2a: SteerAIHeliFlyingAwayFromPlayer(bytes); return;
        case 0x2d:
        case 0x31: SteerAICarParkPerpendicular(bytes, steer, gas, brake, handbrake); return;
        case 0x2e:
        case 0x32: SteerAICarParkParallel(bytes, steer, gas, brake, handbrake); return;
        case 0x2f:
        case 0x30: SteerAIHeliToLand((CHeli*)bytes); return;
        case 0x33: SteerAIHeliToKeepEntityInView((CHeli*)bytes); return;
        case 0x39: Func_424fb0((CPlane*)bytes); return;
        case 0x3a: Func_425020((CHeli*)bytes); return;
        case 0x3e: GetAIPlaneToDoDogFight((CHeli*)bytes); return;
        case 0x3f: GetAIPlaneToDoDogFightAgainstPlayer(bytes); return;
        case 3: { // follow the player's vehicle: drive beside it, slow down / speed up with it
            CVector tgt;
            FindPlayerCoors(&tgt, -1);
            if (FindPlayerVehicle(-1, false)) {
                CVehicle* pv = FindPlayerVehicle(-1, false);
                float dot = DotProduct(pv->m_matrix->up, bytes->m_matrix->up);
                if (!(bytes->m_randomSeed & 1) || dot <= 0.5f) {
                    int r = (bytes->m_randomSeed & 0xff) - 128;
                    CVehicle* v1 = FindPlayerVehicle(-1, false);
                    tgt.x = (float)(v1->m_matrix->right.x * 0.00625f * (float)r + tgt.x);
                    CVehicle* v2 = FindPlayerVehicle(-1, false);
                    tgt.y = (float)(v2->m_matrix->right.y * 0.00625f * (float)r + tgt.y);
                } else {
                    float maxP = ColOf_439140(FindPlayerVehicle(-1, false))->m_vecMax.x;
                    float maxV = ColOf_439140(bytes)->m_vecMax.x;
                    float d;
                    if (!(bytes->m_randomSeed & 2)) {
                        d = (float)((maxV + maxP) - 0.2f);
                        CVehicle* v1 = FindPlayerVehicle(-1, false);
                        tgt.x = tgt.x - v1->m_matrix->right.x * d;
                        CVehicle* v2 = FindPlayerVehicle(-1, false);
                        tgt.y = tgt.y - v2->m_matrix->right.y * d;
                    } else {
                        d = (float)((maxV + maxP) - 0.2f);
                        CVehicle* v1 = FindPlayerVehicle(-1, false);
                        tgt.x = d * v1->m_matrix->right.x + tgt.x;
                        CVehicle* v2 = FindPlayerVehicle(-1, false);
                        tgt.y = v2->m_matrix->right.y * d + tgt.y;
                    }
                    CVehicle* pv3 = FindPlayerVehicle(-1, false);
                    CVector rel;
                    rel.x = pv3->m_vecMoveSpeed.x - bytes->m_vecMoveSpeed.x;
                    rel.y = pv3->m_vecMoveSpeed.y - bytes->m_vecMoveSpeed.y;
                    rel.z = pv3->m_vecMoveSpeed.z - bytes->m_vecMoveSpeed.z;
                    float nearDist = (float)(rel.Magnitude() * 12.0 + 2.0);
                    float* p = PosOf_439140(bytes);
                    float dist = sqrt((p[0] - tgt.x) * (p[0] - tgt.x) + (p[1] - tgt.y) * (p[1] - tgt.y));
                    if (dist < nearDist && bytes->m_autoPilot.m_nTempAction == 0) {
                        bytes->m_autoPilot.m_nTempAction = 8 - ((bytes->m_randomSeed & 2) != 0);
                        bytes->m_autoPilot.m_nTempActionTime = gTimeMs + 250;
                    }
                }
                if (dot < 0.0f) {
                    CVector* spd = FindPlayerSpeed(-1);
                    float f = (float)(-dot * 0.02f);
                    tgt.x = f * spd->x + tgt.x;
                    tgt.y = FindPlayerSpeed(-1)->y * f + tgt.y;
                }
                if (bytes->m_vehicleFlagBytes[0] & 1) {
                    if (((CVector*)(&FindPlayerVehicle(-1, false)->m_vecMoveSpeed.x))->Magnitude2D() > 0.4f) {
                        CPed* passenger = FindPlayerVehicle(-1, false)->PickRandomPassenger();
                        if (passenger)
                            passenger->Say(0x26, 0, 1.0f, 0, 0, 0);
                    }
                }
            }
            SteerTowardDestination(bytes, (CEntity*)FindPlayerVehicle(-1, false), tgt.x, tgt.y, steer, gas, brake, handbrake);
            return;
        }
        case 5: {
            CVector* speed1 = FindPlayerSpeed(-1);
            CVector c1;
            CVector* pos1 = FindPlayerCoors(&c1, -1);
            float vy = FindPlayerSpeed(-1)->y;
            CVector c2;
            float ty = FindPlayerCoors(&c2, -1)->y;
            SteerAICarWithPhysicsTryingToBlockTarget(bytes, FindPlayerEntity(-1), pos1->x, ty, speed1->x, vy,
                         steer, gas, brake, handbrake);
            return;
        }
        case 6: {
            CVector* speed1 = FindPlayerSpeed(-1);
            CVector c1;
            CVector* pos1 = FindPlayerCoors(&c1, -1);
            float vy = FindPlayerSpeed(-1)->y;
            CVector c2;
            float ty = FindPlayerCoors(&c2, -1)->y;
            SteerAICarWithPhysicsTryingToBlockTarget_Stop(bytes, pos1->x, ty, speed1->x, vy, steer, gas, brake, handbrake);
            return;
        }
        case 0xe:
            SteerAIBoatWithPhysicsHeadingForTarget(bytes, bytes->m_autoPilot.m_vecDestinationCoors.x, bytes->m_autoPilot.m_vecDestinationCoors.y,
                         steer, gas, brake);
            *handbrake = 0;
            return;
        case 0x12: {
            CEntity* target = bytes->m_autoPilot.m_TargetEntity;
            float* pos = PosOf_439140(target);
            CPhysical* phys = (CPhysical*)target;
            SteerAICarWithPhysicsTryingToBlockTarget(bytes, target, pos[0], pos[1], phys->m_vecMoveSpeed.x, phys->m_vecMoveSpeed.y,
                         steer, gas, brake, handbrake);
            return;
        }
        case 0x13: {
            CEntity* target = bytes->m_autoPilot.m_TargetEntity;
            float* pos = PosOf_439140(target);
            CPhysical* phys = (CPhysical*)target;
            SteerAICarWithPhysicsTryingToBlockTarget_Stop(bytes, pos[0], pos[1], phys->m_vecMoveSpeed.x, phys->m_vecMoveSpeed.y, steer, gas, brake, handbrake);
            return;
        }
        case 0x15: SteerAIBoatWithPhysicsAttackingPlayer(bytes, steer, gas, brake, handbrake); return;
        case 0x1a: Func_423fc0(bytes, (unsigned*)steer, gas, brake, handbrake); return;
        case 0x1d: { // beside the target entity (-x side)
            CEntity* target = bytes->m_autoPilot.m_TargetEntity;
            SteerAICarTowardsPointInEscort(bytes, (CPhysical*)target,
                         -(float)(ColOf_439140(target)->m_vecMax.x + ColOf_439140(bytes)->m_vecMax.x + 2.0), 0.0f,
                         steer, gas, brake, handbrake);
            return;
        }
        case 0x1e: { // (+x side)
            CEntity* target = bytes->m_autoPilot.m_TargetEntity;
            SteerAICarTowardsPointInEscort(bytes, (CPhysical*)target,
                         (float)(ColOf_439140(target)->m_vecMax.x + ColOf_439140(bytes)->m_vecMax.x + 2.0), 0.0f,
                         steer, gas, brake, handbrake);
            return;
        }
        case 0x1f: { // behind the target (-y)
            CEntity* target = bytes->m_autoPilot.m_TargetEntity;
            SteerAICarTowardsPointInEscort(bytes, (CPhysical*)target, 0.0f,
                         -(float)(ColOf_439140(target)->m_vecMax.y + ColOf_439140(bytes)->m_vecMax.y + 7.0),
                         steer, gas, brake, handbrake);
            return;
        }
        case 0x20: { // in front of the target (+y)
            CEntity* target = bytes->m_autoPilot.m_TargetEntity;
            SteerAICarTowardsPointInEscort(bytes, (CPhysical*)target, 0.0f,
                         (float)(ColOf_439140(target)->m_vecMax.y + ColOf_439140(bytes)->m_vecMax.y + 7.0),
                         steer, gas, brake, handbrake);
            return;
        }
        case 0x21: SteerAICarWithPhysicsFollowPath_Racing((CBmx*)bytes, steer, gas, brake, handbrake); return;
        case 0x22: SteerAICarWithPhysicsFollowPreRecordedPath(bytes, steer, gas, brake, handbrake); return;
        case 0x2c: { // meet the player: stop within 10, else aim for the end of the player's car nearer to us
            float* vp = PosOf_439140(bytes);
            CVector c0;
            CVector* pp = FindPlayerCoors(&c0, -1);
            CVector diff;
            diff.x = pp->x - vp[0];
            diff.y = pp->y - vp[1];
            diff.z = pp->z - vp[2];
            if (diff.Magnitude() < 10.0f) {
                *steer = 0.0f;
                *gas = 0.0f;
                *brake = 1.0f;
                *handbrake = 0;
                return;
            }
            CVector tgt;
            FindPlayerCoors(&tgt, -1);
            if (FindPlayerVehicle(-1, false)) {
                CVector c1;
                float dx = PosOf_439140(bytes)[0] - FindPlayerCoors(&c1, -1)->x;
                CMatrix* m1 = FindPlayerVehicle(-1, false)->m_matrix;
                CMatrix* m2 = FindPlayerVehicle(-1, false)->m_matrix;
                if (dx * m1->up.x + dx * m2->up.y > 0.0) { // sic: both terms use the x difference
                    CVector front = CVector(4.0f, 0.0f, 0.0f);
                    CVector a;
                    MultiplyMatrixWithVector(&a, FindPlayerVehicle(-1, false)->m_matrix, &front);
                    CVector back = CVector(-4.0f, 0.0f, 0.0f);
                    CVector b;
                    MultiplyMatrixWithVector(&b, FindPlayerVehicle(-1, false)->m_matrix, &back);
                    float* p = PosOf_439140(bytes);
                    CVector d1 = CVector(p[0] - a.x, p[1] - a.y, p[2] - a.z);
                    p = PosOf_439140(bytes);
                    CVector d2 = CVector(p[0] - b.x, p[1] - b.y, p[2] - b.z);
                    float l1 = d1.Magnitude();
                    float l2 = d2.Magnitude();
                    tgt = (l1 < l2) ? a : b;
                }
            }
            SteerTowardDestination(bytes, (CEntity*)FindPlayerVehicle(-1, false), tgt.x, tgt.y, steer, gas, brake, handbrake);
            return;
        }
        case 0x35: { // go to the target, then match its speed once close
            CEntity* target = bytes->m_autoPilot.m_TargetEntity;
            float* tp = PosOf_439140(target);
            SteerTowardDestination(bytes, target, tp[0], tp[1], steer, gas, brake, handbrake);
            target = bytes->m_autoPilot.m_TargetEntity;
            tp = PosOf_439140(target);
            float* vp = PosOf_439140(bytes);
            CVector d = CVector(vp[0] - tp[0], vp[1] - tp[1], vp[2] - tp[2]);
            float dist = d.Magnitude();
            double follow = (double)bytes->m_autoPilot.m_ucCarFollowDist;
            if (dist < follow + 10.0) {
                float targetSpeed = (float)(((CVector*)(&((CPhysical*)target)->m_vecMoveSpeed.x))->Magnitude2D() * 60.0);
                float ownSpeed = (float)(((CVector*)(&bytes->m_vecMoveSpeed.x))->Magnitude2D() * 60.0);
                float gap = (float)(dist - follow);
                float f = (float)((gap >= 0.0f ? gap + gap : gap * 5.0) + targetSpeed);
                f = f - ownSpeed;
                if (f < 0.0f) {
                    *gas = 0.0f;
                    float q = (float)(-f / 10.0);
                    *brake = 1.0f < q ? 1.0f : q;
                } else {
                    float q = (float)(f / 20.0);
                    *gas = 1.0f < q ? 1.0f : q;
                    *brake = 0.0f;
                }
            }
            return;
        }
        case 0x3c: { // keep alongside the target's flank (a perpendicular offset of 10, side by the random seed)
            CEntity* target = bytes->m_autoPilot.m_TargetEntity;
            if (!target)
                return;
            float* tp0 = PosOf_439140(target);
            CVector tp = CVector(tp0[0], tp0[1], tp0[2]);
            float* vp = PosOf_439140(bytes);
            CVector dir;
            dir.x = tp.y - vp[1];
            dir.y = vp[0] - tp.x;
            dir.z = 0.0f;
            dir.Normalise();
            dir.x = (float)(dir.x * 10.0);
            dir.y = (float)(dir.y * 10.0);
            dir.z = (float)(dir.z * 10.0);
            if (bytes->m_randomSeed & 1) {
                dir.x = -dir.x;
                dir.y = -dir.y;
                dir.z = -dir.z;
            }
            SteerTowardDestination(bytes, 0, tp.x + dir.x, tp.y + dir.y, steer, gas, brake, handbrake);
            return;
        }
        case 0x40: SteerAIBoatWithPhysicsCirclingPlayer(bytes, steer, gas, brake, handbrake); return;
        default:
            return;
    }
}

// 0x43a050
void DriveBikeAI(CVehicle* vehicle) {
    CVehicle* v = vehicle;
    signed char recording = v->m_autoPilot.m_vehicleRecordingId;
    if (recording >= 0 && !gUseCarAI[recording])
        return;
    UpdateVehicleRoadCollision_423650(vehicle);
    v->m_autoPilot.m_ObstructingEntity = 0;

    unsigned char& mission = v->m_autoPilot.m_nCarMission;
    unsigned char& action = v->m_autoPilot.m_nTempAction;
    unsigned& actionEnd = v->m_autoPilot.m_nTempActionTime;
    if (!v->m_autoPilot.m_TargetEntity) {
        switch ((signed char)mission) { // the original sign-extends the mission before the range check
            case 0xf:
            case 0x10:
            case 0x11:
            case 0x12:
            case 0x13:
            case 0x1b:
            case 0x1c:
            case 0x1d:
            case 0x1e:
            case 0x1f:
            case 0x20:
            case 0x25:
            case 0x34:
            case 0x35:
            case 0x36:
            case 0x37:
                mission = 0;
                break;
            case 0x27:
                mission = 0x2a;
                break;
        }
    }

    float steer = 0.0f;
    float gas = 0.0f;
    float brake = 0.0f;
    char handbrake = 0;
    unsigned char& flags = v->m_autoPilot.m_nMovementFlags;
    if (flags & 1) {
        brake = 0.2f;
        // the original evaluates GetPosition (0x404b30) once per argument, right to left: four inlined copies
        if (gPaths.ArePathsLoaded((float)(PosOf_439140(vehicle)[0] - 270.0), (float)(PosOf_439140(vehicle)[0] + 270.0),
                                  (float)(PosOf_439140(vehicle)[1] - 270.0), (float)(PosOf_439140(vehicle)[1] + 270.0))) {
            flags &= ~1;
            JoinCarWithRoadAccordingToMission(v);
        }
    } else {
        if ((flags & 2) && mission != 0xb && mission != 0) {
            action = 0x16;
            flags &= ~2;
            int previous = v->m_autoPilot.m_currentAddress.Raw();
            int starting = v->m_autoPilot.m_startingRouteNode.Raw();
            actionEnd = gTimeMs + 2000; // the original stores the new end time between the two route reads and the swaps
            v->m_autoPilot.m_startingRouteNode.SetRaw(previous);
            v->m_autoPilot.m_currentAddress.SetRaw(starting);
            v->m_autoPilot.m_endingRouteNode.SetRaw(previous);
        }

        // Case bodies in the original's order; each action sets every output it uses.
        switch ((signed char)action) {
            case 1:
                brake = 0.2f;
                if (gTimeMs > actionEnd) {
                    action = 0;
                    v->m_autoPilot.m_nTimeToStartMission = gTimeMs;
                    v->m_autoPilot.m_nTimeSwitchedToRealPhysics = gTimeMs;
                }
                break;
            case 0x18:
                brake = 1.0f;
                if (gTimeMs > actionEnd) {
                    action = 0;
                    v->m_autoPilot.m_nTimeToStartMission = gTimeMs;
                    v->m_autoPilot.m_nTimeSwitchedToRealPhysics = gTimeMs;
                }
                break;
            case 3: { // reverse: drive the route backwards, hesitating while it is still rolling forward
                SteerAICarWithPhysics_OnlyMission(vehicle, &steer, &gas, &brake, &handbrake);
                steer = -steer;
                handbrake = 0;
                float speed = DotProduct(*(CVector*)&vehicle->m_vecMoveSpeed.x, vehicle->m_matrix->up);
                if (speed > 0.04f) { // 0x8a2004, compared once: `test ah,0x41; jne` to the reverse branch
                    gas = 0.0f;
                    brake = 0.5f;
                } else {
                    gas = -0.5f;
                    brake = 0.0f;
                }
                if (gTimeMs > actionEnd) {
                    action = 0;
                    v->m_autoPilot.m_nTimeToStartMission = gTimeMs;
                }
                break;
            }
            case 0xd:
                gas = -0.75f;
                steer = FindMaxSteerAngle(v);
                if (gTimeMs > actionEnd) {
                    action = 0;
                    v->m_autoPilot.m_nTimeToStartMission = gTimeMs;
                }
                break;
            case 0xe:
                gas = -0.75f;
                steer = -FindMaxSteerAngle(v); // the original calls 0x429a70 in each case (2 sites)
                if (gTimeMs > actionEnd) {
                    action = 0;
                    v->m_autoPilot.m_nTimeToStartMission = gTimeMs;
                }
                break;
            case 4:
                handbrake = 1;
                steer = 1.0f;
                if (gTimeMs > actionEnd)
                    action = 0;
                break;
            case 5:
                handbrake = 1;
                steer = -1.0f;
                if (gTimeMs > actionEnd)
                    action = 0;
                break;
            case 6:
                handbrake = 1;
                steer = 0.0f;
                if (gTimeMs > actionEnd)
                    action = 0;
                break;
            case 7:
                steer = 1.0f;
                gas = 1.0f;
                if (gTimeMs > actionEnd)
                    action = 0;
                break;
            case 8:
                steer = -1.0f;
                gas = 1.0f;
                if (gTimeMs > actionEnd)
                    action = 0;
                break;
            case 9:
                steer = 0.0f;
                gas = 0.5f;
                if (gTimeMs > actionEnd)
                    action = 0;
                break;
            case 0xa:
            case 0xb:
            case 0x14:
            case 0x15:
                steer = (action == 0xb || action == 0x15) ? 0.25f : -0.25f;
                brake = 0.001f;
                if (actionEnd - 1250 < gTimeMs)
                    steer = -steer;
                if (actionEnd < gTimeMs) {
                    if (action == 0x14 || action == 0x15) {
                        action = 1;
                        actionEnd = gTimeMs + 4000;
                    } else
                        action = 0;
                }
                break;
            case 0x13: { // counter-steer towards centre and stop at the end of the timer
                if (gTimeMs > actionEnd)
                    brake = 1.0f;
                if (v->m_steerAngle > 0.0f) {
                    // the clamp tests the unrounded result (a double, `fld qword 0.5`), not the float
                    double steered = v->m_steerAngle + gTimeStep * 0.05;
                    if (steered > 0.5)
                        steered = 0.5;
                    steer = (float)steered;
                } else {
                    double steered = v->m_steerAngle - gTimeStep * 0.05;
                    if (steered < -0.5)
                        steered = -0.5;
                    steer = (float)steered;
                }
                if (gTimeMs > actionEnd)
                    action = 0;
                break;
            }
            case 0x16: { // stop, then pull away straight: never steers, never reads the route
                steer = 0.0f;
                float speed = DotProduct(*(CVector*)&vehicle->m_vecMoveSpeed.x, vehicle->m_matrix->up);
                if ((double)speed > 0.1f) { // 0x8a1d10, a float 0.1 widened to double
                    gas = 0.0f;
                    brake = 0.5f;
                } else {
                    gas = -0.5f;
                    brake = 0.0f;
                }
                if (gTimeMs > actionEnd)
                    action = 0;
                break;
            }
            case 0x17: {
                steer = v->m_steerAngle;
                gas = 1.0f;
                float impulse = (float)(gTimeStep * (double)0.012f);
                CVector forward;
                ((CPlaceable*)vehicle)->GetForward(&forward);
                // the original stages the sum in a CVector temp and copies its three words back
                CVector moved = vehicle->m_vecMoveSpeed + forward * impulse;
                vehicle->m_vecMoveSpeed = moved;
                if (gTimeMs > actionEnd)
                    action = 0;
                break;
            }
            case 0xf:
            case 0x10:
            case 0x11:
            case 0x12:
                if (gTimeMs > actionEnd)
                    action = 0;
                SteerAICarWithPhysics_OnlyMission(vehicle, &steer, &gas, &brake, &handbrake);
                break;
            case 2:
            case 0xc:
            default:
                SteerAICarWithPhysics_OnlyMission(vehicle, &steer, &gas, &brake, &handbrake);
                break;
        }
    }
    v->m_steerAngle = steer;
    v->m_gasPedal = gas;
    v->m_vehicleFlagBytes[0] = (v->m_vehicleFlagBytes[0] & ~0x20) | ((handbrake & 1) << 5);
    v->m_brakePedal = brake;
    if (vehicle->m_modelIndex == 0x21b) {
        // Vortex is a CPlane (gta-reversed, by behaviour); the names are gta-reversed's, paired by offset
        CPlane* vortex = (CPlane*)v;
        vortex->m_fAccelerationBreakStatus = gas; // +0x994
        vortex->m_fLeftRightSkid = steer;         // +0x988
    }
}

extern void (*gCheatFunctions[0x5c])(); // 0x9142d8
char gCheatActive[0x5c]; // 0x9e0c58

// Small out-of-line accessors recovered from retail; original owning type is unestablished.
extern float gTimeScale; // 0xc0fd58
// 0x43a7e0
float Func_43a7e0() { return gTimeScale; }
