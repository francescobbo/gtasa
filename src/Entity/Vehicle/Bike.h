#pragma once
// CBike (split out of Placeable.h). Conventions: see Placeable.h.
// Names marked "gta-reversed" are taken from that project's CBike (1.0 US), paired by member offset: both
// layouts are 0x814 bytes and every member we had found sits at the same offset there. A "gta-reversed:" note
// after one of our own names gives that project's name for the same offset; types stay as our code proves them.
#include "Vehicle.h"
#include "ColPoint.h"

class CBike : public CVehicle { // vtable 0x8bc76c
public:
    static void operator delete(void* bike) { VehicleDelete(bike); }
    virtual ~CBike();
    CBike(int model, unsigned char createdBy); // 0x6ee0a0
    void FixHandsToBars(CPed* ped);                                                                               // 0x6e6780 the rider's hands moved to the handlebar grips
    void ApplyBuoyancy();                                                                                     // 0x6e4740 (name from behaviour)
    void DoSoftGroundResistance(int* flags);                                                                  // 0x6e5500 drag on loose surfaces (Entity/Vehicle/BikeControl.cpp); name: gta-reversed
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
    virtual bool BurstTyre(int a0, int a1);                                                                    // 0x6ed710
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
    virtual bool ProcessAI(int* flags);                                                                        // 0x6eb3b0 name: gta-reversed (the one virtual CBike adds)
    void PlayHornIfNecessary();                                                                                // 0x6e5900 PlayCarHorn (slot 54) when +0x3db & 3 (carCtrlFlags bHonkAtCar|bHonkAtPed); name: gta-reversed CBike::PlayHornIfNecessary (same body)
    void CalculateLeanMatrix();                                                                                // 0x6e5920  (from unit_6eb39e.cpp); name: gta-reversed
    void RenderLights(int mode, CMatrix* matrix, char mask);                                                   // 0x71b1b0  (from unit_6eb39e.cpp)
    void PlaceOnRoadProperly();                                                                                // 0x6edb00  (from Entity/Vehicle/CarRoadLinks.cpp); name: gta-reversed (behaviour: ground-test both ends, pitch onto them; sits between BurstTyre and GetCorrectedWorldDoorPosition there as here)
    CVector GetCorrectedWorldDoorPosition(CVector offset, CVector seat);                                       // 0x6ede90  (from unit_6749a5.cpp); name: gta-reversed
    void ReduceHornCounter();                                                                                  // 0x6e4720  (from Entity/Vehicle/Bmx.cpp); name: gta-reversed (same body: +0x514 horn counter, -1 if non-zero)
    bool Func_6e4ea0();                                                                                        // 0x6e4ea0 tests whether rear-wheel contact byte +0x805 is zero
    struct RwFrame* m_aBikeNodes[10];                                                                          // +0x5a0 gta-reversed (eBikeNodes: 1 chassis, 2 front forks, 3 rear forks, 4 front wheel,
                                                                                                               // 5 rear wheel, 6 mudguard, 7 handlebars, 8 / 9 misc)
    unsigned char m_bLeanMatrixCalculated;                                                                     // +0x5c8 gta-reversed
    char pad_5c9[3];
    char m_mLeanMatrixStorage[sizeof(CMatrix)]; // +0x5cc gta-reversed: CMatrix m_mLeanMatrix (raw storage: a CMatrix member would give
                                     // CBike a generated ctor / dtor the original's don't have in this form). sizeof: 0x48 on x86, 0x50 on 64-bit
                                     // (a fixed 0x48 let the matrix writes run into m_bikeFlags)
    class CMatrix& GetLeanMatrix() { return *(class CMatrix*)m_mLeanMatrixStorage; }
    unsigned char m_bikeFlags; // +0x614 gta-reversed: nBikeFlags (bit 4 bOnSideStand, 5 bPlayerBoost, 6 bEngineOnFire)
    char pad_615[3];
    CVector m_groundNormal;      // +0x618 average of active suspension contacts; gta-reversed: m_vecAveGroundNormal
    CVector m_leanAxis;          // +0x624 gta-reversed: m_vecGroundRight
    CVector m_previousMoveSpeed; // +0x630 gta-reversed: m_vecOldSpeedForPlayback
    tBikeHandlingData* m_BikeHandling; // +0x63c name: gta-reversed
    int m_rideAnimGroup; // +0x640 its AnimGroup (assoc group id); +0x640..+0x65c is gta-reversed's CRideAnimData m_RideAnimData
    float m_leanInput;  // +0x644
    float m_leanAngle;  // +0x648
    float m_leanTarget; // +0x64c
    float m_leanFwd;      // +0x650 gta-reversed CRideAnimData::LeanFwd (the lean the rider pushes: 0x6ee540 gate, 0x6ecef0 `lean`)
    float m_animLeanLeft; // +0x654 gta-reversed CRideAnimData::AnimLeanLeft (decayed by 0.95 per step in 0x6ee540)
    float m_animLeanFwd;  // +0x658 gta-reversed CRideAnimData::AnimLeanFwd (decayed with m_animLeanLeft)
    unsigned char m_wheelStatus[2]; // +0x65c front, rear; gta-reversed: m_nWheelStatus
    char pad_65e[2];
    CColPoint m_wheelColPoints[4];      // +0x660 one per suspension line; gta-reversed: m_aWheelColPoints
    float m_suspensionCompression[4];   // +0x710 gta-reversed: m_aWheelRatios
    float m_previousCompression[4];     // +0x720 gta-reversed: m_aRatioHistory
    float m_contactTime[4];             // +0x730 gta-reversed: m_WheelCounts
    float m_fBrakeCount;                // +0x740 gta-reversed: m_fBrakeCount (by use: the ctor sets 20.0f, as gta's CBike ctor)
    int m_wheelSurface[2];              // +0x744 surface group returned by 0x576dd0; gta-reversed: m_aWheelSkidmarkType
    unsigned char m_bWheelBloody[2];    // +0x74c gta-reversed
    unsigned char m_bMoreSkidMarks[2];  // +0x74e set for surface group 2; gta-reversed
    float m_wheelRotation[2];           // +0x750 gta-reversed: m_aWheelPitchAngles
    float m_wheelSpeed[2];              // +0x758 gta-reversed: m_aWheelAngularVelocity
    float m_aWheelSuspensionHeights[2]; // +0x760 gta-reversed
    float m_aWheelOrigHeights[2];       // +0x768 gta-reversed
    float m_springLength[4];            // +0x770 gta-reversed: m_fSuspensionLength
    float m_lineLength[4];              // +0x780 gta-reversed: m_fLineLength
    float m_fHeightAboveRoad;           // +0x790 gta-reversed: m_fHeightAboveRoad (by use: GetHeightAboveRoad returns it)
    float m_gripScale;                  // +0x794 gta-reversed: m_fExtraTractionMult
    float m_fSwingArmLength;            // +0x798 gta-reversed
    float m_fForkYOffset;               // +0x79c gta-reversed
    float m_fForkZOffset;               // +0x7a0 gta-reversed
    float m_fSteerAngleTan;             // +0x7a4 gta-reversed
    short m_nBrakesOn;                  // +0x7a8 enables the burnout path; gta-reversed (uint16 there)
    char pad_7aa[2];
    float m_burnout;                   // +0x7ac gta-reversed: m_fTyreTemp
    float m_fBrakingSlide;             // +0x7b0 gta-reversed
    unsigned char m_nFixLeftHand;      // +0x7b4 gta-reversed: uint8 m_nFixLeftHand (by use: [0] moves the left arm, Func_6e6780)
    unsigned char m_nFixRightHand;     // +0x7b5 gta-reversed: uint8 m_nFixRightHand (by use: [1] moves the right arm, Func_6e6780)
    unsigned char m_nTestPedCollision; // +0x7b6 player rider state; gta-reversed
    char pad_7b7;
    float m_PrevSpeed;                        // +0x7b8
    float m_fireTimer;                        // +0x7bc gta-reversed: m_BlowUpTimer
    CEntity* m_aGroundPhysicalPtrs[4];        // +0x7c0 contact entity for each suspension line; gta-reversed (CPhysical* there)
    CVector m_contactOffsets[4];              // +0x7d0 point relative to the contact entity; gta-reversed: m_aGroundOffsets
    CEntity* m_fireDamageEntity;              // +0x800 registered by 0x6e7780 when collision damage starts a fire; gta-reversed: m_Damager
    unsigned char m_nNoOfContactWheels;       // +0x804 number of active suspension lines; gta-reversed
    unsigned char m_rearWheelContact;         // +0x805 gta-reversed: m_NumDriveWheelsOnGround
    unsigned char m_previousRearWheelContact; // +0x806 gta-reversed: m_NumDriveWheelsOnGroundLastFrame
    char pad_807;
    float m_GasPedalAudioRevs; // +0x808
    int m_wheelState[2];       // +0x80c front, rear; gta-reversed: m_WheelStates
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
