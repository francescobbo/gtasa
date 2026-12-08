#pragma once
// CPhysical (split out of Placeable.h). Conventions: see Placeable.h.
#include "Entity.h"
#include "EntryInfoList.h"

// fields from the ctor (0x5531f0, its last store is +0x134) and 0x553d70
struct CEntity;
struct CRealTimeShadow;
class CColPoint;
class CPhysical : public CEntity { // vtable 0x8ae7c4
public:
    void SetPhysicalFlagBit25_553040(unsigned char value); // 0x553040
    unsigned GetPhysicalFlagBit23_553030();                // 0x553030
    void SetElasticity_553020(float value);                // 0x553020
    CPhysical();                                           // 0x5531f0
    virtual ~CPhysical();                                  // 0x553420 (slot 0: 0x5558a0)
    void ApplyMoveSpeed();                                 // 0x553d70 position += move speed * time step (0xc0fd50)
    void SetBit28(unsigned char a0);                    // 0x490ea0 sets bit 28 of m_physicalFlags
    void SetMoveSpeed(float x, float y, float z);          // 0x443d90
    void Func_421f70(const CVector* v);                    // 0x421f70 m_vecMoveSpeed = *v (out-of-line copy of an inline setter)
    void AddToMovingList();                                // 0x5537f0 (node in field_b4)
    void RemoveFromMovingList();                           // 0x553850
    // collision against the sector lists (unit_5596f8.cpp)
    bool ApplyCollision(CEntity* other, CColPoint* colPoint, float* a, float* b);                                   // 0x559700 (name from behaviour)
    bool ProcessCollisionSector(int x, int y);                                                                 // 0x55c9d0 one sector (name from behaviour)
    bool ProcessCollisionRepeatSector(class CPtrListDouble* lists);                                                           // 0x55de60 a sector's two entity lists (name from behaviour)
    bool ProcessCollisionSectors();                                                                            // 0x55e750 every sector under the bound rect (name from behaviour)
    bool ProcessCollisionEntrySectors();                                                                       // 0x55e910 the entities on field_b0's list (name from behaviour)
    void RecordCollision(float a, CEntity* other, CColPoint* colPoint, float b);                                    // 0x5538b0 (name from behaviour)
    bool ApplyFrictionBetween(CEntity* other, float f, CColPoint* colPoint);                                        // 0x5568e0 (name from behaviour)
    void UpdateSectorEntries();                                                                                // 0x553530 (end of 0x55e970 / 0x55ee80) (name from behaviour)
    bool ProcessShiftSector(int x, int y);                                                                     // 0x5575f0 one sector (0x55e970's first pass) (name from behaviour)
    void ApplySpeed();                                                                                         // 0x558b70 (moves by the speeds and the time step) (name from behaviour)
    bool ApplySoftCollision(CEntity* other, CColPoint* colPoint, float* a);                                         // 0x5547c0 (name from behaviour)
    bool ApplyBuildingCollision(CEntity* other, CColPoint* colPoint, float* a, CVector* moveOut, CVector* turnOut); // 0x555cd0 (name from behaviour)
    bool ApplyFriction(float f, CColPoint* colPoint);                                                               // 0x5563b0 (name from behaviour)
    bool Func_55b230(CEntity* other, void* colPoint, float* a, float* b);                                      // 0x55b230
    void ApplyMoveForce(CVector f);                                                                            // 0x5539e0 (a move impulse) (name from behaviour)
    void ApplyMoveForceXYZ(float x, float y, float z);                                                         // 0x4b32e0 ApplyMoveForce with a built vector
    void ApplyFrictionMoveForce(CVector f);                                                                    // 0x554020 (the same into the push move speed +0x5c) (name from behaviour)
    void ApplyFrictionTurnForce(CVector f, CVector point);                                                     // 0x554080 (the turn part of 0x554180) (name from behaviour)
    void ApplyForce(CVector f, CVector point, bool turn);                                                      // 0x553b20 (an impulse at a point) (name from behaviour)
    CVector* GetSpeedAtPoint(CVector* out, CVector point);                                                     // 0x553ca0 the speed at a point (by value in the original; same ABI: hidden result pointer) (name from behaviour)
    CVector GetSpeedAtPoint(CVector point);                                                                   // 0x553ca0 GetSpeedAtPoint by value, as the original declared it (result temporaries share stack slots)
    void ApplyFrictionForce(CVector f, CVector point);                                                         // 0x554180 (name from behaviour)
    bool ApplyStaticCollision(CEntity* other, CColPoint* colPoint, float* a);                                       // 0x5544e0 (name from behaviour)
    void UnapplySpeed();                                                                                       // 0x5593d0 (name from behaviour)
    void ApplyGravity();                                                                                       // 0x553f70 gravity (name from behaviour)
    float GetLighting(bool interior);                                                                          // 0x5556a0 lighting from the collision and the time cycle (name from behaviour)
    float GetTotalLighting();                                                                                  // 0x555750 that, interior by area / player, plus +0x130 (name from behaviour)
    void ApplyFrictionSpeeds();                                                                                // 0x559450 (name from behaviour)
    void ApplyAirResistance();                                                                                 // 0x555b90 air resistance (name from behaviour)
    void AddCollidedEntity(CEntity* e);                                                                        // 0x5543a0 remembers a collided entity (name from behaviour)
    bool HasCollidedWith(CEntity* e);                                                                          // 0x554450 (name from behaviour)
    bool HasCollidedWithObject();                                                                              // 0x5544a0 (name from behaviour)
    void RemoveCollidedEntity(CEntity* e);                                                                     // 0x5551a0 forgets a collided entity (name from behaviour)
    void SkipPhysics();                                                                                        // 0x5542f0 (instead of the physics step when standing still) (name from behaviour)
    void ApplyTurnForce(CVector f, CVector point);                                                             // 0x553a40 (a turn impulse at a point) (name from behaviour)
    bool ApplySpringForce(float strength, CVector* dir, CVector* point, float frac, float bias, float* force); // 0x554ba0
    bool ApplySpringCollision(float strength, CVector* normal, CVector* point, float frac, float bias, CVector* dir, float* force); // 0x554c70 spring force (name from behaviour)
    bool ApplySpringDamping(float damping, float speedLimit, CVector* normal, CVector* point, CVector* springDir);                  // 0x554da0 spring damping (name from behaviour)
    bool Func_554ff0(float damping, float unused, CVector* normal, CVector* point, CVector* dir);                                   // 0x554ff0 another spring damping
    void Func_685fd0(CVector f, CVector point);                                                                                     // 0x685fd0 0x553a40 with copies of both (Entity/PhysicalApplyTurnForce.cpp)
    void ApplyTurnSpeed();                                                                                                          // 0x553dd0 (name from behaviour)
    void SetTurnSpeed(float x, float y, float z);                                                                                   // 0x45f520 writes +0x50 (m_vecTurnSpeed) (name from behaviour)
    bool CanPhysicalBeDamaged(int type, bool* out);                                                                                          // 0x5557b0 false when the +0x40 flags make it immune to damage of the type (gta-reversed, by behaviour)
    virtual void Add();                                                                                                             // 0x555980
    virtual void Remove();                                                                                                          // 0x553490
    virtual CRect* GetBoundRect(CRect* rect);                                                                                       // 0x555920
    virtual void ProcessControl();                                                                                                  // 0x559670 (name from behaviour)
    virtual void ProcessCollision();                                                                                                // 0x55ee80 (name from behaviour)
    virtual void ProcessShift();                                                                                                    // 0x55e970 (name from behaviour)
    virtual bool TestCollision(int a0);                                                                                             // 0x55eda0 (name from behaviour)
    virtual int ProcessEntityCollision(CEntity* other, CColPoint* colPoints);                                                                          // 0x557c30 (returns a return of col points, see 0x55de60) (name from behaviour)
    void DetachFromEntityWithPush(float a, float b, float strength, bool push);                                                     // 0x555210 (name from behaviour)
    void DetachFromEntity();                                                                                                        // 0x5555a0 (name from behaviour)
    static void PlaceAttached(CPhysical* a, CPhysical* b, CVector offset);                                                          // 0x557ce0 (name from behaviour)
    float ApplyStaticHit(CVector normal, float elasticity, float friction, CVector* point);                                         // 0x557df0 (name from behaviour)
    CPhysical* AttachToEntity(CPhysical* e, float ox, float oy, float oz, float rx, float ry, float rz);                            // 0x55e370 (name from behaviour)
    CPhysical* AttachToEntityKeeping(CPhysical* e, CVector* offset, float* quat);                                                   // 0x55e490 (name from behaviour)
    void UpdateAttachedPosition();                                                                                                  // 0x557f10  (from World.cpp) (name from behaviour)
    // Names from gta-reversed's CPhysical, paired by offset (both layouts are 0x138 bytes): m_fVelocityFrequency,
    // m_pCollisionList, m_pMovingList, m_nContactSurface, m_fContactSurfaceBrightness. m_centreOfMassY / Z are ours:
    // +0xa4..+0xac is its CVector m_vecCentreOfMass. It has field_38 unnamed too.
    float field_38;          // +0x38 100.0 in the ctor
    unsigned int m_lastCollisionTime; // +0x3c (name from behaviour) gTimeMs of the last collision
    union {
        unsigned m_physicalFlags; // +0x40 flags (2 in the ctor; 0x20 / 0x2000 stop ApplyMoveSpeed) (name from behaviour)
        struct {
            unsigned : 24;
            unsigned m_physicalFlagBit24 : 1; // tested on the player's vehicle by the scan 0x419230 (byte +0x43)
            unsigned : 7;
        };
        struct {
            unsigned : 25;
            unsigned m_physicalFlagBit25 : 1;
            unsigned : 6;
        };
        struct {
            unsigned : 28;
            unsigned m_physicalFlagBit28 : 1; // 0x490ea0
            unsigned : 3;
        };
    };
    // The same storage as vectors, named as in gta-reversed (paired by offset). Code written against the float
    // arrays keeps working; new code should use the vectors.
    union {
        float m_moveSpeed[3];
        CVector m_vecMoveSpeed;
    }; // +0x44
    union {
        float m_turnSpeed[15]; // +0x50..+0x88 zeroed in the ctor (name from behaviour)
        struct {
            CVector m_vecTurnSpeed, m_vecFrictionMoveSpeed, m_vecFrictionTurnSpeed, m_vecForce, m_vecTorque;
        }; // +0x50, +0x5c, +0x68, +0x74, +0x80
    };
    void SetMass(float mass);     // 0x479e30
    void SetTurnMass(float mass); // 0x479e50
    float GetMass();              // 0x479e40
    float GetTurnMass();          // 0x479e60
    float m_mass;                 // +0x8c 1.0 (name from behaviour)
    float m_turnMass;             // +0x90 1.0 (name from behaviour)
    float m_fVelocityFrequency;   // +0x94 1.0
    float m_airResistance;        // +0x98 0.1 (name from behaviour)
    float m_elasticity;           // +0x9c (0.05 in the CPed ctor) (name from behaviour)
    float m_buoyancyConstant;     // +0xa0 (name from behaviour)
    union {
        struct {
            float m_centreOfMass;  // +0xa4 (name from behaviour)
            float m_centreOfMassY; // +0xa8
            float m_centreOfMassZ; // +0xac
        };
        CVector m_vecCentreOfMass; // +0xa4 gta-reversed
    };
    CEntryInfoList m_pCollisionList;     // +0xb0 the sector lists it is on (nodes CEntryInfoNode_553 in Physical.cpp)
    void* m_pMovingList;                 // +0xb4 node in the moving list (0x5537f0 adds it, see CEntity::CreateRwObject)
    unsigned char m_restFrames;          // +0xb8 (name from behaviour; a byte: Object.cpp, 0x5555a0)
    unsigned char m_numCollidedEntities; // +0xb9 return of m_collidedEntities (name from behaviour)
    unsigned char m_nContactSurface;     // +0xba surface index; every use reads or writes one byte (the code never reads +0xbb)
    unsigned char field_bb;              // +0xbb (not read by any code so far)
    CEntity* m_collidedEntities[6];          // +0xbc..+0xd0 (name from behaviour)
    float m_movedDistance;               // +0xd4 (name from behaviour)
    float m_collisionImpulse;            // +0xd8 (name from behaviour)
    CEntity* m_collisionEntity;          // +0xdc (name from behaviour)
    union {
        float m_collisionNormal[6]; // +0xe0..+0xf4 (name from behaviour)
        struct {
            CVector m_vecLastCollisionImpactVelocity, m_vecLastCollisionPosn;
        }; // +0xe0, +0xec gta-reversed
    };
    unsigned short m_collisionPiece;   // +0xf8 (name from behaviour)
    short field_fa;                    // +0xfa
    CEntity* m_attachedTo;             // +0xfc (name from behaviour)
    int m_attachOffset[6];             // +0x100..+0x114 (name from behaviour; float bits: the offset, then the rotation or the attached entity's position)
    float m_attachQuatX;               // +0x118 (name from behaviour)
    float m_attachQuatY;               // +0x11c (name from behaviour)
    float m_attachQuatZ;               // +0x120 (name from behaviour)
    float m_attachQuatW;               // +0x124 (name from behaviour)
    CEntity* m_ignoredCollisionEntity; // +0x128 (name from behaviour)
    float m_fContactSurfaceBrightness; // +0x12c 1.0
    float m_dynamicLighting;           // +0x130 (name from behaviour)
    CRealTimeShadow* m_shadow;         // +0x134 (name from behaviour)
};
// 0x138: the CPed ctor (0x6044a0) has its first member object (ped audio entity) at +0x138
// tuning of 0x557f10 (attached entities turned towards the heading of what they are attached to)
extern float g_9400b0_558; // 0x9400b0 turn rate
extern float g_9400b4_558; // 0x9400b4 heading difference limit
typedef char CPhysical_size_check[sizeof(CPhysical) == 0x138 || sizeof(void*) != 4 ? 1 : -1];
