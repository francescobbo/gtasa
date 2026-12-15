#pragma once
class CPhysical;
#include "Vector.h"
#include "ColPoint.h"
#include "DataGlobals.h"
#include <math.h>
#include <stdio.h>
#include "World.h"
static inline float DBitsF(unsigned int b) {
    union {
        unsigned int u;
        float f;
    } x;
    x.u = b;
    return x.f;
}
// real callees of the draft calls (definitions elsewhere; one declaration per line)
CVector* FindPlayerCoors(CVector*, int);                                                                    // 0x560ce0
CVector* FindPlayerSpeed(int);                                                                                 // 0x560d60
CPhysical* FindPlayerEntity(int);                                                                                    // 0x560df0
float GroundZ(float, float, float, bool*, CEntity**);                                                          // 0x582a50
float FindRoofZFor3DCoord(float, float, float, bool*);                                               // 0x582ad0
bool GetWaterLevelNoWaves(float, float, float, float*, float*, float*);                                 // 0x722bc0
bool GetWaterLevel(float, float, float, float*, bool, CVector*);                                               // 0x725b30
int bIsLampPost(int);                                                                                          // 0x515f90
void SetHelpMessage(const char*, char, bool, bool);                                                            // 0x594cb0
void FindObjectsByPositionInRange(CVector*, float, bool, short*, short, CEntity**, bool, bool, bool, bool, bool); // 0x57dc80
void* GetAnimHierarchyFromSkinClump(void*);                                                                    // 0x761890
int ConvertPedNode2BoneTag(int);                                                                              // 0x4dfa10
FILE* FileOpenWrite(const char*);                                                                             // 0x5488b0 (Replay.cpp / Models/ModelInfoClasses.cpp declare it as int: not shared)
unsigned GetTimeElapsedInMilliseconds();                                                                                        // 0x41cbe0
// Auto-generated draft declarations for Camera.cpp

typedef int(__cdecl* GhidraCodeFn)(...);
inline unsigned int CONCAT13(unsigned char a, unsigned int b) { return ((unsigned int)a << 24) | (b & 0x00ffffffu); }
inline unsigned int CONCAT22(unsigned short a, unsigned short b) { return ((unsigned int)a << 16) | (unsigned int)b; }
inline unsigned int CONCAT31(unsigned int a, unsigned char b) { return (a << 8) | (unsigned int)b; }
inline unsigned __int64 CONCAT44(unsigned int a, unsigned int b) { return ((unsigned __int64)a << 32) | (unsigned __int64)b; }
inline double ABS(double x) { return fabs(x); }
#undef NAN // macOS math.h defines it as a macro
inline bool NAN(double x) { return x != x; }
inline double __CIsqrt(double x = 0.0) { return sqrt(x); }
inline double __CIcos(double x = 0.0) { return cos(x); }
inline double __CIsin(double x = 0.0) { return sin(x); }
inline double __CIatan2_draft(double y = 0.0, double x = 0.0) { return atan2(y, x); }
inline double __CIatan(double x = 0.0) { return atan(x); }
inline double __CIacos_draft(double x = 0.0) { return acos(x); }
inline double __CIasin(double x = 0.0) { return asin(x); }
inline double __CIpow_draft(double x = 0.0, double y = 0.0) { return pow(x, y); }
inline double __CIfmod(double x = 0.0, double y = 0.0) { return fmod(x, y); }
#define _sprintf sprintf


// External globals referenced by drafted functions
extern signed char gCinematicModeSwitchDir;     // 0x93ea13
extern unsigned int ACQUIRED_FREEAIM_STATIC_LIM_A;    // 0x93ebbc
extern unsigned int ACQUIRED_FREEAIM_STATIC_LIM_B;    // 0x93ebc0
extern unsigned int nFadeControlThreshhold;    // 0x93ee58
extern unsigned int SequenceOfCarCams;    // 0x93eeac
extern unsigned int gCarCamFallback;    // 0x93eed8
extern unsigned int SequenceOfTrainCams;    // 0x93eedc
extern unsigned int gTrainCamFallback;    // 0x93eef4
extern unsigned int SequenceOfHeliCams;    // 0x93eef8
extern unsigned int SequenceOfPlaneCams;    // 0x93ef18
extern unsigned int SequenceOfBoatCams;    // 0x93ef34
extern unsigned int gLastFrameProcessedDWCineyCam;    // 0x93f218
extern unsigned int gDWCineyCamStartTime;    // 0x93f21c
extern unsigned int gDWCineyCamEndTime;    // 0x93f220
extern unsigned int gDWHeliChaseMaxDurationMs;    // 0x93f224
extern unsigned int gDWCamManMaxDurationMs;    // 0x93f228
extern unsigned int gDWBirdyMaxDurationMs;    // 0x93f22c
extern unsigned int gDWPlaneSpotterMaxDurationMs;    // 0x93f230
extern unsigned int gDWPlaneCam1MaxDurationMs;    // 0x93f23c
extern unsigned int gDWPlaneCam2MaxDurationMs;    // 0x93f240
extern unsigned int gDWPlaneCam3MaxDurationMs;    // 0x93f244
extern float gMovieCamDistanceLimits[18];      // 0x93f248: two tables of 9 floats, the second at 0x93f26c (= [9])
extern int gHeliChaseTimeSlowTime;    // 0x93f46c
extern unsigned int gCamManTimeOutDefault;    // 0x93f4a0
extern unsigned int gBirdyTimeOutDefault;    // 0x93f4bc
extern unsigned int gPlaneSpotterTimeOutDefault;    // 0x93f4c0
extern unsigned int gPlaneSpotterNumAttempts;    // 0x93f4dc
extern unsigned int gTimeOutDefaultPlaneCam1;    // 0x93f4e0
extern unsigned int gTimeOutDefaultPlaneCam2;    // 0x93f508
extern unsigned int gTimeOutDefaultPlaneCam3;    // 0x93f528
extern char gRightStickCinematicCamSwitchReady;            // 0x93f53c
// 0x93f578 and 0x93f584: elements 5 and 8 of gPedLookBackZoomSettings (float table in Camera.cpp), no own declaration
extern char gTestPositionAimCamUsingCam;            // 0x93f5ac
extern int gObbeCarOldMode;             // 0x93f634
extern int gObbeTrainOldMode;             // 0x93f638
extern int gObbeHeliOldMode;             // 0x93f63c
extern int gObbePlaneOldMode;             // 0x93f640
extern int gObbeBoatOldMode;             // 0x93f644
extern unsigned char gbFirstPersonRunThisFrame;              // 0xbfc060
extern unsigned int gLastTime2PlayerCameraCollided;    // 0xbfc068
extern unsigned char gCinemaCamStartedThisFrame;   // 0xbfc070
extern char gAcquiredFreeAimDirection;            // 0xbfc072
extern float gAvoidTheWallsFraction;           // 0xbfc074
extern float gAvoidTheWallsFractionSpeed;           // 0xbfc078 (a float: 0x516050 writes it through a float*)
extern unsigned int gAcquiredFreeAimInCarIdleCounter;    // 0xbfc080
extern unsigned int gArrestCamMode;    // 0xbfc08c
extern CEntity* gStoredCopPed;        // 0xbfc090 a registered reference (RegisterReference is called on it)
extern char gAvoidTest1;            // 0xbfc099
extern char gbExitCam0;            // 0xbfc0a4
extern char gbExitCam1;            // 0xbfc0a5
extern char gbExitCam2;            // 0xbfc0a6
extern char gbExitCam3;            // 0xbfc0a7
extern char gbExitCam6;            // 0xbfc0aa
extern char gbExitCam7;            // 0xbfc0ab
extern char gbExitCam8;            // 0xbfc0ac
extern CVector gTargetCoordsForLookingBehind;                    // 0xbfc438: the target of the last call (0xbfc438..0xbfc440)
extern unsigned char gFirstPersonPedFailedTestTwelveFramesAgo;   // 0xbfd354
extern char gM16FailedTestTwelveFramesAgo;            // 0xbfd36c
extern unsigned int gRocketFailedTestTwelveFramesAgo;    // 0xbfd378
extern unsigned int gBustedOffsetsInitFlags;    // 0xbfd394
extern char gbKickOffBustedText;            // 0xbfd398
extern unsigned int gCamManLampPostPosX;    // 0xbfd3e0
extern unsigned int gCamManLampPostPosY;    // 0xbfd3e4
extern unsigned int gCamManLampPostPosZ;    // 0xbfd3e8
extern unsigned int gCamManTimeout;    // 0xbfd3ec
extern unsigned int gCamManInitFlags;    // 0xbfd3f0
extern unsigned int gBirdyLampPostPos0X;    // 0xbfd3f4
extern unsigned int gBirdyLampPostPos0Y;    // 0xbfd3f8
extern unsigned int gBirdyLampPostPos0Z;    // 0xbfd3fc
extern unsigned int gBirdyLampPostPos1X;    // 0xbfd400
extern unsigned int gBirdyLampPostPos1Y;    // 0xbfd404
extern unsigned int gBirdyLampPostPos1Z;    // 0xbfd408
extern unsigned int gBirdyTimeout;    // 0xbfd40c
extern unsigned int gBirdyInitFlags;    // 0xbfd410
extern unsigned int gTimeoutPlaneSpotter;    // 0xbfd414
extern char gbFOVZoomPlaneSpotter;            // 0xbfd41c
extern unsigned int gPlaneSpotterLocationX;    // 0xbfd420
extern unsigned int gPlaneSpotterLocationY;    // 0xbfd424
extern unsigned int gPlaneSpotterLocationZ;    // 0xbfd428
extern unsigned int gTimeoutPlaneCam1;    // 0xbfd430
extern unsigned int gTimeoutPlaneCam2;    // 0xbfd43c
extern unsigned int gTimeoutPlaneCam3;    // 0xbfd44c
extern unsigned int gAimWeaponInitFlags;    // 0xbfd488
extern unsigned int gCinemaCarTimeForNext;    // 0xbfd498
extern unsigned int gCinemaTrainTimeForNext;    // 0xbfd49c
extern unsigned int gCinemaHeliTimeForNext;    // 0xbfd4a0
extern unsigned int gCinemaPlaneTimeForNext;    // 0xbfd4a4
extern unsigned int gCinemaBoatTimeForNext;    // 0xbfd4a8
extern char gbBigWhiteDebugLightSwitchedOn;            // 0xbffc16
extern float fRangePlayerRadius;          // 0x93ea1c
extern float fCloseNearClipLimit;          // 0x93ea20
extern float CAM_BUMPED_SWING_PERIOD;          // 0x93eb00
extern float CAM_BUMPED_END_TIME;          // 0x93eb04
extern float CAM_BUMPED_MOVE_MULT;          // 0x93eb0c
extern float BOAT_1STPERSON_LR_OFFSETZ;          // 0x93eb20
extern float BOAT_1STPERSON_L_OFFSETX;          // 0x93eb24
extern float BOAT_1STPERSON_R_OFFSETX;          // 0x93eb28
extern float AIMWEAPON_TARGET_SENS;          // 0x93eb30
extern float AIMWEAPON_FREETARGET_SENS;          // 0x93eb34
extern float AIMWEAPON_DRIVE_SENS_MULT;          // 0x93eb38
extern float AIMWEAPON_DRIVE_CLOSE_ENOUGH;          // 0x93eb3c
extern float AIMWEAPON_RIFLE1_ZOOM;          // 0x93eb40
extern float AIMWEAPON_RIFLE2_ZOOM;          // 0x93eb44
extern float ACQUIRED_FREEAIM_PEDHEADING;          // 0x93ebb8
extern float gTwoPlayerDiffBetaCap;          // 0x93ec6c
extern float gTwoPlayerDiffBetaSwing;          // 0x93ec70
extern float gTwoPlayerDiffBetaSwingCap;          // 0x93ec74
extern float fBike1stPersonOffsetZ;          // 0x93ee38
extern float fDuckingRightOffset;          // 0x93ee3c
extern float fDuckingBackOffset;          // 0x93ee40
extern float fBaseDist;          // 0x93ee44
extern float fAngleDist;          // 0x93ee48
extern float fFalloff;          // 0x93ee4c
extern float fStickSens;          // 0x93ee50
extern float fTranslateCamUp;          // 0x93ee54
extern float fDefaultAlphaOrient;          // 0x93ee5c
extern float fWheelCamCarXOffset;          // 0x93ee60
extern float fWheelCamBikeXOffset;          // 0x93ee64
extern float ARRESTCAM_ROTATION_SPEED;          // 0x93ee68
extern float ARRESTCAM_ROTATION_UP;          // 0x93ee6c
extern float ARRESTCAM_S_ROTATION_UP;          // 0x93ee70
extern float ARRESTDIST_ALONG_GROUND;          // 0x93ee74
extern float ARRESTDIST_SIDE_GROUND;          // 0x93ee78
extern float ARRESTDIST_ABOVE_GROUND;          // 0x93ee7c
extern float ARRESTCAM_LAMPPOST_ROTATEDIST;          // 0x93ee80
extern float ARRESTCAM_LAMPPOST_TRANSLATE;          // 0x93ee84
extern float DEADCAM_HEIGHT_START;          // 0x93ee88
extern float DEADCAM_HEIGHT_RATE;          // 0x93ee8c
extern float DEADCAM_WAFT_AMPLITUDE;          // 0x93ee90
extern float DEADCAM_WAFT_RATE;          // 0x93ee94
extern float DEADCAM_WAFT_TILT_AMP;          // 0x93ee98
extern float fAvoidTweakFOV;          // 0x93eea4
extern float fHeliMinHeightAboveWater;          // 0x93ef44
extern float fSeaplaneMinHeightAboveWater;          // 0x93ef48
extern float ARRESTDIST_BEHIND_COP;          // 0x93ef4c
extern float ARRESTDIST_RIGHTOF_COP;          // 0x93ef50
extern float ARRESTDIST_MINFROM_PLAYER;          // 0x93ef58
extern float ARRESTCAM_LAMP_BEST_DIST;          // 0x93ef5c
extern float gWheelCamBoatOffsetX;          // 0x93f390
extern float gWheelCamBoatOffsetY;          // 0x93f394
extern float gWheelCamBoatOffsetZ;          // 0x93f398
extern float gWheelCamBoatOffsetAltX;          // 0x93f39c
extern float gWheelCamBoatOffsetAltY;          // 0x93f3a0
extern float gWheelCamBoatOffsetAltZ;          // 0x93f3a4
extern float gScalePedClipping;          // 0x93f3cc
extern float alphaLimHeliCam;          // 0x93f3d8
extern float M16_1STPERSON_STICK_RATE_DOWN;          // 0x93f3dc
extern float M16_1STPERSON_STICK_RATE_UP;          // 0x93f3e0
extern float rocketNearClip;          // 0x93f3e4
extern float gWheelCamBoatAltHeightScale;          // 0x93f3e8
extern float gWheelCamBoatAltForwardScale;          // 0x93f3ec
extern float gBustedCamHeadDrop;          // 0x93f3f0
extern float headZOff;          // 0x93f3f4
extern float gTimeToApplyMotion;          // 0x93f3f8
extern float gTwoPlayerCarFocusRate;          // 0x93f3fc
extern float gTopDownAngle;          // 0x93f400
extern float gScaleSideVec;          // 0x93f454
extern float gTimeMinimumForWheelieWheelCam;          // 0x93f458
extern float gTimeLastWheelieWheelCam;          // 0x93f45c
extern float gCam2PlayerGunFireShake;          // 0x93f460
extern float gTwoPlayerCamAlphaRaiseMult;          // 0x93f464
extern float gHeliChaseSlowDownDegree;          // 0x93f468
extern float gHeliChaseBuildingCheckRadius;          // 0x93f470
extern float gCamManMinTmLen;          // 0x93f474
extern float gCamManTmMul;          // 0x93f478
extern float gCamManStartFOV;          // 0x93f47c
extern float gCamManTimeToZoomInAtStart;          // 0x93f480
extern float gCamManNearFOV;          // 0x93f484
extern float gCamManFarFOV;          // 0x93f488
extern float gCamManLenDiv;          // 0x93f48c
extern float gCamManRadiusAroundLampPost;          // 0x93f490
extern float gCamManHeightToleranceToAcceptLampPosts;          // 0x93f494
extern float gCamManDistToAcceptLampPosts;          // 0x93f498
extern float gCamManDistToScanForLampPosts;          // 0x93f49c
extern float gBirdyLampPostOffset;          // 0x93f4a4
extern float gBirdyHeightToleranceToAcceptLampPosts;          // 0x93f4a8
extern float gBirdyRearScanScale;          // 0x93f4ac
extern float gBirdyRearScanRadius;          // 0x93f4b0
extern float gBirdyForwardScanScale;          // 0x93f4b4
extern float gBirdyForwardScanRadius;          // 0x93f4b8
extern float gPlaneSpotterTimeToZoomInAtStart;          // 0x93f4c4
extern float gPlaneSpotterNearFOV;          // 0x93f4c8
extern float gPlaneSpotterFarFOV;          // 0x93f4cc
extern float gPlaneSpotterLenDiv;          // 0x93f4d0
extern float gPlaneSpotterProbeOffsetMax;          // 0x93f4d4
extern float gPlaneSpotterProbeDepth;          // 0x93f4d8
extern float gPlaneAirWaveFloating;          // 0x93f4e4
extern int gPlaneAirWaveFloatingNumWaves;            // 0x93f4e8 (read with fild: an int)
extern float gPlanePitchYFactor;          // 0x93f4ec
extern float gPlaneCamDistUp;          // 0x93f4f0
extern float gPlaneCamDistSide;          // 0x93f4f4
extern float gPlaneCamDistForward;          // 0x93f4f8
extern float gPlaneCamRandSign;          // 0x93f4fc
extern float gPlaneCam1MinDistToGround;          // 0x93f500
extern float gPlaneCam1MinAltitude;          // 0x93f504
extern float gPlaneAirWaveFloating2;          // 0x93f50c
extern int gPlaneAirWaveFloatingNumWaves2;            // 0x93f510 (read with fild: an int)
extern float gPlaneCamDistUp2;          // 0x93f514
extern float gPlaneCamDistSide2;          // 0x93f518
extern float gPlaneCamDistForward2;          // 0x93f51c
extern float gPlaneCamRandSign2;          // 0x93f520
extern float gPlaneCam2MinAltitude;          // 0x93f524
extern float gPlaneCamDistUp3;          // 0x93f52c
extern float gPlaneCamDistForward3;          // 0x93f530
extern float gPlaneCam3MinAltitude;          // 0x93f534
extern float gCinematicCamMaxTime;          // 0x93f538
extern float gMaxTimeForAnyCam;          // 0x93f540
extern float gExtraPedLookBackDist;          // 0x93f594
extern float gLookSideNearClip;          // 0x93f598
extern float gFreeAimTargetTapTime;          // 0x93f59c
extern float gTweakMeleeTargetZ;          // 0x93f5a8
extern float gExtinguisherAimAngle;          // 0x94d9b8
extern float gCameraHeadingStepWhenPlayerIsAttached;          // 0xabbe18
extern float gCameraHeadingWhenPlayerIsAttached;          // 0xabbe1c
extern float g3rdPersonCHairMultX;          // 0xbfc054
extern float gMouseAccelVertical;          // 0xbfc058
extern float gAvoidTheWallsFraction;          // 0xbfc074
extern float gLastEnterTargetingTime;          // 0xbfc084
extern float gTimeDWBustedCamStarted;          // 0xbfc094
extern float gPedClipDist;          // 0xbfc09c
extern float gInitialHeadPosX;          // 0xbfd33c
extern float gInitialHeadPosY;          // 0xbfd340
extern float gInitialHeadPosZ;          // 0xbfd344
extern float gPedDontLookThroughWorldFixer;          // 0xbfd348
extern float gFirstPersonPedResetOnlyFloat1;          // 0xbfd34c
extern float gFirstPersonPedResetOnlyFloat2;          // 0xbfd350
extern unsigned int gInitialHeadPosInitFlags;   // 0xbfd358
extern float gEditorCamSpeed;          // 0xbfd35c
extern float gM16TargetFOV;          // 0xbfd360
extern float gM16ResetOnlyFloat1;          // 0xbfd364
extern float gM16ResetOnlyFloat2;          // 0xbfd368
extern float gRocketResetOnlyFloat1;          // 0xbfd370
extern float gRocketResetOnlyFloat2;          // 0xbfd374
extern float gBustedOffsetPosAt2X;          // 0xbfd37c
extern float gBustedOffsetPosAt2Y;          // 0xbfd380
extern float gBustedOffsetPosAt2Z;          // 0xbfd384
extern float gBustedOffsetLookAt2X;          // 0xbfd388
extern float gBustedOffsetLookAt2Y;          // 0xbfd38c
extern float gBustedOffsetLookAt2Z;          // 0xbfd390
extern float gTimeToStartDWBustedMotion;          // 0xbfd39c
extern float gDontLookThroughWorldFixer;          // 0xbfd3c4
extern float gDeadCamRot;          // 0xbfd3c8
extern float gStartTimeDWDeadCam;          // 0xbfd3cc
extern float gHeliChaseSlowPosX;          // 0xbfd3d0
extern float gHeliChaseSlowPosY;          // 0xbfd3d4
extern float gHeliChaseSlowPosZ;          // 0xbfd3d8
extern unsigned int gHeliChaseSlowPosInitFlags;   // 0xbfd3dc
extern float gPlaneSpotterStartFOV;          // 0xbfd418
extern unsigned int gPlaneSpotterInitFlags;   // 0xbfd42c
extern unsigned int gPlaneCam1InitFlags;   // 0xbfd434
extern float gPlaneCamDirMove;          // 0xbfd438
extern unsigned int gPlaneCam2InitFlags;   // 0xbfd440
extern float gPlaneCamDirMove3;          // 0xbfd444
extern float gPlaneCamDirMove2;          // 0xbfd448
extern unsigned int gPlaneCam3InitFlags;   // 0xbfd450
extern float gFightAimTowardTarget;          // 0xbfd46c
extern float gAimWeaponMeleeLOSCounter;          // 0xbfd470
extern float gFightAimAngleBeta;          // 0xbfd474
extern float gFightAimAngleAlpha;          // 0xbfd478
extern float gWeaponTargetPosX;          // 0xbfd47c
extern float gWeaponTargetPosY;          // 0xbfd480
extern float gWeaponTargetPosZ;          // 0xbfd484
extern CColPoint gaTempSphereColPoints[32];     // 0xc2e588 (32 contact points: World.cpp checks gNumColPoints_c100c4 >= 32, ColPoint.h; also declared in World.cpp)
extern float gAspectRatio;          // 0xccef30

// External functions referenced by drafted functions
extern void __cdecl WellBufferMe(float, float*, float*, float, float, bool);                                                             // 0x516050
extern void __cdecl CamShakeNoPos(class CCamera*, float);                                                                                // 0x517000
extern bool __cdecl CameraObscuredByWaterLevel();                                                                                                     // 0x517f90
extern double __cdecl WaveFunc(float, float, float, float);                                                                   // 0x51abe0 cdecl
extern float __cdecl GetATanOfXY(float, float);                                                                                  // 0x54cbd0 GetATanOfXY
CEntity* TestSphereAgainstWorld(CVector centre, float radius, CEntity* ignore, bool buildings, bool vehicles, bool peds, bool objects, bool dummies, bool checkTime); // 0x5831a0
void PrintBig(const char* text, unsigned time, unsigned short style); // 0x6ccc90
void StoreShadowToBeRendered(unsigned char type, void* tex, CVector* pos, float fx, float fy, float sx, float sy,
                             short intensity, unsigned char r, unsigned char g, unsigned char b, float zDist,
                             unsigned char drawOnWater, float scale, void* realTime, unsigned char drawOnBuildings); // 0x746960
extern unsigned char __cdecl Cam1stPersonForPlayer();                                                                                            // 0x760860
class CPed* FindNearestTargetEntityWithScreenCoors(float sx, float sy, float radius, CVector pos, float* outX, float* outY); // 0x7715e0 (FindTarget draft name; pos by value: the callers copy a CVector)
extern CEntity* __cdecl PickTargetForHeatSeekingMissile(CVector, CVector, float, CEntity*, int, CEntity*);                              // 0x772c40
extern void __cdecl MarkTarget(int, CVector, unsigned char, unsigned char, unsigned char, unsigned char, float, char);                   // 0x775f30
extern int __cdecl DraftCall_00853e0c(...);                                                                                             // 0x853e0c
extern int __cdecl _ftol2_sse(...);                                                                                             // 0x853e30 _ftol2_sse (st0 in, eax out)
extern double __cdecl DraftCall_00854700(...);                                                                                          // 0x854700
extern double __cdecl __CIatan2(...);                                                                                          // 0x8547ea
extern double __cdecl __CIpow(...);                                                                                          // 0x854b20
extern double __cdecl __CIacos(...);                                                                                          // 0x854db0
extern double __cdecl DraftCall_00857060(...);                                                                                          // 0x857060
