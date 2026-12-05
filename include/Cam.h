#pragma once
#include "Vector.h"
struct CVector;
class CEntity;
// CCam: shared class of the units' copies CCam_5187, CCam_52a, CCam_530, CCam_534, CCam_5397, CCam_5ca, CCam_626, CCam_75d, CCam_768 (tools/promote.py).
// Layout 0x238 bytes. Member names from gta-reversed (CCam): its field order agrees with the constructor
// 0x51ae10's stores (value by value) and with the uses in unit_516ff4.cpp, so every offset below +0x234 is
// named after its counterpart. Where behaviour disagrees (+0x110/+0x114, +0x2c's value) the comment says so.
class CCam {
public:
    CCam() { Init(); } // 0x524790
    ~CCam() {}                // 0x515d30
    void Init();       // sub-camera defaults
    int Func_520c10(CVector* front); // 0x520c10 (on the aiming camera's front, mode 0x31)
    short GetMode() { return (short)m_nMode; } // +0xc the camera mode (gta-reversed CCam::m_nMode)
    CVector* GetSource() { return &m_vecSource; } // +0x19c
    void Func_51a0c0();  // 0x51a0c0 (the view/clip globals from the up, front, source and fov)
    __declspec(noinline) void Func_5192e0(float horz, float vert); // 0x5192e0 sets m_fCamBumpedHorz / Vert and the time (script 0x834: the call's ecx is the active CCam, 0x476316)
    void Func_516290();                                                                                                                                                                                                                                        // 0x516290  (from unit_516ff4.cpp)
    void Process_Fixed(CVector* t, float h, float a, float s);                                                                                                                                                                                                    // 0x52aac0  (from unit_516ff4.cpp)
    void Func_516380(CVector* pos, CVector* target, CVector* up, float* elev, float* heading, float* fov);                                                                                                                                                      // 0x516380  (from unit_516ff4.cpp)
    bool Func_516ee0();                                                                                                                                                                                                                                         // 0x516ee0  (from unit_516ff4.cpp)
    void Func_515ed0(int a0, char a1);                                                                                                                                                                                                                          // 0x515ed0
    void Func_515ef0(char a0);                                                                                                                                                                                                                                  // 0x515ef0
    void Func_516200();                                                                                                                                                                                                                                         // 0x516200
    void Process_1rstPersonPedOnPC(CVector* t, float h, float a, float s);                                                                                                                                                                                                    // 0x51b570  (from unit_516ff4.cpp)
    void Process_Editor(CVector* t, float h, float a, float s);                                                                                                                                                                                                    // 0x51be80  (from unit_516ff4.cpp)
    void Process_FollowPedWithMouse(float* t, float h, float a, float s);                                                                                                                                                                                                      // 0x51c3f0  (from unit_516ff4.cpp)
    void Process_M16_1stPerson(CVector* t, float h, float a, float s);                                                                                                                                                                                                    // 0x51d100  (from unit_516ff4.cpp)
    void Process_Rocket(CVector* t, float h, float a, float s, char f);                                                                                                                                                                                            // 0x51e840  (from unit_516ff4.cpp)
    unsigned int Process_WheelCam(CVector* t, float h, float a, float s);                                                                                                                                                                                            // 0x51ee50  (from unit_516ff4.cpp)
    void Process_AttachedCam();                                                                                                                                                                                                                                         // 0x51f890  (from unit_516ff4.cpp)
    void Process_Cam_TwoPlayer_Separate_Cars();                                                                                                                                                                                                                                         // 0x5202c0  (from unit_516ff4.cpp)
    void Process_Cam_TwoPlayer_Separate_Cars_TopDown();                                                                                                                                                                                                                                         // 0x520960  (from unit_516ff4.cpp)
    void Process_SpecialFixedForSyphon(CVector* t, float h, float a, float s);                                                                                                                                                                                                    // 0x524550  (from unit_516ff4.cpp)
    void Process_1stPerson(CVector* t, float h, float a, float s);                                                                                                                                                                                                    // 0x525070  (from unit_516ff4.cpp)
    bool ProcessArrestCamOne();                                                                                                                                                                                                                                         // 0x525760  (from unit_516ff4.cpp)
    unsigned int Func_522d20(int param_1, int param_2, float* param_3, float* param_4);                // 0x522d20 (called by 0x525760 with ecx = this)
    unsigned int Func_522f90(unsigned int param_1, int param_2, float* param_3, float* param_4);       // 0x522f90
    unsigned int Func_523100(unsigned int param_1, unsigned int param_2, float* param_3, float* param_4); // 0x523100
    void ProcessPedsDeadBaby();                                                                                                                                                                                                                                         // 0x526710  (from unit_516ff4.cpp)
    void Process_Cam_TwoPlayer_InCarAndShooting();                                                                                                                                                                                                                                         // 0x526c90  (from unit_516ff4.cpp)
    unsigned int Process_DW_HeliChaseCam(int a);                                                                                                                                                                                                                            // 0x527df0  (from unit_516ff4.cpp)
    unsigned int Process_DW_CamManCam(int a);                                                                                                                                                                                                                            // 0x528820  (from unit_516ff4.cpp)
    unsigned int Process_DW_BirdyCam(int a);                                                                                                                                                                                                                            // 0x528f70  (from unit_516ff4.cpp)
    unsigned int Process_DW_PlaneSpotterCam(int a);                                                                                                                                                                                                                            // 0x5298b0  (from unit_516ff4.cpp)
    unsigned short Process_DW_PlaneCam1(int a);                                                                                                                                                                                                                          // 0x529e00  (from unit_516ff4.cpp)
    unsigned short Process_DW_PlaneCam2(int a);                                                                                                                                                                                                                          // 0x52a2b0  (from unit_516ff4.cpp)
    unsigned short Process_DW_PlaneCam3(int a);                                                                                                                                                                                                                          // 0x52a750  (from unit_516ff4.cpp)
    unsigned int Func_52dde0();                                                                                                                                                                                                                                 // 0x52dde0  (from unit_516ff4.cpp)
    unsigned char Func_52e610(char a);                                                                                                                                                                                                                          // 0x52e610  (from unit_516ff4.cpp)
    void Process_AimWeapon(CVector* t, float h, float a, float s);                                                                                                                                                                                                    // 0x52ed00  (from unit_516ff4.cpp)
    void Process_FollowPed_SA(CVector* t, float h, float a, float s, bool f);                                                                                                                                                                                            // 0x530790  (from unit_516ff4.cpp)
    void Process_FollowCar_SA(CVector* t, float h, float a, float s, bool f);                                                                                                                                                                                            // 0x5321c0  (from unit_516ff4.cpp)
    void Process_Cam_TwoPlayer();                                                                                                                                                                                                                                         // 0x533d20  (from unit_516ff4.cpp)
    void Process();                                                                                                                                                                                                                                         // 0x534e40  (from unit_516ff4.cpp)
    void Process_FlyBy(CVector* t, float h, float a, float s);                                                                                                                                                                                                    // 0x5ca180  (from unit_516ff4.cpp)
    void GetForward(CVector* out);                                                                                                                                                                                                                              // 0x41dbf0  (from unit_7587d0.cpp)
    bool Func_517580();                                                                                                                                                                                                                                         // 0x517580  (from unit_7587d0.cpp)
    bool IsSphereVisible(CVector* c, float r);                                                                                                                                                                                                                  // 0x421f00  (from unit_768cb0.cpp)
    CVector* GetRight(CVector* out);                                                                                                                                                                                                                            // 0x41db90  (from unit_5105d8.cpp)
    void Func_51ad00(CVector* p0, int a1); // 0x51ad00 (this unused; neighbours of CCam::GetUp 0x51adb0): out = (0, 0, 0)
    void Func_51ad90(CVector* p0);          // 0x51ad90 (this unused): out = (0, 0, 1)
    bool Func_516350();                                                                                                                                                                                                                                         // 0x516350  (from unit_516ff4.cpp)
    unsigned char Func_51fca0(float param_2, char param_3);                                                                                                                                                                                                     // 0x51fca0  (CCam body calls; was Draft_51fca0 in the camera placeholder)
    void Func_51a6c0(float* param_2, float* param_3, float param_4, float param_5, float param_6, float param_7);                                                                                                                                               // 0x51a6c0  (CCam body calls; was Draft_51a6c0 in the camera placeholder)
    void Func_524170(int* param_2, int* param_3, unsigned int* param_4, unsigned int* param_5, unsigned int* param_6, float* param_7, float* param_8, unsigned int* param_9, float* param_10, unsigned int* param_11, float* param_12, unsigned int* param_13); // 0x524170  (CCam body calls; was Draft_524170 in the camera placeholder)
    unsigned int Func_524430(int param_1, float* param_2, float* param_3, unsigned int param_4, char param_5);                                                                                                                                                  // 0x524430  (CCam body calls; was Draft_524430 in the camera placeholder)
    void Func_520050(float param_1, float* param_2, float* param_3, float* param_4);                                                                                                                                                                            // 0x520050  (CCam body calls; was Draft_520050 in the camera placeholder)
    bool Func_51ffa0(CVector pos);                                                                                                                                                                                                                        // 0x51ffa0  (CCam body calls; was Draft_51ffa0 in the camera placeholder)
    // src/unit_5154c2.cpp (one of the camera's three CCams, 0x238 bytes, at CCamera +0x174)
    bool Func_516250(float* out);                  // 0x516250 the target's flying handling's +0x20 (false: none)
    bool Func_516af0(CVector* pos, float heading); // 0x516af0 eases the heading (+0xbc) behind a vehicle target
    // fields by offset, only what the functions above touch
    // The constructor 0x51ae10 (Func_51ae10) and the CCamera constructor 0x527ae0 write the defaults of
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
    char field_14; // +0x14 set by Func_515ed0 (its 2nd argument)
    unsigned char field_15; // +0x15
    unsigned char field_16; // +0x16
    unsigned char field_17; // +0x17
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
    float m_fAlphaSpeedOverOneFrame; // +0x40 elevation delta (Func_516380)
    float m_fBetaSpeedOverOneFrame; // +0x44 heading delta, wrapped into [-pi, pi) by Func_516190 (Func_516380)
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
    float m_fFovSpeedOverOneFrame; // +0x74 fov delta (Func_516380)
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
    // +0xc4..+0x123 (the mode functions' tuning values, defaults in Func_51ae10 / 0x5d99d0, and the aim
    // point +0x144.. of the look-at modes) are still read by offset in src/unit_516ff4.cpp: kept as bytes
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
    int field_110; // +0x110
    float field_114; // +0x114
    float m_fCamBumpedHorz; // +0x118 (ctor 1.0)
    float m_fCamBumpedVert; // +0x11c
    int m_nCamBumpedTime; // +0x120
    float field_124; // +0x124 position delta x (Func_516380)
    float field_128; // +0x128 position delta y (Func_516380)
    // +0x12c: the bit below (Func_515ef0) and the float z position delta of Func_516380 share these bytes (sic: a conflict, see unit_5154c2.cpp)
    unsigned char field_12c_b0 : 1; // +0x12c
    unsigned char : 7;
    char pad_12d[0x130 - 0x12d];
    float field_130; // +0x130 target delta x (Func_516380)
    float field_134; // +0x134 target delta y
    float field_138; // +0x138 target delta z
    float field_13c; // +0x13c up delta x
    float field_140; // +0x140 up delta y
    float field_144; // +0x144 up delta z
    CVector m_vecTargetCoorsForFudgeInter; // +0x148 (gta-reversed CCam::m_vecTargetCoorsForFudgeInter; here a copy of the front, 12 bytes)
    CVector m_vecCamFixedModeVector; // +0x154
    CVector m_vecCamFixedModeSource; // +0x160
    CVector m_vecCamFixedModeUpOffSet; // +0x16c
    CVector m_vecLastAboveWaterCamPosition; // +0x178
    CVector m_vecBufferedPlayerBodyOffset; // +0x184
    CVector m_vecFront; // +0x190 front (Func_516290)
    CVector m_vecSource; // +0x19c the source position
    CVector m_vecSourceBeforeLookBehind; // +0x1a8
    CVector m_vecUp; // +0x1b4 up (Func_516290)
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
