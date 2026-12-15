#pragma once
// The camera (0xbfc448; CCamera is its RTTI name) and its parts. Layout from the matched ctor 0x527ae0
// and the camera functions in Camera.cpp; fields not listed are still read by offset there.
#include <stdio.h>
#include "Matrix.h"
#include "Entity.h"
#include "Cam.h"
struct RwCamera; // RW SDK, only used by pointer (RwCamera.h)
class CGarage; // Garage.h
class CPhysical;

// 4-byte element of the camera's array at +0x960 (cleared by its ctor 0x515d10). Name and member from
// gta-reversed (CCamPathSplines::m_pArrPathData): 0x5ca030 reads the cutscene splines into a new[] block here.
struct CCamPathSplines {
    CCamPathSplines() { m_pArrPathData = 0; } // 0x515d10
    ~CCamPathSplines() {}                     // 0x515d20
    float* m_pArrPathData;
};
// 0x10-byte element of the camera's array at +0xcf4 (defaults from its ctor 0x51adf0). Name and members from
// Android Core/Camera.h (nested there in CCamera). Filled per model by 0x516990.
struct CVehicleCamTweak {
    CVehicleCamTweak() { // 0x51adf0
        m_ModelId = -1;
        m_LenMod = 1.0f;
        m_TargetZMod = 1.0f;
        m_PitchMod = 0.0f;
    }
    ~CVehicleCamTweak(); // 0x515d60
    int m_ModelId;
    float m_LenMod, m_TargetZMod, m_PitchMod;
};
// 0xbfc448, the camera object. Methods by address; most camera functions still use local
// placeholder structs with raw offsets (B/W/D/F in Camera.cpp).
// Names from gta-reversed (CCamera): its bool/uint field order agrees with ours up to m_aCams (+0x174: the
// 0x59 active-cam byte and the 0x78/0x7c transition times match), so the fields up to there carry its names;
// for the Android correspondence see docs/camera-names.md.
class CPed;
// A camera mode with its duration and zoom limits (0xc bytes). Name and members: Android Core/Camera.h.
struct CQueuedMode {
    short Mode;     // +0x0
    float Duration; // +0x4
    short MinZoom;  // +0x8
    short MaxZoom;  // +0xa
};
typedef char CQueuedMode_size_check[sizeof(CQueuedMode) == 0xc || sizeof(void*) != 4 ? 1 : -1];

class CCamera : public CPlaceable {
public:
    static float m_fMouseAccelHorzntl; // 0xbfc05c
    static float m_fMouseAccelVertical; // 0xbfc058
    static float m_f3rdPersonCHairMultX; // 0xbfc054
    static float m_f3rdPersonCHairMultY; // 0xbfc050

    __declspec(noinline) int GetFadingDirection();                                                         // 0x517500
    bool GetLookingLRBFirstPerson();                                                                             // 0x517580 the active sub-camera is in mode 16 (gta-reversed, by behaviour)
    void SetCamCutSceneOffSet(CVector* p0);                                                                  // 0x518450
    __declspec(noinline) void SetPercentAlongCutScene(float pct);                                               // 0x5187e0
    void CameraGenericModeSpecialCases(CEntity* ped);                                                                    // 0x519530
    void CameraPedAimModeSpecialCases(CPed* p0);                                                                     // 0x5195a0
    void ProcessScriptedCommands();                                                                             // 0x5239e0 (gta-reversed, by behaviour)
    bool ConeCastCollisionResolve(CVector* a, CVector* b, CVector* out, float r, float p, float* frac);          // 0x527c60 (gta-reversed, by behaviour)
    void TakeControlAttachToEntity(CEntity* a, CEntity* veh, float* off, float* look, float f, unsigned short s, int mode); // 0x5190d0
    void RestoreCameraAfterMirror();                                                                             // 0x527c30 (gta-reversed, by behaviour)
    void SetCameraUpForMirror();                                                                             // 0x527bf0 (gta-reversed, by behaviour)
    void SetCameraDirectlyInFrontForFollowPed_CamOnAString();                                                                             // 0x5184c0 (gta-reversed, by behaviour)
    void AddShake(float duration, int unused0, int unused1, int unused2, int unused3); // 0x523380 starts the blend 0x519a60 runs (ca0 = 1, c90 = 1.0, c94 = now, c98 = now + duration) (gta-reversed, by behaviour)
    void LerpFOV(float a, float b, float c, unsigned char d);                                  // 0x519ab0
    void SetCameraDirectlyBehindForFollowPed_ForAPed_CamOnAString(CEntity* entity);                                                                 // 0x518500 gta-reversed SetCameraDirectlyBehindForFollowPed_ForAPed_CamOnAString; 0x5185a0 is its ...InFront_... twin
    void SetCameraDirectlyInFrontForFollowPed_ForAPed_CamOnAString(CPed* ped);                                                                  // 0x5185a0 (gta-reversed, by behaviour)
    float GetRoughDistanceToGround();                                                      // 0x523a00
    CCamera();                                                                                      // 0x527ae0
    void CamShake(float strength, float x, float y, float z);                                       // 0x517080 gta-reversed name
    ~CCamera();                                                                                     // 0x516f00
    void InitialiseScriptableComponents();
    void SetRwCamera(RwCamera* rwCamera);
    void HandleCameraMotionForDuckingDuringAim(CPed* ped, CVector* source, CVector* target, char flag); // 0x5198a0 raises both z by the ducking offset it eases towards (Android Core/Camera.cpp)
    void SetZoomValueCamStringScript(unsigned int mode);                                     // 0x518960 gta-reversed SetZoomValueCamStringScript (the camera's first sub-camera target)
    void Fade(float time, short dir);                                         // 0x5172f0: start a screen fade (dir 1 = to clear)
    void GetScreenRect(struct CRect* r);                               // 0x517220 the picture area (without the widescreen borders)
    void DrawBorders();                                                // 0x521770 the black widescreen borders
    void ProcessFade();                                                       // 0x517d00: fade step
    void ProcessMusicFade();                                                       // 0x517e30: sound fade step
    __declspec(noinline) void SetFadeColour(char a, char b, char c);     // 0x518690  (from GangWars.cpp)
    double Find3rdPersonQuickAimPitch();                                                     // 0x517410 (gta-reversed, by behaviour)
    bool IsItTimeForNewcam(int a, int b);                           // 0x52adc0
    void AvoidTheGeometry(float* a, float* b, float* c, float d);                  // 0x520e50
    void Init();                                                       // 0x5d99d0
    void TakeControlWithSpline(short a);                                                // 0x519280 (gta-reversed, by behaviour)
    void VectorMoveLinear(CVector* end, CVector* start, float dur, bool smooth);   // 0x519960
    void VectorTrackLinear(CVector* end, CVector* start, float dur, bool smooth);   // 0x5199e0
    void ProcessVectorTrackLinear(float t);                                                // 0x519b80
    void ProcessVectorMoveLinear(float t);                                                // 0x519c90
    void ProcessFOVLerp(float t);                                                // 0x519da0
    void ResetDuckingSystem(CEntity* ped);                                              // 0x519710 (gta-reversed, by behaviour)
    void HandleCameraMotionForDucking(CEntity* ped, CVector* a, CVector* b, bool noBlend);        // 0x5197b0
    void ProcessShakeAtTime(float t);                                                // 0x523520
    void CopyCameraMatrixToRWCam(bool a0);                                                // 0x5176c0  (from Camera.cpp) (gta-reversed, by behaviour)
    void ProcessWideScreenOn();                                                       // 0x518000  (from Camera.cpp) (gta-reversed, by behaviour)
    void StoreValuesDuringInterPol(CVector* pos, CVector* target, CVector* up, float* fov); // 0x518a40  (from Camera.cpp)
    void UpdateTargetEntity();                                                       // 0x518b30  (from Camera.cpp) (gta-reversed, by behaviour)
    void CalculateDerivedValues(bool a0, bool a1);                                        // 0x521f00  (from Camera.cpp)
    void CameraPedModeSpecialCases();                                                       // 0x522b30  (from Camera.cpp) (gta-reversed, by behaviour)
    void CalculateFrustumPlanes(bool second);                                            // 0x521d00 the frustum planes
    void ImproveNearClip(CEntity* veh, CEntity* ped, CVector* a, CVector* b);           // 0x523a30 near clip plane for the frame
    bool CameraColDetAndReact(CVector* a, CVector* b);                                 // 0x52d7c0 pulls a towards b when a swept sphere hits
    void ProcessVectorTrackLinearScript();                                                       // 0x5233d0  (from Camera.cpp)
    void ProcessVectorMoveLinearScript();                                                       // 0x523440  (from Camera.cpp)
    void ProcessFOVLerpScript();                                                       // 0x5234b0  (from Camera.cpp)
    void ProcessShake();                                                       // 0x527d90  (from Camera.cpp)
    void CamControl();                                                        // 0x536010 per-frame mode selection (gta-reversed CCamera::CamControl)
    // callees of CamControl, declared by address (defined in Camera.cpp under other placeholder classes)
    __declspec(noinline) void StartTransition(int mode);                           // 0x522050
    bool GetArrPosForVehicleType(int type, int* idx);                                      // 0x517620 (gta-reversed, by behaviour)
    void ProcessObbeCinemaCameraPlane();                                                        // 0x534b20
    void ProcessObbeCinemaCameraHeli();                                                        // 0x534990
    void ProcessObbeCinemaCameraBoat();                                                        // 0x534cb0
    void ProcessObbeCinemaCameraTrain();                                                        // 0x534810
    void ProcessObbeCinemaCameraCar();                                                        // 0x534690
    void Process();                                                        // 0x5397c0  (from Camera.cpp)
    unsigned GetCutSceneFinishTime();                                                    // 0x5174a0  (from Cutscene.cpp) (gta-reversed, by behaviour)
    int GetScreenFadeStatus();                                                         // 0x517530  (from Cutscene.cpp) (gta-reversed, by behaviour)
    void RestoreWithJumpCut();                                                        // 0x518230  (from Cutscene.cpp)
    void SetWideScreenOff();                                                        // 0x5188d0  (from Cutscene.cpp)
    __declspec(noinline) void DeleteCutSceneCamDataMemory();                                   // 0x5ca000  (from Cutscene.cpp)
    __declspec(noinline) void LoadCutsceneSplines(FILE* f);                            // 0x5ca030 reads the cutscene camera splines into m_arrPathArray
    __declspec(noinline) void ClearPlayerWeaponMode();                                   // 0x5171e0  (from Entity/Ped/PlayerPedControl.cpp)
    bool Using1stPersonWeaponMode();                                                        // 0x518770  (from Entity/Ped/PlayerPedControl.cpp) (gta-reversed, by behaviour)
    short SetNewPlayerWeaponMode(short a0, short a1, short a2);                           // 0x518740 camera mode  (from TaskSimplePlayerOnFoot.cpp) (gta-reversed, by behaviour)
    void UpdateAimingCoors(CVector* v);                                              // 0x5192b0 aim target  (from TaskSimplePlayerOnFoot.cpp)
    char IsExtraEntityToIgnore(CEntity* e);                                              // 0x519690  (from Collision/CollisionTests.cpp) (gta-reversed, by behaviour)
    bool IsSphereVisibleM(CVector* c, float r, void* m);                       // 0x421df0 (own name: overloads with two addresses resolve to neither)  (from CarCtrl.cpp)
    bool IsSphereVisible(CVector* c, float r);                                 // 0x421f00  (from CarCtrl.cpp)
    bool Func_74d2b0(CVector* c, float r);                                     // 0x74d2b0 0x421df0 with the matrix at +0xa4c
    int GetLookDirection();                                                         // 0x5175b0  (from CarCtrl.cpp)
    __declspec(noinline) void SetMotionBlur(int a, int b, int c, int d, int e);  // 0x5186d0  (from GangWars.cpp)
    void SetCameraDirectlyBehindForFollowPed();                                // 0x518480  (from TheScripts.cpp)
    __declspec(noinline) void SetCamPositionForFixedMode(void* pos, void* zero);              // 0x518640  (from Fx/CFx.cpp)
    void TakeControl(CPhysical* entity, short mode, unsigned short a2, int a3);     // 0x518f70  (from Fx/CFx.cpp) (gta-reversed, by behaviour)
    char Get_Just_Switched_Status();                                           // 0x517520  (from AEAudioHardware.cpp)
    void InitCameraVehicleTweaks();                                                        // 0x516990  (from Camera.cpp) (gta-reversed, by behaviour)
    void ApplyVehicleCameraTweaks(CEntity* veh);                                               // 0x516a80  (from Camera.cpp) (gta-reversed, by behaviour)
    __declspec(noinline) void CameraVehicleModeSpecialCases(CEntity* veh);                          // 0x5195f0  (from Camera.cpp)
    void RenderMotionBlur();                                                        // 0x518060  (from Pad.cpp) (gta-reversed, by behaviour)
    __declspec(noinline) void SetMotionBlurAlpha(int a);                              // 0x518710  (from Pad.cpp)
    float FindCamFOV();                                                       // 0x5173f0  (from PoolInstances.cpp) (gta-reversed, by behaviour)
    float CalculateGroundHeight(int a);                                                  // 0x521af0  (from PoolInstances.cpp) (gta-reversed, by behaviour)
    __declspec(noinline) char GetFading();                                   // 0x5174f0  (from menu/MenuMgr.cpp)
    __declspec(noinline) float GetPositionAlongSpline();                                  // 0x5176a0
    __declspec(noinline) void SetZoomValueFollowPedScript(short a0);                           // 0x518900
    __declspec(noinline) void StartCooperativeCamMode();                                   // 0x518a10
    __declspec(noinline) char AllowShootingWith2PlayersInCar(char a0);                            // 0x518a30
    __declspec(noinline) void RandomizeCamSettings();                                   // 0x51a9c0 scales the five settings at +0x18..+0x28 by random factors (the receiver is the 0x9c-byte settings record at 0xbfd238 that 0x51aaf0 fills)
    __declspec(noinline) void SetDefaultCamSettings();                                // 0x51aaf0 the defaults of the camera settings
    void StartTransitionWhenNotFinishedInter(int a0);                             // 0x522b20
    __declspec(noinline) void SetNearClipScript(float a0);                           // 0x518720  (from Cutscene.cpp)
    __declspec(noinline) void FinishCutscene();                                   // 0x521860  (from Cutscene.cpp)
    CVector* GetGameCamPosition();                                                    // 0x517570 (camera position)  (from CopPed.cpp)
    bool GetLookingForwardFirstPerson();                                                        // 0x5175f0  (from Automobile.cpp) (gta-reversed, by behaviour)
    void AddShakeSimple(float dur, int a, float target);                          // 0x519a60  (from TheScripts.cpp)
    void DealWithMirrorBeforeConstructRenderList(bool on, float x, float y, float z, float w, CMatrix* m); // 0x517c50  (from MirrorZone.cpp) (gta-reversed, by behaviour)
    void SetParametersForScriptInterpolation(float a, float b, int c);                                 // 0x5187b0  (from TheScripts.cpp) (gta-reversed, by behaviour)
    void Restore();                                                        // 0x5180a0  (from TheScripts.cpp)
    void SetWideScreenOn();                                                        // 0x5188c0  (from TheScripts.cpp) (gta-reversed, by behaviour)
    void TakeControlNoEntity(CVector* v, short a, int mode);                           // 0x519060  (from TheScripts.cpp) (gta-reversed, by behaviour)
    int VectorTrackRunning(); // 0x47a110 the time is not past field_c60 (gta-reversed, by behaviour)
    int VectorMoveRunning(); // 0x47a150 the time is not past field_cc0 (gta-reversed, by behaviour)
    void Func_4681f0(char a0); // 0x4681f0 field_cf0 = a0
    void Func_468390(char a0); // 0x468390 field_2a = a0 unless it is 57 or 58
    void Func_479df0(char a0); // 0x479df0 field_cef = a0
    void Func_479e00(char a0); // 0x479e00 field_cee = a0
    void Func_479e10(char a0); // 0x479e10 field_ced = a0
    bool Find3rdPersonCamTargetVector(float range, CVector at, float* start, float* end);         // 0x521880 (ecx = 0xbfc448 at every caller; the aim line)
    bool TryToStartNewCamMode(unsigned int action);                                                                 // 0x52bac0 (ecx = the camera at 0x53474b..; reads +0x958 and the player ped)
    unsigned char m_bAboveGroundTrainNodesLoaded; // +0x18 (CCamera::Init clears from here on: memset(+0x18, 0, 0xd60)); name: Android CCamera::m_bAboveGroundTrainNodesLoaded
    unsigned char m_bBelowGroundTrainNodesLoaded; // +0x19; name: Android CCamera::m_bBelowGroundTrainNodesLoaded
    unsigned char m_bCamDirectlyBehind; // +0x1a (the camera's flags, set by the look-back / aim modes)
    unsigned char m_bCamDirectlyInFront; // +0x1b
    unsigned char m_bCameraJustRestored; // +0x1c; name: Android CCamera::m_bCameraJustRestored
    unsigned char m_bCutsceneFinished; // +0x1d
    unsigned char m_bCullZoneChecksOn; // +0x1e; name: Android CCamera::m_bCullZoneChecksOn
    unsigned char m_bFirstPersonOnFoot; // +0x1f (a 16-bit store at +0x1f also writes +0x20, Camera.cpp CamControl); PC only, forces mode 0x10 until input or the 2850 ms timeout
    unsigned char m_bFirstPersonExitedForTargeting; // +0x20 PC only, set by GetEnterTargeting in CamControl
    unsigned char m_bIdleOn; // +0x21; name: Android CCamera::m_bIdleOn
    unsigned char m_bInATunnelAndABigVehicle; // +0x22; name: Android CCamera::m_bInATunnelAndABigVehicle
    unsigned char m_bInitialNodeFound; // +0x23; name: Android CCamera::m_bInitialNodeFound
    unsigned char m_bInitialNoNodeStaticsSet; // +0x24; name: Android CCamera::m_bInitialNoNodeStaticsSet
    unsigned char m_bIgnoreFadingStuffForMusic; // +0x25 (a 16-bit store at +0x25 also writes +0x26); name: Android CCamera::m_bIgnoreFadingStuffForMusic
    unsigned char m_bPlayerIsInGarage; // +0x26
    unsigned char m_bPlayerWasOnBike; // +0x27; name: Android CCamera::m_bPlayerWasOnBike
    unsigned char m_bJustCameOutOfGarage; // +0x28
    unsigned char m_bJustInitalised; // +0x29; name: Android CCamera::m_bJustInitalised
    unsigned char m_bJust_Switched; // +0x2a set on a cut (heading jump, mode change), cleared each frame
    unsigned char m_bLookingAtPlayer; // +0x2b (a short write here also clears +0x2c) (gta-reversed, by use)
    unsigned char m_bLookingAtVector; // +0x2c (gta-reversed, by use)
    unsigned char m_bMoveCamToAvoidGeom; // +0x2d; name: Android CCamera::m_bMoveCamToAvoidGeom
    unsigned char m_bObbeCinematicPedCamOn; // +0x2e (a short write here also clears +0x2f); name: Android CCamera::m_bObbeCinematicPedCamOn
    unsigned char m_bObbeCinematicCarCamOn; // +0x2f; name: Android CCamera::m_bObbeCinematicCarCamOn
    unsigned char m_bRestoreByJumpCut; // +0x30 (a short write here also sets +0x31); name: Android CCamera::m_bRestoreByJumpCut
    unsigned char m_bUseNearClipScript; // +0x31
    unsigned char m_bStartInterScript; // +0x32 (gta-reversed, by use)
    unsigned char m_bStartingSpline; // +0x33; name: Android CCamera::m_bStartingSpline
    unsigned char m_bTargetJustBeenOnTrain; // +0x34; name: Android CCamera::m_bTargetJustBeenOnTrain
    unsigned char m_bTargetJustCameOffTrain; // +0x35; name: Android CCamera::m_bTargetJustCameOffTrain
    unsigned char m_bUseSpecialFovTrain; // +0x36 the fov override flag (field_130 is that fov)
    unsigned char m_bUseTransitionBeta; // +0x37; name: Android CCamera::m_bUseTransitionBeta
    unsigned char m_bUseScriptZoomValuePed; // +0x38
    unsigned char m_bUseScriptZoomValueCar; // +0x39 (0x518960 sets it; gta-reversed name)
    unsigned char m_bWaitForInterpolToFinish; // +0x3a
    unsigned char m_bItsOkToLookJustAtThePlayer; // +0x3b (set to 0 by 0x522050); name: Android CCamera::m_bItsOkToLookJustAtThePlayer
    unsigned char m_bWantsToSwitchWidescreenOff; // +0x3c; name: Android CCamera::m_bWantsToSwitchWidescreenOff
    unsigned char m_WideScreenOn; // +0x3d; name: Android CCamera::m_WideScreenOn
    unsigned char m_1rstPersonRunCloseToAWall; // +0x3e; name: Android CCamera::m_1rstPersonRunCloseToAWall
    unsigned char m_bHeadBob; // +0x3f; name: Android CCamera::m_bHeadBob
    unsigned char m_bVehicleSuspenHigh; // +0x40; name: Android CCamera::m_bVehicleSuspenHigh
    unsigned char m_bEnable1rstPersonCamCntrlsScript; // +0x41 (an int write from 0x41 also sets +0x43 and +0x44); name: Android CCamera::m_bEnable1rstPersonCamCntrlsScript
    unsigned char m_bAllow1rstPersonWeaponsCamera; // +0x42; name: Android CCamera::m_bAllow1rstPersonWeaponsCamera
    unsigned char m_bCooperativeCamMode; // +0x43
    unsigned char m_bAllowShootingWith2PlayersInCar; // +0x44
    unsigned char m_bDisableFirstPersonInCar; // +0x45; name: Android CCamera::m_bDisableFirstPersonInCar
    short m_nModeForTwoPlayersSeparateCars; // +0x46 (two players in separate cars; gta-reversed name, by use in 0x516ff4 593-595)
    short m_nModeForTwoPlayersSameCarShootingAllowed; // +0x48 (two players in one car, shooting allowed; gta-reversed name, by use)
    short m_nModeForTwoPlayersSameCarShootingNotAllowed; // +0x4a (two players in one car, shooting not allowed; gta-reversed name, by use)
    short m_nModeForTwoPlayersNotBothInCar; // +0x4c (gta-reversed name, by use: the default branch)
    unsigned char m_bGarageFixedCamPositionSet; // +0x4e
    unsigned char m_bDoingSpecialInterp; // +0x4f
    unsigned char m_bScriptParametersSetForInterPol; // +0x50; name: Android CCamera::m_bScriptParametersSetForInterPol
    unsigned char m_bFading; // +0x51
    unsigned char m_bMusicFading; // +0x52 (gta-reversed, by use)
    unsigned char m_bMusicFadedOut; // +0x53
    unsigned char m_bFailedCullZoneTestPreviously; // +0x54 flag (set from CamCloseInForPlayer() when m_bCullZoneChecksOn == 1, read by the zoom code in 0x536010; Android: the CCullZones::CamCloseInForPlayer result); name: Android CCamera::m_bFailedCullZoneTestPreviously
    unsigned char m_bFadeTargetIsSplashScreen; // +0x55
    unsigned char WorldViewerBeingUsed; // +0x56 (the reset at 0x5d99d0 clears it); name: Android CCamera::WorldViewerBeingUsed
    unsigned char m_uiTransitionJUSTStarted; // +0x57 (set to 1 by 0x522050); name: Android CCamera::m_uiTransitionJUSTStarted
    unsigned char m_bTransitionState; // +0x58 blending between the sub-cameras (start +0x78, length +0x7c)
    unsigned char m_nActiveCam; // +0x59 the active sub-camera (0 or 1)
    char pad_5a[2];                              // +0x5a
    unsigned int m_nCamShakeStart;               // +0x5c (gta-reversed name; CamShake and the shake strength in 0x517000)
    int m_uiFirstPersonCamLastInputTime; // +0x60; name: Android CCamera::m_uiFirstPersonCamLastInputTime (offset only: Android never reads it; here the time compared with 2850 ms in CamControl 0x536010)
    int m_nLongestTimeInMill; // +0x64 (gta-reversed name; the reset 0x5d99d0 sets 5000)
    char pad_68[4];                              // +0x68
    int m_uiTimeLastChange; // +0x6c; name: Android CCamera::m_uiTimeLastChange
    int m_uiTimeWeLeftIdle_StillNoInput; // +0x70; name: Android CCamera::m_uiTimeWeLeftIdle_StillNoInput
    int m_uiTimeWeEnteredIdle; // +0x74; name: Android CCamera::m_uiTimeWeEnteredIdle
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
    int m_iCheckCullZoneThisNumFrames; // +0xa8 (0x536010 compares m_iZoneCullFrameNumWereAt with it and wraps m_iZoneCullFrameNumWereAt to 1; reset to 6 by 0x5d99d0); name: Android CCamera::m_iCheckCullZoneThisNumFrames
    int m_iZoneCullFrameNumWereAt; // +0xac (the counter of 0x536010); name: Android CCamera::m_iZoneCullFrameNumWereAt
    int m_nWhoIsInControlOfTheCamera; // +0xb0 the mode argument of 0x5190d0 (TakeControlAttachToEntity: skipped when it is 2 and this is already 1) (gta-reversed, by use)
    int m_nCarZoom; // +0xb4 car zoom level (0..5, cycled by the zoom keys in 0x5397c0)
    float m_fCarZoomBase; // +0xb8 car zoom table value (0x5397c0 picks it by field_b4); name: Android CCamera::m_fCarZoomBase
    float m_fCarZoomTotal; // +0xbc car zoom total (starts at m_fCarZoomBase); name: Android CCamera::m_fCarZoomTotal
    float m_fCarZoomSmoothed; // +0xc0 car zoom smoothed (Approach to m_fCarZoomValueScript); name: Android CCamera::m_fCarZoomSmoothed
    float m_fCarZoomValueScript; // +0xc4 (0x518960 stores a table value; gta-reversed name)
    int m_nPedZoom; // +0xc8 ped zoom level (0x5397c0); name: Android CCamera::m_nPedZoom
    float m_fPedZoomBase; // +0xcc ped zoom table value; name: Android CCamera::m_fPedZoomBase
    float m_fPedZoomTotal; // +0xd0; name: Android CCamera::m_fPedZoomTotal
    float m_fPedZoomSmoothed; // +0xd4 ped zoom smoothed (Approach to m_fPedZoomValueScript); name: Android CCamera::m_fPedZoomSmoothed
    float m_fPedZoomValueScript; // +0xd8
    float CamFrontXNorm; // +0xdc the camera's forward direction in 2d, normalised (0x521f00); name: Android CCamera::CamFrontXNorm
    float CamFrontYNorm; // +0xe0 its y; name: Android CCamera::CamFrontYNorm
    float m_fDistToWavyWater; // +0xe4 the distance to the nearest wavy water (set by WaterLevel.cpp, read by the ambience audio; name by behaviour)
    float m_fWavyWaterLevel; // +0xe8 that water's level (z) (name by behaviour)
    float m_fFOVDuringInter; // +0xec (gta-reversed name; StoreValuesDuringInterPol 0x518a40 stores it)
    float LODDistMultiplier; // +0xf0 (70 / CDraw::GetFOV(), then scaled by gLodDistScale); name: Android CCamera::LODDistMultiplier
    float GenerationDistMultiplier; // +0xf4 (copy of LODDistMultiplier before the scaling); name: Android CCamera::GenerationDistMultiplier
    float m_fAlphaSpeedAtStartInter; // +0xf8 (copy of the sub-camera's alpha speed, +0x40 of its CCam, by 0x522050); name: Android CCamera::m_fAlphaSpeedAtStartInter
    char pad_fc[0x100 - 0xfc];                   // +0xfc
    float m_fAlphaDuringInterPol; // +0x100 (gta-reversed name; atan of the distance on the ground vs z, 0x518a40)
    float m_fBetaDuringInterPol; // +0x104 (gta-reversed name; atan(x, y), 0x518a40)
    float m_fBetaSpeedAtStartInter; // +0x108 (copy of the sub-camera's beta speed, +0x44 of its CCam, by 0x522050); name: Android CCamera::m_fBetaSpeedAtStartInter
    char pad_10c[0x110 - 0x10c];                 // +0x10c
    float m_fFOVWhenInterPol; // +0x110 the fov the interpolation starts from (passed to 0x518a40 by 0x5397c0); name: Android CCamera::m_fFOVWhenInterPol
    float m_fFOVSpeedAtStartInter; // +0x114 (gta-reversed name; 0x5397c0 adds it times the step)
    float m_fStartingBetaForInterPol; // +0x118
    float m_fStartingAlphaForInterPol; // +0x11c
    float m_fPedOrientForBehindOrInFront; // +0x120 (float: the heading GetATanOfXY gives; written as float by Camera.cpp and GameStartup.cpp)
    float m_fCameraAverageSpeed; // +0x124 (gta-reversed name; the average over field 0x94 frames, 0x5397c0)
    float m_fCameraSpeedSoFar; // +0x128 (gta-reversed name)
    float m_fCamShakeForce; // +0x12c (gta-reversed name; CamShake 0x5397c0 and 0x517000)
    float m_fFovForTrain; // +0x130 the overridden fov (when field_36 is 1)
    float m_fFOV_Wide_Screen; // +0x134 (gta-reversed name; 0.3 of the active fov while widescreen)
    float m_fNearClipScript; // +0x138
    char pad_13c[0x140 - 0x13c];
    float m_fPositionAlongSpline; // +0x140
    float m_fScreenReductionPercentage; // +0x144 (gta-reversed name; 30 while widescreen, 0x5397c0)
    float m_ScreenReductionSpeed; // +0x148 (the reset 0x5d99d0 sets 0); name: Android CCamera::m_ScreenReductionSpeed
    float m_fCamVerticalAngle; // +0x14c a sub-camera's vertical angle, stored by its process code in Camera.cpp (name by behaviour)
    float Orientation; // +0x150 (0x5397c0 keeps it plus pi as a heading; name inferred); name: Android CCamera::Orientation
    float PlayerExhaustion; // +0x154 (the reset 0x5d99d0 sets 1.0); name: Android CCamera::PlayerExhaustion
    float SoundDistUp; // +0x158 (CameraPedModeSpecialCases 0x522b30: the blend of SoundDistUpAsReadOld and SoundDistUpAsRead); name: Android CCamera::SoundDistUp
    float SoundDistUpAsRead; // +0x15c (the ground height above the ped, set by 0x522b30 every 12th frame); name: Android CCamera::SoundDistUpAsRead
    float SoundDistUpAsReadOld; // +0x160 (the previous SoundDistUpAsRead, copied by 0x522b30 before each update); name: Android CCamera::SoundDistUpAsReadOld
    float m_fAvoidTheGeometryProbsTimer; // +0x164 (reset to 0 by 0x520050) (gta-reversed, by use)
    unsigned short m_nAvoidTheGeometryProbsDirn; // +0x168 (set to 1 or 0xffff by 0x520050: a sign); name: Android CCamera::m_nAvoidTheGeometryProbsDirn
    char pad_16a[2];                             // +0x16a
    float m_fWideScreenReductionAmount; // +0x16c (gta-reversed name; 1.0 while widescreen)
    float m_fStartingFOVForInterPol; // +0x170 (gta-reversed name)
    CCam m_cams[3]; // +0x174 (0x238 bytes each), Android CCamera::Cams[3]
    CGarage* m_pToGarageWeAreIn; // +0x81c a garage the camera is in (cast to the garage record, 0x536..); zeroed by 0x5d99d0
    CGarage* m_pToGarageWeAreInForHackAvoidFirstPerson; // +0x820 (zeroed by 0x5d99d0)
    CQueuedMode m_PlayerMode;           // +0x824 name: Android CCamera::m_PlayerMode (0x536010 uses Mode when non-zero)
    CQueuedMode PlayerWeaponMode;       // +0x830 name: Android CCamera::PlayerWeaponMode (SetNewPlayerWeaponMode / ClearPlayerWeaponMode)
    CVector m_PreviousCameraPosition; // +0x83c the camera position of the previous frame (0x5397c0 speed average); name: Android CCamera::m_PreviousCameraPosition
    CVector m_RealPreviousCameraPosition; // +0x848 the camera position at the start of 0x5397c0 (matrix pos or +0x4); name: Android CCamera::m_RealPreviousCameraPosition
    CVector m_cvecAimingTargetCoors; // +0x854 (0x5192b0); name: Android CCamera::m_cvecAimingTargetCoors
    CVector m_vecFixedModeVector; // +0x860 (gta-reversed, by use)
    CVector m_vecFixedModeSource; // +0x86c (0x518640); name: Android CCamera::m_vecFixedModeSource
    CVector m_vecFixedModeUpOffSet; // +0x878 (0x518640); name: Android CCamera::m_vecFixedModeUpOffSet
    CVector m_vecCutSceneOffset; // +0x884 (0x518450); name: Android CCamera::m_vecCutSceneOffset
    CVector m_cvecStartingSourceForInterPol; // +0x890 sub-camera blend (0x5397c0); name: Android CCamera::m_cvecStartingSourceForInterPol
    CVector m_cvecStartingTargetForInterPol; // +0x89c sub-camera blend (0x5397c0): copied to m_vecTargetWhenInterPol when the blend starts; name: Android CCamera::m_cvecStartingTargetForInterPol
    CVector m_cvecStartingUpForInterPol; // +0x8a8 sub-camera blend (0x5397c0); name: Android CCamera::m_cvecStartingUpForInterPol
    CVector m_cvecSourceSpeedAtStartInter; // +0x8b4 name: Android CCamera (StartTransition 0x522050 copies the active cam's deltas)
    CVector m_cvecTargetSpeedAtStartInter; // +0x8c0 name: Android CCamera
    CVector m_cvecUpSpeedAtStartInter;     // +0x8cc name: Android CCamera
    CVector m_vecSourceWhenInterPol; // +0x8d8 sub-camera blend (0x5397c0): the interpolated position; name: Android CCamera::m_vecSourceWhenInterPol
    CVector m_vecTargetWhenInterPol; // +0x8e4 the target (0x5397c0 passes it to 0x518a40); name: Android CCamera::m_vecTargetWhenInterPol
    CVector m_vecUpWhenInterPol; // +0x8f0 the up vector (0x5397c0 passes it to 0x518a40); name: Android CCamera::m_vecUpWhenInterPol
    CVector m_vecClearGeometryVec; // +0x8fc added to the position (0x5397c0); zeroed by 0x520e50; name: Android CCamera::m_vecClearGeometryVec
    CVector m_vecGameCamPos; // +0x908 (0x517570); name: Android CCamera::m_vecGameCamPos
    CVector SourceDuringInter; // +0x914 the position stored by 0x518a40; name: Android CCamera::SourceDuringInter
    CVector TargetDuringInter; // +0x920 the target stored by 0x518a40; name: Android CCamera::TargetDuringInter
    CVector UpDuringInter; // +0x92c the up vector stored by 0x518a40; name: Android CCamera::UpDuringInter
    CVector m_vecAttachedCamOffset; // +0x938 TakeControlAttachToEntity (0x5190d0): the offset argument (gta-reversed, by use)
    CVector m_vecAttachedCamLookAt; // +0x944 the look-at argument; name: Android CCamera::m_vecAttachedCamLookAt
    float m_fAttachedCamAngle;   // +0x950 the float argument (gta-reversed, by use)
    RwCamera* m_pRwCamera; // +0x954 the RenderWare camera (0x518880) (gta-reversed, by use)
    CEntity* m_pFollowedEntity; // +0x958 the followed entity (a registered reference; uses in 0x516ff4 and 0x5d7270 are CEntity*)
    CEntity* m_pAttachedEntity; // +0x95c a registered reference (0x5190d0: the vehicle, or the player's ped) (gta-reversed, by use)
    CCamPathSplines m_arrPathArray[4]; // +0x960 (gta-reversed m_aPathArray); name: Android CCamera::m_arrPathArray
    unsigned char m_bMirrorActive; // +0x970 the mirror flag (0x517c50 stores its bool argument; when set, +0xadc and +0xa94 are used)
    unsigned char m_bResetOldMatrix; // +0x971 (gta-reversed, by use)
    char pad_972[2];
    CMatrix m_cameraMatrix; // +0x974 ( written each frame by 0x5397c0); name: Android CCamera::m_cameraMatrix
    CMatrix m_cameraMatrixOld; // +0x9bc (six separate members: the ctors are unrolled); name: Android CCamera::m_cameraMatrixOld
    CMatrix m_mViewMatrix; // +0xa04 (attached to the rw camera's frame, 0x518880) (gta-reversed, by use)
    CMatrix m_matInverse; // +0xa4c the inverse of +0x974 (0x521f00); name: Android CCamera::m_matInverse
    CMatrix m_matMirrorInverse; // +0xa94; name: Android CCamera::m_matMirrorInverse
    CMatrix m_matMirror; // +0xadc; name: Android CCamera::m_matMirror
    CVector m_avecFrustumNormals[4]; // +0xb24 gta-reversed (paired by offset: then the world normals +0xb54, mirror +0xb84, offsets +0xbb4 / +0xbc4, as 0x521d00 lays them out)
    CVector m_vecFrustumWorldNormals[4]; // +0xb54 the frustum normals in world space (0x521d00); name: Android CCamera::m_vecFrustumWorldNormals
    CVector m_vecFrustumWorldNormals_Mirror[4]; // +0xb84 the same, the mirror (second) set; name: Android CCamera::m_vecFrustumWorldNormals_Mirror
    float m_fFrustumPlaneOffsets[4]; // +0xbb4 each normal's dot with the camera position; name: Android CCamera::m_fFrustumPlaneOffsets
    float m_fFrustumPlaneOffsets_Mirror[4]; // +0xbc4 the same, the mirror set; name: Android CCamera::m_fFrustumPlaneOffsets_Mirror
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
    CVector m_vectorTrackFrom; // +0xc64 blend start (0x5199e0); name: Android CCamera::m_vectorTrackFrom
    CVector m_vectorTrackTo; // +0xc70 blend end; name: Android CCamera::m_vectorTrackTo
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
    float m_FOVLerpStartTime; // +0xca4 start time of the blend 0x519da0 (0x519b00 sets -1); name: Android CCamera::m_FOVLerpStartTime
    float m_fEndZoomTime; // +0xca8 its end time (gta-reversed, by use)
    float m_fZoomInFactor; // +0xcac (gta-reversed, by use)
    float m_fZoomOutFactor; // +0xcb0 (gta-reversed, by use)
    unsigned char m_nZoomMode; // +0xcb4 (gta-reversed, by use)
    unsigned char m_bFOVLerpProcessed; // +0xcb5 (gta-reversed, by use)
    char pad_cb6[2];
    float m_MyFOV; // +0xcb8 written by the FOV lerp 0x519da0; name: Android CCamera::m_MyFOV
    float m_fMoveLinearStartTime; // +0xcbc start time of the vector blend 0x519960 (gta-reversed, by use)
    float m_fMoveLinearEndTime; // +0xcc0 end time of that blend: now + dur (0x519960), compared with the time by 0x47a150
    CVector m_vectorMoveFrom; // +0xcc4 blend start (0x519960); name: Android CCamera::m_vectorMoveFrom
    CVector m_vectorMoveTo; // +0xcd0 blend end; name: Android CCamera::m_vectorMoveTo
    unsigned char m_bMoveLinearWithEase; // +0xcdc eased blend (sine) when set (gta-reversed, by use)
    char pad_cdd[3];
    CVector m_VectorMoveScript; // +0xce0 the blended vector (0x519c90); name: Android CCamera::m_VectorMoveScript
    unsigned char m_bVecMoveLinearProcessed; // +0xcec blend 0x519c90 has run (gta-reversed, by use)
    unsigned char m_bBlockZoom; // +0xced
    unsigned char m_bCameraPersistPosition; // +0xcee
    unsigned char m_bCameraPersistTrack; // +0xcef
    unsigned char m_bCinemaCamera; // +0xcf0
    char pad_cf1[3];
    CVehicleCamTweak m_VehicleTweaks[5]; // +0xcf4 (gta-reversed m_aCamTweak)
    unsigned char m_bCameraVehicleTweaksInitialized;     // +0xd44 per-model vehicle settings filled (0x516990)
    float m_VehicleTweakLenMod;             // +0xd48 current entry (0x516a80)
    float m_VehicleTweakTargetZMod;             // +0xd4c
    float m_VehicleTweakPitchMod;             // +0xd50
    int m_VehicleTweakLastModelId;               // +0xd54 model of the current entry
    // Android Core/Camera.h ends with 0x20 bytes of FOV lock-on state after m_VehicleTweakLastModelId.
    // Steam copies the whole tail but has no known individual accesses. Keep the opaque words.
    int field_d58;               // +0xd58 0x463a40 allocates 0xd78 bytes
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
// Name and fields from Android Core/Camera.h (ang and vel split into components). 0x51a240 integrates three angles with random pushes towards 0
// and builds a rotation matrix from them; 0x523520 turns the active camera's front/up by it.
// Layout from 0x51a180, 0x51a240, 0x524370, 0x523520 (SetEntry): +0 angles, +0xc their limits, +0x18 random
// push range, +0x24 angular speed, +0x30 damping, +0x3c a CMatrix (0x5247a0 clears its +0x40/+0x44),
// +0x84/+0x88 push scale range, +0x8c kick period, +0x90 kick size.
struct CHandShaker {
    float angX, angY, angZ;         // +0x0 angles
    CVector lim;                         // +0xc limits (x, y, z: +0xc, +0x10, +0x14)
    CVector motion;                        // +0x18 random push range (x, y, z: +0x18, +0x1c, +0x20)
    float velX, velY, velZ;      // +0x24 angular speed
    CVector slow;                        // +0x30 damping (x, y, z: +0x30, +0x34, +0x38)
    CMatrix resultMat;                     // +0x3c the shake rotation (0x51a240); the first entry's is 0xbfc0fc
    float scaleReactionMin;                          // +0x84
    float scaleReactionMax;                          // +0x88
    int twitchFreq;                            // +0x8c
    float twitchVel;                          // +0x90
    CHandShaker();                     // 0x5247a0
    ~CHandShaker();                    // 0x515d70 (only the matrix at +0x3c is destroyed)
    void SetDefaults();                      // 0x524370 sets the defaults
    __declspec(noinline) void Reset(); // 0x51a180 clears the angles, picks the speed at random
    void Process(float t);               // 0x51a240
};
typedef char CHandShaker_size_check[sizeof(CHandShaker) == 0x94 || sizeof(void*) != 4 ? 1 : -1];
// One 0x18-byte record of the camera zoom table at 0x93ef60 (selected by 0x519310 / 0x519420 / 0x519470;
// used by the camera's sphere sweep 0x52d7c0 and near clip 0x519340). Name and fields from Android Core/Camera.h.
struct SCamColVars {
    float camRad;  // +0x0 scales the swept sphere's radius
    float maxCamRad;  // +0x4 upper limit of that radius
    float camMinDist;  // +0x8
    float distToModClipping;  // +0xc compared with the kept fraction
    float clippingDistance; // +0x10 near clip distance
    float speedZoomOut; // +0x14 times the time step
};
typedef char SCamColVars_size_check[sizeof(SCamColVars) == 0x18 || sizeof(void*) != 4 ? 1 : -1];
extern SCamColVars gCamColVars[28];  // 0x93ef60 28 entries: the next global of ours (0x93f200) starts after 0x2a0 bytes = 28 * 0x18
extern SCamColVars* gpCamColVars;   // 0xbfc444 the current record of the table at 0x93ef60 (0x519420)
extern CCamera gCamera; // 0xbfc448

extern char gAllowScriptedFixedCameraCollision; // 0xbfc061: collision check of the fixed camera
