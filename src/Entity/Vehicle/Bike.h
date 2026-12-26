#pragma once
// CBike (split out of Placeable.h). Conventions: see Placeable.h.
// Size 0x814 bytes. Types stay as our code proves them.
#include "Vehicle.h"
#include "ColPoint.h"

class CBike : public CVehicle { // vtable 0x8bc76c
public:
    static void operator delete(void* bike) { VehicleDelete(bike); }
    virtual ~CBike();
    CBike(int model, unsigned char createdBy); // 0x6ee0a0
    void FixHandsToBars(CPed* ped);                                                                               // 0x6e6780 the rider's hands moved to the handlebar grips
    void ApplyBuoyancy();                                                                                     // 0x6e4740 (name from behaviour)
    void DoSoftGroundResistance(int* flags);                                                                  // 0x6e5500 drag on loose surfaces (Entity/Vehicle/BikeControl.cpp)
    virtual void SetModelIndex(int id);                                                                        // 0x6e71a0
    virtual void ProcessControl();                                                                             // 0x6e7b10 (name from behaviour)
    virtual void Teleport(CVector pos, char a3);                                                 // 0x6ebac0 (name from behaviour)
    virtual void PreRender();                                                                                  // 0x6ebbd0 (name from behaviour)
    virtual void Render();                                                                                     // 0x6eca70 (name from behaviour)
    virtual int ProcessEntityCollision(CEntity* other, CColPoint* colPoints);                                                     // 0x6ecb00 (returns a count of col points, see 0x55de60) (name from behaviour)
    virtual void ProcessControlCollisionCheck(int a0);                                                         // 0x6e4d40
    virtual void ProcessControlInputs(int a0);                                                                 // 0x6ecef0
    virtual void GetComponentWorldPosition(int component, CVector* out);                                       // 0x6e40f0
    virtual bool IsComponentPresent(int a0);                                                                   // 0x6e4140
    virtual void ProcessOpenDoor(CPed* a0, int a1, int a2, int a3, float a4);                                      // 0x6e4010
    virtual bool IsDoorReadyU32(int a0);                                                                       // 0x6e4060
    virtual bool IsDoorReady(int a0);                                                                          // 0x6e4020
    virtual bool IsDoorFullyOpenU32(int a0);                                                                   // 0x6e4070
    virtual bool IsDoorFullyOpen(int a0);                                                                      // 0x6e4030
    virtual bool IsDoorClosedU32(int a0);                                                                      // 0x6e4080
    virtual bool IsDoorClosed(int a0);                                                                         // 0x6e4040
    virtual bool IsDoorMissingU32(int a0);                                                                     // 0x6e4090
    virtual bool IsDoorMissing(int a0);                                                                        // 0x6e4050
    virtual void RemoveRefsToVehicle(CEntity* a0);                                                                  // 0x6e4ec0
    virtual void BlowUpCar(CEntity* damager, bool noEffect);                                                                    // 0x6ed600
    virtual bool SetUpWheelColModel(CColModel* colModel);                                                                   // 0x6e4f10
    virtual bool BurstTyre(unsigned char a0, bool a1);                                                                    // 0x6ed710
    virtual bool IsRoomForPedToLeaveCar(int a0, int a1);                                                       // 0x6e5aa0
    virtual void ProcessDrivingAnims(CPed* a0, unsigned char a1);                                                          // 0x6ee060
    virtual void* GetRideAnimData();                                                                           // 0x6e4000
    virtual void SetupSuspensionLines();                                                                       // 0x6e7210
    virtual void Fix();                                                                                        // 0x6e5810
    virtual void SetupDamageAfterLoad();                                                                       // 0x6e5830
    virtual void DoBurstAndSoftGroundRatios();                                                                 // 0x6e5090
    virtual float GetHeightAboveRoad();                                                                        // 0x6e3ff0
    virtual void PlayCarHorn();                                                                                // 0x6e5840
    virtual int GetNumContactWheels();                                                                         // 0x6e3fe0
    virtual void VehicleDamage(float impulse, unsigned short piece, CEntity* damager, CVector* position, CVector* normal, int weapon); // 0x6e7780
    virtual float FindWheelWidth(int a0);                                                                      // 0x6e7100
    virtual bool ProcessAI(int* flags);                                                                        // 0x6eb3b0 (the one virtual CBike adds)
    void PlayHornIfNecessary();                                                                                // 0x6e5900 PlayCarHorn (slot 54) when +0x3db & 3 (carCtrlFlags bHonkAtCar|bHonkAtPed) (same body)
    void CalculateLeanMatrix();                                                                                // 0x6e5920  (from unit_6eb39e.cpp)
    void RenderLights(int mode, CMatrix* matrix, char mask);                                                   // 0x71b1b0  (from unit_6eb39e.cpp)
    void PlaceOnRoadProperly();                                                                                // 0x6edb00  (from Entity/Vehicle/CarRoadLinks.cpp): ground-test both ends, pitch onto them
    CVector GetCorrectedWorldDoorPosition(CVector offset, CVector seat);                                       // 0x6ede90  (from unit_6749a5.cpp)
    void ReduceHornCounter();                                                                                  // 0x6e4720  (from Entity/Vehicle/Bmx.cpp) (+0x514 horn counter, -1 if non-zero)
    bool Func_6e4ea0();                                                                                        // 0x6e4ea0 tests whether rear-wheel contact byte +0x805 is zero
    struct RwFrame* m_aBikeNodes[10];                                                                          // +0x5a0 (eBikeNodes: 1 chassis, 2 front forks, 3 rear forks, 4 front wheel,
                                                                                                               // 5 rear wheel, 6 mudguard, 7 handlebars, 8 / 9 misc)
    unsigned char m_bLeanMatrixCalculated;                                                                     // +0x5c8
    char pad_5c9[3];
    char m_mLeanMatrixStorage[sizeof(CMatrix)]; // +0x5cc (raw storage: a CMatrix member would give
                                     // CBike a generated ctor / dtor the original's don't have in this form). sizeof: 0x48 on x86, 0x50 on 64-bit
                                     // (a fixed 0x48 let the matrix writes run into m_bikeFlags)
    class CMatrix& GetLeanMatrix() { return *(class CMatrix*)m_mLeanMatrixStorage; }
    unsigned char m_bikeFlags; // +0x614 (bit 4 bOnSideStand, 5 bPlayerBoost, 6 bEngineOnFire)
    char pad_615[3];
    CVector m_groundNormal;      // +0x618 average of active suspension contacts
    CVector m_leanAxis;          // +0x624
    CVector m_previousMoveSpeed; // +0x630
    tBikeHandlingData* m_BikeHandling; // +0x63c
    int m_rideAnimGroup; // +0x640 its AnimGroup (assoc group id); +0x640..+0x65c is CRideAnimData m_RideAnimData
    float m_leanInput;  // +0x644
    float m_leanAngle;  // +0x648
    float m_leanTarget; // +0x64c
    float m_leanFwd;      // +0x650 CRideAnimData::LeanFwd (the lean the rider pushes: 0x6ee540 gate, 0x6ecef0 `lean`)
    float m_animLeanLeft; // +0x654 CRideAnimData::AnimLeanLeft (decayed by 0.95 per step in 0x6ee540)
    float m_animLeanFwd;  // +0x658 CRideAnimData::AnimLeanFwd (decayed with m_animLeanLeft)
    unsigned char m_wheelStatus[2]; // +0x65c front, rear
    char pad_65e[2];
    CColPoint m_wheelColPoints[4];      // +0x660 one per suspension line
    float m_suspensionCompression[4];   // +0x710
    float m_previousCompression[4];     // +0x720
    float m_contactTime[4];             // +0x730
    float m_fBrakeCount;                // +0x740 (by use: the ctor sets 20.0f, as gta's CBike ctor)
    int m_wheelSurface[2];              // +0x744 surface group returned by 0x576dd0
    unsigned char m_bWheelBloody[2];    // +0x74c
    unsigned char m_bMoreSkidMarks[2];  // +0x74e set for surface group 2
    float m_wheelRotation[2];           // +0x750
    float m_wheelSpeed[2];              // +0x758
    float m_aWheelSuspensionHeights[2]; // +0x760
    float m_aWheelOrigHeights[2];       // +0x768
    float m_springLength[4];            // +0x770
    float m_lineLength[4];              // +0x780
    float m_fHeightAboveRoad;           // +0x790 (by use: GetHeightAboveRoad returns it)
    float m_gripScale;                  // +0x794
    float m_fSwingArmLength;            // +0x798
    float m_fForkYOffset;               // +0x79c
    float m_fForkZOffset;               // +0x7a0
    float m_fSteerAngleTan;             // +0x7a4
    short m_nBrakesOn;                  // +0x7a8 enables the burnout path
    char pad_7aa[2];
    float m_burnout;                   // +0x7ac
    float m_fBrakingSlide;             // +0x7b0
    unsigned char m_nFixLeftHand;      // +0x7b4 (by use: [0] moves the left arm, Func_6e6780)
    unsigned char m_nFixRightHand;     // +0x7b5 (by use: [1] moves the right arm, Func_6e6780)
    unsigned char m_nTestPedCollision; // +0x7b6 player rider state
    char pad_7b7;
    float m_PrevSpeed;                        // +0x7b8
    float m_fireTimer;                        // +0x7bc
    CEntity* m_aGroundPhysicalPtrs[4];        // +0x7c0 contact entity for each suspension line
    CVector m_contactOffsets[4];              // +0x7d0 point relative to the contact entity
    CEntity* m_fireDamageEntity;              // +0x800 registered by 0x6e7780 when collision damage starts a fire
    unsigned char m_nNoOfContactWheels;       // +0x804 number of active suspension lines
    unsigned char m_rearWheelContact;         // +0x805
    unsigned char m_previousRearWheelContact; // +0x806
    char pad_807;
    float m_GasPedalAudioRevs; // +0x808
    int m_wheelState[2];       // +0x80c front, rear
};
// CBmx's first member, its hop charge, starts at +0x814.
typedef char CBike_size_check[sizeof(CBike) == 0x814 || sizeof(void*) != 4 ? 1 : -1];

// Defined in BikeControl.cpp
class CEntity;
struct CVector;
class CVehicle;
class CPed;
struct CRideAnimData;
struct tBikeHandlingData;
bool ApplyBikeImpact(CVehicle* v, float impulse, unsigned short piece, CEntity* source, CVector* point, CVector* direction); // 0x6e4170 (Entity/Vehicle/BikeControl.cpp)
void ProcessRiderAnims(CPed* ped, CVehicle* vehicle, CRideAnimData* anims, tBikeHandlingData* bikeHandling, int a4); // 0x6e5ab0

// declared for the units that call them (tools/declhome.py --move)
extern float gGameAccelerationConstX10_Bike;       // 0xca8898
