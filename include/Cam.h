#pragma once
#include "Vector.h"
struct CVector;
class CEntity;
// CCam: shared class of the units' copies CCam_5187, CCam_52a, CCam_530, CCam_534, CCam_5397, CCam_5ca, CCam_626, CCam_75d, CCam_768 (tools/promote.py).
// Layout 0x238 bytes. Member names from gta-reversed (CCam): its field order agrees with the constructor
// 0x51ae10's stores (value by value) and with the uses in Camera.cpp, so every offset below +0x234 is
// named after its counterpart. The two-player focus fields at +0x110 and +0x114 follow Android.
// Position delta's Z storage also has a byte flag written by 0x515ef0 (sic).
// Keep this union of scalar views separate from the constructor-bearing vectors.
struct CamPositionDelta {
    float x, y;
    union {
        float z;
        unsigned char field_z_b0 : 1;
    };
};
// The three deltas KeepTrackOfTheSpeed stores each frame.
struct CamMotionDeltas {
    CamPositionDelta pos;
    CVector target;
    CVector up;
};
typedef char CamPositionDelta_size_check[sizeof(CamPositionDelta) == 0xc ? 1 : -1];
typedef char CamMotionDeltas_size_check[sizeof(CamMotionDeltas) == 0x24 ? 1 : -1];
class CCam {
public:
    static int CAM_BUMPED_SWING_PERIOD; // 0x93eb00
    static int CAM_BUMPED_END_TIME; // 0x93eb04
    static float CAM_BUMPED_DAMP_RATE; // 0x93eb08
    static float CAM_BUMPED_MOVE_MULT; // 0x93eb0c

    CCam() { Init(); } // 0x524790
    ~CCam() {}                // 0x515d30
    void Init();       // sub-camera defaults
    class CPed* Get_TwoPlayer_AimVector(CVector* front); // 0x520c10 (on the aiming camera's front, mode 0x31)
    short GetMode() { return (short)m_nMode; } // +0xc the camera mode (gta-reversed CCam::m_nMode)
    CVector* GetSource() { return &m_vecSource; } // +0x19c
    void CacheLastSettingsDWCineyCam();  // 0x51a0c0 (the view/clip globals from the up, front, source and fov)
    __declspec(noinline) void DoCamBump(float horz, float vert); // 0x5192e0 sets m_fCamBumpedHorz / Vert and the time (script 0x834: the call's ecx is the active CCam, 0x476316)
    void GetVectorsReadyForRW();                                                                                                                                                                                                                                        // 0x516290  (from Camera.cpp) (gta-reversed, by behaviour)
    void Process_Fixed(CVector* t, float h, float a, float s);                                                                                                                                                                                                    // 0x52aac0  (from Camera.cpp)
    void KeepTrackOfTheSpeed(CVector* pos, CVector* target, CVector* up, float* elev, float* heading, float* fov);                                                                                                                                                      // 0x516380  (from Camera.cpp) (gta-reversed, by behaviour)
    bool Using3rdPersonMouseCam();                                                                                                                                                                                                                                         // 0x516ee0  (from Camera.cpp) (gta-reversed, by behaviour)
    void Func_515ed0(int a0, char a1);                                                                                                                                                                                                                          // 0x515ed0
    void Func_515ef0(char a0);                                                                                                                                                                                                                                  // 0x515ef0
    void ClipBeta();                                                                                                                                                                                                                                         // 0x516200
    void Process_1rstPersonPedOnPC(CVector* t, float h, float a, float s);                                                                                                                                                                                                    // 0x51b570  (from Camera.cpp)
    void Process_Editor(CVector* t, float h, float a, float s);                                                                                                                                                                                                    // 0x51be80  (from Camera.cpp)
    void Process_FollowPedWithMouse(CVector* t, float h, float a, float s);                                                                                                                                                                                                      // 0x51c3f0  (from Camera.cpp)
    void Process_M16_1stPerson(CVector* t, float h, float a, float s);                                                                                                                                                                                                    // 0x51d100  (from Camera.cpp)
    void Process_Rocket(CVector* t, float h, float a, float s, char f);                                                                                                                                                                                            // 0x51e840  (from Camera.cpp)
    unsigned int Process_WheelCam(CVector* t, float h, float a, float s);                                                                                                                                                                                            // 0x51ee50  (from Camera.cpp)
    void Process_AttachedCam();                                                                                                                                                                                                                                         // 0x51f890  (from Camera.cpp)
    void Process_Cam_TwoPlayer_Separate_Cars();                                                                                                                                                                                                                                         // 0x5202c0  (from Camera.cpp)
    void Process_Cam_TwoPlayer_Separate_Cars_TopDown();                                                                                                                                                                                                                                         // 0x520960  (from Camera.cpp)
    void Process_SpecialFixedForSyphon(CVector* t, float h, float a, float s);                                                                                                                                                                                                    // 0x524550  (from Camera.cpp)
    void Process_1stPerson(CVector* t, float h, float a, float s);                                                                                                                                                                                                    // 0x525070  (from Camera.cpp)
    bool ProcessArrestCamOne();                                                                                                                                                                                                                                         // 0x525760  (from Camera.cpp)
    unsigned int GetLookOverShoulderPos(CEntity* param_1, CEntity* param_2, float* param_3, float* param_4);                // 0x522d20 (called by 0x525760 with ecx = this)
    bool GetLookAlongGroundPos(CEntity* param_1, CEntity* param_2, float* param_3, float* param_4);       // 0x522f90
    bool GetLookFromLampPostPos(CEntity* param_1, CEntity* param_2, float* param_3, float* param_4); // 0x523100
    void ProcessPedsDeadBaby();                                                                                                                                                                                                                                         // 0x526710  (from Camera.cpp)
    void Process_Cam_TwoPlayer_InCarAndShooting();                                                                                                                                                                                                                                         // 0x526c90  (from Camera.cpp)
    unsigned int Process_DW_HeliChaseCam(int a);                                                                                                                                                                                                                            // 0x527df0  (from Camera.cpp)
    bool Process_DW_CamManCam(int a);                                                                                                                                                                                                                         // 0x528820  (from Camera.cpp)
    bool Process_DW_BirdyCam(int a);                                                                                                                                                                                                                         // 0x528f70  (from Camera.cpp)
    bool Process_DW_PlaneSpotterCam(int a);                                                                                                                                                                                                                         // 0x5298b0  (from Camera.cpp)
    bool Process_DW_PlaneCam1(int a);                                                                                                                                                                                                                       // 0x529e00  (from Camera.cpp)
    bool Process_DW_PlaneCam2(int a);                                                                                                                                                                                                                       // 0x52a2b0  (from Camera.cpp)
    bool Process_DW_PlaneCam3(int a);                                                                                                                                                                                                                       // 0x52a750  (from Camera.cpp)
    unsigned int LookBehind();                                                                                                                                                                                                                                 // 0x52dde0  (from Camera.cpp)
    unsigned char LookRight(char a);                                                                                                                                                                                                                          // 0x52e610  (from Camera.cpp)
    void Process_AimWeapon(CVector* t, float h, float a, float s);                                                                                                                                                                                                    // 0x52ed00  (from Camera.cpp)
    void Process_FollowPed_SA(CVector* t, float h, float a, float s, bool f);                                                                                                                                                                                            // 0x530790  (from Camera.cpp)
    void Process_FollowCar_SA(CVector* t, float h, float a, float s, bool f);                                                                                                                                                                                            // 0x5321c0  (from Camera.cpp)
    void Process_Cam_TwoPlayer();                                                                                                                                                                                                                                         // 0x533d20  (from Camera.cpp)
    void Process();                                                                                                                                                                                                                                         // 0x534e40  (from Camera.cpp)
    void Process_FlyBy(CVector* t, float h, float a, float s);                                                                                                                                                                                                    // 0x5ca180  (from Camera.cpp)
    void DoAverageOnVector(CVector* p0, int a1); // 0x51ad00 (this unused; neighbours of CCam::GetUp 0x51adb0): out = (0, 0, 0)
    void GetSimpleTransformUp(CVector* p0);          // 0x51ad90 (this unused): out = (0, 0, 1)
    char GetWeaponFirstPersonOn();                                                                                                                                                                                                                                         // 0x516350  (from Camera.cpp)
    unsigned char ProcessDWBustedCam1(CEntity* subject, char param_3);                                                                                                                                                                                                     // 0x51fca0
    void Finalise_DW_CineyCams(float* param_2, float* param_3, float param_4, float param_5, float param_6, float param_7);                                                                                                                                               // 0x51a6c0 (gta-reversed, by behaviour)
    void GetCoreDataForDWCineyCamMode(CEntity** ent1, CEntity** ent2, CVector* pos, CVector* saved, CVector* at, CVector* right, CVector* up, CVector* moveSpeed, float* moveLength, CVector* turnSpeed, float* turnLength, class CColSphere* sphere); // 0x524170
    bool IsTimeToExitThisDWCineyCamMode(int param_1, float* param_2, float* param_3, float param_4, char param_5);                                                                                                                                                  // 0x524430 (gta-reversed, by behaviour)
    void Process_Cam_TwoPlayer_CalcSource(float param_1, float* param_2, float* param_3, float* param_4);                                                                                                                                                                            // 0x520050
    bool Process_Cam_TwoPlayer_TestLOSs(CVector pos);                                                                                                                                                                                                                        // 0x51ffa0
    // Camera.cpp (one of the camera's three CCams, 0x238 bytes, at CCamera +0x174)
    bool GetBoatLook_L_R_HeightOffset(float* out);                  // 0x516250 the target's flying handling's +0x20 (false: none)
    bool RotCamIfInFrontCar(CVector* pos, float heading); // 0x516af0 eases the heading (+0xbc) behind a vehicle target (gta-reversed, by behaviour)
    // fields by offset, only what the functions above touch
    // The constructor 0x51ae10 and the CCamera constructor 0x527ae0 write the defaults of
    // every field named here; the 12 flag bytes (+0x0..+0xb) are separate bytes.
    // names from gta-reversed (CCam), checked against the constructor 0x51ae10's values and the uses
    unsigned char m_bBelowMinDist; // +0x0
    unsigned char m_bBehindPlayerDesired; // +0x1
    unsigned char m_bCamLookingAtVector; // +0x2
    unsigned char m_bCollisionChecksOn; // +0x3
    char m_bFixingBeta; // +0x4 set when the target turned away, cleared once the heading caught up (0x516af0)
    unsigned char m_bTheHeightFixerVehicleIsATrain; // +0x5
    unsigned char m_bLookBehindCamWasInFront; // +0x6
    unsigned char m_bLookingBehind; // +0x7
    unsigned char m_bLookingLeft; // +0x8
    unsigned char m_bLookingRight; // +0x9
    unsigned char m_bResetStatics; // +0xa
    unsigned char m_bRotating; // +0xb
    unsigned short m_nMode; // +0xc gta-reversed (paired by offset: the 12 flag bytes come first); scripts 0xa25 read it
    char pad_e[2];
    unsigned int m_nFinishTime; // +0x10 the cutscene length in ms (0x5187e0)
    char m_nDoCollisionChecksOnFrameNum; // +0x14 set by Func_515ed0 (its 2nd argument)
    unsigned char m_collisionFrameByte1; // +0x15
    unsigned char m_collisionFrameByte2; // +0x16
    unsigned char m_collisionFrameByte3; // +0x17
    int m_nDoCollisionCheckEveryNumOfFrames; // +0x18
    int m_nFrameNumWereAt; // +0x1c
    int m_nRunningVectorArrayPos; // +0x20
    int m_nRunningVectorCounter; // +0x24
    int m_nDirectionWasLooking; // +0x28 0..3 (3 = forward; the look left / right / behind keys set the others)
    float m_fMaxRoleAngle; // +0x2c
    int m_fRoll; // +0x30 set by Func_515ed0 (its 1st argument)
    float m_fRollSpeed; // +0x34
    float m_fSyphonModeTargetZOffSet; // +0x38
    float m_fAmountFractionObscured; // +0x3c
    float m_fAlphaSpeedOverOneFrame; // +0x40 elevation delta (KeepTrackOfTheSpeed)
    float m_fBetaSpeedOverOneFrame; // +0x44 heading delta, wrapped into [-pi, pi) by Func_516190 (KeepTrackOfTheSpeed)
    float m_fBufferedTargetBeta; // +0x48
    float m_fBufferedTargetOrientation; // +0x4c
    float m_fBufferedTargetOrientationSpeed; // +0x50
    float m_fCamBufferedHeight; // +0x54
    float m_fCamBufferedHeightSpeed; // +0x58
    float m_fCloseInPedHeightOffset; // +0x5c
    float m_fCloseInPedHeightOffsetSpeed; // +0x60
    float m_fCloseInCarHeightOffset; // +0x64
    float m_fCloseInCarHeightOffsetSpeed; // +0x68
    float m_fDimensionOfHighestNearCar; // +0x6c
    float m_fDistanceBeforeChanges; // +0x70
    float m_fFovSpeedOverOneFrame; // +0x74 fov delta (KeepTrackOfTheSpeed)
    float m_fMinDistAwayFromCamWhenInterPolating; // +0x78
    float m_fPedBetweenCameraHeightOffset; // +0x7c
    float m_fPlayerInFrontSyphonAngleOffSet; // +0x80
    float m_fRadiusForDead; // +0x84
    float m_fRealGroundDist; // +0x88
    float m_fTargetBeta; // +0x8c
    float m_fTimeElapsedFloat; // +0x90 the cutscene time in ms (0x5ca180)
    float m_fTilt; // +0x94
    float m_fTiltSpeed; // +0x98
    float m_fTransitionBeta; // +0x9c a heading
    float m_fTrueBeta; // +0xa0
  float m_fTrueAlpha; // +0xa4
  float m_fInitialPlayerOrientation; // +0xa8
    float m_fVerticalAngle; // +0xac gta-reversed (paired by offset; field_bc is its m_fHorizontalAngle)
    float m_fAlphaSpeed; // +0xb0
    float m_fFOV; // +0xb4 the field of view
    float m_fFOVSpeed; // +0xb8
    float m_fHorizontalAngle; // +0xbc the heading
    float m_fBetaSpeed; // +0xc0 its speed
    // +0xc4..+0x123 (the mode functions' tuning values, defaults in 0x51ae10 / 0x5d99d0, and the aim
    // point +0x144.. of the look-at modes) are still read by offset in Camera.cpp: kept as bytes
    float m_fDistance; // +0xc4 (ctor 30.0)
    float m_fDistanceSpeed; // +0xc8
    float m_fCaMinDistance; // +0xcc
    float m_fCaMaxDistance; // +0xd0
    float m_fSpeedVar; // +0xd4 the smoothed speed passed to the mode functions (0x516ff4's dispatch: x * 0.895 + speed * 0.105)
    float m_fCameraHeightMultiplier; // +0xd8 (ctor 0.75)
    float m_fTargetZoomGroundOne; // +0xdc
    float m_fTargetZoomGroundTwo; // +0xe0
    float m_fTargetZoomGroundThree; // +0xe4
    float m_fTargetZoomOneZExtra; // +0xe8 (the follow-ped mode adds it to the pitch offset)
    float m_fTargetZoomTwoZExtra; // +0xec
    float m_fTargetZoomTwoInteriorZExtra; // +0xf0
    float m_fTargetZoomThreeZExtra; // +0xf4
    float m_fTargetZoomZCloseIn; // +0xf8
    float m_fMinRealGroundDist; // +0xfc
    float m_fTargetCloseInDist; // +0x100
    float m_fBeta_Targeting; // +0x104
    float m_fX_Targetting; // +0x108
    float m_fY_Targetting; // +0x10c
    // gta-reversed has CVehicle* m_pCarWeAreFocussingOn(+0x110) / m_pCarWeAreFocussingOnI(+0x114) here; 0x5202c0 uses +0x110 as an int 0/1 (player index, toggled by `(x - 1) & 1`) and +0x114 as a float ramp 0..1: behaviour decides
    // Android Core/Camera.h, player index and blend between the two cars (0x520050).
    int CarWeAreFocussingOn; // +0x110
    float CarWeAreFocussingOnI; // +0x114
    float m_fCamBumpedHorz; // +0x118 (ctor 1.0)
    float m_fCamBumpedVert; // +0x11c
    int m_nCamBumpedTime; // +0x120
    // +0x124: the per-frame deltas of position, target and up (KeepTrackOfTheSpeed, 0x5154c2; 0x516ff4 copies the 36 bytes).
    // +0x12c is both the z of the position delta and a bit that Func_515ef0 sets (sic: a conflict, see Camera.cpp)
    CamMotionDeltas m_deltas; // +0x124 (position delta Z / flag at +0x12c)
    CVector m_vecTargetCoorsForFudgeInter; // +0x148 (gta-reversed CCam::m_vecTargetCoorsForFudgeInter; here a copy of the front, 12 bytes)
    CVector m_vecCamFixedModeVector; // +0x154
    CVector m_vecCamFixedModeSource; // +0x160
    CVector m_vecCamFixedModeUpOffSet; // +0x16c
    CVector m_vecLastAboveWaterCamPosition; // +0x178
    CVector m_vecBufferedPlayerBodyOffset; // +0x184
    CVector m_vecFront; // +0x190 front (GetVectorsReadyForRW)
    CVector m_vecSource; // +0x19c the source position
    CVector m_vecSourceBeforeLookBehind; // +0x1a8
    CVector m_vecUp; // +0x1b4 up (GetVectorsReadyForRW)
    CVector m_avecPreviousVectors[2]; // +0x1c0
    CVector m_avecTargetHistoryPos[4]; // +0x1d8 the look-from points (ctor 0x51ae10 clears them)
    unsigned int m_anTargetHistoryTime[4]; // +0x208
    unsigned int m_nCurrentHistoryPoints; // +0x218
    class CEntity* m_pCamTargetEntity; // +0x21c the target entity (a CPed for the follow-ped mode 0x530790)
    float m_fCameraDistance; // +0x220
    float m_fIdealAlpha; // +0x224
    float m_fPlayerVelocity; // +0x228
    class CVehicle* m_pLastCarEntered; // +0x22c
    class CPed* m_pLastPedLookedAt; // +0x230
    unsigned char m_bFirstPersonRunAboutActive; // +0x234
    char pad_235[3];
};
typedef char CCam_size_check[sizeof(CCam) == 0x238 || sizeof(void*) != 4 ? 1 : -1];

float FTrunc(float x, int n); // 0x516610 x rounded at n decimals
void VecTrunc(CVector* v, int n); // 0x5166b0 the same on a vector
