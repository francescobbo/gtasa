#pragma once
// The camera (0xbfc448; CCamera is its RTTI name) and its parts. Layout from the matched ctor 0x527ae0
// and the camera functions in src/unit_516ff4.cpp; fields not listed are still read by offset there.
#include <stdio.h>
#include "Matrix.h"
#include "Entity.h"
#include "Cam.h"
struct RwCamera; // RW SDK, only used by pointer (RwCamera.h)
class CGarage; // Garage.h

// 4-byte element of the camera's array at +0x960 (cleared by its ctor 0x515d10). Name and member from
// gta-reversed (CCamPathSplines::m_pArrPathData): 0x5ca030 reads the cutscene splines into a new[] block here.
struct CCamPathSplines {
    CCamPathSplines() { m_pArrPathData = 0; } // 0x515d10
    ~CCamPathSplines() {}                     // 0x515d20
    float* m_pArrPathData;
};
// 0x10-byte element of the camera's array at +0xcf4 (defaults from its ctor 0x51adf0). Name and members from
// gta-reversed (CamTweak, CCamera::m_aCamTweak[5]; the flag after the array is its
// m_bCameraVehicleTweaksInitialized, filled per model by 0x516990).
struct CamTweak {
    CamTweak() { // 0x51adf0
        ModelID = -1;
        Dist = 1.0f;
        Alt = 1.0f;
        Angle = 0.0f;
    }
    ~CamTweak(); // 0x515d60
    int ModelID;
    float Dist, Alt, Angle;
};
// 0xbfc448, the camera object. Methods by address; most camera functions still use local
// placeholder structs with raw offsets (B/W/D/F in src/unit_516ff4.cpp).
// Names from gta-reversed (CCamera): its bool/uint field order agrees with ours up to m_aCams (+0x174: the
// 0x59 active-cam byte and the 0x78/0x7c transition times match), so the fields up to there carry its names;
// the methods renamed from Func_<addr> have the same arguments and behaviour as theirs.
class CPed;
class CCamera : public CPlaceable {
public:
    __declspec(noinline) int GetFadingDirection();                                                         // 0x517500
    bool GetLookingLRBFirstPerson();                                                                             // 0x517580 the active sub-camera is in mode 16 (gta-reversed, by behaviour)
    void Func_518450(CVector* p0);                                                                  // 0x518450
    __declspec(noinline) void SetPercentAlongCutScene(float pct);                                               // 0x5187e0
    void Func_519530(CEntity* ped);                                                                    // 0x519530
    void Func_5195a0(CPed* p0);                                                                     // 0x5195a0
    void ProcessScriptedCommands();                                                                             // 0x5239e0 (gta-reversed, by behaviour)
    bool ConeCastCollisionResolve(CVector* a, CVector* b, CVector* out, float r, float p, float* frac);          // 0x527c60 (gta-reversed, by behaviour)
    void TakeControlAttachToEntity(CEntity* a, CEntity* veh, float* off, float* look, float f, unsigned short s, int mode); // 0x5190d0
    void RestoreCameraAfterMirror();                                                                             // 0x527c30 (gta-reversed, by behaviour)
    void SetCameraUpForMirror();                                                                             // 0x527bf0 (gta-reversed, by behaviour)
    void SetCameraDirectlyInFrontForFollowPed_CamOnAString();                                                                             // 0x5184c0 (gta-reversed, by behaviour)
    void AddShake(float duration, int unused0, int unused1, int unused2, int unused3); // 0x523380 starts the blend 0x519a60 runs (ca0 = 1, c90 = 1.0, c94 = now, c98 = now + duration) (gta-reversed, by behaviour)
    void LerpFOV(float a, float b, float c, unsigned char d);                                  // 0x519ab0
    void Func_518500(CEntity* entity);                                                                 // 0x518500 gta-reversed SetCameraDirectlyBehindForFollowPed_ForAPed_CamOnAString; 0x5185a0 is its ...InFront_... twin
    void SetCameraDirectlyInFrontForFollowPed_ForAPed_CamOnAString(CPed* ped);                                                                  // 0x5185a0 (gta-reversed, by behaviour)
    float GetSourceHeightAboveGround_523a00();                                                      // 0x523a00
    CCamera();                                                                                      // 0x527ae0
    void CamShake(float strength, float x, float y, float z);                                       // 0x517080 gta-reversed name
    ~CCamera();                                                                                     // 0x516f00
    void InitialiseScriptableComponents();
    void SetRwCamera(RwCamera* rwCamera);
    void HandleCameraMotionForDucking(CPed* ped, CVector* source, CVector* target, char flag); // 0x5198a0 raises both z by the ducking offset it eases towards (name from gta-reversed: same behaviour)
    void Func_518960(unsigned int mode);                                     // 0x518960 gta-reversed SetZoomValueCamStringScript (the camera's first sub-camera target)
    void Fade(float time, short dir);                                         // 0x5172f0: start a screen fade (dir 1 = to clear)
    void GetScreenRect_517220(struct CRect* r);                               // 0x517220 the picture area (without the widescreen borders)
    void DrawBorders_521770();                                                // 0x521770 the black widescreen borders
    void ProcessFade();                                                       // 0x517d00: fade step
    void ProcessMusicFade();                                                       // 0x517e30: sound fade step
    __declspec(noinline) void RestoreWithJumpCut(char a, char b, char c);     // 0x518690  (from unit_443e60.cpp)
    double Find3rdPersonQuickAimPitch();                                                     // 0x517410 (gta-reversed, by behaviour)
    unsigned int Func_52adc0(float a, float b);                               // 0x52adc0
    void Func_520e50(float* a, float* b, float* c, float d);                  // 0x520e50
    void Func_5d99d0();                                                       // 0x5d99d0
    void TakeControlWithSpline(short a);                                                // 0x519280 (gta-reversed, by behaviour)
    void VectorMoveLinear(CVector* end, CVector* start, float dur, bool smooth);   // 0x519960
    void VectorTrackLinear(CVector* end, CVector* start, float dur, bool smooth);   // 0x5199e0
    void ProcessVectorTrackLinear(float t);                                                // 0x519b80
    void ProcessVectorMoveLinear(float t);                                                // 0x519c90
    void ProcessFOVLerp(float t);                                                // 0x519da0
    void ResetDuckingSystem(CEntity* ped);                                              // 0x519710 (gta-reversed, by behaviour)
    void Func_5197b0(CEntity* ped, CVector* a, CVector* b, bool noBlend);        // 0x5197b0
    void Func_523520(float t);                                                // 0x523520
    void CopyCameraMatrixToRWCam(bool a0);                                                // 0x5176c0  (from unit_516ff4.cpp) (gta-reversed, by behaviour)
    void ProcessWideScreenOn();                                                       // 0x518000  (from unit_516ff4.cpp) (gta-reversed, by behaviour)
    void Func_518a40(CVector* pos, CVector* target, CVector* up, float* fov); // 0x518a40  (from unit_516ff4.cpp)
    void UpdateTargetEntity();                                                       // 0x518b30  (from unit_516ff4.cpp) (gta-reversed, by behaviour)
    void CalculateDerivedValues(bool a0, bool a1);                                        // 0x521f00  (from unit_516ff4.cpp)
    void CameraPedModeSpecialCases();                                                       // 0x522b30  (from unit_516ff4.cpp) (gta-reversed, by behaviour)
    void CalculateFrustumPlanes(bool second);                                            // 0x521d00 the frustum planes
    void ImproveNearClip(CEntity* veh, CEntity* ped, CVector* a, CVector* b);           // 0x523a30 near clip plane for the frame
    bool Func_52d7c0(CVector* a, CVector* b);                                 // 0x52d7c0 pulls a towards b when a swept sphere hits
    void Func_5233d0();                                                       // 0x5233d0  (from unit_516ff4.cpp)
    void Func_523440();                                                       // 0x523440  (from unit_516ff4.cpp)
    void Func_5234b0();                                                       // 0x5234b0  (from unit_516ff4.cpp)
    void Func_527d90();                                                       // 0x527d90  (from unit_516ff4.cpp)
    void Func_536010();                                                       // 0x536010  (from unit_516ff4.cpp)
    __forceinline void ApplyMode_536(char b176);                              // placeholder name (inline helper of Func_536010, unit_516ff4.cpp)
    // callees of Func_536010, declared by address (defined in unit_516ff4.cpp under other placeholder classes)
    __declspec(noinline) void StartTransition(int mode);                           // 0x522050
    bool GetArrPosForVehicleType(int type, int* idx);                                      // 0x517620 (gta-reversed, by behaviour)
    void Func_534b20();                                                        // 0x534b20
    void Func_534990();                                                        // 0x534990
    void Func_534cb0();                                                        // 0x534cb0
    void Func_534810();                                                        // 0x534810
    void Func_534690();                                                        // 0x534690
    void Func_5397c0();                                                        // 0x5397c0  (from unit_516ff4.cpp)
    unsigned GetCutSceneFinishTime();                                                    // 0x5174a0  (from unit_5c04d8.cpp) (gta-reversed, by behaviour)
    int GetScreenFadeStatus();                                                         // 0x517530  (from unit_5c04d8.cpp) (gta-reversed, by behaviour)
    void Func_518230();                                                        // 0x518230  (from unit_5c04d8.cpp)
    void Func_5188d0();                                                        // 0x5188d0  (from unit_5c04d8.cpp)
    __declspec(noinline) void DeleteCutSceneCamDataMemory();                                   // 0x5ca000  (from unit_5c04d8.cpp)
    __declspec(noinline) void LoadCutsceneSplines(FILE* f);                            // 0x5ca030 reads the cutscene camera splines into field_960
    __declspec(noinline) void ClearPlayerWeaponMode();                                   // 0x5171e0  (from unit_627771.cpp)
    bool Using1stPersonWeaponMode();                                                        // 0x518770  (from unit_627771.cpp) (gta-reversed, by behaviour)
    short SetNewPlayerWeaponMode(short a0, short a1, short a2);                           // 0x518740 camera mode  (from TaskSimplePlayerOnFoot.cpp) (gta-reversed, by behaviour)
    void Func_5192b0(CVector* v);                                              // 0x5192b0 aim target  (from TaskSimplePlayerOnFoot.cpp)
    char IsExtraEntityToIgnore(CEntity* e);                                              // 0x519690  (from unit_40ff50.cpp) (gta-reversed, by behaviour)
    bool IsSphereVisibleM(CVector* c, float r, void* m);                       // 0x421df0 (own name: overloads with two addresses resolve to neither)  (from CarCtrl.cpp)
    bool IsSphereVisible(CVector* c, float r);                                 // 0x421f00  (from CarCtrl.cpp)
    bool Func_74d2b0(CVector* c, float r);                                     // 0x74d2b0 0x421df0 with the matrix at +0xa4c
    int Func_5175b0();                                                         // 0x5175b0  (from CarCtrl.cpp)
    __declspec(noinline) void SetMotionBlur(int a, int b, int c, int d, int e);  // 0x5186d0  (from unit_443e60.cpp)
    void SetCameraDirectlyBehindForFollowPed();                                // 0x518480  (from TheScripts.cpp)
    __declspec(noinline) void SetCamPositionForFixedMode(void* pos, void* zero);              // 0x518640  (from unit_49f47b.cpp)
    void TakeControl(CPhysical* entity, short mode, unsigned short a2, int a3);     // 0x518f70  (from unit_49f47b.cpp) (gta-reversed, by behaviour)
    char Get_Just_Switched_Status();                                           // 0x517520  (from AEAudioHardware.cpp)
    void InitCameraVehicleTweaks();                                                        // 0x516990  (from unit_5154c2.cpp) (gta-reversed, by behaviour)
    void ApplyVehicleCameraTweaks(CEntity* veh);                                               // 0x516a80  (from unit_5154c2.cpp) (gta-reversed, by behaviour)
    __declspec(noinline) void CameraVehicleModeSpecialCases(CEntity* veh);                          // 0x5195f0  (from unit_516ff4.cpp)
    void RenderMotionBlur();                                                        // 0x518060  (from unit_5483f0.cpp) (gta-reversed, by behaviour)
    __declspec(noinline) void SetMotionBlurAlpha(int a);                              // 0x518710  (from unit_5483f0.cpp)
    float FindCamFOV();                                                       // 0x5173f0  (from unit_560fe0.cpp) (gta-reversed, by behaviour)
    float CalculateGroundHeight(int a);                                                  // 0x521af0  (from unit_560fe0.cpp) (gta-reversed, by behaviour)
    __declspec(noinline) char GetFading();                                   // 0x5174f0  (from unit_586ad0.cpp)
    __declspec(noinline) float GetPositionAlongSpline();                                  // 0x5176a0
    __declspec(noinline) void SetZoomValueFollowPedScript(short a0);                           // 0x518900
    __declspec(noinline) void StartCooperativeCamMode();                                   // 0x518a10
    __declspec(noinline) char Func_518a30(char a0);                            // 0x518a30
    __declspec(noinline) void RandomizeCamSettings();                                   // 0x51a9c0 scales the five settings at +0x18..+0x28 by random factors (the receiver is the 0x9c-byte settings record at 0xbfd238 that 0x51aaf0 fills)
    __declspec(noinline) void SetDefaultCamSettings();                                // 0x51aaf0 the defaults of the camera settings
    __declspec(noinline) void StartTransitionWhenNotFinishedInter(int a0);                             // 0x522b20
    __declspec(noinline) void SetNearClipScript(float a0);                           // 0x518720  (from unit_5c04d8.cpp)
    __declspec(noinline) void FinishCutscene();                                   // 0x521860  (from unit_5c04d8.cpp)
    CVector* Func_517570();                                                    // 0x517570 (camera position)  (from CopPed.cpp)
    bool GetLookingForwardFirstPerson();                                                        // 0x5175f0  (from Automobile.cpp) (gta-reversed, by behaviour)
    void AddShakeSimple(float dur, int a, float target);                          // 0x519a60  (from TheScripts.cpp)
    void DealWithMirrorBeforeConstructRenderList(bool on, float x, float y, float z, float w, CMatrix* m); // 0x517c50  (from unit_74c880.cpp) (gta-reversed, by behaviour)
    void SetParametersForScriptInterpolation(float a, float b, int c);                                 // 0x5187b0  (from TheScripts.cpp) (gta-reversed, by behaviour)
    void Func_5180a0();                                                        // 0x5180a0  (from TheScripts.cpp)
    void SetWideScreenOn();                                                        // 0x5188c0  (from TheScripts.cpp) (gta-reversed, by behaviour)
    void TakeControlNoEntity(CVector* v, short a, int mode);                           // 0x519060  (from TheScripts.cpp) (gta-reversed, by behaviour)
    int VectorTrackRunning(); // 0x47a110 the time is not past field_c60 (gta-reversed, by behaviour)
    int VectorMoveRunning(); // 0x47a150 the time is not past field_cc0 (gta-reversed, by behaviour)
    void Func_4681f0(char a0); // 0x4681f0 field_cf0 = a0
    void Func_468390(char a0); // 0x468390 field_2a = a0 unless it is 57 or 58
    void Func_479df0(char a0); // 0x479df0 field_cef = a0
    void Func_479e00(char a0); // 0x479e00 field_cee = a0
    void Func_479e10(char a0); // 0x479e10 field_ced = a0
    unsigned int Func_521880(float range, CVector at, float* start, float* end);         // 0x521880 (ecx = 0xbfc448 at every caller; the aim line)
    bool Func_52bac0(unsigned int action);                                                                 // 0x52bac0 (ecx = the camera at 0x53474b..; reads +0x958 and the player ped)
    unsigned char field_18; // +0x18 (CCamera::Func_5d99d0 clears from here on: memset(+0x18, 0, 0xd60))
    unsigned char field_19; // +0x19
    unsigned char m_bCamDirectlyBehind; // +0x1a (the camera's flags, set by the look-back / aim modes)
    unsigned char m_bCamDirectlyInFront; // +0x1b
    unsigned char field_1c; // +0x1c
    unsigned char m_bCutsceneFinished; // +0x1d
    unsigned char field_1e; // +0x1e
    unsigned char field_1f; // +0x1f (a 16-bit store at +0x1f also writes +0x20, unit_516ff4 Func_536010)
    unsigned char field_20; // +0x20
    unsigned char field_21; // +0x21
    unsigned char field_22; // +0x22
    unsigned char field_23; // +0x23
    unsigned char field_24; // +0x24
    unsigned char field_25; // +0x25 (a 16-bit store at +0x25 also writes +0x26)
    unsigned char m_bPlayerIsInGarage; // +0x26
    unsigned char field_27; // +0x27
    unsigned char m_bJustCameOutOfGarage; // +0x28
    unsigned char field_29; // +0x29
    unsigned char m_bJust_Switched; // +0x2a set on a cut (heading jump, mode change), cleared each frame
    unsigned char m_bLookingAtPlayer; // +0x2b (a short write here also clears +0x2c) (gta-reversed, by use)
    unsigned char m_bLookingAtVector; // +0x2c (gta-reversed, by use)
    unsigned char field_2d; // +0x2d
    unsigned char field_2e; // +0x2e (a short write here also clears +0x2f)
    unsigned char field_2f; // +0x2f
    unsigned char field_30; // +0x30 (a short write here also sets +0x31)
    unsigned char m_bUseNearClipScript; // +0x31
    unsigned char m_bStartInterScript; // +0x32 (gta-reversed, by use)
    unsigned char field_33; // +0x33
    unsigned char field_34; // +0x34
    unsigned char field_35; // +0x35
    unsigned char m_bUseSpecialFovTrain; // +0x36 the fov override flag (field_130 is that fov)
    unsigned char field_37; // +0x37
    unsigned char m_bUseScriptZoomValuePed; // +0x38
    unsigned char m_bUseScriptZoomValueCar; // +0x39 (0x518960 sets it; gta-reversed name)
    unsigned char m_bWaitForInterpolToFinish; // +0x3a
    unsigned char field_3b; // +0x3b (set to 0 by 0x522050)
    unsigned char field_3c; // +0x3c
    unsigned char field_3d; // +0x3d
    unsigned char field_3e; // +0x3e
    unsigned char field_3f; // +0x3f
    unsigned char field_40; // +0x40
    unsigned char field_41; // +0x41 (an int write from 0x41 also sets +0x43 and +0x44)
    unsigned char field_42; // +0x42
    unsigned char m_bCooperativeCamMode; // +0x43
    unsigned char m_bAllowShootingWith2PlayersInCar; // +0x44
    unsigned char field_45; // +0x45
    short m_nModeForTwoPlayersSeparateCars; // +0x46 (two players in separate cars; gta-reversed name, by use in 0x516ff4 593-595)
    short m_nModeForTwoPlayersSameCarShootingAllowed; // +0x48 (two players in one car, shooting allowed; gta-reversed name, by use)
    short m_nModeForTwoPlayersSameCarShootingNotAllowed; // +0x4a (two players in one car, shooting not allowed; gta-reversed name, by use)
    short m_nModeForTwoPlayersNotBothInCar; // +0x4c (gta-reversed name, by use: the default branch)
    unsigned char m_bGarageFixedCamPositionSet; // +0x4e
    unsigned char m_bDoingSpecialInterp; // +0x4f
    unsigned char field_50; // +0x50
    unsigned char m_bFading; // +0x51
    unsigned char m_bMusicFading; // +0x52 (gta-reversed, by use)
    unsigned char m_bMusicFadedOut; // +0x53
    unsigned char field_54; // +0x54 flag (set from Func_760840() when field_1e == 1, read by the zoom code in 0x536010; no name proved)
    unsigned char m_bFadeTargetIsSplashScreen; // +0x55
    unsigned char field_56; // +0x56 (the reset at 0x5d99d0 clears it)
    unsigned char field_57; // +0x57 (set to 1 by 0x522050)
    unsigned char m_bTransitionState; // +0x58 blending between the sub-cameras (start +0x78, length +0x7c)
    unsigned char m_nActiveCam; // +0x59 the active sub-camera (0 or 1)
    char pad_5a[2];                              // +0x5a
    unsigned int m_nCamShakeStart;               // +0x5c (gta-reversed name; CamShake and the shake strength in 0x517000)
    int field_60; // +0x60
    int m_nLongestTimeInMill; // +0x64 (gta-reversed name; the reset 0x5d99d0 sets 5000)
    char pad_68[4];                              // +0x68
    int field_6c; // +0x6c
    int field_70; // +0x70
    int field_74; // +0x74
    int m_nTimeTransitionStart;                  // +0x78 (gta-reversed name; set when a transition starts)
    int m_nTransitionDuration;                   // +0x7c (gta-reversed name)
    int m_nTransitionDurationTargetCoors;        // +0x80 (gta-reversed name)
    int m_nBlurBlue; // +0x84
    int m_nBlurGreen; // +0x88
    int m_nBlurRed; // +0x8c
    int m_nBlurAlpha; // +0x90
    int m_nWorkOutSpeedThisNumFrames; // +0x94 frames averaged for the camera speed (gta-reversed name; code comment in 0x5397c0)
    int m_nNumFramesSoFar; // +0x98 frames counted so far (gta-reversed name)
    char pad_9c[0xa0 - 0x9c];                    // +0x9c
    int m_nMotionBlur; // +0xa0
    int m_nMotionBlurAddAlpha; // +0xa4
    int field_a8; // +0xa8 (0x536010 compares field_ac with it and wraps field_ac to 1; reset to 6 by 0x5d99d0)
    int field_ac; // +0xac (the counter of 0x536010)
    int m_nWhoIsInControlOfTheCamera; // +0xb0 the mode argument of 0x5190d0 (TakeControlAttachToEntity: skipped when it is 2 and this is already 1) (gta-reversed, by use)
    int m_nCarZoom; // +0xb4 car zoom level (0..5, cycled by the zoom keys in 0x5397c0)
    float field_b8; // +0xb8 car zoom table value (0x5397c0 picks it by field_b4)
    float field_bc; // +0xbc car zoom total (starts at field_b8)
    float field_c0; // +0xc0 car zoom smoothed (Approach to m_fCarZoomValueScript)
    float m_fCarZoomValueScript; // +0xc4 (0x518960 stores a table value; gta-reversed name)
    int field_c8; // +0xc8 ped zoom level (0x5397c0)
    float field_cc; // +0xcc ped zoom table value
    float field_d0; // +0xd0
    float field_d4; // +0xd4 ped zoom smoothed (Approach to m_fPedZoomValueScript)
    float m_fPedZoomValueScript; // +0xd8
    float field_dc; // +0xdc the camera's forward direction in 2d, normalised (0x521f00)
    float field_e0; // +0xe0 its y
    float m_fDistToWavyWater; // +0xe4 the distance to the nearest wavy water (set by WaterLevel.cpp, read by the ambience audio; name by behaviour)
    float m_fWavyWaterLevel; // +0xe8 that water's level (z) (name by behaviour)
    float m_fFOVDuringInter; // +0xec (gta-reversed name; StoreValuesDuringInterPol 0x518a40 stores it)
    float field_f0; // +0xf0 (70 / gFov, then scaled by g_940130)
    float field_f4; // +0xf4 (copy of field_f0 before the scaling)
    float field_f8; // +0xf8 (copy of the sub-camera's alpha speed, +0x40 of its CCam, by 0x522050)
    char pad_fc[0x100 - 0xfc];                   // +0xfc
    float m_fAlphaDuringInterPol; // +0x100 (gta-reversed name; atan of the distance on the ground vs z, 0x518a40)
    float m_fBetaDuringInterPol; // +0x104 (gta-reversed name; atan(x, y), 0x518a40)
    float field_108; // +0x108 (copy of the sub-camera's beta speed, +0x44 of its CCam, by 0x522050)
    char pad_10c[0x110 - 0x10c];                 // +0x10c
    float field_110; // +0x110 the fov the interpolation starts from (passed to 0x518a40 by 0x5397c0)
    float m_fFOVSpeedAtStartInter; // +0x114 (gta-reversed name; 0x5397c0 adds it times the step)
    float m_fStartingBetaForInterPol; // +0x118
    float m_fStartingAlphaForInterPol; // +0x11c
    float m_fPedOrientForBehindOrInFront; // +0x120 (float: the heading GetATanOfXY gives; written as float by unit_516ff4.cpp and unit_5d7270.cpp)
    float m_fCameraAverageSpeed; // +0x124 (gta-reversed name; the average over field 0x94 frames, 0x5397c0)
    float m_fCameraSpeedSoFar; // +0x128 (gta-reversed name)
    float m_fCamShakeForce; // +0x12c (gta-reversed name; CamShake 0x5397c0 and 0x517000)
    float m_fFovForTrain; // +0x130 the overridden fov (when field_36 is 1)
    float m_fFOV_Wide_Screen; // +0x134 (gta-reversed name; 0.3 of the active fov while widescreen)
    float m_fNearClipScript; // +0x138
    char pad_13c[0x140 - 0x13c];
    float m_fPositionAlongSpline; // +0x140
    float m_fScreenReductionPercentage; // +0x144 (gta-reversed name; 30 while widescreen, 0x5397c0)
    float field_148; // +0x148 (the reset 0x5d99d0 sets 0)
    float m_fCamVerticalAngle; // +0x14c a sub-camera's vertical angle, stored by its process code in unit_516ff4.cpp (name by behaviour)
    float field_150; // +0x150 (0x5397c0 keeps it plus pi as a heading; not named)
    float field_154; // +0x154 (the reset 0x5d99d0 sets 1.0)
    float field_158; // +0x158 (CameraPedModeSpecialCases 0x522b30: the blend of field_160 and field_15c)
    float field_15c; // +0x15c (the ground height above the ped, set by 0x522b30 every 12th frame)
    float field_160; // +0x160 (the previous field_15c, copied by 0x522b30 before each update)
    float m_fAvoidTheGeometryProbsTimer; // +0x164 (reset to 0 by 0x520050) (gta-reversed, by use)
    unsigned short field_168; // +0x168 (set to 1 or 0xffff by 0x520050: a sign)
    char pad_16a[2];                             // +0x16a
    float m_fWideScreenReductionAmount; // +0x16c (gta-reversed name; 1.0 while widescreen)
    float m_fStartingFOVForInterPol; // +0x170 (gta-reversed name)
    CCam m_cams[3]; // +0x174 (0x238 bytes each)
    CGarage* m_pToGarageWeAreIn; // +0x81c a garage the camera is in (cast to the garage record, 0x536..); zeroed by 0x5d99d0
    CGarage* m_pToGarageWeAreInForHackAvoidFirstPerson; // +0x820 (zeroed by 0x5d99d0)
    short m_nRequestedMode; // +0x824 a requested mode (0x536010 uses it when non-zero)
    char pad_826[0x830 - 0x826]; // +0x826
    short field_830; // +0x830
    char pad_832[2];
    float field_834; // +0x834
    short field_838; // +0x838
    short field_83a; // +0x83a
    CVector field_83c; // +0x83c the camera position of the previous frame (0x5397c0 speed average)
    CVector field_848; // +0x848 the camera position at the start of 0x5397c0 (matrix pos or +0x4)
    CVector field_854; // +0x854 (0x5192b0)
    CVector m_vecFixedModeVector; // +0x860 (gta-reversed, by use)
    CVector field_86c; // +0x86c (0x518640)
    CVector field_878; // +0x878 (0x518640)
    CVector field_884; // +0x884 (0x518450)
    CVector field_890; // +0x890 sub-camera blend (0x5397c0)
    CVector field_89c; // +0x89c sub-camera blend (0x5397c0): copied to field_8e4 when the blend starts
    CVector field_8a8; // +0x8a8 sub-camera blend (0x5397c0)
    CamMotionDeltas field_8b4; // +0x8b4 sub-camera blend (0x5397c0): the active cam's deltas at the start of a transition (position, target, up at +0x8b4, +0x8c0, +0x8cc)
    CVector field_8d8; // +0x8d8 sub-camera blend (0x5397c0): the interpolated position
    CVector field_8e4; // +0x8e4 the target (0x5397c0 passes it to 0x518a40)
    CVector field_8f0; // +0x8f0 the up vector (0x5397c0 passes it to 0x518a40)
    CVector field_8fc; // +0x8fc added to the position (0x5397c0); zeroed by 0x520e50
    CVector field_908; // +0x908 (0x517570)
    CVector field_914; // +0x914 the position stored by 0x518a40
    CVector field_920; // +0x920 the target stored by 0x518a40
    CVector field_92c; // +0x92c the up vector stored by 0x518a40
    CVector m_vecAttachedCamOffset; // +0x938 TakeControlAttachToEntity (0x5190d0): the offset argument (gta-reversed, by use)
    CVector field_944; // +0x944 the look-at argument
    float m_fAttachedCamAngle;   // +0x950 the float argument (gta-reversed, by use)
    RwCamera* m_pRwCamera; // +0x954 the RenderWare camera (0x518880) (gta-reversed, by use)
    CEntity* m_pFollowedEntity; // +0x958 the followed entity (a registered reference; uses in 0x516ff4 and 0x5d7270 are CEntity*)
    CEntity* m_pAttachedEntity; // +0x95c a registered reference (0x5190d0: the vehicle, or the player's ped) (gta-reversed, by use)
    CCamPathSplines field_960[4]; // +0x960 (gta-reversed m_aPathArray)
    unsigned char m_bMirrorActive; // +0x970 the mirror flag (0x517c50 stores its bool argument; when set, +0xadc and +0xa94 are used)
    unsigned char m_bResetOldMatrix; // +0x971 (gta-reversed, by use)
    char pad_972[2];
    CMatrix field_974; // +0x974 (the placeable's matrix; written each frame by 0x5397c0)
    CMatrix field_9bc; // +0x9bc (six separate members: the ctors are unrolled)
    CMatrix m_mViewMatrix; // +0xa04 (attached to the rw camera's frame, 0x518880) (gta-reversed, by use)
    CMatrix field_a4c; // +0xa4c the inverse of +0x974 (0x521f00)
    CMatrix field_a94; // +0xa94
    CMatrix field_adc; // +0xadc
    CVector m_avecFrustumNormals[4]; // +0xb24 gta-reversed (paired by offset: then the world normals +0xb54, mirror +0xb84, offsets +0xbb4 / +0xbc4, as 0x521d00 lays them out)
    CVector field_b54[4]; // +0xb54 the frustum normals in world space (0x521d00)
    CVector field_b84[4]; // +0xb84 the same, the mirror (second) set
    float field_bb4[4]; // +0xbb4 each normal's dot with the camera position
    float field_bc4[4]; // +0xbc4 the same, the mirror set
    char pad_bd4[0xbfc - 0xbd4]; // +0xbd4
    float m_fFadeAlpha; // +0xbfc (gta-reversed, same offset; by use in 0x516ff4: the 0..255 fade value)
    float m_fEffectsFaderScalingFactor; // +0xc00 (gta-reversed; passed to AudioEngine in 0x516ff4)
    float m_fFadeDuration; // +0xc04 (gta-reversed; the time argument of 0x516ff4)
    float m_fTimeToFadeMusic; // +0xc08 (gta-reversed; by use in 0x516ff4)
    float m_fTimeToWaitToFadeMusic; // +0xc0c (gta-reversed; by use in 0x516ff4)
    float m_fFractionInterToStopMoving; // +0xc10 (gta-reversed; default 0.25 set in 0x5d7270)
    float m_fFractionInterToStopCatchUp; // +0xc14 (gta-reversed; default 0.75 set in 0x5d7270)
    float m_fFractionInterToStopMovingTarget; // +0xc18 (gta-reversed; by use in 0x516ff4)
    float m_fFractionInterToStopCatchUpTarget; // +0xc1c (gta-reversed; by use in 0x516ff4)
    float m_fGaitSwayBuffer; // +0xc20 (gta-reversed; default 0.85 set in 0x5d7270)
    float m_fScriptPercentageInterToStopMoving; // +0xc24 (gta-reversed; 0x516ff4 stores a / 100 here)
    float m_fScriptPercentageInterToCatchUp; // +0xc28 (gta-reversed; 0x516ff4 stores b / 100 here)
    int m_nScriptTimeForInterpolation; // +0xc2c (gta-reversed; by use in 0x516ff4)
    short m_nFadeInOutFlag; // +0xc30 (gta-reversed m_nFadeInOutFlag; by use in 0x516ff4)
    char pad_c32[2]; // +0xc32
    int m_nModeObbeCamIsInForCar; // +0xc34 (gta-reversed, same default: 30, set in 0x516ff4)
    short m_nModeToGoTo; // +0xc38 0x5190d0 sets 0x2f (gta-reversed, by use)
    short m_nMusicFadingDirection; // +0xc3a (gta-reversed, same offset; by use in 0x516ff4)
    unsigned short m_nTypeOfSwitch; // +0xc3c the unsigned short argument of 0x5190d0 (gta-reversed, by use)
    char pad_c3e[2]; // +0xc3e
    int m_nFadeStartTime; // +0xc40 (gta-reversed, same offset; gTimeMs when a fade starts)
    int m_nFadeTimeStartedMusic; // +0xc44 (gta-reversed, same offset; gTimeMs when the music fade starts)
    int m_nExtraEntitiesCount;      // +0xc48 the number of entries in the list at +0xc4c
    void* m_pExtraEntity[2]; // +0xc4c entity list: two slots before field_c54, indexed by field_c48 (gta-reversed, by use)
    float m_fDuckCamMotionFactor;    // +0xc54
    float m_fDuckAimCamMotionFactor;    // +0xc58 (gta-reversed, by use)
    float m_fTrackLinearStartTime; // +0xc5c start time of the vector blend 0x5199e0 (0x519b00 sets -1) (gta-reversed, by use)
    float m_fTrackLinearEndTime; // +0xc60 end time of that blend: now + dur (0x5199e0), compared with the time by 0x47a110
    CVector field_c64; // +0xc64 blend start (0x5199e0)
    CVector field_c70; // +0xc70 blend end
    unsigned char m_bTrackLinearWithEase; // +0xc7c eased blend (sine) when set (gta-reversed, by use)
    char pad_c7d[3];
    CVector m_vecTrackLinear; // +0xc80 the blended vector (0x519b80) (gta-reversed, by use)
    unsigned char m_bVecTrackLinearProcessed; // +0xc8c blend 0x519b80 has run (gta-reversed, by use)
    char pad_c8d[3];
    float m_fShakeIntensity; // +0xc90 (0x519a60 target) (gta-reversed, by use)
    float m_fStartShakeTime; // +0xc94 start time (0x519a60) (gta-reversed, by use)
    float m_fEndShakeTime; // +0xc98 end time (0x519a60) (gta-reversed, by use)
    char pad_c9c[4];
    int m_nShakeType; // +0xca0 (gta-reversed, by use)
    float field_ca4; // +0xca4 start time of the blend 0x519da0 (0x519b00 sets -1)
    float m_fEndZoomTime; // +0xca8 its end time (gta-reversed, by use)
    float m_fZoomInFactor; // +0xcac (gta-reversed, by use)
    float m_fZoomOutFactor; // +0xcb0 (gta-reversed, by use)
    unsigned char m_nZoomMode; // +0xcb4 (gta-reversed, by use)
    unsigned char m_bFOVLerpProcessed; // +0xcb5 (gta-reversed, by use)
    char pad_cb6[2];
    float field_cb8; // +0xcb8 written by the FOV lerp 0x519da0
    float m_fMoveLinearStartTime; // +0xcbc start time of the vector blend 0x519960 (gta-reversed, by use)
    float m_fMoveLinearEndTime; // +0xcc0 end time of that blend: now + dur (0x519960), compared with the time by 0x47a150
    CVector field_cc4; // +0xcc4 blend start (0x519960)
    CVector field_cd0; // +0xcd0 blend end
    unsigned char m_bMoveLinearWithEase; // +0xcdc eased blend (sine) when set (gta-reversed, by use)
    char pad_cdd[3];
    CVector field_ce0; // +0xce0 the blended vector (0x519c90)
    unsigned char m_bVecMoveLinearProcessed; // +0xcec blend 0x519c90 has run (gta-reversed, by use)
    unsigned char m_bBlockZoom; // +0xced
    unsigned char m_bCameraPersistPosition; // +0xcee
    unsigned char m_bCameraPersistTrack; // +0xcef
    unsigned char m_bCinemaCamera; // +0xcf0
    char pad_cf1[3];
    CamTweak field_cf4[5]; // +0xcf4 (gta-reversed m_aCamTweak)
    unsigned char m_bCameraVehicleTweaksInitialized;     // +0xd44 per-model vehicle settings filled (0x516990)
    float field_d48;             // +0xd48 current entry (0x516a80)
    float field_d4c;             // +0xd4c
    float field_d50;             // +0xd50
    int field_d54;               // +0xd54 model of the current entry
    int field_d58;               // +0xd58 unused (gta-reversed: field_D58..field_D74); the object is 0xd78 bytes: 0x463a40 allocates 0xd78
    int field_d5c;               // +0xd5c and copies exactly 0x35e dwords from gCamera (0xbfc448), the next global (gSavedCameraMatrix) starts at 0xbfd1c0
    int field_d60;               // +0xd60
    int field_d64;               // +0xd64
    int field_d68;               // +0xd68
    int field_d6c;               // +0xd6c
    int field_d70;               // +0xd70
    int field_d74;               // +0xd74
};
typedef char CCamera_size_check[sizeof(CCamera) == 0xd78 || sizeof(void*) != 4 ? 1 : -1];

// A 0x94-byte entry of the camera shake table at 0xbfc0c0 (6 entries by its static initializer, indexed by CCamera +0xca0).
// Name from behaviour (no RTTI/string): 0x51a240 integrates three angles with random pushes towards 0
// and builds a rotation matrix from them; 0x523520 turns the active camera's front/up by it.
// Layout from 0x51a180, 0x51a240, 0x524370, 0x523520 (SetEntry): +0 angles, +0xc their limits, +0x18 random
// push range, +0x24 angular speed, +0x30 damping, +0x3c a CMatrix (0x5247a0 clears its +0x40/+0x44),
// +0x84/+0x88 push scale range, +0x8c kick period, +0x90 kick size.
struct CCamShakeEntry_94 {
    float field_0, field_4, field_8;         // +0x0 angles
    CVector field_c;                         // +0xc limits (x, y, z: +0xc, +0x10, +0x14)
    CVector field_18;                        // +0x18 random push range (x, y, z: +0x18, +0x1c, +0x20)
    float field_24, field_28, field_2c;      // +0x24 angular speed
    CVector field_30;                        // +0x30 damping (x, y, z: +0x30, +0x34, +0x38)
    CMatrix field_3c;                     // +0x3c the shake rotation (0x51a240); the first entry's is 0xbfc0fc
    float field_84;                          // +0x84
    float field_88;                          // +0x88
    int field_8c;                            // +0x8c
    float field_90;                          // +0x90
    CCamShakeEntry_94();                     // 0x5247a0
    ~CCamShakeEntry_94();                    // 0x515d70 (only the matrix at +0x3c is destroyed)
    void Func_524370();                      // 0x524370 sets the defaults
    __declspec(noinline) void Func_51a180(); // 0x51a180 clears the angles, picks the speed at random
    void Func_51a240(float t);               // 0x51a240
};
typedef char CCamShakeEntry_94_size_check[sizeof(CCamShakeEntry_94) == 0x94 || sizeof(void*) != 4 ? 1 : -1];
// One 0x18-byte record of the camera zoom table at 0x93ef60 (selected by 0x519310 / 0x519420 / 0x519470;
// used by the camera's sphere sweep 0x52d7c0 and near clip 0x519340). Name inferred from that behaviour.
struct CCamZoomRecord {
    float field_0;  // +0x0 scales the swept sphere's radius
    float field_4;  // +0x4 upper limit of that radius
    float field_8;  // +0x8
    float field_c;  // +0xc compared with the kept fraction
    float field_10; // +0x10 near clip distance
    float field_14; // +0x14 times the time step
};
typedef char CCamZoomRecord_size_check[sizeof(CCamZoomRecord) == 0x18 || sizeof(void*) != 4 ? 1 : -1];
extern CCamZoomRecord g_93ef60[28];  // 0x93ef60 28 entries: the next global of ours (0x93f200) starts after 0x2a0 bytes = 28 * 0x18
extern CCamZoomRecord* g_bfc444;   // 0xbfc444 the current record of the table at 0x93ef60 (0x519420)
extern CCamera gCamera; // 0xbfc448
