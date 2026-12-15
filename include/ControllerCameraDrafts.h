#pragma once
class CPhysical;
#include "Draw.h"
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
// 0x93f578 and 0x93f584: elements 5 and 8 of gPedLookBackZoomSettings (float table in Camera.cpp), no own declaration
extern unsigned char gbFirstPersonRunThisFrame;              // 0xbfc060
extern unsigned char gCinemaCamStartedThisFrame;   // 0xbfc070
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
extern char gbBigWhiteDebugLightSwitchedOn;            // 0xbffc16
extern float fRangePlayerRadius;          // 0x93ea1c
extern float fCloseNearClipLimit;          // 0x93ea20
extern float BOAT_1STPERSON_LR_OFFSETZ;          // 0x93eb20
extern float BOAT_1STPERSON_L_OFFSETX;          // 0x93eb24
extern float BOAT_1STPERSON_R_OFFSETX;          // 0x93eb28
extern float AIMWEAPON_FREETARGET_SENS;          // 0x93eb34
extern float AIMWEAPON_DRIVE_SENS_MULT;          // 0x93eb38
extern float AIMWEAPON_DRIVE_CLOSE_ENOUGH;          // 0x93eb3c
extern float AIMWEAPON_RIFLE1_ZOOM;          // 0x93eb40
extern float AIMWEAPON_RIFLE2_ZOOM;          // 0x93eb44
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
extern float gWheelCamBoatAltHeightScale;          // 0x93f3e8
extern float gWheelCamBoatAltForwardScale;          // 0x93f3ec
extern float gTwoPlayerCarFocusRate;          // 0x93f3fc
extern float gPlaneCam1MinDistToGround;          // 0x93f500
extern float gLookSideNearClip;          // 0x93f598
extern float gFreeAimTargetTapTime;          // 0x93f59c
extern float gExtinguisherAimAngle;          // 0x94d9b8
extern float gCameraHeadingStepWhenPlayerIsAttached;          // 0xabbe18
extern float gCameraHeadingWhenPlayerIsAttached;          // 0xabbe1c
extern float gLastEnterTargetingTime;          // 0xbfc084
extern float gPedClipDist;          // 0xbfc09c
extern float gFirstPersonPedResetOnlyFloat1;          // 0xbfd34c
extern float gFirstPersonPedResetOnlyFloat2;          // 0xbfd350
extern float gM16ResetOnlyFloat1;          // 0xbfd364
extern float gM16ResetOnlyFloat2;          // 0xbfd368
extern float gRocketResetOnlyFloat1;          // 0xbfd370
extern float gRocketResetOnlyFloat2;          // 0xbfd374
extern CColPoint gaTempSphereColPoints[32];     // 0xc2e588 (32 contact points: World.cpp checks gNumColPoints_c100c4 >= 32, ColPoint.h; also declared in World.cpp)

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
