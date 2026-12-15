#include "CollisionTests.h"
#include "CullZones.h"
#include "CutsceneData.h"
#include "Draw.h"
#include "MotionBlur.h"
#include "Renderer.h"
#include "Shadows.h"
#include "Weather.h"
#include "Common.h"
#include "ColourSet_577.h"
#include "ColPoint.h"
#include "Maths.h"
#include "tasks/TaskSimpleClasses.h"
#include "AEAudioData.h"
#include "DataGlobals.h"
#include "HandlingMgr.h"
#include "IkMgr.h"
#include "tasks/TaskComplexClasses.h"
#include "PedIntelligence.h"
#include "RwCamera.h"
#include "Cam.h"
#include "Sprite2d.h"
#include "IdleCam.h"
#include "PedModelInfo.h"
#include "ColModel.h"
#include "Text.h"
#include "AudioEngine.h"
#include "Task.h"
#include "Pad.h"
#include "CCamAimRecord.h"
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "Matrix.h"
#include "Ped.h"
#include "Vehicle.h"
#include "RwGlobals.h"
#include "BaseModelInfo.h"
#include "Camera.h"
#include "CHeliCamSettings.h"
#include "ControllerCameraDrafts.h"
#include "PlayerInfo.h"
#include "Weapon.h"
#include "WeaponEffects.h"
#include "Clothes.h"
#include "Bike.h"
#include "Automobile.h"
#include "Wanted.h"
#include "ColSphere.h"
#include "ColData.h"
#include "Garage.h"
#include "CullZone.h"
#include "TaskManager.h"
#include "PlayerPed.h"
#include "ControllerConfig.h"
#include "MouseState.h"
#include "Timer.h"
#include "Zone.h"
#include "InterestingEvents.h"
#include "DataGlobalsC.h"
#include "AEAudioGameState.h"
#include "Pools.h"
#include "World.h"
#include "rw_api.h"
#include "Vector.h"
#include "VehicleModelInfo.h"
#include "AccidentManager.h"
#include "GameLogic.h"

// inline random-in-range as the DW cams use it (rand() / 32767.0 widened, then rounded to float)
static inline float CamRandomInRange(float lo, float hi) {
    return lo + (float)(rand() / 32767.0) * (hi - lo);
}

// Names and static storage follow Android Core/Camera.cpp where Steam agrees.
// Steam uses integer timings at 0x51d90f (fidiv) and 0x51d9ad (add).
int CCam::CAM_BUMPED_SWING_PERIOD = 800; // 0x93eb00
int CCam::CAM_BUMPED_END_TIME = 600; // 0x93eb04
float CCam::CAM_BUMPED_DAMP_RATE = 0.95f; // 0x93eb08
float CCam::CAM_BUMPED_MOVE_MULT = 0.1f; // 0x93eb0c
float CCamera::m_fMouseAccelHorzntl; // 0xbfc05c
float CCamera::m_fMouseAccelVertical; // 0xbfc058
float CCamera::m_f3rdPersonCHairMultX; // 0xbfc054
float CCamera::m_f3rdPersonCHairMultY; // 0xbfc050

unsigned char gFadeValue; // 0xccef37 name: Android CDraw::FadeValue
CVector gTargetCoordsForLookingBehind; // 0xbfc438
float gCameraHeadingStepWhenPlayerIsAttached; // 0xabbe18 name: Android CTheScripts::fCameraHeadingStepWhenPlayerIsAttached
float gCameraHeadingWhenPlayerIsAttached; // 0xabbe1c name: Android CTheScripts::fCameraHeadingWhenPlayerIsAttached
static float AvoidTheWallsFraction; // 0xbfc074
float gAspectRatio; // 0xccef30 name: Android CDraw::ms_fAspectRatio
unsigned char gCamCollideWithVehicles = 1; // 0x914117
unsigned char gCamCollideWithObjects = 1; // 0x91411c
unsigned char gCamCollideWithPeds = 1; // 0x91411e
int g2PlayerPedInFocus = 2; // 0x9146a8
unsigned char gPlayerPedVisible = 1; // 0x93ea10 name: Android gPlayerPedVisible
signed char gbCineyCamMessageDisplayed = 2; // 0x93ea11 name: Android gbCineyCamMessageDisplayed
signed char gCinematicModeSwitchDir = 1; // 0x93ea13
static int DirectionIsLooking = 3; // 0x93ea14
float fRangePlayerRadius = 0.5f; // 0x93ea1c
float fCloseNearClipLimit = 0.15f; // 0x93ea20
float fAvoidProbTimerDamp = 0.9f; // 0x93eea0
unsigned int gDWLastModeForCineyCam = 0xffffffff; // 0x93eb14
float BOAT_1STPERSON_LR_OFFSETZ = 0.2f; // 0x93eb20
float BOAT_1STPERSON_L_OFFSETX = 0.7f; // 0x93eb24
float BOAT_1STPERSON_R_OFFSETX = 0.3f; // 0x93eb28
float AIMWEAPON_FREETARGET_SENS = 0.1f; // 0x93eb34
float AIMWEAPON_DRIVE_SENS_MULT = 0.25f; // 0x93eb38
float AIMWEAPON_DRIVE_CLOSE_ENOUGH = 0.17453294f; // 0x93eb3c
float AIMWEAPON_RIFLE1_ZOOM = 50.0f; // 0x93eb40
float AIMWEAPON_RIFLE2_ZOOM = 35.0f; // 0x93eb44
static float ACQUIRED_FREEAIM_PEDHEADING = -1001.0f; // 0x93ebb8
unsigned int ACQUIRED_FREEAIM_STATIC_LIM_A = 5000; // 0x93ebbc
unsigned int ACQUIRED_FREEAIM_STATIC_LIM_B = 2000; // 0x93ebc0
float gTwoPlayerDiffBetaCap = 0.1f; // 0x93ec6c
float gTwoPlayerDiffBetaSwing = 0.1f; // 0x93ec70
float gTwoPlayerDiffBetaSwingCap = 0.02f; // 0x93ec74
unsigned int BOAT_UNDERWATER_CAM_BLUR = 20; // 0x93ec84
float fBike1stPersonOffsetZ = 0.15f; // 0x93ee38
float fDuckingRightOffset = 0.18f; // 0x93ee3c
float fDuckingBackOffset = 0.5f; // 0x93ee40
float fBaseDist = 1.7f; // 0x93ee44
float fAngleDist = 2.0f; // 0x93ee48
float fFalloff = 3.0f; // 0x93ee4c
float fStickSens = 0.01f; // 0x93ee50
float fTranslateCamUp = 0.8f; // 0x93ee54
unsigned int nFadeControlThreshhold = 45; // 0x93ee58
float fDefaultAlphaOrient = -0.22f; // 0x93ee5c
float fWheelCamCarXOffset = 0.33f; // 0x93ee60
float fWheelCamBikeXOffset = 0.2f; // 0x93ee64
float ARRESTCAM_ROTATION_SPEED = 0.1f; // 0x93ee68
float ARRESTCAM_ROTATION_UP = 0.05f; // 0x93ee6c
float ARRESTCAM_S_ROTATION_UP = 0.1f; // 0x93ee70
float ARRESTDIST_ALONG_GROUND = 5.0f; // 0x93ee74
float ARRESTDIST_SIDE_GROUND = 10.0f; // 0x93ee78
float ARRESTDIST_ABOVE_GROUND = 0.7f; // 0x93ee7c
float ARRESTCAM_LAMPPOST_ROTATEDIST = 10.0f; // 0x93ee80
float ARRESTCAM_LAMPPOST_TRANSLATE = 0.1f; // 0x93ee84
float DEADCAM_HEIGHT_START = 2.0f; // 0x93ee88
float DEADCAM_HEIGHT_RATE = 0.04f; // 0x93ee8c
float DEADCAM_WAFT_AMPLITUDE = 2.0f; // 0x93ee90
float DEADCAM_WAFT_RATE = 600.0f; // 0x93ee94
float DEADCAM_WAFT_TILT_AMP = -0.35f; // 0x93ee98
float fAvoidTweakFOV = 1.15f; // 0x93eea4
unsigned int SequenceOfCarCams = 20; // 0x93eeac
unsigned int gCarCamFallback = 6; // 0x93eed8
unsigned int SequenceOfTrainCams = 20; // 0x93eedc
unsigned int gTrainCamFallback; // 0x93eef4
unsigned int SequenceOfHeliCams = 26; // 0x93eef8
unsigned int SequenceOfPlaneCams = 26; // 0x93ef18
unsigned int SequenceOfBoatCams = 20; // 0x93ef34
float fHeliMinHeightAboveWater = 1.0f; // 0x93ef44
float fSeaplaneMinHeightAboveWater = -2.0f; // 0x93ef48
float ARRESTDIST_BEHIND_COP = 5.0f; // 0x93ef4c
float ARRESTDIST_RIGHTOF_COP = 3.0f; // 0x93ef50
float ARRESTDIST_MINFROM_PLAYER = 8.0f; // 0x93ef58
float ARRESTCAM_LAMP_BEST_DIST = 17.0f; // 0x93ef5c
unsigned int gLastFrameProcessedDWCineyCam = 0xffffffff; // 0x93f218
unsigned int gDWCineyCamStartTime = 0xffffffff; // 0x93f21c
unsigned int gDWCineyCamEndTime = 0xffffffff; // 0x93f220
unsigned int gDWHeliChaseMaxDurationMs = 20000; // 0x93f224
unsigned int gDWCamManMaxDurationMs = 10000; // 0x93f228
unsigned int gDWBirdyMaxDurationMs = 5000; // 0x93f22c
unsigned int gDWPlaneSpotterMaxDurationMs = 10000; // 0x93f230
unsigned int gDWPlaneCam1MaxDurationMs = 12000; // 0x93f23c
unsigned int gDWPlaneCam2MaxDurationMs = 7000; // 0x93f240
unsigned int gDWPlaneCam3MaxDurationMs = 5000; // 0x93f244
float gMovieCamDistanceLimits[18] = {3.0f, 3.0f, 1.0f, 3.0f, 5.0f, 3.0f, 3.0f, 3.0f, 3.0f, 185.0f, 100.0f, 100.0f, 100.0f, 30.0f, 30.0f, 100.0f, 100.0f, 100.0f}; // 0x93f248
static float vecHeadCamOffset[3] = {0.06f, 0.05f, 0.0f}; // 0x93f384: default body offset (a plain array: CVector has constructors, which would add a dynamic initialiser)
float gWheelCamBoatOffsetX = -0.5f; // 0x93f390
float gWheelCamBoatOffsetY = -0.8f; // 0x93f394
float gWheelCamBoatOffsetZ = 0.3f; // 0x93f398
float gWheelCamBoatOffsetAltX = 0.2f; // 0x93f39c
float gWheelCamBoatOffsetAltY = -0.2f; // 0x93f3a0
float gWheelCamBoatOffsetAltZ = -0.3f; // 0x93f3a4
float gWheelCamBoatAltHeightScale = 1.0f; // 0x93f3e8
float gWheelCamBoatAltForwardScale = -1.0f; // 0x93f3ec
static float gBustedCamHeadDrop = 0.5f; // 0x93f3f0
static float headZOff = -0.06f; // 0x93f3f4
static float gTimeToApplyMotion = 1000.0f; // 0x93f3f8
float gTwoPlayerCarFocusRate = 0.04f; // 0x93f3fc
float gPlaneCam1MinDistToGround = 30.0f; // 0x93f500
float gLookSideNearClip = 0.05f; // 0x93f598
float gFreeAimTargetTapTime = 500.0f; // 0x93f59c
char gUseMouse3rdPerson; // 0xbfc063
static unsigned int gLastTime2PlayerCameraCollided; // 0xbfc068
static char ACQUIRED_FREEAIM_DIRECTION; // 0xbfc072
static float AvoidTheWallsFractionSpeed; // 0xbfc078
int gbCineyCamProcessedOnFrame; // 0xbfc07c
static unsigned int ACQUIRED_FREEAIM_INCAR_IDLE_COUNTER; // 0xbfc080
float gLastEnterTargetingTime; // 0xbfc084
unsigned int gArrestCamMode; // 0xbfc08c
CEntity* gStoredCopPed; // 0xbfc090
static float gTimeDWBustedCamStarted; // 0xbfc094
char gAvoidTest1; // 0xbfc099
float gPedClipDist; // 0xbfc09c
char gbExitCam0; // 0xbfc0a4
char gbExitCam1; // 0xbfc0a5
char gbExitCam2; // 0xbfc0a6
char gbExitCam3; // 0xbfc0a7
char gbExitCam6; // 0xbfc0aa
char gbExitCam7; // 0xbfc0ab
char gbExitCam8; // 0xbfc0ac
float gAimSmoothingStill = 0.5f; // 0x93f5a0
float gAimSmoothingMoving = 0.8f; // 0x93f5a4
// The three pairs labelled ResetOnly have zero stores in the respective mode resets and no known reads.
float gFirstPersonPedResetOnlyFloat1; // 0xbfd34c
float gFirstPersonPedResetOnlyFloat2; // 0xbfd350
float gM16ResetOnlyFloat1; // 0xbfd364
float gM16ResetOnlyFloat2; // 0xbfd368
float gRocketResetOnlyFloat1; // 0xbfd370
float gRocketResetOnlyFloat2; // 0xbfd374
// ProcessArrestCamOne also runs the ProcessDWBustedCam1 logic and shares its state.
static float gBustedOffsetPosAt2X; // 0xbfd37c
static float gBustedOffsetPosAt2Y; // 0xbfd380
static float gBustedOffsetPosAt2Z; // 0xbfd384
static float gBustedOffsetLookAt2X; // 0xbfd388
static float gBustedOffsetLookAt2Y; // 0xbfd38c
static float gBustedOffsetLookAt2Z; // 0xbfd390
static unsigned int gBustedOffsetsInitFlags; // 0xbfd394
static char gbKickOffBustedText; // 0xbfd398
static float gTimeToStartDWBustedMotion; // 0xbfd39c
char gbBigWhiteDebugLightSwitchedOn; // 0xbffc16
unsigned gFrameCounter; // 0xc0fd40
char gHudOn; // 0xc3552a
CEntity* gIgnoredEntity; // 0xc100b0 the entity the line tests skip
static int gLastCamMode = -1; // 0x93ea18
static int gLastTime2PlayerCameraWasOK; // 0xbfc064
unsigned char gCurCamColVars = 5; // 0x93eb11
float gCurDistForCam = 1.0f; // 0x93f200 name: Android gCurDistForCam (fraction of the camera distance kept, eased back to 1)
float gRelVelCamCollisionVehiclesSqr = 0.010000001f; // 0x914120
static float gDuckBugFixLo = 0.3f; // 0x93f210
static float gDuckBugFixMed = 0.3f; // 0x93f214
float gLastRadiusUsedInCollisionPreventionOfCamera; // 0xbfc0a0 sphere radius from the last collision test
float BOAT_UNDERWATER_CAM_COLORMAG_LIMIT = 10.0f; // 0x93ee2c its maximum length
float gRadiusScalarForLengthToVehicle = 0.2939f; // 0x93f20c
float PEDCAM_SET[30] = {0.6f, 2.0f, 0.15f, 2.0f, 4.0f, 0.8f, 0.1f, 0.5f, 0.8f, 0.1f, 0.1f, 0.02f, 1.0f, 0.7853982f, 1.4835298f, 0.6f, 2.0f, 0.15f, 2.0f, 3.0f, 0.9f, 0.1f, 1.0f, 0.8f, 0.1f, 0.3f, 0.05f, 1.0f, 0.7853982f, 0.7853982f}; // 0x93ebd0 two rows of 15 (outdoors, interiors): tbl = base + inside * 15 (0x2626 region)
float gLastCamDist; // 0xbfc088 the distance of the last call
unsigned char gForceCamBehindPlayer; // 0xbfc073
static CVector vecPedPosTrend; // 0xbfc0b0
static CVector vecPedPosEst = CVector(0.0f, 0.0f, 10000.0f); // 0x93f36c
float AIMWEAPON_STICK_SENS = 0.007f; // 0x93eb2c
float gFollowPedAlphaSpeedMin = 0.0001f; // 0x93f5c0
float gFollowPedBetaSpeedMin = 0.0001f; // 0x93f5c4
char gSpeedFXUserFlagCurrentFrame = 1; // 0x94d1bb
unsigned char gbFirstPersonRunThisFrame; // 0xbfc060 name: Android gbFirstPersonRunThisFrame
float PLAYERPED_LEVEL_SMOOTHING_CONST_INV = 0.6f; // 0x93ea24
float PLAYERPED_TREND_SMOOTHING_CONST_INV = 0.8f; // 0x93ea28
float PLAYERFIGHT_LEVEL_SMOOTHING_CONST = 0.9f; // 0x93ea2c
// ---- 0x5321c0 (vehicle follow camera) ----
float ZmOneAlphaOffset[5] = {0.08f, 0.08f, 0.15f, 0.08f, 0.08f}; // 0x93eaac by vehicle-type index, zoom 1
float ZmTwoAlphaOffset[5] = {0.07f, 0.08f, 0.3f, 0.08f, 0.08f}; // 0x93eac0 zoom 2
float ZmThreeAlphaOffset[10] = {0.055f, 0.05f, 0.15f, 0.06f, 0.08f, 2.419f, -0.052399f, -0.523658f, -0.445058f, -0.5f}; // 0x93ead4 zoom 3
short gHydraNozzleAngleLimit = 3000; // 0x94b3f4
float fTestShiftHeliCamTarget = 0.6f; // 0x93ebc4
float CAR_FOV_START_SPEED = 0.4f; // 0x93ebc8
float CAR_FOV_FADE_MULT = 0.98f; // 0x93ebcc
float gVehicleMouseLookTimeLeft; // 0xbfd490
float gFollowCarMouseHoldSeconds = 1.0f; // 0x93f614
float gFollowCarBetaSpeedMin = 0.0001f; // 0x93f604
float gFollowCarAlphaSpeedMin = 0.0001f; // 0x93f5fc
// ---- 0x536010 (camera mode selection) ----
unsigned char gCinemaCamStartedThisFrame; // 0xbfc070
int gPendingVehicleCamMode = -1; // 0x93eea8
float ZOOM_ONE_DISTANCE[5] = {-1.0f, -0.2f, -3.2f, 0.05f, -2.41f}; // 0x93ea70
float ZOOM_TWO_DISTANCE[5] = {1.0f, 1.4f, 0.65f, 1.9f, 6.49f}; // 0x93ea84
float ZOOM_THREE_DISTANCE[5] = {6.0f, 6.0f, 15.9f, 15.9f, 15.0f}; // 0x93ea98
float gDeadTargetSyphonEnterDist = 3.0f; // 0x93f650
float gDeadTargetSyphonExitDist = 4.0f; // 0x93f64c
float MAX_ANGLE_BEFORE_AIMWEAPON_JUMPCUT = 30.0f; // 0x93eafc
char gDidWeProcessAnyCinemaCam; // 0xbfc062
char gbModelViewer; // 0xc33928
static float DrunkRotation; // 0xbfc06c shake angle (degrees)
// static initializers (.text$yc 0x898fa0-) and the globals they set
// Likely handlingMgr.h copies. Each 0.0004f precedes 0.00555556f in Steam, matching Android
// GAME_ACCELERATION_CONST and GAME_VELOCITY_CONST. The initializers compute G_fGravity.
float gAccelConstCamera1 = 0.0004f; // 0x93e9a0
float gAccelConstCamera2 = 0.0004f; // 0x93f2c4
float gAccelConstCamera3 = 0.0004f; // 0x93f684
float gAccelConstCamera4 = 0.0004f; // 0x93f698
float gAccelConstCamera5 = 0.0004f; // 0x93f6ac
float gAccelConstCamera6 = 0.0004f; // 0x93f6c0
float gDWCineyCamLastNearClip; // 0xbfc048
float gDWCineyCamLastFov; // 0xbfc04c
CVector gCamSourceCopy; // 0xbfd208 (copy of the camera source, 0x51a0c0)
CVector gCamUpCopy; // 0xbfd214 (copy of the up vector)
CVector gCamRight; // 0xbfd220 (front x up)
CVector gCamFrontCopy; // 0xbfd22c (copy of the front vector)

// 0x89a8e0 target: ??__EgCamera@@YAXXZ
// 0x89d670 target: ??__FgCamera@@YAXXZ
// 0x520e20 target: ??_GCCamera@@UAEPAXI@Z
CCamera gCamera; // 0xbfc448

// 0x89a870 target: ??__EgAccelConstX10Camera1@@YAXXZ
float gAccelConstX10Camera1 = gAccelConstCamera1 * 10.0; // 0xbfc044

// 0x89a890 target: ??__EgAccelConstX10Camera2@@YAXXZ
float gAccelConstX10Camera2 = gAccelConstCamera2 * 10.0; // 0xbfc0bc

// 0x89a8b0 target: ??__EgHandShaker@@YAXXZ
// 0x89d610 target: ??__FgHandShaker@@YAXXZ
CHandShaker gHandShaker[6]; // 0xbfc0c0

// 0x89a960 target: ??__EgSavedCameraMatrix@@YAXXZ
// 0x89d640 target: ??__FgSavedCameraMatrix@@YAXXZ
CMatrix gSavedCameraMatrix; // 0xbfd1c0 (a saved camera matrix: 0x527bf0 copies m_cameraMatrix into it, 0x527c30 sets it)

// static initializer: pointer to element [gCurCamColVars] of a 0x18-byte table
// 0x89a970 target: ??__EgpCamColVars@@YAXXZ
SCamColVars* gpCamColVars = &gCamColVars[gCurCamColVars]; // 0xbfc444

// 0x89a990 target: ??__EgHCM@@YAXXZ
// 0x89d650 target: ??__FgHCM@@YAXXZ
CHeliCamSettings gHCM[1]; // 0xbfd238 (0x527df0 indexes downwards from here)

// 0x89a9c0 target: ??__EgAccelConstX10Camera3@@YAXXZ
float gAccelConstX10Camera3 = gAccelConstCamera3 * 10.0; // 0xbfd4d4

// 0x89a9e0 target: ??__EgAccelConstX10Camera4@@YAXXZ
float gAccelConstX10Camera4 = gAccelConstCamera4 * 10.0; // 0xbfd4dc

// 0x89aa50 target: ??__EgAccelConstX10Camera5@@YAXXZ
float gAccelConstX10Camera5 = gAccelConstCamera5 * 10.0; // 0xbfe840

// 0x89aa70 target: ??__EgAccelConstX10Camera6@@YAXXZ
float gAccelConstX10Camera6 = gAccelConstCamera6 * 10.0; // 0xbfeb14

float CARCAM_SET[7][15] = { // 0x93ec88: camera tuning rows of 15 by vehicle kind (0..6) for 0x5321c0; 0x93ee2c follows
    {1.3f, 1.0f, 0.4f, 10.0f, 15.0f, 0.5f, 1.0f, 1.0f, 0.85f, 0.2f, 0.075f, 0.05f, 0.8f, 0.7853982f, 1.553343f},
    {1.1f, 1.0f, 0.1f, 10.0f, 11.0f, 0.5f, 1.0f, 1.0f, 0.85f, 0.2f, 0.075f, 0.05f, 0.75f, 0.7853982f, 1.553343f},
    {1.1f, 1.0f, 0.2f, 10.0f, 15.0f, 0.05f, 0.05f, 0.0f, 0.9f, 0.05f, 0.01f, 0.05f, 1.0f, 0.17453294f, 1.2217306f},
    {1.1f, 3.5f, 0.2f, 10.0f, 25.0f, 0.5f, 1.0f, 1.0f, 0.75f, 0.1f, 0.005f, 0.2f, 1.0f, 1.553343f, 1.553343f},
    {1.3f, 1.0f, 0.4f, 10.0f, 15.0f, 0.5f, 1.0f, 0.0f, 0.9f, 0.05f, 0.005f, 0.05f, 1.0f, 0.34906587f, 1.2217306f},
    {1.1f, 1.0f, 0.2f, 10.0f, 5.0f, 0.5f, 1.0f, 1.0f, 0.75f, 0.1f, 0.005f, 0.2f, 1.0f, 0.7853982f, 1.553343f},
    {1.1f, 1.0f, 0.2f, 10.0f, 5.0f, 0.5f, 1.0f, 1.0f, 0.75f, 0.1f, 0.005f, 0.2f, 1.0f, 0.34906587f, 1.2217306f},
};

// keeps row (x, y, z) at last when it moved less than r, then stores it as last
static void SnapCameraRow(float* row, float* last, float r2) {
    float dx = last[0] - row[0], dy = last[1] - row[1], dz = last[2] - row[2];
    float d2 = dz * dz + dy * dy + dx * dx;
    if (d2 < r2) {
        row[0] = last[0];
        row[1] = last[1];
        row[2] = last[2];
    }
}

// reference helpers: drop the old reference in *ref, store e and register it
static __forceinline void SetCameraReference(CEntity** ref, CEntity* e) {
    if (*ref)
        (*ref)->CleanUpOldReference(ref);
    *ref = e;
    (*ref)->RegisterReference(ref);
}

SCamColVars gCamColVars[28] = { // 0x93ef60 (28 entries: the next object starts at 0x93f200)
    {1.0f, 3.0f, 0.1f, 0.75f, 0.04f, 0.2f},
    {0.65f, 3.0f, 0.1f, 0.3f, 0.05f, 0.2f},
    {0.65f, 3.0f, 0.1f, 0.3f, 0.05f, 0.2f},
    {0.65f, 3.0f, 0.1f, 0.3f, 0.05f, 0.2f},
    {0.65f, 3.0f, 0.1f, 0.5f, 0.05f, 0.2f},
    {0.65f, 3.0f, 0.1f, 0.3f, 0.05f, 0.2f},
    {0.65f, 3.0f, 0.05f, 0.3f, 0.05f, 0.2f},
    {0.65f, 3.0f, 0.1f, 0.5f, 0.05f, 0.2f},
    {0.65f, 3.0f, 0.1f, 0.3f, 0.05f, 0.2f},
    {0.65f, 3.0f, 0.05f, 0.3f, 0.05f, 0.2f},
    {0.65f, 0.65f, 0.1f, 0.1f, 0.05f, 0.1f},
    {0.65f, 0.65f, 0.1f, 0.1f, 0.05f, 0.1f},
    {0.65f, 0.65f, 0.1f, 0.1f, 0.05f, 0.1f},
    {0.65f, 0.65f, 0.07f, 0.3f, 0.05f, 0.1f},
    {0.65f, 0.65f, 0.05f, 0.3f, 0.05f, 0.1f},
    {0.65f, 0.65f, 0.02f, 0.3f, 0.05f, 0.1f},
    {0.65f, 3.0f, 0.1f, 0.1f, 0.05f, 0.1f},
    {0.65f, 3.0f, 0.1f, 0.1f, 0.05f, 0.1f},
    {0.65f, 3.0f, 0.1f, 0.1f, 0.05f, 0.1f},
    {0.65f, 3.0f, 0.1f, 0.1f, 0.05f, 0.1f},
    {0.65f, 3.0f, 0.1f, 0.1f, 0.05f, 0.1f},
    {0.65f, 3.0f, 0.1f, 0.1f, 0.05f, 0.1f},
    {0.65f, 0.25f, 0.1f, 0.1f, 0.05f, 0.1f},
    {0.65f, 0.65f, 0.1f, 0.1f, 0.05f, 0.1f},
    {0.65f, 0.65f, 0.1f, 0.1f, 0.05f, 0.1f},
    {0.65f, 0.65f, 0.1f, 0.1f, 0.05f, 0.1f},
    {0.65f, 0.65f, 0.1f, 0.1f, 0.05f, 0.1f},
    {0.65f, 0.65f, 0.1f, 0.1f, 0.05f, 0.1f},
};

// the height offset (+0xc54) for a ped in the 0x19f task (flag 0x4000000): moving or still
static float DuckHeightOffset(CEntity* ped, bool moving) {
    return moving ? gDuckBugFixMed - 0.5 : gDuckBugFixLo - 1.0;
}

static bool CameraModeUsesTargetHeading(short mode) {
    switch (mode) {
        case 7:
        case 8:
        case 0x22:
        case 0x27:
        case 0x28:
        case 0x29:
        case 0x2a:
        case 0x2b:
        case 0x2d:
        case 0x2e:
        case 0x33:
        case 0x34:
            return true;
    }
    return false;
}

static void SetTransitionTarget(CCam* active, CEntity* target) {
    CEntity** slot = &active->m_pCamTargetEntity;
    if (*slot)
        (*slot)->CleanUpOldReference(slot);
    *slot = target;
    target->RegisterReference(slot);
}

static __forceinline void SetShakePreset(int i, float c14, int n, float kick) {
    CHandShaker* this_ = &gHandShaker[i];
    this_->lim.x = 0.02f;
    this_->lim.y = 0.02f;
    this_->lim.z = c14;
    this_->motion.x = 0.0002f;
    this_->motion.y = 0.0002f;
    this_->motion.z = 0.0001f;
    this_->slow.x = 1.3f;
    this_->slow.y = 1.3f;
    this_->slow.z = 1.4f;
    this_->scaleReactionMin = 0.3f;
    this_->scaleReactionMax = 1.0f;
    this_->twitchFreq = n;
    this_->twitchVel = kick;
}

// a sphere of radius r moved from b to a: on a hit (0x4199c0), out = the point at the fraction it
// returns; else out = a, fraction 1
// local vector helpers for 0x527c60 (returned by value: the original keeps each result in a stack temp)
static CVector SubtractCastVectors(const CVector& a, const CVector& b) {
    CVector r = CVector(a.x - b.x, a.y - b.y, a.z - b.z);
    return r;
}

static CVector ScaleCastVector(const CVector& v, float f) {
    CVector r = CVector(v.x * f, v.y * f, v.z * f);
    return r;
}

static CVector AddCastVectors(const CVector& a, const CVector& b) {
    CVector r = CVector(a.x + b.x, a.y + b.y, a.z + b.z);
    return r;
}

CCamAimRecord gCamAimRecords[4] = { // 0x93eb48 the four aim records (CCam::Process_AimWeapon reads record iVar10 at 0x93eb48 + i * 0x1c)
    {1.0f, 1.6f, 1.0f, -0.12f, 0.0f, 0.7853982f, 1.553343f},
    {3.5f, 0.7f, 1.0f, -0.16f, 0.2f, 0.6108653f, 1.2217306f},
    {6.0f, 0.7f, 1.0f, -0.16f, 0.4f, 0.6108653f, 1.2217306f},
    {2.5f, 0.7f, 1.0f, -0.12f, 0.15f, 0.7853982f, 0.79412484f},
};

// -asin of (ped +0x578) . (its matrix up), clamped to [-1, 1]
static __forceinline float PedSlopePitch(CPed* ped) {
    float x = DotProduct(ped->m_surfaceNormal, ped->m_matrix->up);
    if (-1.0 > x)
        x = -1.0f;
    if (x > 1.0)
        x = 1.0f;
    return 0.0f - asin(x);
}

// the CCam mode functions (target, heading, +0xd4, speed[, flag])
// the matrix of a placeable, allocated from its placement on first use
static CMatrix* EnsureEntityMatrix(CEntity* e) {
    CPlaceable* p = e;
    if (!p->m_matrix) {
        p->AllocateMatrix();
        p->m_placement.UpdateMatrix(p->m_matrix);
    }
    return (CMatrix*)p->m_matrix;
}

static __forceinline float EntityHeading(CEntity* e) {
    if (EnsureEntityMatrix(e)->up.x == 0.0f && EnsureEntityMatrix(e)->up.y == 0.0f)
        return 0.0f;
    CMatrix* m = EnsureEntityMatrix(e);
    return GetATanOfXY(EnsureEntityMatrix(e)->up.x, m->up.y);
}

static CVector* EntityPosition(CEntity* e) {
    CPlaceable* p = e;
    CMatrix* m = p->m_matrix;
    return m ? &m->pos : (CVector*)&p->m_placement;
}

// the first non-null primary task of ped's task manager (intelligence +0x47c, +4)
static CTask* FirstPrimaryTask(CPed* ped) {
    return ped->m_intelligence->GetTaskManager()->GetActiveTask();
}

static float* EntityPositionComponents(CEntity* e) { // the entity's matrix position, else its placement
    return e->m_matrix ? &e->m_matrix->pos.x : &e->m_placement.x;
}

// approaches *cur towards target by the frame step (0.12 per frame unit)
static __forceinline void ApproachZoom(float* cur, const float& target) {
    double v;
    if (*cur < target) {
        v = gTimeStep * (double)0.12f + *cur;
        if (target < v)
            v = target;
    } else {
        v = *cur - gTimeStep * (double)0.12f;
        if (v < target)
            v = target;
    }
    *cur = (float)v;
}

static inline float UnsignedToFloat(unsigned u) { return (float)u; }

// front normalised, up made perpendicular to it (modes 1 and 0x25: from the world -x axis)
static __forceinline void OrthonormaliseCameraUp(CVector& front, CVector& up, short mode) {
    CVector tmp, side;
    if (mode == 1 || mode == 0x25) {
        front.Normalise();
        side.x = -1.0f;
        side.y = 0.0f;
        side.z = 0.0f;
        up = (tmp = CrossProduct(front, side));
    } else {
        front.Normalise();
        up.Normalise();
        side = (tmp = CrossProduct(front, up));
        side.Normalise();
        up = (tmp = CrossProduct(side, front));
    }
    up.Normalise();
}

// 0x515c40
void Func_515c40(float a0) { gNearClip = a0; }

// 0x515c50
void Func_515c50(float a0) { gFarClip = a0; }

// 0x515c60
float Func_515c60() { return gFov; }

// 0x515c70
float Func_515c70() { return gAspectRatio; }

// 0x515c80
float Func_515c80(float x, float* intPart) {
    double i;
    double r = modf(x, &i);
    *intPart = (float)i;
    return (float)r;
}

// 0x515cb0
float Func_515cb0(float x) { return tan(x); }

// 0x515cd0
float Func_515cd0(float x) { return tan(x); }

// 0x515cf0
float Func_515cf0(float x) { return asin(x); }

// 0x515d10 target: ??0CCamPathSplines@@QAE@XZ
// 0x515d20 target: ??1CCamPathSplines@@QAE@XZ
// 0x515d30 target: ??1CCam@@QAE@XZ
// 0x515d60
CVehicleCamTweak::~CVehicleCamTweak() {}

// 0x515d70
CHandShaker::~CHandShaker() {}

// Small out-of-line accessors recovered from retail; original owning type is unestablished.
// 0x515dd0
float GetAmountWheelMoved() { return gMouseCur.z; }

// 0x515e60
float GetWaterRed() { return gCurColours.m_fWater[0]; }

// 0x515e70
float GetWaterGreen() { return gCurColours.m_fWater[1]; }

// 0x515e80
float GetWaterBlue() { return gCurColours.m_fWater[2]; }

// 0x515ed0
void CCam::Func_515ed0(int a0, char a1) {
    m_fRoll = a0;
    m_nDoCollisionChecksOnFrameNum = a1;
}

// 0x515ef0
void CCam::Func_515ef0(char a0) { m_deltas.pos.field_z_b0 = a0; }

// 0x515f10
float Func_515f10() { return gLodDistScale; }

// 0x515f90
int bIsLampPost(int a0) {
    if (a0 != g_93fda0 && a0 != g_93fda4 && a0 != g_93fda8 && a0 != g_93fe84 && a0 != g_93fe9c && a0 != g_93fdb0 && a0 != g_93fdb4 && a0 != g_93fea8 && a0 != g_93fd84 && a0 != g_93fd8c && a0 != g_93fd90 && a0 != g_93fd94 && a0 != g_93fd9c && a0 != g_93fd98) {
        return 0;
    }
    return 1;
}

// Android defines WellBufferMe here. Seeing the body keeps the requested mode in DI.
// moves *cur towards target with the speed *speed, which itself approaches (target - *cur) * accel
// at rate damp; angles (isAngle) take the short way round; steps capped at 10
// 0x516050
void WellBufferMe(float target, float* cur, float* speed, float accel, float damp, bool isAngle) {
    float delta = target - *cur;
    if (isAngle) {
        while (delta >= PI)
            delta -= 2 * PI;
        while (delta < -PI)
            delta += 2 * PI;
    }
    float targetSpeed = delta * accel;
    float d = targetSpeed - *speed;
    if (0.0f > d)
        *speed -= fabs(d) * damp * gTimeStep;
    else
        *speed += fabs(d) * damp * gTimeStep;
    if (targetSpeed < 0.0f) {
        if (*speed < targetSpeed)
            *speed = targetSpeed;
    } else if (targetSpeed > 0.0f) {
        if (*speed > targetSpeed)
            *speed = targetSpeed;
    }
    float step = gTimeStep;
    if (step > 10.0)
        step = 10.0f;
    *cur += *speed * step;
}

// *a back into [-pi, pi)
// 0x516190
void Func_516190(float* a) {
    while (*a >= PI)
        *a -= 2 * PI;
    while (*a < -PI)
        *a += 2 * PI;
}

// the angle +0xbc back into [-pi, pi]
// 0x516200
void CCam::ClipBeta() {
    if (m_fHorizontalAngle > PI)
        m_fHorizontalAngle -= 2 * PI;
    else if (m_fHorizontalAngle < -PI)
        m_fHorizontalAngle += 2 * PI;
}

// 0x516250
bool CCam::GetBoatLook_L_R_HeightOffset(float* out) {
    if (m_pCamTargetEntity) {
        // +0x4a of the vehicle model info: its handling index
        CBaseModelInfo* mi = gModelInfos[m_pCamTargetEntity->m_modelIndex];
        int hi = (short)((CVehicleModelInfo*)mi)->m_nHandlingId; // the vehicle model's handling index (+0x4a, read signed)
        tBoatHandlingData* h = gHandlingMgr.GetBoatPointer(hi);
        if (h) {
            *out = h->m_fLookLRBehindCamHeight;
            return true;
        }
    }
    return false;
}

// up (+0x1b4) = z, front (+0x190) normalised (nudged off the vertical), up re-derived from
// front x (front x z)
// 0x516290
void CCam::GetVectorsReadyForRW() {
    CVector& up = this->m_vecUp;
    CVector& front = this->m_vecFront;
    up.x = 0.0f;
    up.y = 0.0f;
    up.z = 1.0f;
    front.Normalise();
    if (front.x == 0.0f && front.y == 0.0f) {
        front.x = 0.0001f;
        front.y = 0.0001f;
    }
    CVector tmp;
    CVector right = (tmp = CrossProduct(front, up));
    right.Normalise();
    up = (tmp = CrossProduct(right, front));
}

// Android calls this GetWeaponFirstPersonOn. CamControl keeps the requested mode
// across this call only when the compiler can see the body here.
// 0x516350
char CCam::GetWeaponFirstPersonOn() {
    CEntity* t = m_pCamTargetEntity;
    if (t && t->m_type == 3) {
        CPed* ped = (CPed*)t;
        return ped->m_weapons[ped->m_currentWeaponSlot].m_bFirstPersonWeaponModeSelected;
    }
    return false;
}

// per-frame deltas against the previous call (function statics, latched on first use and reset on a
// cut, camera +0x2a): position +0x124, target +0x130, up +0x13c, fov +0x74, heading +0x44, elev +0x40
// 0x516380
void CCam::KeepTrackOfTheSpeed(CVector* pos, CVector* target, CVector* up, float* elev, float* heading, float* fov) {
    static CVector prevPos = *pos;
    static CVector prevTarget = *target;
    static CVector prevUp = *up;
    static float prevHeading = *heading;
    static float prevElev = *elev;
    static float prevFov = *fov;
    if (gCamera.m_bJust_Switched) {
        prevPos = *pos;
        prevTarget = *target;
        prevUp = *up;
    }
    m_deltas.pos.x = pos->x - prevPos.x;
    m_deltas.pos.y = pos->y - prevPos.y;
    m_deltas.pos.z = pos->z - prevPos.z; // sic: the float shares +0x12c with field_12c_b0 (Func_515ef0); the original does both
    m_deltas.target.x = target->x - prevTarget.x;
    m_deltas.target.y = target->y - prevTarget.y;
    m_deltas.target.z = target->z - prevTarget.z;
    m_deltas.up.x = up->x - prevUp.x;
    m_deltas.up.y = up->y - prevUp.y;
    m_deltas.up.z = up->z - prevUp.z;
    m_fFovSpeedOverOneFrame = *fov - prevFov;
    m_fBetaSpeedOverOneFrame = *heading - prevHeading;
    Func_516190(&m_fBetaSpeedOverOneFrame);
    m_fAlphaSpeedOverOneFrame = *elev - prevElev;
    Func_516190(&m_fAlphaSpeedOverOneFrame);
    prevPos = *pos;
    prevTarget = *target;
    prevUp = *up;
    prevHeading = *heading;
    prevElev = *elev;
    prevFov = *fov;
}

// x rounded at n decimals (half away from zero at digit n + 1)
// 0x516610
float FTrunc(float x, int n) {
    float v = x * (float)pow(10.0, (double)(n + 1));
    if (0.0f <= v)
        v += 5.0;
    else
        v -= 5.0;
    v /= 10.0;
    double ip;
    modf(v, &ip);
    float r = (float)ip;
    return r / (float)pow(10.0, (double)n);
}

// 0x5166b0
void VecTrunc(CVector* p0, int a1) {
    p0->x = FTrunc(p0->x, a1);
    p0->y = FTrunc(p0->y, a1);
    p0->z = FTrunc(p0->z, a1);
}

// Android also resets both vectors by assignment. The two temporary copies keep
// Reset out of line in Init and Process with the Steam compiler.
// 0x516700
void CIdleCam::Reset(bool resetControls) {
    m_Target = 0;
    m_PositionToSlerpFrom = CVector(0.0f, 0.0f, 0.0f);
    m_LastIdlePos = CVector(0.0f, 0.0f, 0.0f);
    m_TimeSlerpStarted = -1.0f;
    m_TimeIdleCamStarted = -1.0f;
    m_TimeLastTargetSelected = -1.0f;
    m_ZoomState = 3;
    m_ZoomFrom = -1.0f;
    m_ZoomTo = -1.0f;
    m_TimeZoomStarted = -1.0f;
    m_TimeTargetEntityWasLastVisible = -1.0f;
    m_bForceAZoomOut = 0;
    m_CurFOV = 70.0f;
    m_TargetLOSCounter = 0;
    m_bHasZoomedIn = 0;
    m_TimeLastZoomIn = -1.0f;
    m_SlerpTime = 1.0f;
    if (resetControls) {
        unsigned now = gTimeMs;
        CPad::GetPad(0)->LastTimeTouched = now;
    }
}

// +0x94 counts the ms since pad 0's +0x120 stamp last changed (latched in +0x90)
// 0x5167b0
void CIdleCam::UpdateIdleTicker() {
    if (this->m_LastTimePadTouched == CPad::GetPad(0)->LastTimeTouched) {
        this->m_IdleTickerFrames += (unsigned int)(gTimeStep / 50.0 * 1000.0);
    } else {
        this->m_LastTimePadTouched = CPad::GetPad(0)->LastTimeTouched;
        this->m_IdleTickerFrames = 0;
    }
}

// 0x516850
void CIdleCam::SetTarget(CEntity* target) {
    float now = (float)gTimeMs;
    CEntity* old = m_Target;
    if (old) {
        this->m_PositionToSlerpFrom = this->m_LastIdlePos;
    } else {
        CCam* cam = this->m_Cam;
        float x = cam->m_vecSource.x + cam->m_vecFront.x;
        float y = cam->m_vecSource.y + cam->m_vecFront.y;
        float z = cam->m_vecSource.z + cam->m_vecFront.z;
        this->m_PositionToSlerpFrom.x = x;
        this->m_PositionToSlerpFrom.y = y;
        this->m_PositionToSlerpFrom.z = z;
    }
    if (target) {
        if (old)
            old->CleanUpOldReference(&m_Target);
        m_Target = target;
        target->RegisterReference(&m_Target);
    } else if (old) {
        old->CleanUpOldReference(&m_Target);
        m_Target = 0;
    }
    this->m_TimeSlerpStarted = now;
    this->m_TargetLOSCounter = 0;
    this->m_TimeLastTargetSelected = now;
    this->m_bHasZoomedIn = 0;
}

// 0x516920
void __stdcall Func_516920(CVector* v, float* elevation, float* heading) {
    *heading = GetATanOfXY(v->x, v->y) + PI;
    float xy = v->y * v->y + v->x * v->x;
    *elevation = GetATanOfXY(v->z, sqrt(xy));
}

// the camera's per-model vehicle settings: 5 entries at +0xcf4 (model, three floats; filled once,
// +0xd44) and the current one +0xd48..+0xd50 for model +0xd54
// 0x516990
void CCamera::InitCameraVehicleTweaks() {
    this->m_VehicleTweakLenMod = 1.0f;
    this->m_VehicleTweakTargetZMod = 1.0f;
    this->m_VehicleTweakLastModelId = -1;
    this->m_VehicleTweakPitchMod = 0.0f;
    if (this->m_bCameraVehicleTweaksInitialized)
        return;
    for (int i = 0; i < 5; i++) {
        m_VehicleTweaks[i].m_ModelId = -1;
        m_VehicleTweaks[i].m_LenMod = 1.0f;
        m_VehicleTweaks[i].m_TargetZMod = 1.0f;
        m_VehicleTweaks[i].m_PitchMod = 0.0f;
    }
    this->m_VehicleTweaks[0].m_ModelId = 0x1f5;
    this->m_VehicleTweaks[0].m_LenMod = 1.0f;
    this->m_VehicleTweaks[0].m_TargetZMod = 1.0f;
    this->m_VehicleTweaks[0].m_PitchMod = 0.178997f;
    this->m_bCameraVehicleTweaksInitialized = 1;
}

// selects the entry for the vehicle's model (+0x22) when it changed
// 0x516a80
void CCamera::ApplyVehicleCameraTweaks(CEntity* veh) {
    if (veh->m_modelIndex == this->m_VehicleTweakLastModelId)
        return;
    InitCameraVehicleTweaks();
    for (int i = 0; i < 5; i++) {
        CVehicleCamTweak* e = &m_VehicleTweaks[i];
        if (e->m_ModelId >= 0 && e->m_ModelId == veh->m_modelIndex) {
            this->m_VehicleTweakLenMod = e->m_LenMod;
            this->m_VehicleTweakLastModelId = e->m_ModelId;
            this->m_VehicleTweakTargetZMod = e->m_TargetZMod;
            this->m_VehicleTweakPitchMod = e->m_PitchMod;
            return;
        }
    }
}

// behind a vehicle target: the heading eased towards the target's (its move direction when moving), the
// source pulled along on the circle of the current distance
// 0x516af0
bool CCam::RotCamIfInFrontCar(CVector* pos, float heading) {
    CEntity* t = m_pCamTargetEntity;
    if (t->m_type != 2)
        return false;
    if (!t->m_matrix) {
        t->AllocateMatrix();
        t->m_placement.UpdateMatrix(t->m_matrix);
    }
    CPhysical* ph = (CPhysical*)t;
    CMatrix* m = t->m_matrix;
    bool forward = false;
    float fwd = ph->m_vecMoveSpeed.y * m->up.y + m->up.x * ph->m_vecMoveSpeed.x + ph->m_vecMoveSpeed.z * m->up.z;
    if (fwd > (double)0.1f)
        forward = true;
    float sx = ph->m_vecMoveSpeed.x, sy = ph->m_vecMoveSpeed.y;
    float sp = sy * sy + sx * sx + 0.0f * 0.0f;
    if (sp > (double)0.0036f)
        heading = (atan2(-sx, sy) - HALF_PI);
    float dx = m_vecSource.x - pos->x, dy = m_vecSource.y - pos->y;
    float dist = sqrt(dy * dy + dx * dx);
    float* h = &m_fHorizontalAngle;
    float diff = heading - *h;
    while (diff > PI)
        diff = (diff - TWO_PI);
    while (diff < -PI)
        diff = (diff + TWO_PI);
    if (fabs(diff) > 0.34906578f && forward && !gCamera.m_bTransitionState)
        m_bFixingBeta = 1;
    char look;
    if (CPad::GetPad(0)->GetLookBehindForCar() || CPad::GetPad(0)->GetLookBehindForPed() || CPad::GetPad(0)->GetLookLeft() || CPad::GetPad(0)->GetLookRight() || m_nDirectionWasLooking == 3) {
        look = gCamera.m_bCamDirectlyBehind;
    } else {
        look = 1;
        gCamera.m_bCamDirectlyBehind = 1;
    }
    char back = gCamera.m_bCamDirectlyInFront;
    if (!m_bFixingBeta && !gCamera.m_bUseTransitionBeta && !look && !back)
        return false;
    bool active = false;
    if ((look == 1 || back == 1 || gCamera.m_bUseTransitionBeta == 1) && &gCamera.m_cams[gCamera.m_nActiveCam] == this)
        active = true;
    if (m_bFixingBeta || active) {
        WellBufferMe(heading, h, &m_fBetaSpeed, 0.1f, 0.003f, 1);
        if (gCamera.m_bCamDirectlyBehind == 1 && &gCamera.m_cams[gCamera.m_nActiveCam] == this)
            *h = heading;
        if (gCamera.m_bCamDirectlyInFront == 1 && &gCamera.m_cams[gCamera.m_nActiveCam] == this)
            *h = (heading + PI);
        if (gCamera.m_bUseTransitionBeta && &gCamera.m_cams[gCamera.m_nActiveCam] == this)
            *h = m_fTransitionBeta;
        float ox = -cos(*h) * dist;
        float oy = -sin(*h) * dist;
        m_vecSource.x = pos->x - ox;
        m_vecSource.y = pos->y - oy;
        diff = heading - *h;
        while (diff > PI)
            diff = (diff - TWO_PI);
        while (diff < -PI)
            diff = (diff + TWO_PI);
        if (fabs(diff) < (PI * 2.0f / 180.0f))
            m_bFixingBeta = 0;
    }
    gCamera.m_bCamDirectlyBehind = 0;
    return true;
}

// 0x516ee0
bool CCam::Using3rdPersonMouseCam() {
    if (gUseMouse3rdPerson && m_nMode == 4) {
        return true;
    }
    return false;
}

// 0x516f00
CCamera::~CCamera() { m_matrix = 0; }

// camera shake: the shake left (+0x12c minus a thousandth per ms since +0x5c, kept in [0, 2]) raised to
// strength, restarting the timer
// 0x517000
void CamShakeNoPos(CCamera* cam, float strength) {
    float cur = (float)(cam->m_fCamShakeForce - (float)(gTimeMs - cam->m_nCamShakeStart) * 0.0010000000474974513);
    if (!(cur < 2.0f)) {
        cur = 2.0f;
    } else {
        if (!(cur > 0.0f))
            cur = 0.0f;
    }
    if (strength > cur) {
        cam->m_fCamShakeForce = strength;
        cam->m_nCamShakeStart = gTimeMs;
    }
}

// 0x517080
void CCamera::CamShake(float strength, float x, float y, float z) {
    float d[3];
    d[0] = m_cams[this->m_nActiveCam].m_vecSource.x - x;
    d[1] = m_cams[this->m_nActiveCam].m_vecSource.y - y;
    d[2] = m_cams[this->m_nActiveCam].m_vecSource.z - z;
    float dist = sqrt(d[1] * d[1] + d[0] * d[0]);
    dist = sqrt(dist * dist + d[2] * d[2]);
    if (dist > 100.0)
        dist = 100.0f;
    else if (dist < 0.0f)
        dist = 0.0f;
    unsigned int age = gTimeMs - this->m_nCamShakeStart;
    float falloff = 1.0f - dist * 0.01;
    float cur = falloff * (this->m_fCamShakeForce - (float)age * 0.0010000000474974513);
    if (2.0f <= cur)
        cur = 2.0f;
    else if (cur <= 0.0f)
        cur = 0.0f;
    float s = falloff * 0.3499999940395355 * strength;
    if (s > cur) {
        this->m_fCamShakeForce = s;
        this->m_nCamShakeStart = gTimeMs;
    }
}

// 0x5171e0
void CCamera::ClearPlayerWeaponMode() {
    PlayerWeaponMode.Mode = 0;
    PlayerWeaponMode.Duration = 0.0f;
    PlayerWeaponMode.MaxZoom = 1;
    PlayerWeaponMode.MinZoom = -1;
}

// left 0, right the width; with the widescreen borders (+0x3d, size +0x144 in percent) bottom / top
// move in by half the height scaled, less 22 / 14 448ths of the height; else 0 / the height
// 0x517220
void CCamera::GetScreenRect(CRect* r) {
    r->left = 0.0f;
    r->right = (float)gScreenW;
    if (this->m_WideScreenOn) {
        int half = gScreenH / 2;
        r->bottom = (float)((float)half * (this->m_fScreenReductionPercentage / 100.0) - gScreenH / 448.0 * 22.0);
        float h = (float)gScreenH;
        r->top = (float)(h - (gScreenH / 2) * (this->m_fScreenReductionPercentage / 100.0) - h / 448.0 * 14.0);
    } else {
        r->bottom = 0.0f;
        r->top = (float)gScreenH;
    }
}

// 0x5172f0
void CCamera::Fade(float time, short dir) {
    this->m_fFadeDuration = time;
    m_bFading = 1;
    this->m_nFadeInOutFlag = dir;
    this->m_nFadeStartTime = gTimeMs;
    if (this->m_bIgnoreFadingStuffForMusic && dir != 1)
        return;
    this->m_bMusicFading = 1;
    this->m_nMusicFadingDirection = dir;
    float m = time * 0.3f;
    float lo = m > 0.3f ? m : 0.3f;
    float t = lo > time ? time : lo;
    this->m_fTimeToFadeMusic = t;
    if (dir) {
        this->m_fTimeToWaitToFadeMusic = 0.0f;
        this->m_nFadeTimeStartedMusic = gTimeMs;
        return;
    }
    this->m_fTimeToWaitToFadeMusic = time - t;
    this->m_fTimeToFadeMusic = t - 0.1f > 0.0f ? t - 0.1f : 0.0f;
    this->m_nFadeTimeStartedMusic = gTimeMs;
}

// 0x5173f0
float CCamera::FindCamFOV() { return m_cams[m_nActiveCam].m_fFOV; }

// 0x517410
double CCamera::Find3rdPersonQuickAimPitch() {
    unsigned char b = this->m_nActiveCam;
    double h = m_cams[b].m_fFOV * 0.5;
    float f = (float)(h * PI / 180.0);
    float a = (float)tan((double)f); // 0x857060 is tan (the original calls it here)
    double v = 0.5 - CCamera::m_f3rdPersonCHairMultY;
    float t2 = (float)(v + v);
    float e = (float)(a * (t2 * (1.0 / gAspectRatio)));
    float c = (float)atan((double)e);
    float r = c + m_cams[b].m_fVerticalAngle;
    return -(double)r;
}

// +0x184 of whichever sub-camera (active first) is in mode 0x11, else 0
// 0x5174a0
unsigned CCamera::GetCutSceneFinishTime() {
    int i = this->m_nActiveCam;
    if (m_cams[i].m_nMode == 0x11)
        return m_cams[i].m_nFinishTime;
    i = (i + 1) % 2;
    if (m_cams[i].m_nMode == 0x11)
        return m_cams[i].m_nFinishTime;
    return 0;
}

// 0x5174f0
char CCamera::GetFading() { return m_bFading; }

// 0x517500
int CCamera::GetFadingDirection() {
    if (!m_bFading) {
        return 2;
    }
    return m_nFadeInOutFlag == 1;
}

// 0x517520
char CCamera::Get_Just_Switched_Status() { return m_bJust_Switched; }

// the screen fade (+0xbfc): 0 clear, 2 fully faded, 1 in between
// 0x517530
int CCamera::GetScreenFadeStatus() {
    if (this->m_fFadeAlpha == 0.0f)
        return 0;
    return this->m_fFadeAlpha == 255.0f ? 2 : 1;
}

// 0x517570
CVector* CCamera::GetGameCamPosition() { return &m_vecGameCamPos; }

// the active sub-camera (+0x59) in mode 16 (+0xc) and not in state 3 (+0x28)
// 0x517580
bool CCamera::GetLookingLRBFirstPerson() {
    if (m_cams[this->m_nActiveCam].m_nMode == 16 && m_cams[this->m_nActiveCam].m_nDirectionWasLooking != 3)
        return true;
    return false;
}

// the active sub-camera's state (+0x28) in modes 0x12, 0x10, 0x16 and 4, else 3
// 0x5175b0
int CCamera::GetLookDirection() {
    short mode = m_cams[this->m_nActiveCam].m_nMode;
    if ((mode == 0x12 || mode == 0x10 || mode == 0x16 || mode == 4) && m_cams[this->m_nActiveCam].m_nDirectionWasLooking != 3)
        return m_cams[this->m_nActiveCam].m_nDirectionWasLooking;
    return 3;
}

// the active sub-camera is in mode 0x10 and in state 3
// 0x5175f0
bool CCamera::GetLookingForwardFirstPerson() {
    if (m_cams[this->m_nActiveCam].m_nMode == 0x10 && m_cams[this->m_nActiveCam].m_nDirectionWasLooking == 3)
        return true;
    return false;
}

// the camera's vehicle-type index for a vehicle type (1-5; 4 and 5 swap); false for other types
// 0x517620
bool CCamera::GetArrPosForVehicleType(int type, int* idx) {
    switch (type) {
        case 1:
            *idx = 0;
            return true;
        case 2:
            *idx = 1;
            return true;
        case 3:
            *idx = 2;
            return true;
        case 5:
            *idx = 3;
            return true;
        case 4:
            *idx = 4;
            return true;
    }
    return false;
}

// 0x5176a0
float CCamera::GetPositionAlongSpline() { return m_fPositionAlongSpline; }

// Copies the camera matrix (+0x974) into the RenderWare camera's frame (+0x954 -> frame +0x4),
// snapping rows that barely moved since the last frame, and updates the frame.
// 0x5176c0
void CCamera::CopyCameraMatrixToRWCam(bool keepMatrix) {
    static float clampTrans = 0.00001f; // 0x93f3c4 position snap distance
    static float clampRot = 0.00001f; // 0x93f3c0 direction snap distance
    static unsigned gLastRWCameraInitFlags; // 0xbfd338 init flags of the four statics below
    static float gLastRWCameraRight[3]; // 0xbfd308 last right
    static float gLastRWCameraUp[3]; // 0xbfd314 last up
    static float gLastRWCameraAt[3]; // 0xbfd320 last at
    static float gLastRWCameraTrans[3]; // 0xbfd32c last position

    RwFrame* frame = m_pRwCamera->object.object.parent;
    RwMatrix* rw = &frame->modelling;
    if (!keepMatrix)
        m_cameraMatrixOld.UpdateMatrix((CMatrix*)rw);
    unsigned flags = gLastRWCameraInitFlags;
    rw->pos.x = m_cameraMatrix.pos.x; rw->pos.y = m_cameraMatrix.pos.y; rw->pos.z = m_cameraMatrix.pos.z;
    rw->at.x = m_cameraMatrix.up.x; rw->at.y = m_cameraMatrix.up.y; rw->at.z = m_cameraMatrix.up.z; // sic: up goes to at, at to up
    rw->up.x = m_cameraMatrix.at.x; rw->up.y = m_cameraMatrix.at.y; rw->up.z = m_cameraMatrix.at.z;
    rw->right.x = m_cameraMatrix.right.x; rw->right.y = m_cameraMatrix.right.y; rw->right.z = m_cameraMatrix.right.z;
    if (!(flags & 1)) {
        flags |= 1;
        gLastRWCameraTrans[0] = gLastRWCameraTrans[1] = gLastRWCameraTrans[2] = -99999.0f;
        gLastRWCameraInitFlags = flags;
    }
    if (!(flags & 2)) {
        flags |= 2;
        gLastRWCameraAt[0] = gLastRWCameraAt[1] = gLastRWCameraAt[2] = -99999.0f;
        gLastRWCameraInitFlags = flags;
    }
    if (!(flags & 4)) {
        flags |= 4;
        gLastRWCameraUp[0] = gLastRWCameraUp[1] = gLastRWCameraUp[2] = -99999.0f;
        gLastRWCameraInitFlags = flags;
    }
    if (!(flags & 8)) {
        flags |= 8;
        gLastRWCameraRight[0] = gLastRWCameraRight[1] = gLastRWCameraRight[2] = -99999.0f;
        gLastRWCameraInitFlags = flags;
    }
    SnapCameraRow(&rw->pos.x, gLastRWCameraTrans, clampTrans * clampTrans);
    float r2 = clampRot * clampRot;
    SnapCameraRow(&rw->at.x, gLastRWCameraAt, r2);
    SnapCameraRow(&rw->up.x, gLastRWCameraUp, r2);
    SnapCameraRow(&rw->right.x, gLastRWCameraRight, r2);
    memcpy(gLastRWCameraTrans, &rw->pos, 12);
    memcpy(gLastRWCameraAt, &rw->at, 12);
    memcpy(gLastRWCameraUp, &rw->up, 12);
    memcpy(gLastRWCameraRight, &rw->right, 12);
    RwMatrixUpdate(rw);
    RwFrameUpdateObjects(frame);
    RwFrameOrthoNormalize(frame);
    if (m_bResetOldMatrix && !keepMatrix) {
        m_cameraMatrixOld.UpdateMatrix((CMatrix*)rw);
        m_bResetOldMatrix = 0;
    }
}

// 0x517a80
void __stdcall CalculateMirroredMatrix(float param_1, float param_2, float param_3, float param_4, CMatrix* param_5, float* param_6) {
    float fVar1;
    float fVar2;
    float fVar3;
    float fVar4;
    float fVar5;
    float fVar6;

    fVar1 = param_5->pos.y;
    fVar2 = param_5->pos.z;
    fVar6 = (float)2.0;
    fVar3 = ((param_1 * param_5->pos.x + param_2 * fVar1 + param_3 * fVar2) - param_4) *
            fVar6;
    param_6[0xc] = param_5->pos.x - fVar3 * param_1;
    param_6[0xd] = fVar1 - param_2 * fVar3;
    param_6[0xe] = fVar2 - fVar3 * param_3;
    fVar3 = (param_5->up.z * param_3 +
             param_5->up.x * param_1 + param_5->up.y * param_2) *
            fVar6;
    fVar2 = param_5->up.x - fVar3 * param_1;
    fVar1 = param_5->up.y - param_2 * fVar3;
    fVar3 = param_5->up.z - fVar3 * param_3;
    param_6[4] = fVar2;
    param_6[5] = fVar1;
    param_6[6] = fVar3;
    fVar6 = (param_5->at.z * param_3 +
             param_5->at.x * param_1 + param_5->at.y * param_2) *
            fVar6;
    fVar4 = param_5->at.x - fVar6 * param_1;
    fVar5 = param_5->at.y - fVar6 * param_2;
    fVar6 = param_5->at.z - fVar6 * param_3;
    param_6[8] = fVar4;
    param_6[9] = fVar5;
    param_6[10] = fVar6;
    *param_6 = fVar5 * fVar3 - fVar1 * fVar6;
    param_6[1] = fVar2 * fVar6 - fVar4 * fVar3;
    param_6[2] = fVar1 * fVar4 - fVar5 * fVar2;
    return;
}

// +0x970 = on; when on, the matrix +0xadc (from m, or built by 0x517a80 from the value and +0x974)
// and its inverse in +0xa94
// 0x517c50
void CCamera::DealWithMirrorBeforeConstructRenderList(bool on, float x, float y, float z, float w, CMatrix* m) {
    CVector v = CVector(x, y, z);
    m_bMirrorActive = on;
    if (!on)
        return;
    CMatrix* mm = &m_matMirror;
    if (m)
        *mm = *m;
    else
        CalculateMirroredMatrix(v.x, v.y, v.z, w, &m_cameraMatrix, &mm->right.x);
    m_matMirrorInverse = InvertByValue(mm);
}

// 0x517d00
void CCamera::ProcessFade() {
    if (m_bFading != 1)
        return;
    if (this->m_nFadeInOutFlag == 1) {
        if (this->m_fFadeDuration == 0.0f)
            this->m_fFadeAlpha = 0.0f;
        else {
            float step = gTimeStep / 50.0;
            this->m_fFadeAlpha = this->m_fFadeAlpha - step * 255.0 / this->m_fFadeDuration;
        }
        if (this->m_fFadeAlpha <= 0.0f) {
            this->m_fFadeAlpha = 0.0f;
            m_bFading = 0;
        }
    } else if (!this->m_nFadeInOutFlag) {
        float step = gTimeStep / 50.0;
        float full = 255.0f;
        if (this->m_fFadeAlpha >= 255.0)
            m_bFading = 0;
        if (this->m_fFadeDuration == 0.0f)
            this->m_fFadeAlpha = full;
        else
            this->m_fFadeAlpha = step * 255.0 / this->m_fFadeDuration + this->m_fFadeAlpha;
        if (this->m_fFadeAlpha >= full) {
            this->m_fFadeAlpha = full;
            m_bFading = 0;
        }
    }
    gFadeValue = (unsigned char)(int)this->m_fFadeAlpha;
}

// 0x517e30
void CCamera::ProcessMusicFade() {
    if (!this->m_bMusicFading)
        return;
    if (this->m_fTimeToWaitToFadeMusic > 0.0f) {
        float step = gTimeStep / 50.0f;
        this->m_fTimeToWaitToFadeMusic = this->m_fTimeToWaitToFadeMusic - step;
    } else if (this->m_nMusicFadingDirection == 1) {
        float step = gTimeStep / 50.0f;
        if (this->m_fTimeToFadeMusic > 0.0f)
            this->m_fEffectsFaderScalingFactor = step / this->m_fTimeToFadeMusic + this->m_fEffectsFaderScalingFactor;
        else
            this->m_fEffectsFaderScalingFactor = 1.0f;
        if (1.0f <= this->m_fEffectsFaderScalingFactor) {
            this->m_fEffectsFaderScalingFactor = 1.0f;
            this->m_bMusicFading = 0;
            this->m_bMusicFadedOut = 0;
        }
    } else if (!this->m_nFadeInOutFlag) {
        if (this->m_fEffectsFaderScalingFactor <= 0.0f) {
            this->m_fEffectsFaderScalingFactor = 0.0f;
            this->m_bMusicFading = 0;
            this->m_bMusicFadedOut = 1;
        }
        float step = gTimeStep / 50.0f;
        this->m_fEffectsFaderScalingFactor = this->m_fTimeToFadeMusic > 0.0f ? this->m_fEffectsFaderScalingFactor - step / this->m_fTimeToFadeMusic : 0.0f;
        if (this->m_fEffectsFaderScalingFactor <= 0.0f)
            this->m_fEffectsFaderScalingFactor = 0.0f;
    }
    if (!AudioEngine.IsLoadingTuneActive()) {
        AudioEngine.SetMusicFaderScalingFactor(this->m_fEffectsFaderScalingFactor);
        AudioEngine.SetEffectsFaderScalingFactor(this->m_fEffectsFaderScalingFactor);
    }
}

// 0x517f90
bool CameraObscuredByWaterLevel() {
    float local_8;
    CVector* p = &gCamera.m_cams[gCamera.m_nActiveCam].m_vecSource; // 0xbfc758 = gCamera (0xbfc448) + 0x174 + 0x19c

    if (!GetWaterLevel(p->x, p->y, p->z, &local_8, true, 0))
        return false;
    if (local_8 < p->z)
        return false;
    return true;
}

// zoom (+0x3c, +0x3d) of the active sub-camera: target fov +0x134 = 0.3 * its fov, +0x16c 1,
// +0x144 30; with +0x3c set, everything cleared
// 0x518000
void CCamera::ProcessWideScreenOn() {
    if (!this->m_bWantsToSwitchWidescreenOff) {
        this->m_fFOV_Wide_Screen = m_cams[this->m_nActiveCam].m_fFOV * 0.3f;
        this->m_fWideScreenReductionAmount = 1.0f;
        this->m_fScreenReductionPercentage = 30.0f;
        return;
    }
    this->m_bWantsToSwitchWidescreenOff = 0;
    this->m_fScreenReductionPercentage = 0.0f;
    this->m_WideScreenOn = 0;
    this->m_fFOV_Wide_Screen = 0.0f;
    this->m_fWideScreenReductionAmount = 0.0f;
}

// with +0x90 set: 0x73b7b0(rw camera, +0x8c, +0x88, +0x84, +0xa0, +0x90, +0xa4)
// 0x518060
void CCamera::RenderMotionBlur() {
    if (m_nBlurAlpha)
        MotionBlurRender(this->m_pRwCamera, m_nBlurRed, m_nBlurGreen, m_nBlurBlue, m_nMotionBlur, m_nBlurAlpha, m_nMotionBlurAddAlpha);
}

// as 0x518230 for one player: re-targets the camera (+0x958) on the player's vehicle or ped, clears
// +0x95c and resets the mode state
// 0x5180a0
void CCamera::Restore() {
    this->m_fPositionAlongSpline = 0.0f;
    this->m_bLookingAtPlayer = 1;
    this->m_bLookingAtVector = 0;
    this->m_nTypeOfSwitch = 1;
    this->m_bUseNearClipScript = 0;
    this->m_nModeObbeCamIsInForCar = 30;
    this->m_bStartingSpline = 0;
    this->m_bScriptParametersSetForInterPol = 0;
    this->m_nWhoIsInControlOfTheCamera = 0;
    CEntity** target = &this->m_pFollowedEntity;
    if (!((CEntity*)FindPlayerVehicle(-1, false))) {
        this->m_nModeToGoTo = 4;
        if (*target)
            (*target)->CleanUpOldReference(target);
        *target = gPlayerInfos[gPlayerIndex].m_ped;
    } else {
        this->m_nModeToGoTo = 0x12;
        if (*target)
            (*target)->CleanUpOldReference(target);
        *target = ((CEntity*)FindPlayerVehicle(-1, false));
    }
    (*target)->RegisterReference(target);
    if (gPlayerInfos[gPlayerIndex].m_ped->m_pedState == 0x3b)
        this->m_nModeToGoTo = 0x12;
    int state = gPlayerInfos[gPlayerIndex].m_ped->m_pedState;
    if (state == 0x39 || state == 0x35)
        this->m_nModeToGoTo = 0x12;
    if (gPlayerInfos[gPlayerIndex].m_ped->m_pedState == 0x3d) {
        this->m_nModeToGoTo = 4;
        if (*target)
            (*target)->CleanUpOldReference(target);
        *target = gPlayerInfos[gPlayerIndex].m_ped;
        (*target)->RegisterReference(target);
    }
    CEntity** t2 = &this->m_pAttachedEntity;
    if (*t2)
        (*t2)->CleanUpOldReference(t2);
    *t2 = 0;
    this->m_bEnable1rstPersonCamCntrlsScript = 0;
    this->m_bAllow1rstPersonWeaponsCamera = 0;
    this->m_fAvoidTheGeometryProbsTimer = 0.0f;
    this->m_bUseScriptZoomValuePed = 0;
    this->m_bUseScriptZoomValueCar = 0;
    this->m_bStartInterScript = 1;
    this->m_bCameraJustRestored = 1;
}

// re-targets the camera (+0x958) on the player's vehicle or ped, choosing the mode +0xc38
// 0x518230
void CCamera::RestoreWithJumpCut() {
    CEntity** target = &m_pFollowedEntity;
    m_fPositionAlongSpline = 0.0f;
    this->m_bLookingAtPlayer = 1;
    this->m_bLookingAtVector = 0;
    this->m_nTypeOfSwitch =2;
    this->m_nWhoIsInControlOfTheCamera = 0;
    this->m_bStartingSpline = 0;
    this->m_bRestoreByJumpCut = 1;
    this->m_bUseNearClipScript = 0;
    this->m_nModeObbeCamIsInForCar = 30;
    this->m_bScriptParametersSetForInterPol = 0;
    this->m_bCameraJustRestored = 1;
    this->m_bEnable1rstPersonCamCntrlsScript = 0;
    this->m_bAllow1rstPersonWeaponsCamera = 0;
    if (!((CEntity*)FindPlayerVehicle(-1, false))) {
        this->m_nModeToGoTo =4;
        if (*target)
            (*target)->CleanUpOldReference(target);
        *target = gPlayerInfos[gPlayerIndex].m_ped;
    } else {
        this->m_nModeToGoTo =0x12;
        if (*target)
            (*target)->CleanUpOldReference(target);
        *target = ((CEntity*)FindPlayerVehicle(-1, false));
    }
    (*target)->RegisterReference(target);
    if (gPlayerInfos[gPlayerIndex].m_ped->m_pedState == 0x3b)
        this->m_nModeToGoTo =0x12;
    int state = gPlayerInfos[gPlayerIndex].m_ped->m_pedState;
    if (state == 0x39 || state == 0x35)
        this->m_nModeToGoTo =0x12;
    if (gPlayerInfos[gPlayerIndex].m_ped->m_pedState == 0x3d) {
        this->m_nModeToGoTo =4;
        if (*target)
            (*target)->CleanUpOldReference(target);
        *target = gPlayerInfos[gPlayerIndex].m_ped;
        (*target)->RegisterReference(target);
    }
    if (m_bCooperativeCamMode && gPlayerInfos[0].m_ped && gPlayerInfos[1].m_ped) {
        if (*target)
            (*target)->CleanUpOldReference(target);
        CPed* p0 = gPlayerInfos[0].m_ped;
        CPed* p1 = gPlayerInfos[1].m_ped;
        // both players in vehicles (flag 0x100, vehicle +0x58c): same vehicle or not
        if ((p0->m_nPedFlags & 0x100) && (p1->m_nPedFlags & 0x100) && p0->m_pVehicle && p1->m_pVehicle) {
            if (p0->m_pVehicle == p1->m_pVehicle)
                this->m_nModeToGoTo =m_bAllowShootingWith2PlayersInCar ? this->m_nModeForTwoPlayersSameCarShootingAllowed : this->m_nModeForTwoPlayersSameCarShootingNotAllowed;
            else
                this->m_nModeToGoTo =this->m_nModeForTwoPlayersSeparateCars;
            *target = gPlayerInfos[0].m_ped->m_pVehicle;
            (*target)->RegisterReference(target);
            this->m_bUseScriptZoomValuePed = 0;
            this->m_bUseScriptZoomValueCar = 0;
            return;
        }
        this->m_nModeToGoTo =this->m_nModeForTwoPlayersNotBothInCar;
        *target = gPlayerInfos[0].m_ped;
        (*target)->RegisterReference(target);
    }
    this->m_bUseScriptZoomValuePed = 0;
    this->m_bUseScriptZoomValueCar = 0;
}

// 0x518450
void CCamera::SetCamCutSceneOffSet(CVector* p0) {
    m_vecCutSceneOffset = *p0;
}

// 0x518480
void CCamera::SetCameraDirectlyBehindForFollowPed() {
    m_bCamDirectlyBehind = 1;
    CPed* p = (CPed*)FindPlayerPed(-1);
    if (p) {
        CMatrixLink* m = p->m_matrix;
        m_fPedOrientForBehindOrInFront = GetATanOfXY(m->up.x, m->up.y);
    }
}

// 0x5184c0
void CCamera::SetCameraDirectlyInFrontForFollowPed_CamOnAString() {
    this->m_bCamDirectlyInFront = 1;
    CPed* ped = (CPed*)FindPlayerPed(-1);
    if (ped) {
        CMatrix* matrix = ped->m_matrix;
        this->m_fPedOrientForBehindOrInFront = GetATanOfXY(matrix->up.x, matrix->up.y);
    }
}

// The active-cam index (0xbfc4a1) and the CCam array belong to one object (TheCamera): the original reads the
// index and the slot through the global, so stores to a slot force the index to be reloaded.
// 0x518500
void CCamera::SetCameraDirectlyBehindForFollowPed_ForAPed_CamOnAString(CEntity* entity) {
#define ACTIVE_CAM_TARGET (gCamera.m_cams[gCamera.m_nActiveCam].m_pCamTargetEntity)
    if (entity != 0) {
        this->m_bCamDirectlyBehind = 1;
        this->m_bLookingAtPlayer = 0;
        gCamera.m_pFollowedEntity = entity;
        if (ACTIVE_CAM_TARGET != 0)
            ACTIVE_CAM_TARGET->CleanUpOldReference(&ACTIVE_CAM_TARGET);
        ACTIVE_CAM_TARGET = entity;
        ACTIVE_CAM_TARGET->RegisterReference(&ACTIVE_CAM_TARGET);
        CMatrixLink* p = entity->m_matrix;
        this->m_fPedOrientForBehindOrInFront = GetATanOfXY(p->up.x, p->up.y);
    }
#undef ACTIVE_CAM_TARGET
}

// 0x5185a0
void CCamera::SetCameraDirectlyInFrontForFollowPed_ForAPed_CamOnAString(CPed* entity) {
#define ACTIVE_CAM_TARGET (gCamera.m_cams[gCamera.m_nActiveCam].m_pCamTargetEntity)
    if (entity != 0) {
        this->m_bLookingAtPlayer = 0;
        gCamera.m_pFollowedEntity = (CEntity*)entity;
        if (ACTIVE_CAM_TARGET != 0)
            ACTIVE_CAM_TARGET->CleanUpOldReference(&ACTIVE_CAM_TARGET);
        ACTIVE_CAM_TARGET = (CEntity*)entity;
        ACTIVE_CAM_TARGET->RegisterReference(&ACTIVE_CAM_TARGET);
        this->m_bCamDirectlyInFront = 1;
        CMatrixLink* p = entity->m_matrix;
        this->m_fPedOrientForBehindOrInFront = GetATanOfXY(p->up.x, p->up.y);
    }
#undef ACTIVE_CAM_TARGET
}

// 0x518640
void CCamera::SetCamPositionForFixedMode(void* pos, void* zero) {
    m_vecFixedModeSource = *(CVector*)pos;
    m_vecFixedModeUpOffSet = *(CVector*)zero;
    m_bGarageFixedCamPositionSet = 0;
}

// 0x518690
void CCamera::SetFadeColour(char a0, char a1, char a2) {
    m_bFadeTargetIsSplashScreen = 0;
    if (a0 == 2) {
        if (a1 == 2) {
            if (a2 == a1) {
                m_bFadeTargetIsSplashScreen = 1;
            }
        }
    }
    gFadeGreen = a1;
    gFadeRed = a0;
    gFadeBlue = a2;
}

// 0x5186d0
void CCamera::SetMotionBlur(int a0, int a1, int a2, int a3, int a4) {
    m_nBlurRed = a0;
    m_nBlurGreen = a1;
    m_nBlurBlue = a2;
    m_nBlurAlpha = a4;
    m_nMotionBlur = a3;
}

// 0x518710
void CCamera::SetMotionBlurAlpha(int a0) { m_nMotionBlurAddAlpha = a0; }

// 0x518720
void CCamera::SetNearClipScript(float a0) {
    m_bUseNearClipScript = 1;
    m_fNearClipScript = a0;
}

// 0x518740
short CCamera::SetNewPlayerWeaponMode(short a0, short a1, short a2) {
    PlayerWeaponMode.Duration = 0.0f;
    PlayerWeaponMode.Mode = a0;
    PlayerWeaponMode.MaxZoom = a2;
    PlayerWeaponMode.MinZoom = a1;
    return a1;
}

// is the scripted mode (+0x830) one of 7, 0x22, 8, 0x33, 0x2d, 0x2e, 0x41?
// 0x518770
bool CCamera::Using1stPersonWeaponMode() {
    short m = this->PlayerWeaponMode.Mode;
    if (m == 7 || m == 0x22 || m == 8 || m == 0x33 || m == 0x2d || m == 0x2e || m == 0x41)
        return true;
    return false;
}

// 0x5187b0
void CCamera::SetParametersForScriptInterpolation(float a, float b, int c) {
    this->m_nScriptTimeForInterpolation = c;
    this->m_bScriptParametersSetForInterPol = 1;
    this->m_fScriptPercentageInterToStopMoving = (float)(a / 100.0);
    this->m_fScriptPercentageInterToCatchUp = (float)(b / 100.0);
}

// Sets +0x204 of the camera (+0x174, 0x238 each) in mode 0x11 (the active one, else the other) to
// its +0x184 (unsigned) times pct / 100.
// 0x5187e0
void CCamera::SetPercentAlongCutScene(float pct) {
    if (m_cams[m_nActiveCam].GetMode() == 0x11)
        m_cams[m_nActiveCam].m_fTimeElapsedFloat = (float)m_cams[m_nActiveCam].m_nFinishTime * (pct / 100.0);
    else if (m_cams[(m_nActiveCam + 1) % 2].GetMode() == 0x11)
        m_cams[(m_nActiveCam + 1) % 2].m_fTimeElapsedFloat = (float)m_cams[(m_nActiveCam + 1) % 2].m_nFinishTime * (pct / 100.0);
}

// Attaches the RenderWare camera (+0x954) and copies its frame matrix (camera + 0x20) to +0xa04.
// 0x518880
void CCamera::SetRwCamera(RwCamera* rwCamera) {
    this->m_pRwCamera = rwCamera;
    m_mViewMatrix.Attach(&rwCamera->viewMatrix, false);
    MotionBlurOpen(this->m_pRwCamera);
}

// 0x5188c0
void CCamera::SetWideScreenOn() {
    this->m_bWantsToSwitchWidescreenOff = 0;
    this->m_WideScreenOn = 1;
}

// 0x5188d0
void CCamera::SetWideScreenOff() {
    m_bWantsToSwitchWidescreenOff = m_WideScreenOn == 1;
    CPad::GetPad(0)->JustOutOfFrontEnd = 1;
    CPad::GetPad(1)->JustOutOfFrontEnd = 1;
}

// 0x518900
void CCamera::SetZoomValueFollowPedScript(short a0) {
    if (!a0) {
        m_bUseScriptZoomValuePed = 1;
        m_fPedZoomValueScript = 0.25f;
        return;
    }
    if (a0 == 1) {
        m_bUseScriptZoomValuePed = 1;
        m_fPedZoomValueScript = 1.5f;
    } else {
        if (a0 == 2) {
            m_fPedZoomValueScript = 2.9f;
        }
        m_bUseScriptZoomValuePed = 1;
    }
}

// 0x518960
void CCamera::SetZoomValueCamStringScript(unsigned int param_2) {
    int local_8;

    if (m_cams[0].m_pCamTargetEntity->m_type != 2) {
        SetZoomValueFollowPedScript((short)param_2);
        return;
    }
    local_8 = 0;
    GetArrPosForVehicleType(((CVehicle*)m_cams[0].m_pCamTargetEntity)->GetVehicleAppearance(), &local_8);
    if ((short)param_2 == 0) {
        this->m_fCarZoomValueScript = ZOOM_ONE_DISTANCE[local_8];
        this->m_bUseScriptZoomValueCar = 1;
        return;
    }
    if ((short)param_2 == 1) {
        this->m_fCarZoomValueScript = ZOOM_TWO_DISTANCE[local_8];
        this->m_bUseScriptZoomValueCar = (unsigned char)param_2;
        return;
    }
    if ((short)param_2 == 2) {
        this->m_fCarZoomValueScript = ZOOM_THREE_DISTANCE[local_8];
    }
    this->m_bUseScriptZoomValueCar = 1;
}

// 0x518a10
void CCamera::StartCooperativeCamMode() {
    m_bCooperativeCamMode = 1;
    g2PlayerPedInFocus = 2;
}

// 0x518a30
char CCamera::AllowShootingWith2PlayersInCar(char a0) {
    m_bAllowShootingWith2PlayersInCar = a0;
    return a0;
}

#undef ZONE_ABS

// 0x518a40
void CCamera::StoreValuesDuringInterPol(CVector* pos, CVector* target, CVector* up, float* fov) {
    this->SourceDuringInter = *pos;
    CVector& savedTarget = this->TargetDuringInter;
    savedTarget = *target;
    this->UpDuringInter = *up;
    this->m_fFOVDuringInter = *fov;
    float x = pos->x - savedTarget.x;
    float y = pos->y - savedTarget.y;
    float z = pos->z - savedTarget.z;
    this->m_fBetaDuringInterPol = GetATanOfXY(x, y);
    this->m_fAlphaDuringInterPol = GetATanOfXY(sqrt(x * x + y * y), z);
}

// Picks the entity the camera follows (+0x958): the player ped or the player's vehicle, by the
// player state (+0x530 of the player's ped).
// 0x518b30
void CCamera::UpdateTargetEntity() {
    static float USE_BIKE_TRANSITION_SPEED = 0.3f; // 0x93f3c8 squared speed above which +0x27 is set

    bool b = false;
    bool noTarget = false;
    m_bPlayerWasOnBike = 0;
    CEntity** ref = &m_pFollowedEntity;
    CEntity* e = *ref;
    if (e && e->m_type == 2) {
        CVector* v = &((CPhysical*)e)->m_vecMoveSpeed;
        if ((v->y * v->y + v->x * v->x) + v->z * v->z > USE_BIKE_TRANSITION_SPEED)
            m_bPlayerWasOnBike = 1;
    }
    if (m_nWhoIsInControlOfTheCamera == 2) {
        b = true;
        if (m_nModeObbeCamIsInForCar == 8 || m_nModeObbeCamIsInForCar == 7) {
            b = FindPlayerPed(-1)->m_pedState == 0x3f;
            if (!FindPlayerVehicle(-1, false))
                SetCameraReference(ref, FindPlayerPed(-1));
        }
    }
    if ((!(m_bLookingAtPlayer == 1 || b) || this->m_bTransitionState) && *ref && m_bTargetJustBeenOnTrain != 1)
        return;
    bool usePed = true;
    if (FindPlayerVehicle(-1, false)) {
        usePed = false;
        if (!CGameLogic::IsCoopGameGoingOn()) {
            CTaskManager* tm = &FindPlayerPed(-1)->m_intelligence->m_TaskMgr;
            if (tm->GetSimplestActiveTask()) {
                CTask* t = (&FindPlayerPed(-1)->m_intelligence->m_TaskMgr)->GetSimplestActiveTask();
                if (t->GetTaskType() == 0x3fe)
                    usePed = true;
            }
        }
        if (!usePed)
            SetCameraReference(ref, FindPlayerVehicle(-1, false));
    }
    if (usePed) {
        SetCameraReference(ref, FindPlayerPed(-1));
        int st = FindPlayerPed(-1)->m_pedState;
        if (st == 0x3b || FindPlayerPed(-1)->m_pedState == 0x39 || FindPlayerPed(-1)->m_pedState == 0x35)
            noTarget = true;
        else {
            CEntity** t = &m_cams[this->m_nActiveCam].m_pCamTargetEntity;
            if (*ref != *t)
                SetCameraReference(t, *ref);
        }
    }
    CPlayerPed** player = &gPlayerInfos[gPlayerIndex].m_ped;
    bool notInCar = true;
    if (*player && (*player)->m_pVehicle) {
        CPlayerPed* ped = FindPlayerPed(-1);
        if (FindPlayerPed(-1)->m_pVehicle->CanPedOpenLocks(ped))
            notInCar = false;
    }
    player = &gPlayerInfos[gPlayerIndex].m_ped;
    if ((*player)->m_pedState == 0x3b && !notInCar && !noTarget && m_nCarZoom) {
        if (*ref)
            (*ref)->CleanUpOldReference(ref);
        *ref = (*player)->m_pVehicle;
        if (!(*player)->m_pVehicle)
            *ref = FindPlayerPed(-1);
        (*ref)->RegisterReference(ref);
    }
    int st = (*player)->m_pedState;
    if ((st == 0x39 || st == 0x35) && !notInCar) {
        if (!noTarget && m_nCarZoom)
            SetCameraReference(ref, (*player)->m_pVehicle);
        if (!(*player)->m_pVehicle)
            SetCameraReference(ref, FindPlayerPed(-1));
    }
    if ((*player)->m_pedState == 0x3d)
        SetCameraReference(ref, FindPlayerPed(-1));
    if ((*player)->m_pedState == 0x3a)
        SetCameraReference(ref, FindPlayerPed(-1));
    if ((*ref)->m_type == 2 && !m_nCarZoom && FindPlayerPed(-1)->m_pedState == 0x3f)
        SetCameraReference(ref, FindPlayerPed(-1));
}

// 0x518f70
void CCamera::TakeControl(CPhysical* param_2, short param_3, unsigned short param_4, int param_5) {
    CCamera* param_1 = this;
    CEntity** piVar1;
    bool bVar2;
    unsigned char bVar3;
    CVehicle* iVar4;

    bVar2 = true;
    if ((param_5 == 2) && (this->m_nWhoIsInControlOfTheCamera == 1)) {
        bVar2 = false;
    }
    if ((this->m_bCinemaCamera != '\0') || bVar2) {
        this->m_nWhoIsInControlOfTheCamera = param_5;
        if (param_2 == 0) {
            iVar4 = FindPlayerVehicle(0xffffffff, 0);
            if (iVar4 != 0) {
                param_2 = (CPhysical*)FindPlayerVehicle(0xffffffff, 0);
            } else {
                param_2 = (CPhysical*)gPlayerInfos[gPlayerIndex].m_ped;
            }
        } else if (param_3 == 0) {
            bVar3 = this->m_pFollowedEntity->m_typeStatus & 7;
            if (bVar3 == 3) {
                param_3 = 4;
            } else if (bVar3 == 2) {
                param_3 = 0x12;
            }
        }
        piVar1 = &this->m_pFollowedEntity;
        CEntity* old = this->m_pFollowedEntity;
        this->m_bLookingAtVector = 0;
        if (old != 0) {
            old->CleanUpOldReference(piVar1);
        }
        *piVar1 = (CEntity*)param_2;
        ((CEntity*)param_2)->RegisterReference(piVar1);
        this->m_nModeToGoTo =param_3;
        this->m_nTypeOfSwitch =param_4;
        this->m_bLookingAtPlayer = 0;
        this->m_bStartInterScript = 1;
        FindPlayerPed(0xffffffff);
    }
    return;
}

// scripted mode 0xf (+0xc38) at v (+0x860), +0xb0 = mode (kept at 1 against a request of 2)
// 0x519060
void CCamera::TakeControlNoEntity(CVector* v, short a, int mode) {
    if (mode == 2 && this->m_nWhoIsInControlOfTheCamera == 1)
        return;
    this->m_nWhoIsInControlOfTheCamera = mode;
    this->m_nModeToGoTo =0xf;
    this->m_bLookingAtPlayer = 0;
    this->m_bLookingAtVector = 1;
    this->m_vecFixedModeVector = *v;
    this->m_nTypeOfSwitch =a;
    this->m_bStartInterScript = 1;
}

// 0x5190d0
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void CCamera::TakeControlAttachToEntity(CEntity* param_2, CEntity* param_3, float* param_4, float* param_5, float param_6, unsigned short param_7, int param_8) {
    CEntity** piVar1;
    bool bVar2;
    CVehicle* pvVar3;
    unsigned int uVar4;
    float fVar5;

    if ((param_8 != 2) || (this->m_nWhoIsInControlOfTheCamera != 1)) {
        this->m_nWhoIsInControlOfTheCamera = param_8;
        if (param_3 == 0) {
            pvVar3 = FindPlayerVehicle((-1), false);
            if (pvVar3 == (void*)0x0) {
                param_3 = gPlayerInfos[gPlayerIndex].m_ped;
            } else {
                param_3 = FindPlayerVehicle((-1), false);
            }
        }
        if (param_2 == 0) {
            this->m_bLookingAtVector = 1;
            bVar2 = VectorsDiffer((const CVector*)param_5, (const CVector*)param_4);
            if (bVar2) {
                this->m_vecAttachedCamLookAt.x = param_5[0];
                this->m_vecAttachedCamLookAt.y = param_5[1];
                fVar5 = param_5[2];
            } else {
                fVar5 = 0;
                this->m_vecAttachedCamLookAt.x = 0;
                this->m_vecAttachedCamLookAt.y = 0;
            }
            this->m_vecAttachedCamLookAt.z = fVar5;
        } else {
            piVar1 = &this->m_pFollowedEntity;
            if (this->m_pFollowedEntity != 0) {
                this->m_pFollowedEntity->CleanUpOldReference(piVar1);
            }
            *piVar1 = param_2;
            (*piVar1)->RegisterReference(piVar1);
            this->m_bLookingAtVector = 0;
        }
        fVar5 = 2.0f;
        if (((*param_4 == 0.0) && (param_4[1] == 0.0)) && (param_4[2] == 0.0)) {
            this->m_vecAttachedCamOffset.x = 0;
            this->m_vecAttachedCamOffset.y = 0;
        } else {
            this->m_vecAttachedCamOffset.x = *param_4;
            this->m_vecAttachedCamOffset.y = param_4[1];
            fVar5 = param_4[2];
        }
        piVar1 = &this->m_pAttachedEntity;
        this->m_vecAttachedCamOffset.z = fVar5;
        this->m_fAttachedCamAngle = param_6;
        if (*piVar1 != 0) {
            (*piVar1)->CleanUpOldReference(piVar1);
        }
        *piVar1 = param_3;
        param_3->RegisterReference(piVar1);
        this->m_nModeToGoTo = 0x2f;
        this->m_nTypeOfSwitch = param_7;
        this->m_bLookingAtPlayer = 0;
        this->m_bStartInterScript = 1;
        FindPlayerPed((-1));
    }
    return;
}

// 0x519280
void CCamera::TakeControlWithSpline(short a) {
    this->m_nModeToGoTo =0x11;
    this->m_bLookingAtPlayer = 0;
    this->m_bLookingAtVector = 0;
    m_bCutsceneFinished = 0;
    this->m_nTypeOfSwitch =a;
    this->m_bStartInterScript = 1;
}

// 0x5192b0
void CCamera::UpdateAimingCoors(CVector* p0) {
    m_cvecAimingTargetCoors = *p0;
}

// 0x5192e0
void CCam::DoCamBump(float horz, float vert) {
    m_fCamBumpedHorz = horz;
    m_fCamBumpedVert = vert;
    m_nCamBumpedTime = gTimeMs;
}

// selects table entry i if it isn't the current one
// 0x519310
void SetCamCollisionVarDataSet(int i) {
    if (i != gCurCamColVars) {
        gCurCamColVars = (unsigned char)i;
        gCurDistForCam = 1.0f;
        gpCamColVars = &gCamColVars[i];
    }
}

// 0x519340
void __stdcall SetNearClipBasedOnPedCollision(float distSq) {
    static float gScalePedClipping = 0.25f; // 0x93f3cc

    float base = gpCamColVars->clippingDistance;
    float t = sqrt(distSq) / gPedClipDist * gScalePedClipping;
    float clip = base + (float)(0.30000001192092896 - base) * t;
    if (clip < base)
        clip = base;
    RwCameraSetNearClipPlane(gRwCamera, clip);
}

// 0x5193c0
void SetColVarsAimWeapon(unsigned int param_1) {
    switch (param_1) {
        case 0:
            SetCamCollisionVarDataSet(0);
            return;
        case 1:
            SetCamCollisionVarDataSet(1);
            return;
        case 2:
            SetCamCollisionVarDataSet(2);
            return;
        case 3:
            SetCamCollisionVarDataSet(3);
    }
    return;
}

// selects table entry b + 3 (a 0) or b + 6 (a 1) if it isn't the current one
// 0x519420
void SetColVarsPed(int a, int b) {
    int i;
    switch (a) {
        case 0: i = b + 3; break;
        case 1: i = b + 6; break;
        default: return;
    }
    if (i != gCurCamColVars) {
        gCurCamColVars = (unsigned char)i;
        gCurDistForCam = 1.0f;
        gpCamColVars = &gCamColVars[i];
    }
}

// the table entry for vehicle kind a (0x5321c0) and zoom b: b + 9 (kinds 0, 4), + 12, 15, 18, 21, 24
// 0x519470
void SetColVarsVehicle(int a, int b) {
    switch (a) {
        case 0:
        case 4: SetCamCollisionVarDataSet(b + 9); break;
        case 1: SetCamCollisionVarDataSet(b + 0xc); break;
        case 2: SetCamCollisionVarDataSet(b + 0xf); break;
        case 3: SetCamCollisionVarDataSet(b + 0x12); break;
        case 5: SetCamCollisionVarDataSet(b + 0x15); break;
        case 6: SetCamCollisionVarDataSet(b + 0x18); break;
    }
}

// the entity list +0xc4c (count +0xc48): restarted with the ped's task's +0x8 (task 0x61d390(0))
// 0x519530
void CCamera::CameraGenericModeSpecialCases(CEntity* ped) {
    this->m_nExtraEntitiesCount = 0;
    if (ped) {
        CTaskSimpleHoldEntity* t = (CTaskSimpleHoldEntity*)((CPed*)ped)->m_intelligence->GetTaskHold(0);
        if (t && t->m_pEntityToHold) {
            m_pExtraEntity[this->m_nExtraEntitiesCount] = t->m_pEntityToHold;
            this->m_nExtraEntitiesCount++;
        }
    }
}

// 0x5195a0
void CCamera::CameraPedAimModeSpecialCases(CPed* p0) {
    gCamCollideWithVehicles = 1;
    gCamCollideWithObjects = 1;
    gCamCollideWithPeds = 1;
    if ((p0->m_nPedFlags & 256)) {
        if (p0->m_pVehicle) {
            m_pExtraEntity[m_nExtraEntitiesCount] = p0->m_pVehicle;
            m_nExtraEntitiesCount++;
        }
        return;
    } else {
        return;
    }
}

// collision flags for the vehicle camera: slow (speed <= 0x93f3d0) sets 0x91411c / 0x91411e and
// 0x914120 = 0.01, else clears them and 0x914120 = 1; the vehicle's trailer (+0x4c8) goes in the
// entity list +0xc4c
// 0x5195f0
void CCamera::CameraVehicleModeSpecialCases(CEntity* veh) {
    static float SPEED_FOR_CAMERA_TO_IGNORE_VECHICLES = 0.2f; // 0x93f3d0

    gCamCollideWithObjects = 0;
    float* mv = (&((CPhysical*)veh)->m_vecMoveSpeed.x);
    float m2 = mv[1] * mv[1] + mv[0] * mv[0] + mv[2] * mv[2];
    gCamCollideWithVehicles = 1;
    if (SPEED_FOR_CAMERA_TO_IGNORE_VECHICLES * SPEED_FOR_CAMERA_TO_IGNORE_VECHICLES >= m2) {
        gCamCollideWithPeds = 1;
        gCamCollideWithObjects = 1;
        gRelVelCamCollisionVehiclesSqr = 0.01f;
    } else {
        gCamCollideWithPeds = 0;
        gCamCollideWithObjects = 0;
        gRelVelCamCollisionVehiclesSqr = 1.0f;
    }
    CVehicle* trailer = ((CVehicle*)veh)->m_pVehicleBeingTowed;
    if (trailer) {
        int n = this->m_nExtraEntitiesCount;
        m_pExtraEntity[n] = trailer;
        this->m_nExtraEntitiesCount += 1;
    }
}

// is e in the entity list +0xc4c (count +0xc48)?
// 0x519690
char CCamera::IsExtraEntityToIgnore(CEntity* e) {
    for (int i = 0; i < this->m_nExtraEntitiesCount; i++)
        if (m_pExtraEntity[i] == e)
            return true;
    return false;
}

// 0x5196d0
unsigned int __stdcall ConsiderPedAsDucking(CPed* param_1) {
    CTask* iVar1;

    iVar1 = param_1->m_intelligence->GetTaskDuck(1); // 0x5196df
    if (((iVar1 != 0) && ((param_1->m_nPedFlags & 0x4000000) != 0)) &&
        (((CTaskSimpleDuck*)iVar1)->m_duckFlags[1] == '\0')) {
        return 1;
    }
    return 0;
}

// 0x519710
void CCamera::ResetDuckingSystem(CEntity* p) {
    CEntity* ped = p;
    this->m_fDuckCamMotionFactor = 0.0f;
    this->m_fDuckAimCamMotionFactor = 0.0f;
    if (!ped)
        return;
    CTaskSimpleDuck* t = (CTaskSimpleDuck*)((CPed*)ped)->m_intelligence->GetTaskDuck(1);
    if (t && (((CPed*)ped)->m_nPedFlags & 0x4000000) && !t->m_duckFlags[1]) {
        float* v = &((CPed*)ped)->m_vecMoveSpeed.x;
        float s2 = v[1] * v[1] + v[0] * v[0] + v[2] * v[2];
        bool moving = !(1.0000001e-06f >= s2);
        this->m_fDuckCamMotionFactor = moving ? gDuckBugFixMed - 0.5 : gDuckBugFixLo - 1.0;
        this->m_fDuckAimCamMotionFactor = -0.35f;
    }
}

// blends +0xc54 towards the ped's offset (unless noBlend) and adds it to a->z, b->z
// 0x5197b0
void CCamera::HandleCameraMotionForDucking(CEntity* p, CVector* a, CVector* b, bool noBlend) {
    CEntity* ped = p;
    CPedIntelligence* intel = ((CPed*)ped)->m_intelligence;
    intel->GetTaskDuck(1);
    float target = 0.0f;
    CTaskSimpleDuck* t = (CTaskSimpleDuck*)((CPed*)ped)->m_intelligence->GetTaskDuck(1);
    if (t && (((CPed*)ped)->m_nPedFlags & 0x4000000) && !t->m_duckFlags[1]) {
        float* v = &((CPed*)ped)->m_vecMoveSpeed.x;
        float s2 = v[1] * v[1] + v[0] * v[0] + v[2] * v[2];
        target = DuckHeightOffset(ped, s2 > 1.0000001e-6f);
    }
    if (!noBlend) {
        float diff = target - this->m_fDuckCamMotionFactor;
        float ts = (float)(gTimeStep * (double)0.1f);
        this->m_fDuckCamMotionFactor += diff * ts;
    }
    if (a)
        a->z += this->m_fDuckCamMotionFactor;
    if (b)
        b->z += this->m_fDuckCamMotionFactor;
}

// 0x5198a0
void CCamera::HandleCameraMotionForDuckingDuringAim(CPed* ped, CVector* source, CVector* target, char flag) {
    float fv;
    CTask* pv;

    ped->GetIntelligence()->GetTaskDuck(1);
    fv = 0.0f;
    pv = ped->GetIntelligence()->GetTaskDuck(1);
    if (pv != 0 && (ped->m_nPedFlags & 0x4000000) != 0 && ((CTaskSimpleDuck*)pv)->m_duckFlags[1] == 0) {
        fv = -0.35f;
    }
    if (flag == 0) {
        this->m_fDuckAimCamMotionFactor = (fv - this->m_fDuckAimCamMotionFactor) * gTimeStep * (float)0.12999999523162842 + this->m_fDuckAimCamMotionFactor;
    }
    if (source != 0) {
        source->z = this->m_fDuckAimCamMotionFactor + source->z;
    }
    if (target != 0) {
        target->z = this->m_fDuckAimCamMotionFactor + target->z;
    }
}

// timed blends (see 0x5233d0/0x523440): start = now, end = now + dur, the two vectors and a smooth flag
// 0x519960
void CCamera::VectorMoveLinear(CVector* end, CVector* start, float dur, bool smooth) {
    float now = (float)gTimeMs;
    this->m_fMoveLinearStartTime = now;
    this->m_fMoveLinearEndTime = now + dur;
    this->m_vectorMoveFrom = *start;
    this->m_vectorMoveTo = *end;
    this->m_bMoveLinearWithEase = smooth;
}

// 0x5199e0
void CCamera::VectorTrackLinear(CVector* end, CVector* start, float dur, bool smooth) {
    float now = (float)gTimeMs;
    this->m_fTrackLinearStartTime = now;
    this->m_fTrackLinearEndTime = now + dur;
    this->m_vectorTrackFrom = *start;
    this->m_vectorTrackTo = *end;
    this->m_bTrackLinearWithEase = smooth;
}

// 0x519a60
void CCamera::AddShakeSimple(float dur, int a, float target) {
    this->m_fShakeIntensity = target;
    this->m_nShakeType = a;
    float now = (float)gTimeMs;
    this->m_fStartShakeTime = now;
    this->m_fEndShakeTime = now + dur;
}

// 0x519ab0
void CCamera::LerpFOV(float a, float b, float c, unsigned char d) {
    float now;

    now = (float)gTimeMs;
    if (gTimeMs < 0) {
        now = now + 4294967300.0f;
    }
    this->m_nZoomMode = d;
    this->m_FOVLerpStartTime = now;
    this->m_fEndZoomTime = now + c;
    this->m_fZoomInFactor = a;
    this->m_fZoomOutFactor = b;
    return;
}

// 0x519b00
void CCamera::InitialiseScriptableComponents() {
    this->m_fTrackLinearStartTime = -1.0f;
    this->m_bTrackLinearWithEase = 0x1;
    this->m_fTrackLinearEndTime = -1.0f;
    this->m_nZoomMode = 0x1;
    this->m_fStartShakeTime = -1.0f;
    this->m_bMoveLinearWithEase = 0x1;
    this->m_fEndShakeTime = -1.0f;
    this->m_fEndZoomTime = -1.0f;
    this->m_bBlockZoom = 0;
    this->m_bCameraPersistPosition = 0;
    this->m_FOVLerpStartTime = -1.0f;
    this->m_bCameraPersistTrack = 0;
    this->m_bVecTrackLinearProcessed = 0;
    this->m_fZoomInFactor = 0.0f;
    this->m_bVecMoveLinearProcessed = 0;
    this->m_fZoomOutFactor = 0.0f;
    this->m_bFOVLerpProcessed = 0;
    this->m_fMoveLinearStartTime = -1.0f;
    this->m_fMoveLinearEndTime = -1.0f;
}

// blend progress t of the vector blend +0xc64 -> +0xc70 into +0xc80 (eased when +0xc7c)
// 0x519b80
void CCamera::ProcessVectorTrackLinear(float t) {
    this->m_bVecTrackLinearProcessed = 1;
    if (this->m_bTrackLinearWithEase) {
        float a = (float)((270.0 - t * 180.0) * PI / 180.0);
        float s = sin(a);
        double u = (s + 1.0) * 0.5;
        this->m_vecTrackLinear.x = (this->m_vectorTrackTo.x - this->m_vectorTrackFrom.x) * u + this->m_vectorTrackFrom.x;
        this->m_vecTrackLinear.y = (this->m_vectorTrackTo.y - this->m_vectorTrackFrom.y) * u + this->m_vectorTrackFrom.y;
        this->m_vecTrackLinear.z = (this->m_vectorTrackTo.z - this->m_vectorTrackFrom.z) * u + this->m_vectorTrackFrom.z;
    } else {
        this->m_vecTrackLinear.x = (this->m_vectorTrackTo.x - this->m_vectorTrackFrom.x) * t + this->m_vectorTrackFrom.x;
        this->m_vecTrackLinear.y = (this->m_vectorTrackTo.y - this->m_vectorTrackFrom.y) * t + this->m_vectorTrackFrom.y;
        this->m_vecTrackLinear.z = (this->m_vectorTrackTo.z - this->m_vectorTrackFrom.z) * t + this->m_vectorTrackFrom.z;
    }
}

// the same for +0xcc4 -> +0xcd0 into +0xce0 (eased when +0xcdc)
// 0x519c90
void CCamera::ProcessVectorMoveLinear(float t) {
    this->m_bVecMoveLinearProcessed = 1;
    if (this->m_bMoveLinearWithEase) {
        float a = (float)((270.0 - t * 180.0) * PI / 180.0);
        float s = sin(a);
        double u = (s + 1.0) * 0.5;
        this->m_VectorMoveScript.x = (this->m_vectorMoveTo.x - this->m_vectorMoveFrom.x) * u + this->m_vectorMoveFrom.x;
        this->m_VectorMoveScript.y = (this->m_vectorMoveTo.y - this->m_vectorMoveFrom.y) * u + this->m_vectorMoveFrom.y;
        this->m_VectorMoveScript.z = (this->m_vectorMoveTo.z - this->m_vectorMoveFrom.z) * u + this->m_vectorMoveFrom.z;
    } else {
        this->m_VectorMoveScript.x = (this->m_vectorMoveTo.x - this->m_vectorMoveFrom.x) * t + this->m_vectorMoveFrom.x;
        this->m_VectorMoveScript.y = (this->m_vectorMoveTo.y - this->m_vectorMoveFrom.y) * t + this->m_vectorMoveFrom.y;
        this->m_VectorMoveScript.z = (this->m_vectorMoveTo.z - this->m_vectorMoveFrom.z) * t + this->m_vectorMoveFrom.z;
    }
}

// 0x519da0
void CCamera::ProcessFOVLerp(float param_2) {
    CCamera* param_1 = this;
    double fVar1;

    this->m_bFOVLerpProcessed = 1;
    if (this->m_nZoomMode != '\0') {
        param_2 = ((float)270.0 - param_2 * (float)180.0) * (float)3.1415927410125732 /
                  (float)180.0;
        param_2 = sin(param_2);
        fVar1 = param_2;
        param_1->m_MyFOV =
            (param_1->m_fZoomOutFactor - param_1->m_fZoomInFactor) *
                ((float)fVar1 + (float)1.0) * (float)0.5 +
            param_1->m_fZoomInFactor;
        return;
    }
    param_1->m_MyFOV =
        (param_1->m_fZoomOutFactor - param_1->m_fZoomInFactor) * param_2 +
        param_1->m_fZoomInFactor;
    return;
}

// 0x519e30
double GetNearestDistanceOfPedSphereToCameraNearClip(CEntity* param_1) {
    float& slot = *(float*)&param_1; // [ebp+8]: the original's temp lives in the parameter slot
    float local_8 = 999999.0f;
    CPedModelInfo* iVar2 = (CPedModelInfo*)gModelInfos[param_1->m_modelIndex];
    iVar2->AnimatePedColModelSkinnedWorld(param_1->m_rwObject);
    CCam& cb = gCamera.m_cams[gCamera.m_nActiveCam];
    RwCamera* ca3da8 = gRwCamera;
    float* pfBlock = &iVar2->m_pHitColModel->m_pColData->m_pSpheres->m_center.x; // the spheres read as a float block (5 floats each)
    float* pfVar7 = pfBlock + 7;  // +0x1c
    float* pfVar8 = pfBlock + 2;  // +8
    float fVar3 = cb.m_vecSource.y * cb.m_vecFront.y + cb.m_vecSource.x * cb.m_vecFront.x + cb.m_vecSource.z * cb.m_vecFront.z;
    slot = fVar3;
    float fVar1 = ca3da8->nearPlane;
    int iVar9 = 2;
    do {
        slot = cb.m_vecFront.y * pfVar8[-1] + cb.m_vecFront.x * pfVar8[-2] + cb.m_vecFront.z * pfVar8[0];
        slot = slot - fVar3;
        slot = slot - pfVar8[1];
        slot = slot - fVar1;
        if (slot < local_8) local_8 = slot;
        slot = cb.m_vecFront.x * pfVar8[3] + cb.m_vecFront.y * pfVar7[-1] + cb.m_vecFront.z * pfVar7[0];
        slot = slot - fVar3;
        slot = slot - pfVar7[1];
        slot = slot - fVar1;
        if (slot < local_8) local_8 = slot;
        slot = cb.m_vecFront.x * pfVar8[8] + cb.m_vecFront.y * pfVar7[4] + cb.m_vecFront.z * pfVar7[5];
        slot = slot - fVar3;
        slot = slot - pfVar7[6];
        slot = slot - fVar1;
        if (slot < local_8) local_8 = slot;
        slot = cb.m_vecFront.x * pfVar8[0xd] + cb.m_vecFront.y * pfVar7[9] + cb.m_vecFront.z * pfVar7[10];
        slot = slot - fVar3;
        slot = slot - pfVar7[0xb];
        slot = slot - fVar1;
        if (slot < local_8) local_8 = slot;
        slot = cb.m_vecFront.x * pfVar8[0x12] + cb.m_vecFront.y * pfVar7[0xe] + cb.m_vecFront.z * pfVar7[0xf];
        slot = slot - fVar3;
        slot = slot - pfVar7[0x10];
        slot = slot - fVar1;
        if (slot < local_8) local_8 = slot;
        slot = cb.m_vecFront.x * pfVar8[0x17] + cb.m_vecFront.y * pfVar7[0x13] + cb.m_vecFront.z * pfVar7[0x14];
        slot = slot - fVar3;
        slot = slot - pfVar7[0x15];
        slot = slot - fVar1;
        if (slot < local_8) local_8 = slot;
        pfVar8 += 0x1e;
        pfVar7 += 0x1e;
    } while (--iVar9 != 0);
    return (double)local_8;
}

// 0x51a0c0
void CCam::CacheLastSettingsDWCineyCam() {
    gCamUpCopy = m_vecUp;
    CVector right = CrossProduct(m_vecFront, m_vecUp);
    gCamRight = right;
    gCamFrontCopy = m_vecFront;
    gDWCineyCamLastFov = this->m_fFOV;
    gDWCineyCamLastNearClip = gRwCamera->nearPlane;
    gCamSourceCopy = this->m_vecSource;
    return;
}

// clears the vector at +0 and picks +0x24..+0x2c at random in [0, +0x18..+0x20]
// 0x51a180
void CHandShaker::Reset() {
    CVector zero = CVector(0.0f, 0.0f, 0.0f);
    *(CVector*)this = zero;
    float hz = this->motion.z;
    float rz = rand() / 32767.0;
    float hy = this->motion.y;
    float ry = rand() / 32767.0;
    float hx = this->motion.x;
    float rx = rand() / 32767.0;
    CVector out;
    out.x = (hx - 0.0f) * rx + 0.0f;
    out.y = (hy - 0.0f) * ry + 0.0f;
    out.z = (hz - 0.0f) * rz + 0.0f;
    (*(CVector*)&this->velX) = out; // sic: one 12-byte struct copy over velX, velY, velZ (0x51a180 matches; three float stores lose it)
}

// CHandShaker (include/Camera.h): +0x84/+0x88 push scale range, +0x8c 1 in n frames a kick of +0x90
// steps the angles (random pushes back towards 0, the occasional kick) and sets +0x3c to their
// rotation scaled by t
// 0x51a240
void CHandShaker::Process(float t) {
    float* angles = &this->angX;
    float* limits = &this->lim.x;
    float* speeds = &this->velX;
    float s[3];
    for (int i = 0; i < 3; i++)
        s[i] = fabs(angles[i] / limits[i]) * (this->scaleReactionMax - this->scaleReactionMin) + this->scaleReactionMin;
    // moving away from 0: damped (unrolled, one block per axis, as the original)
    if ((this->angX > 0.0f && this->velX > 0.0f) || (this->angX < 0.0f && this->velX < 0.0f))
        s[0] *= this->slow.x;
    if ((this->angY > 0.0f && this->velY > 0.0f) || (this->angY < 0.0f && this->velY < 0.0f))
        s[1] *= this->slow.y;
    if ((this->angZ > 0.0f && this->velZ > 0.0f) || (this->angZ < 0.0f && this->velZ < 0.0f))
        s[2] *= this->slow.z;

    float rz = this->motion.z, fz = (float)(rand() / 32767.0);
    float ry = this->motion.y, fy = (float)(rand() / 32767.0);
    float rx = this->motion.x, fx = (float)(rand() / 32767.0);
    float d[3];
    d[0] = ((rx - 0.0f) * fx + 0.0f) * s[0];
    d[1] = ((ry - 0.0f) * fy + 0.0f) * s[1];
    d[2] = ((rz - 0.0f) * fz + 0.0f) * s[2];
    if (this->angX > 0.0f)
        d[0] *= -1.0f;
    if (this->angY > 0.0f)
        d[1] *= -1.0f;
    if (this->angZ > 0.0f)
        d[2] *= -1.0f;
    this->velX += d[0];
    this->velY += d[1];
    this->velZ += d[2];
    unsigned ms = (unsigned)(int)(gTimeStepNonClipped / 50.0 * 1000.0);
    float frames = ((float)ms / 33.333332f);
    int n = (int)(this->twitchFreq * frames) - 1;
    float r = (float)((rand() & 0xffff) * 3.0517578125e-05);
    if ((int)(r * n) + 1 == 2) {
        // a kick in [-+0x90, +0x90] on each axis
        float lz = -this->twitchVel, hz = this->twitchVel, gz = (float)(rand() / 32767.0);
        float ly = -this->twitchVel, hy = this->twitchVel, gy = (float)(rand() / 32767.0);
        float lx = -this->twitchVel, hx = this->twitchVel, gx = (float)(rand() / 32767.0);
        this->velX += (hx - lx) * gx + lx;
        this->velY += (hy - ly) * gy + ly;
        this->velZ += (hz - lz) * gz + lz;
    }
    for (int i = 0; i < 3; i++) {
        float a = angles[i] + speeds[i] * frames;
        angles[i] = a;
        float lim = limits[i];
        if (lim < a)
            angles[i] = lim;
        else if (-lim > a)
            angles[i] = -lim;
    }
    this->resultMat.SetRotateXYZ(this->angX * t, this->angY * t, this->angZ * t);
}

// 0x51a6c0
void CCam::Finalise_DW_CineyCams(float* param_2, float* param_3, float param_4_f, float param_5_f, float param_6_f, float param_7_f) {
    unsigned int param_7 = *(unsigned int*)&param_7_f;
    unsigned int param_5 = *(unsigned int*)&param_5_f;
    unsigned int param_4 = *(unsigned int*)&param_4_f;
    unsigned int param_6 = *(unsigned int*)&param_6_f;
    CCam* param_1 = this;
    float* pfVar1;
    float fVar2;
    unsigned int uVar3;
    float* pfVar4;
    float* pfVar5;
    double fVar6;
    CVector local_28;
    CVector local_1c;
    CVector local_10;

    local_10.x = *param_3 - *param_2;
    pfVar5 = &param_1->m_vecFront.x;
    local_10.y = param_3[1] - param_2[1];
    local_10.z = param_3[2] - param_2[2];
    *pfVar5 = local_10.x;
    param_1->m_vecFront.y = local_10.y;
    param_1->m_vecFront.z = local_10.z;
    (&param_1->m_vecFront)->Normalise();
    param_1->m_vecSource.x = *param_2;
    param_1->m_vecSource.y = param_2[1];
    param_1->m_vecSource.z = param_2[2];
    fVar6 = sin(*(float*)&param_4);
    local_1c.x = (float)fVar6;
    local_1c.y = 0;
    fVar6 = cos(*(float*)&param_4);
    local_1c.z = (float)fVar6;
    pfVar1 = &param_1->m_vecUp.x;
    *pfVar1 = local_1c.x;
    this->m_vecUp.y = local_1c.y;
    param_1->m_vecUp.z = local_1c.z;
    local_10 = CrossProduct(*((const CVector*)pfVar5), *((const CVector*)pfVar1));
    local_10.Normalise();
    pfVar4 = (float*)(intptr_t)(&(local_1c = CrossProduct(local_10, *((const CVector*)pfVar5))));
    *pfVar1 = *pfVar4;
    param_1->m_vecUp.y = pfVar4[1];
    param_1->m_vecUp.z = pfVar4[2];
    fVar2 = 0.0001f;
    if ((*pfVar5 == 0.0) && (param_1->m_vecFront.y == 0.0)) {
        *pfVar5 = 0.0001f;
        param_1->m_vecFront.y = fVar2;
    }
    pfVar4 = (float*)(intptr_t)(&(local_1c = CrossProduct(*((const CVector*)pfVar5), *((const CVector*)pfVar1))));
    local_10.x = *pfVar4;
    local_10.y = pfVar4[1];
    local_10.z = pfVar4[2];
    local_10.Normalise();
    pfVar4 = (float*)(intptr_t)(&(local_1c = CrossProduct(local_10, *((const CVector*)pfVar5))));
    *pfVar1 = *pfVar4;
    param_1->m_vecUp.y = pfVar4[1];
    fVar2 = pfVar4[2];
    this->m_fFOV = *(float*)&param_5;
    uVar3 = 0.4f;
    param_1->m_vecUp.z = fVar2;
    RwCameraSetNearClipPlane(gRwCamera, *(float*)&uVar3); // the draft's raw float bits
    this->CacheLastSettingsDWCineyCam();
    gLastFrameProcessedDWCineyCam = gFrameCounter;
    gHandShaker[0].Process(*(float*)&param_7);
    local_28 = Multiply3x3_VM(*((CVector*)pfVar5), gHandShaker[0].resultMat);
    *pfVar5 = local_28.x;
    this->m_vecFront.y = local_28.y;
    this->m_vecFront.z = local_28.z;
    (&param_1->m_vecFront)->Normalise();
    param_1->m_vecSource.x = *param_2;
    param_1->m_vecSource.y = param_2[1];
    param_1->m_vecSource.z = param_2[2];
    fVar6 = sin(gHandShaker[0].angZ * *(float*)&param_7);
    local_1c.x = (float)fVar6;
    local_1c.y = 0;
    fVar6 = cos(gHandShaker[0].angZ * *(float*)&param_7);
    local_1c.z = (float)fVar6;
    *pfVar1 = local_1c.x;
    this->m_vecUp.y = local_1c.y;
    param_1->m_vecUp.z = local_1c.z;
    pfVar4 = (float*)(intptr_t)(&(local_1c = CrossProduct(*((const CVector*)pfVar5), *((const CVector*)pfVar1))));
    local_10.x = *pfVar4;
    local_10.y = pfVar4[1];
    local_10.z = pfVar4[2];
    local_10.Normalise();
    pfVar4 = (float*)(intptr_t)(&(local_1c = CrossProduct(local_10, *((const CVector*)pfVar5))));
    *pfVar1 = *pfVar4;
    param_1->m_vecUp.y = pfVar4[1];
    param_1->m_vecUp.z = pfVar4[2];
    fVar2 = 0.0001f;
    if ((*pfVar5 == 0.0) && (param_1->m_vecFront.y == 0.0)) {
        *pfVar5 = 0.0001f;
        param_1->m_vecFront.y = fVar2;
    }
    pfVar4 = (float*)(intptr_t)(&(local_1c = CrossProduct(*((const CVector*)pfVar5), *((const CVector*)pfVar1))));
    local_10.x = *pfVar4;
    local_10.y = pfVar4[1];
    local_10.z = pfVar4[2];
    local_10.Normalise();
    pfVar5 = (float*)(intptr_t)(&(local_1c = CrossProduct(local_10, *((const CVector*)pfVar5))));
    *pfVar1 = *pfVar5;
    param_1->m_vecUp.y = pfVar5[1];
    param_1->m_vecUp.z = pfVar5[2];
    return;
}

// 0x51a9b0
CHeliCamSettings::~CHeliCamSettings() {}

// Android CHeliCamSettings::RandomiseABit. The Steam declaration still takes a CCamera receiver.
// 0x51a9c0
void CCamera::RandomizeCamSettings() {
    CHeliCamSettings* s = (CHeliCamSettings*)this;   // the CHeliCamSettings record at 0xbfd238 (see CHeliCamSettings.h)
    int iVar1;
    double t; // sic: a double local (each assignment is cast to float first); a float local with the literal constants swaps the fmul operands

    // every step is double arithmetic, each intermediate rounded to float (fstp DWORD)
    iVar1 = rand();
    t = (float)((double)iVar1 / 32767.0);
    t = (float)(t * 1.3999999985098839 + (double)0.1f);
    s->heliSpeed = t * s->heliSpeed;
    iVar1 = rand();
    t = (float)((double)iVar1 / 32767.0);
    t = (float)(0.5 + t * 0.5);
    s->behindStart = t * s->behindStart;
    iVar1 = rand();
    t = (float)((double)iVar1 / 32767.0);
    t = (float)(0.5 + t * 0.5);
    s->heliHeight = t * s->heliHeight;
    iVar1 = rand();
    t = (float)((double)iVar1 / 32767.0);
    t = (float)(0.5 + t * 0.5);
    s->heliOutSideOfVehicle = t * s->heliOutSideOfVehicle;
    iVar1 = rand();
    t = (float)((double)iVar1 / 32767.0);
    t = (float)(t * 1.5 + 0.5);
    s->zoomInTime = t * s->zoomInTime;
    return;
}

// defaults (0x51aaf0)
// 0x51aaf0
void CCamera::SetDefaultCamSettings() {
    // the receiver is the CHeliCamSettings record at 0xbfd238 (see CHeliCamSettings.h)
    CHeliCamSettings* s = (CHeliCamSettings*)this;
    float v50 = 50.0f;
    int v60 = 60;
    s->heliSpeed = v50;
    s->gLockDestHeliTimeoutDefault = 30;
    s->behindStart = 30.0f;
    s->numAttemptsToFindAValidOne = 8;
    s->gDefaultFramesOutOfSightBeforeWeLoseTheCar = v60;
    s->heliHeight = 55.0f;
    s->gZoomBackOutSpeed = 4000;
    s->gbLockDest = 0;
    s->heliOutSideOfVehicle = v50;
    s->gbHeliCollided = 0;
    s->gbWeLostTheCar = 0;
    s->gbNoZoom = 0;
    s->zoomInTime = 0.05f;
    s->gFramesBeenOutOfSight = v60;
    s->gLockDestTimeOut = 30;
    s->zoomFOVStart = 70.0f;
    s->gZoomBackOut = 0;
    s->zoomFOVEnd = 22.0f;
    s->heliSpeedLookInFrontMul = 1.0f;
    s->heliRollScale = 0.0f;
    float v10 = 10.0f;
    s->heliClip = v10;
    s->gHeliDistFOVZoomMore = 100.0f;
    s->gHeliDistFOVZoomMoreMax = 110.0f;
    s->gLessFOV = v10;
    s->gLenToCarToPushCameraOut = 5.0f;
    s->gRadiusOfSphereAroundHeli = 12.0f;
    s->timeToZoomOut = 0.75f;
    s->gZoomOutFOV = 48.0f;
}

// sin of (a - b) / (c - b) * d turns, in radians
// 0x51abe0
double WaveFunc(float a, float b, float c, float d) {
    float t = a - b;
    a = c - b;
    a = t / a;
    a = a * d * 360.0;
    a = a * 3.1415927f / 180.0;
    a = sin(a);
    return a;
}

// 0x51ad00
void CCam::DoAverageOnVector(CVector* p0, int a1) {
    p0->x = 0.0f;
    p0->y = 0.0f;
    p0->z = 0.0f;
}

// Tentative names by Android source order after DoAverageOnVector. Both Steam bodies just return true.
// 0x51ad70
char ShouldPedControlsBeRelative() { return 1; }

// 0x51ad80
char ProcessArrestCamTwo() { return 1; }

// 0x51ad90
void CCam::GetSimpleTransformUp(CVector* p0) {
    p0->x = 0.0f;
    p0->y = 0.0f;
    p0->z = 1.0f;
}

// 0x51adb0
CVector CPlaceable::GetUp() {
    if (m_matrix)
        return m_matrix->at;
    return CVector(0.0f, 0.0f, 1.0f);
}

// 0x51adf0 target: ??0CVehicleCamTweak@@QAE@XZ

// Sub-camera defaults (three of them in the camera object).
// 0x51ae10
void CCam::Init() {
    gIdleCam.Reset(1);
    m_nMode = 0x4;
    m_vecFront.x = 0.0f;
    m_vecFront.y = 0.0f;
    m_vecFront.z = -1.0f;
    m_fRealGroundDist = 0.0f;
    m_vecUp.x = 0.0f;
    m_fBetaSpeed = 0.0f;
    m_vecUp.y = 0.0f;
    m_fAlphaSpeed = 0.0f;
    m_vecUp.z = 1.0f;
    m_fCameraHeightMultiplier = 0.75f; // +0xd8
    m_nDoCollisionChecksOnFrameNum = 1; // the dword at +0x14 (1)
    m_collisionFrameByte1 = 0;
    m_collisionFrameByte2 = 0;
    m_collisionFrameByte3 = 0;
    m_nDoCollisionCheckEveryNumOfFrames = 0x9;
    m_fMaxRoleAngle = (PI * 2.0f / 180.0f);
    m_nFrameNumWereAt = 0;
    m_pLastCarEntered = 0;
    m_fDistance = 30.0f; // +0xc4
    m_pLastPedLookedAt = 0;
    m_bResetStatics = 1;
    m_bRotating = 0;
    m_bCollisionChecksOn = 1;
    m_bFixingBeta = 0;
    m_fDistanceSpeed = 0.0f; // +0xc8
    m_bLookingBehind = 0;
    m_bLookingLeft = 0;
    m_fHorizontalAngle = 0.0f;
    m_bLookingRight = 0;
    m_fTilt = 0.0f;
    m_nDirectionWasLooking = 0x3;
    m_fTiltSpeed = 0.0f;
    m_bLookBehindCamWasInFront = 0;
    m_fCaMinDistance = 0.0f; // +0xcc
    CarWeAreFocussingOn = 0; // +0x110
    m_fCaMaxDistance = 0.0f; // +0xd0
    m_fPlayerInFrontSyphonAngleOffSet = (PI / 9.0f);
    m_fSyphonModeTargetZOffSet = 0.5f;
    m_fRadiusForDead = 1.5f;
    m_fRoll = 0; // a float 0.0 in the original's asm: the same bits
    m_fRollSpeed = 0.0f;
    m_fCloseInPedHeightOffset = 0.0f;
    m_fCloseInPedHeightOffsetSpeed = 0.0f;
    m_fCloseInCarHeightOffset = 0.0f;
    m_fCloseInCarHeightOffsetSpeed = 0.0f;
    m_fPedBetweenCameraHeightOffset = 0.0f;
    m_fTargetBeta = 0.0f;
    m_fBufferedTargetBeta = 0.0f;
    m_fBufferedTargetOrientation = 0.0f;
    m_fBufferedTargetOrientationSpeed = 0.0f;
    m_fDimensionOfHighestNearCar = 0.0f;
    m_fBeta_Targeting = 0.0f; // +0x104
    m_fY_Targetting = 0.0f; // +0x10c
    m_fX_Targetting = 0.0f; // +0x108
    CarWeAreFocussingOnI = 0.0f; // +0x114
    m_nCamBumpedTime = 0;      // +0x120
    m_fCamBumpedVert = 0.0f; // +0x11c
    DirectionIsLooking = 0x3;
    gLastCamMode = 0xffffffff;
    m_fCamBumpedHorz = 1.0f; // +0x118
    gLastTime2PlayerCameraWasOK = 0;
    gLastTime2PlayerCameraCollided = 0;
    // the four look-from points at +0x1d8, +0x1e4, +0x1f0, +0x1fc and five ints after them
    m_avecTargetHistoryPos[0].x = 0.0f;
    m_avecTargetHistoryPos[0].y = 0.0f;
    m_avecTargetHistoryPos[0].z = 0.0f;
    m_anTargetHistoryTime[0] = 0;
    m_avecTargetHistoryPos[1].x = 0.0f;
    m_avecTargetHistoryPos[1].y = 0.0f;
    m_avecTargetHistoryPos[1].z = 0.0f;
    m_anTargetHistoryTime[1] = 0;
    m_avecTargetHistoryPos[2].x = 0.0f;
    m_avecTargetHistoryPos[2].y = 0.0f;
    m_avecTargetHistoryPos[2].z = 0.0f;
    m_anTargetHistoryTime[2] = 0;
    m_avecTargetHistoryPos[3].x = 0.0f;
    m_avecTargetHistoryPos[3].y = 0.0f;
    m_avecTargetHistoryPos[3].z = 0.0f;
    m_anTargetHistoryTime[3] = 0;
    m_nCurrentHistoryPoints = 0;
    gPlayerPedVisible = 0x1;
    gbCineyCamMessageDisplayed = 0x2;
    gCamera.m_bCinemaCamera = 0;
}

// 0x51b090
void CIdleCam::Init() {
    this->m_SlerpDuration = 2e+03f;
    this->m_TimeControlsIdleForIdleToKickIn = 9e+04f;
    this->m_TargetLOSFramesToReject = 0xe;
    this->m_LastTimePadTouched = 0;
    this->m_IdleTickerFrames = 0;
    this->m_TimeToConsiderNonVisibleEntityAsOccluded = 3e+03f;
    this->m_DistTooClose = 4.0f;
    this->m_DistStartFOVZoom = 15.0f;
    this->m_DistTooFar = 8e+01f;
    this->m_DegreeShakeIdleCam = 1.0f;
    this->m_ShakeBuildUpTime = this->m_TimeToConsiderNonVisibleEntityAsOccluded;
    this->m_ZoomNearest = this->m_DistStartFOVZoom;
    this->m_ZoomFarthest = 7e+01f;
    this->m_DurationFOVZoom = 1e+03f;
    this->m_TimeBeforeNewZoomIn = 1.2e+04f;
    this->m_TimeMinimumToLookAtSomething = 5e+03f;
    this->m_IncreaseMinimumTimeFactorForZoomedIn = 2.0f;
    Reset(0);
}

// 0x51b130
void CIdleCam::FinaliseIdleCamera(float param_2, float param_3, float param_4) {
    CIdleCam* param_1 = this;
    CCam* iVar1;
    float uVar2;
    CVector* puVar3;
    double fVar4;
    CVector local_30;
    CVector local_24;
    CVector local_18;
    float local_c;
    float local_8;

    // args recovered from the asm: cos/sin of the two angles (st0 at each __CI call)
    local_8 = (float)cos((double)param_2);
    local_c = (float)cos((double)param_3);
    local_24.x = -local_c * local_8;
    param_3 = (float)sin((double)param_3);
    local_24.y = -param_3 * local_8;
    local_24.z = (float)sin((double)param_2);
    iVar1 = this->m_Cam;
    iVar1->m_vecFront.x = local_24.x;
    iVar1->m_vecFront.y = local_24.y;
    iVar1->m_vecFront.z = local_24.z;
    this->m_Cam->m_vecFront.Normalise();
    iVar1 = this->m_Cam;
    local_24.x = iVar1->m_vecFront.x + iVar1->m_vecSource.x;
    local_24.y = iVar1->m_vecSource.y + iVar1->m_vecFront.y;
    local_24.z = iVar1->m_vecSource.z + iVar1->m_vecFront.z;
    param_1->m_LastIdlePos.x = local_24.x;
    param_1->m_LastIdlePos.y = local_24.y;
    param_1->m_LastIdlePos.z = local_24.z;
    gHandShaker[0].Process(param_4 * param_1->m_DegreeShakeIdleCam);
    param_3 = gHandShaker[0].angZ * param_1->m_DegreeShakeIdleCam * param_4;
    local_30 = Multiply3x3_VM(this->m_Cam->m_vecFront, gHandShaker[0].resultMat);
    iVar1 = this->m_Cam;
    iVar1->m_vecFront.x = local_30.x;
    iVar1->m_vecFront.y = local_30.y;
    iVar1->m_vecFront.z = local_30.z;
    local_24.x = (float)sin((double)param_3);
    local_24.y = 0.0f;
    local_24.z = (float)cos((double)param_3);
    iVar1 = this->m_Cam;
    iVar1->m_vecUp.x = local_24.x;
    iVar1->m_vecUp.y = local_24.y;
    iVar1->m_vecUp.z = local_24.z;
    local_18 = CrossProduct(this->m_Cam->m_vecFront, this->m_Cam->m_vecUp);
    local_18.Normalise();
    puVar3 = (&(local_24 = CrossProduct(local_18, this->m_Cam->m_vecFront)));
    iVar1 = this->m_Cam;
    iVar1->m_vecUp.x = puVar3->x;
    iVar1->m_vecUp.y = puVar3->y;
    iVar1->m_vecUp.z = puVar3->z;
    uVar2 = 0.0001f;
    iVar1 = this->m_Cam;
    if ((iVar1->m_vecFront.x == 0.0) && (iVar1->m_vecFront.y == 0.0)) {
        iVar1->m_vecFront.x = 0.0001f;
        this->m_Cam->m_vecFront.y = uVar2;
    }
    puVar3 = (&(local_24 = CrossProduct(this->m_Cam->m_vecFront, this->m_Cam->m_vecUp)));
    local_18.x = puVar3->x;
    local_18.y = puVar3->y;
    local_18.z = puVar3->z;
    local_18.Normalise();
    puVar3 = (&(local_24 = CrossProduct(local_18, this->m_Cam->m_vecFront)));
    iVar1 = this->m_Cam;
    iVar1->m_vecUp.x = puVar3->x;
    iVar1->m_vecUp.y = puVar3->y;
    iVar1->m_vecUp.z = puVar3->z;
    local_24.x = 0.0f;
    iVar1 = this->m_Cam;
    local_24.y = 0.0f;
    local_24.z = 1.0f;
    iVar1->m_vecUp.x = 0.0f;
    iVar1->m_vecUp.y = 0.0f;
    iVar1->m_vecUp.z = 1.0f;
    this->m_Cam->m_vecFront.Normalise();
    uVar2 = 0.0001f;
    iVar1 = this->m_Cam;
    if ((iVar1->m_vecFront.x == 0.0) && (iVar1->m_vecFront.y == 0.0)) {
        iVar1->m_vecFront.x = 0.0001f;
        this->m_Cam->m_vecFront.y = uVar2;
    }
    puVar3 = (&(local_24 = CrossProduct(this->m_Cam->m_vecFront, this->m_Cam->m_vecUp)));
    local_18.x = puVar3->x;
    local_18.y = puVar3->y;
    local_18.z = puVar3->z;
    local_18.Normalise();
    puVar3 = (&(local_24 = CrossProduct(local_18, this->m_Cam->m_vecFront)));
    iVar1 = this->m_Cam;
    iVar1->m_vecUp.x = puVar3->x;
    iVar1->m_vecUp.y = puVar3->y;
    iVar1->m_vecUp.z = puVar3->z;
    return;
}

// 0x51b4e0
void CIdleCam::GetLookAtPositionOnTarget(CEntity* param_1, CVector* param_2) {
    static float femalePartsOffset = 0.1f; // 0x93f3d4

    CVector* puVar1;
    if (param_1->m_matrix != 0) {
        puVar1 = &param_1->m_matrix->pos;
    } else {
        puVar1 = param_1->m_placement.GetPos();
    }
    *param_2 = *puVar1;
    if ((param_1->m_typeStatus & 7) == 3) {
        CPed* ped = (CPed*)param_1; // type 3 = ped
        // bool result of an inline helper (Android: CPedType::IsFemaleType); a plain || in the if lays the blocks out the other way
        bool isFemale = ped->m_pedType == 0x16 || ped->m_pedType == 5;
        if (isFemale) {
            param_2->z = param_2->z + femalePartsOffset;
        } else {
            param_2->z = (float)(param_2->z + 0.5);
        }
    }
}

// 0x51b570
void CCam::Process_1rstPersonPedOnPC(CVector* param_2_v, float param_3, float, float) {
    static float gInitialHeadPosX; // 0xbfd33c
    static float gInitialHeadPosY; // 0xbfd340
    static float gInitialHeadPosZ; // 0xbfd344
    static float DontLookThroughWorldFixer; // 0xbfd348
    static unsigned char FailedTestTwelveFramesAgo; // 0xbfd354
    static unsigned int gInitialHeadPosInitFlags; // 0xbfd358

    CCam* param_1 = this;
    float fVar1;
    float fVar2;
    char cVar3;
    short sVar4;
    unsigned int uVar5;
    unsigned int uVar6;
    int iVar7;
    CPed* pTarget;
    RpHAnimHierarchy* pHier;
    RwMatrix* pMatrices;
    RwMatrix* pBone;
    CMatrixLink* pMatrix;
    CVector* pvOut;
    float* pfVar9;
    double fVar10;
    double fVar11;
    CVector local_54;
    CVector zeroScale; // was local_48/44/40 (unsigned zeros)
    CVector local_3c;
    CVector local_30;
    CVector bodyOffset; // was local_24/20/1c
    CVector local_18;
    float local_c;
    float local_8;

    if ((gInitialHeadPosInitFlags & 1) == 0) {
        gInitialHeadPosInitFlags = gInitialHeadPosInitFlags | 1;
    }
    if (GetMode() != 0x27) {
        param_1->m_fFOV = 70.0f;
    }
    gCamera.m_1rstPersonRunCloseToAWall = 0;
    pTarget = (CPed*)this->m_pCamTargetEntity;
    if (pTarget->m_rwObject == 0) {
        return;
    }
    if ((pTarget->m_typeStatus & 7) != 3) goto LAB_0051be3e;
    bodyOffset.x = vecHeadCamOffset[0];
    bodyOffset.y = vecHeadCamOffset[1];
    bodyOffset.z = vecHeadCamOffset[2];
    pHier = (RpHAnimHierarchy*)GetAnimHierarchyFromSkinClump(pTarget->m_rwObject);
    uVar6 = ConvertPedNode2BoneTag(2);
    iVar7 = RpHAnimIDGetIndex(pHier, uVar6);
    pMatrices = RpHAnimHierarchyGetMatrixArray(pHier);
    pBone = pMatrices + iVar7;
    RwV3dTransformPoints(&bodyOffset, &bodyOffset, 1, pBone);
    zeroScale.x = 0.0f;
    zeroScale.y = 0.0f;
    zeroScale.z = 0.0f;
    RwMatrixScale(pBone, &zeroScale, rwCOMBINEPRECONCAT);
    fVar2 = (float)1.5707963705062866;
    if (m_bResetStatics != '\0') {
        pTarget = (CPed*)this->m_pCamTargetEntity;
        param_1->m_fHorizontalAngle = param_3;
        this->m_fVerticalAngle = 0.0f;
        param_1->m_fInitialPlayerOrientation = param_3;
        if ((pTarget->m_typeStatus & 7) == 3) {
            FailedTestTwelveFramesAgo = 0;
            param_1->m_fHorizontalAngle = pTarget->m_fCurrentRotation + fVar2;
            this->m_fVerticalAngle = 0.0f;
            fVar1 = pTarget->m_fCurrentRotation;
            m_bCollisionChecksOn = 1;
            param_1->m_fInitialPlayerOrientation = fVar1 + fVar2;
            gFirstPersonPedResetOnlyFloat2 = 0;
            gFirstPersonPedResetOnlyFloat1 = 0;
        }
        DontLookThroughWorldFixer = 0;
        param_1->m_vecBufferedPlayerBodyOffset.x = bodyOffset.x;
        param_1->m_vecBufferedPlayerBodyOffset.y = bodyOffset.y;
        param_1->m_vecBufferedPlayerBodyOffset.z = bodyOffset.z;
        gInitialHeadPosX = bodyOffset.x;
        gInitialHeadPosY = bodyOffset.y;
        gInitialHeadPosZ = bodyOffset.z;
    }
    param_1->m_vecBufferedPlayerBodyOffset.y = bodyOffset.y;
    if (gCamera.m_bHeadBob == '\0') {
        pTarget = (CPed*)this->m_pCamTargetEntity;
        local_3c.x = bodyOffset.x - gInitialHeadPosX;
        local_3c.y = bodyOffset.y - gInitialHeadPosY;
        if (pTarget->m_matrix == 0) {
            pTarget->AllocateMatrix();
            pTarget->m_placement.UpdateMatrix(pTarget->m_matrix);
        }
        local_18.x = pTarget->m_matrix->up.x;
        local_18.y = pTarget->m_matrix->up.y;
        local_18.z = 0.0;
        local_18.Normalise();
        fVar10 = sqrt((double)(local_3c.x * local_3c.x + local_3c.y * local_3c.y));
        fVar2 = (float)fVar10;
        pMatrix = this->m_pCamTargetEntity->m_matrix;
        local_3c.z = (float)1.2300000190734863;
        local_3c.x = fVar2 * local_18.x * local_3c.z;
        local_3c.y = local_18.y * fVar2 * local_3c.z;
        local_3c.z = local_3c.z * fVar2 * local_18.z;
        if (pMatrix == 0) {
            pfVar9 = &this->m_pCamTargetEntity->m_placement.x;
        } else {
            pfVar9 = &pMatrix->pos.x;
        }
        bodyOffset.x = *pfVar9 + local_3c.x;
        bodyOffset.y = pfVar9[1] + local_3c.y;
        local_30.z = pfVar9[2] + local_3c.z;
        bodyOffset.z = local_30.z + (float)0.5899999737739563;
        local_30.x = bodyOffset.x;
        local_30.y = bodyOffset.y;
    } else {
        pfVar9 = &param_1->m_vecBufferedPlayerBodyOffset.x;
        pTarget = (CPed*)this->m_pCamTargetEntity;
        *pfVar9 = bodyOffset.x * (1.0 - gCamera.m_fGaitSwayBuffer) + *pfVar9 * gCamera.m_fGaitSwayBuffer;
        param_1->m_vecBufferedPlayerBodyOffset.z =
            gCamera.m_fGaitSwayBuffer * param_1->m_vecBufferedPlayerBodyOffset.z + bodyOffset.z * (1.0 - gCamera.m_fGaitSwayBuffer);
        if (pTarget->m_matrix == 0) {
            pTarget->AllocateMatrix();
            pTarget->m_placement.UpdateMatrix(pTarget->m_matrix);
        }
        pvOut = MultiplyMatrixWithVector(&local_3c, pTarget->m_matrix, (CVector*)pfVar9);
        bodyOffset.x = pvOut->x;
        bodyOffset.y = pvOut->y;
        bodyOffset.z = pvOut->z;
    }
    param_1->m_vecSource.x = bodyOffset.x;
    param_1->m_vecSource.y = bodyOffset.y;
    param_1->m_vecSource.z = bodyOffset.z;
    ((CPed*)this->m_pCamTargetEntity)->GetBonePosition(&local_54, 3, 1);
    CPad::GetPad(0);
    local_18.y = gMouseCur.x;
    local_18.z = gMouseCur.y;
    if ((gMouseCur.x == 0.0) && (gMouseCur.y == 0.0)) {
        sVar4 = CPad::GetPad(0)->LookAroundLeftRight();
        fVar2 = (float)-(int)sVar4;
        sVar4 = CPad::GetPad(0)->LookAroundUpDown();
        local_8 = (float)(int)sVar4;
        local_c = 1.0;
        local_18.z = 1.0;
        if (fVar2 < 0.0) {
            local_c = -1.0f;
        }
        if (local_8 < 0.0) {
            local_18.z = -1.0f;
        }
        fVar1 = param_1->m_fFOV / (float)80.0;
        param_3 = gTimeStep *
                  (float)0.05714285746216774 * fVar1 *
                  local_c * (((fVar2 / (float)100.0) * fVar2) / (float)100.0);
        local_18.z = gTimeStep *
                   fVar1 * (float)0.0714285746216774 *
                   local_18.z * (((local_8 / (float)150.0) * local_8) / (float)150.0);
    } else {
        local_8 = gMouseCur.y * (float)4.0;
        local_18.z = param_1->m_fFOV / (float)80.0;
        param_3 = CCamera::m_fMouseAccelHorzntl * -gMouseCur.x * (float)3.0 * local_18.z;
        local_18.z = CCamera::m_fMouseAccelVertical * local_8 * local_18.z;
    }
    param_1->m_fHorizontalAngle = param_1->m_fHorizontalAngle + param_3;
    param_1->m_fVerticalAngle = param_1->m_fVerticalAngle + local_18.z;
    ((CCam*)((intptr_t)param_1))->ClipBeta();
    if (param_1->m_fVerticalAngle <= (float)1.0471975803375244 + 0.0) {
        if (param_1->m_fVerticalAngle < 0.0 - (float)1.5620696544647217) {
            param_1->m_fVerticalAngle = 0.0 - (float)1.5620696544647217;
        }
    } else {
        param_1->m_fVerticalAngle = (float)1.0471975803375244 + 0.0;
    }
    cVar3 = (int)((CPed*)this->m_pCamTargetEntity)->IsPlayer();
    if ((cVar3 != '\0') && (pTarget = (CPed*)this->m_pCamTargetEntity, pTarget->m_attachedTo != 0)) {
        switch (pTarget->m_attachType) {
            case 0:
                fVar10 = (double)pTarget->m_attachedTo->GetHeading();
                fVar10 = fVar10 + 1.5707963705062866;
                break;
            case 1:
                fVar10 = (double)pTarget->m_attachedTo->GetHeading();
                fVar10 = fVar10 + 3.1415927410125732;
                break;
            case 2:
                fVar10 = (double)pTarget->m_attachedTo->GetHeading();
                fVar10 = fVar10 - 1.5707963705062866;
                break;
            case 3:
                fVar10 = (double)pTarget->m_attachedTo->GetHeading();
                break;
            default:
                goto switchD_0051ba99_default;
        }
        param_3 = (float)fVar10;
    switchD_0051ba99_default:
        fVar2 = param_1->m_fHorizontalAngle - param_3;
        if (fVar2 <= (float)3.1415927410125732) {
            if (fVar2 < (float)-3.1415927410125732) {
                fVar2 = fVar2 + (float)6.2831854820251465;
            }
        } else {
            fVar2 = fVar2 - (float)6.2831854820251465;
        }
        if (fVar2 <= pTarget->m_attachHeadingRange) {
            if (fVar2 < -pTarget->m_attachHeadingRange) {
                fVar2 = -pTarget->m_attachHeadingRange;
            }
        } else {
            fVar2 = pTarget->m_attachHeadingRange;
        }
        param_1->m_fHorizontalAngle = fVar2 + param_3;
    }
    fVar10 = cos(param_1->m_fVerticalAngle);
    fVar11 = cos(param_1->m_fHorizontalAngle);
    local_18.z = (float)fVar11;
    local_3c.x = local_18.z * (float)fVar10;
    fVar11 = sin(param_1->m_fHorizontalAngle);
    local_18.z = (float)fVar11;
    local_3c.y = local_18.z * (float)fVar10;
    fVar10 = sin(param_1->m_fVerticalAngle);
    fVar2 = (float)3.0;
    local_3c.x = param_1->m_vecSource.x + local_3c.x * fVar2;
    local_3c.y = local_3c.y * fVar2 + param_1->m_vecSource.y;
    local_3c.z = fVar2 * (float)fVar10 + param_1->m_vecSource.z;
    local_30.x = local_3c.x - param_1->m_vecSource.x;
    local_30.y = local_3c.y - param_1->m_vecSource.y;
    local_30.z = local_3c.z - param_1->m_vecSource.z;
    param_1->m_vecFront.x = local_30.x;
    param_1->m_vecFront.y = local_30.y;
    param_1->m_vecFront.z = local_30.z;
    (&param_1->m_vecFront)->Normalise();
    local_3c.z = (float)0.4000000059604645;
    local_3c.x = param_1->m_vecFront.x * local_3c.z;
    local_3c.y = param_1->m_vecFront.y * local_3c.z;
    local_3c.z = local_3c.z * param_1->m_vecFront.z;
    param_1->m_vecSource.x = param_1->m_vecSource.x + local_3c.x;
    param_1->m_vecSource.y = local_3c.y + param_1->m_vecSource.y;
    param_1->m_vecSource.z = local_3c.z + param_1->m_vecSource.z;
    gCamera.m_fCamVerticalAngle = this->m_fVerticalAngle;
    param_1->GetVectorsReadyForRW();
    fVar10 = atan2(-(double)param_1->m_vecFront.x, (double)param_1->m_vecFront.y);
    fVar2 = (float)fVar10;
    ((CPed*)gCamera.m_pFollowedEntity)->m_fCurrentRotation = fVar2;
    ((CPed*)gCamera.m_pFollowedEntity)->m_fAimingRotation = fVar2;
    if (gCamera.m_pFollowedEntity->m_matrix == 0) {
        gCamera.m_pFollowedEntity->m_placement.heading = fVar2;
    } else {
        gCamera.m_pFollowedEntity->m_matrix->SetRotateZOnly(fVar2);
    }
    if (gCamera.m_pFollowedEntity->m_rwObject != 0) {
        RwMatrix* rwMat = &gCamera.m_pFollowedEntity->m_rwObject->parent->modelling;
        if (gCamera.m_pFollowedEntity->m_matrix == 0) {
            gCamera.m_pFollowedEntity->m_placement.UpdateRwMatrix(rwMat);
        } else {
            gCamera.m_pFollowedEntity->m_matrix->UpdateRwMatrix(rwMat);
        }
    }
    if (GetMode() != 0x27) goto LAB_0051be3e;
    cVar3 = CPad::GetPad(0)->SniperZoomOut();
    if (cVar3 == '\0') {
        cVar3 = CPad::GetPad(0)->SniperZoomIn();
        if (cVar3 != '\0') goto LAB_0051bd69;
    } else {
    LAB_0051bd69:
        cVar3 = CPad::GetPad(0)->SniperZoomOut();
        if (cVar3 == '\0') {
            cVar3 = CPad::GetPad(0)->SniperZoomIn();
            if (cVar3 == '\0') goto LAB_0051bdd5;
            fVar2 = param_1->m_fFOV /
                    ((gTimeStep * (float)255.0 + (float)10000.0) / (float)10000.0);
        } else {
            fVar2 = ((gTimeStep * (float)255.0 + (float)10000.0) / (float)10000.0) * param_1->m_fFOV;
        }
        param_1->m_fFOV = fVar2;
    }
LAB_0051bdd5:
    gCamera.m_nBlurRed = 0xb4;
    gCamera.m_nBlurBlue = 0xb4;
    gCamera.m_nBlurGreen = 0xff;
    gCamera.m_nBlurAlpha = 1;
    gCamera.m_nMotionBlur = 0x78;
    if (70.0f < param_1->m_fFOV) {
        param_1->m_fFOV = 70.0f;
    }
    if (param_1->m_fFOV < (float)15.0) {
        this->m_fFOV = 15.0f;
    }
LAB_0051be3e:
    uVar5 = 0.05f;
    m_bResetStatics = 0;
    RwCameraSetNearClipPlane(gRwCamera, *(float*)&uVar5); // the draft's raw float bits
    return;
}

// 0x51be80
void CCam::Process_Editor(CVector*, float, float, float) {
    static float Speed; // 0xbfd35c

    CCam* param_1 = this;
    float fVar1;
    float fVar2;
    float fVar3;
    short sVar4;
    float fVar5;
    float fVar6;
    unsigned int uVar7;
    CPad* pPad;
    CPad* iVar9;
    CVector* pfVar10;
    CEntity* pEnt;
    int* piVar12;
    char local_124[252];
    float local_28;
    float local_24;
    float local_20;
    float local_1c;
    float local_18;
    float local_14;
    float local_10;
    float local_c;
    int local_8;

    if (m_bResetStatics != '\0') {
        local_14 = 796.0f;
        this->m_vecSource.x = 796.0f;
        local_c = 40.0f;
        local_10 = -937.0f;
        this->m_vecSource.y = -937.0f;
        param_1->m_vecSource.z = local_c;
        if (this->m_pCamTargetEntity != 0) {
            this->m_pCamTargetEntity->CleanUpOldReference((CEntity**)(&this->m_pCamTargetEntity));
        }
        this->m_pCamTargetEntity = 0;
    }
    uVar7 = 0.3f;
    m_bResetStatics = 0;
    RwCameraSetNearClipPlane(gRwCamera, *(float*)&uVar7); // the draft's raw float bits
    param_1->m_fFOV = 70.0f;
    pPad = CPad::GetPad(1);
    sVar4 = pPad->NewState.LeftStickX;
    iVar9 = CPad::GetPad(1);
    local_8 = (int)sVar4;
    pEnt = this->m_pCamTargetEntity;
    param_1->m_fVerticalAngle =
        ((float)(int)iVar9->NewState.LeftStickY * (float)0.01745329238474369) / (float)50.0 +
        param_1->m_fVerticalAngle;
    param_1->m_fHorizontalAngle =
        ((float)local_8 * (float)0.02617993950843811) / (float)19.0 + param_1->m_fHorizontalAngle;
    if (pEnt == 0) {
        local_14 = param_1->m_vecSource.x + 0.0;
        local_10 = param_1->m_vecSource.y + 0.0;
        local_c = param_1->m_vecSource.z + 0.0;
    } else {
        if (pEnt->m_matrix == 0) {
            pfVar10 = pEnt->m_placement.GetPos();
        } else {
            pfVar10 = &pEnt->m_matrix->pos;
        }
        local_14 = pfVar10->x;
        local_10 = pfVar10->y;
        local_c = pfVar10->z;
    }
    if ((float)1.5620696544647217 < param_1->m_fVerticalAngle) {
        this->m_fVerticalAngle = 1.5620697f;
    }
    if ((float)-1.5620696544647217 <= param_1->m_fVerticalAngle) {
        pPad = CPad::GetPad(1);
        if (pPad->NewState.ButtonSquare == 0) {
            pPad = CPad::GetPad(1);
            if (pPad->NewState.ButtonCross == 0) {
                Speed = 0.0;
                goto LAB_0051c075;
            }
            Speed = Speed - (float)0.1f;
        } else {
            Speed = Speed + (float)0.1f;
        }
    } else {
        this->m_fVerticalAngle = -1.5620697f;
    }
    if (Speed <= 70.0f) {
        if (Speed < -70.0f) {
            Speed = -70.0f;
        }
    } else {
        Speed = 70.0f;
    }
LAB_0051c075:
    pfVar10 = &param_1->m_vecSource;
    local_20 = local_14 - pfVar10->x;
    local_1c = local_10 - param_1->m_vecSource.y;
    local_18 = local_c - param_1->m_vecSource.z;
    param_1->m_vecFront.x = local_20;
    param_1->m_vecFront.y = local_1c;
    param_1->m_vecFront.z = local_18;
    (&param_1->m_vecFront)->Normalise();
    local_20 = Speed * param_1->m_vecFront.x;
    local_1c = param_1->m_vecFront.y * Speed;
    local_18 = Speed * param_1->m_vecFront.z;
    pfVar10->x = local_20 + pfVar10->x;
    param_1->m_vecSource.y = param_1->m_vecSource.y + local_1c;
    param_1->m_vecSource.z = param_1->m_vecSource.z + local_18;
    if (param_1->m_vecSource.z < (float)-450.0) {
        this->m_vecSource.z = -450.0f;
    }
    pPad = CPad::GetPad(1);
    if ((pPad->NewState.RightShoulder2 != 0) && (pPad->OldState.RightShoulder2 == 0)) {
        CVehicle* pVeh = FindPlayerVehicle(0xffffffff, 0);
        if (pVeh == 0) {
            local_28 = pfVar10->x;
            local_24 = this->m_vecSource.y;
            float local_z = this->m_vecSource.z;
            pEnt = gPlayerInfos[gPlayerIndex].m_ped;
            if (pEnt->m_matrix == 0) {
                pEnt->m_placement.x = local_28;
                pEnt->m_placement.y = local_24;
                pEnt->m_placement.z = local_z;
            } else {
                pEnt->m_matrix->pos.x = local_28;
                pEnt->m_matrix->pos.y = local_24;
                pEnt->m_matrix->pos.z = local_z;
            }
        } else {
            CVector tp = CVector(pfVar10->x, this->m_vecSource.y, this->m_vecSource.z);
            FindPlayerVehicle(0xffffffff, 0)->Teleport(tp, 0); // vtable slot 14 (+0x38)
        }
    }
    fVar6 = (float)50.0;
    fVar5 = (float)60.0;
    fVar3 = (float)115.0;
    if (fVar3 < pfVar10->x / fVar6 + fVar5) {
        fVar1 = pfVar10->x;
        do {
            fVar1 = fVar1 - 1.0;
        } while (fVar3 < fVar1 / fVar6 + fVar5);
        pfVar10->x = fVar1;
    }
    fVar1 = (float)5.0;
    if (pfVar10->x / fVar6 + fVar5 < fVar1) {
        fVar2 = pfVar10->x;
        do {
            fVar2 = fVar2 + 1.0;
        } while (fVar2 / fVar6 + fVar5 < fVar1);
        pfVar10->x = fVar2;
    }
    if (fVar3 < param_1->m_vecSource.y / fVar6 + fVar5) {
        fVar2 = param_1->m_vecSource.y;
        do {
            fVar2 = fVar2 - 1.0;
        } while (fVar3 < fVar2 / fVar6 + fVar5);
        param_1->m_vecSource.y = fVar2;
    }
    if (param_1->m_vecSource.y / fVar6 + fVar5 < fVar1) {
        fVar3 = param_1->m_vecSource.y;
        do {
            fVar3 = fVar3 + 1.0;
        } while (fVar3 / fVar6 + fVar5 < fVar1);
        param_1->m_vecSource.y = fVar3;
    }
    param_1->GetVectorsReadyForRW();
    pPad = CPad::GetPad(1);
    if (((pPad->NewState.ShockButtonL == 0) || (pPad->OldState.ShockButtonL != 0)) &&
        (gbBigWhiteDebugLightSwitchedOn != '\0')) {
        StoreShadowToBeRendered(2, gShadowTextures[5], pfVar10, 12.0f, 0, 0, -12.0f, 0x80, 0x80, 0x80, 0x80,
                           1000.0f, 0, 1.0f, 0, 0);
    }
    if (gHudOn != '\0') {
        _sprintf(local_124, "CamX: %0.3f CamY: %0.3f  CamZ:  %0.3f", (double)pfVar10->x,
                 (double)param_1->m_vecSource.y, (double)param_1->m_vecSource.z);
        _sprintf(local_124, "Frontx: %0.3f, Fronty: %0.3f, Frontz: %0.3f ",
                 (double)param_1->m_vecFront.x, (double)param_1->m_vecFront.y,
                 (double)param_1->m_vecFront.z);
        _sprintf(local_124, "LookAT: %0.3f, LookAT: %0.3f, LookAT: %0.3f ",
                 (double)(param_1->m_vecFront.x + pfVar10->x),
                 (double)(param_1->m_vecFront.y + param_1->m_vecSource.y),
                 (double)(param_1->m_vecSource.z + param_1->m_vecFront.z));
    }
    return;
}

// 0x51c3f0
void CCam::Process_FollowPedWithMouse(CVector* param_2, float param_3, float, float) {
    CCam* param_1 = this;
    float* pfVar1;
    float fVar2;
    float fVar3;
    bool bVar4;
    float fVar5;
    char cVar6;
    short sVar7;
    short sVar8;
    int iVar9;
    CVehicle* iVeh;
    CPad* iPad;
    CEntity* pHitEnt; // the entity ProcessLineOfSight stores (was float local_8)
    CEntity* pSphereHit; // TestSphereAgainstWorld's result (was int iVar10)
    CVector sphereCentre;
    double fVar11;
    double fVar12;
    CColPoint local_b4; // ProcessLineOfSight's col point (was a CVector: 12 bytes too small)
    float local_88;
    float local_84;
    float local_80;
    float local_7c;
    float local_78;
    float local_74;
    float local_70;
    float local_6c;
    float local_68;
    float local_64;
    float local_60;
    float local_5c;
    float local_58;
    float local_54;
    float local_50;
    float local_4c;
    float local_48;
    float local_44;
    float local_40;
    float local_3c;
    float local_38;
    float local_34;
    CVector local_30;
    CVector local_24;
    char local_15;
    CVector local_14;
    float local_8;
    float fVertDelta; // the pitch change of this frame (the draft kept it in param_2)

    this->m_fFOV = 70.0f;
    local_15 = '\0';
    if (this->m_pCamTargetEntity->m_type != 3) {
        return;
    }
    if (m_bResetStatics != '\0') {
        m_bRotating = 0;
        m_bCollisionChecksOn = 1;
        CPad::GetPad(0);
        ClearMouseStates();
        m_bResetStatics = 0;
    }
    iVeh = FindPlayerVehicle(0xffffffff, 0);
    if ((iVeh != 0) && (iVeh = FindPlayerVehicle(0xffffffff, 0), iVeh->m_nVehicleType == 6)) {
        local_15 = '\x01';
    }
    local_24.x = param_2->x;
    local_24.y = param_2->y;
    local_24.z = fTranslateCamUp + param_2->z;
    iPad = CPad::GetPad(0);
    if ((iPad->DisablePlayerControls & 0x20) == 0) {
        CPad::GetPad(0);
        local_14.y = gMouseCur.x;
        local_14.z = gMouseCur.y;
        if (((gMouseCur.x == 0.0) && (gMouseCur.y == 0.0)) ||
            (iPad = CPad::GetPad(0), iPad->DisablePlayerControls != 0)) {
            sVar7 = CPad::GetPad(0)->LookAroundLeftRight();
            sVar8 = CPad::GetPad(0)->LookAroundUpDown();
            local_34 = (float)(int)sVar8;
            fVar3 = param_1->m_fFOV / (float)80.0;
            local_14.z = gTimeStep * fVar3 * (float)0.0714285746216774 * fStickSens * (float)-(int)sVar7;
            fVertDelta = fVar3 * (float)0.04285714402794838 * local_34 * fStickSens * gTimeStep;
        } else {
            local_34 = local_14.z * (float)4.0;
            fVar3 = param_1->m_fFOV / (float)80.0;
            local_14.z = CCamera::m_fMouseAccelHorzntl * -local_14.y * (float)2.5 * fVar3;
            fVertDelta = CCamera::m_fMouseAccelVertical * local_34 * fVar3;
        }
    } else {
        local_14.x = param_1->m_vecSource.x - local_24.x;
        local_14.y = param_1->m_vecSource.y - local_24.y;
        local_14.z = param_1->m_vecSource.z - local_24.z;
        local_14.Normalise();
        if ((float)-0.8999999761581421 <= local_14.z) {
            fVar11 = atan2((double)local_14.y, (double)local_14.x);
            local_14.z = (float)fVar11;
        } else {
            local_14.z = param_3 + (float)3.1415927410125732;
        }
        local_14.z = local_14.z - param_1->m_fHorizontalAngle;
        fVertDelta = 0.0f;
    }
    if (((((gCamera.m_bFading != '\0') && (gCamera.m_nFadeInOutFlag == 1)) && (nFadeControlThreshhold < gFadeValue)) ||
         (200 < gFadeValue || (iPad = CPad::GetPad(0), (iPad->DisablePlayerControls & 0x20) != 0))) &&
        (fVertDelta = 0.05f,
         fDefaultAlphaOrient - (float)0.05000000074505806 <= param_1->m_fVerticalAngle)) {
        if (fDefaultAlphaOrient <= param_1->m_fVerticalAngle) {
            fVertDelta = -0.05f;
            if (param_1->m_fVerticalAngle <= fDefaultAlphaOrient + (float)0.05000000074505806) {
                if (param_1->m_fVerticalAngle <= fDefaultAlphaOrient) {
                    fVertDelta = 0.0f;
                } else {
                    fVertDelta = fDefaultAlphaOrient - this->m_fVerticalAngle;
                }
            }
        } else {
            fVertDelta = fDefaultAlphaOrient - this->m_fVerticalAngle;
        }
    }
    local_8 = param_1->m_fHorizontalAngle + local_14.z;
    param_1->m_fHorizontalAngle = local_8;
    fVar3 = param_1->m_fVerticalAngle + fVertDelta;
    param_1->m_fVerticalAngle = fVar3;
    if (local_8 <= (float)3.1415927410125732) {
        if ((float)-3.1415927410125732 <= local_8) goto LAB_0051c752;
        fVar2 = param_1->m_fHorizontalAngle + (float)6.2831854820251465;
    } else {
        fVar2 = local_8 - (float)6.2831854820251465;
    }
    param_1->m_fHorizontalAngle = fVar2;
LAB_0051c752:
    if (fVar3 <= (float)0.7853981852531433 + 0.0) {
        if (fVar3 < 0.0 - (float)PI) {
            param_1->m_fVerticalAngle = 0.0 - (float)PI;
        }
    } else {
        param_1->m_fVerticalAngle = (float)0.7853981852531433 + 0.0;
    }
    fVar3 = fBaseDist;
    if (param_1->m_fVerticalAngle <= 0.0) {
        fVar11 = cos(param_1->m_fVerticalAngle);
    } else {
        local_8 = param_1->m_fVerticalAngle * fFalloff;
        if ((float)1.5707963705062866 < local_8) {
            local_8 = (float)1.5707963705062866;
        }
        fVar11 = cos(local_8);
    }
    local_8 = (float)fVar11;
    fVar3 = local_8 * fAngleDist + fVar3;
    if (gCamera.m_bUseTransitionBeta == '\x01') {
        this->m_fHorizontalAngle = this->m_fTransitionBeta;
    }
    if (gCamera.m_bCamDirectlyBehind == '\x01') {
        param_1->m_fHorizontalAngle = gCamera.m_fPedOrientForBehindOrInFront + (float)3.1415927410125732;
    }
    if (gCamera.m_bCamDirectlyInFront == '\x01') {
        param_1->m_fHorizontalAngle = gCamera.m_fPedOrientForBehindOrInFront;
    }
    if (local_15 != '\0') {
        param_1->m_fHorizontalAngle = param_3;
    }
    fVar11 = cos(param_1->m_fVerticalAngle);
    fVar12 = cos(param_1->m_fHorizontalAngle);
    local_8 = (float)fVar12;
    local_14.x = -local_8 * (float)fVar11;
    fVar12 = sin(param_1->m_fHorizontalAngle);
    local_8 = (float)fVar12;
    local_14.y = -local_8 * (float)fVar11;
    fVar11 = sin(param_1->m_fVerticalAngle);
    param_1->m_vecFront.x = local_14.x;
    param_1->m_vecFront.y = local_14.y;
    param_1->m_vecFront.z = (float)fVar11;
    local_14.x = fVar3 * param_1->m_vecFront.x;
    local_14.y = fVar3 * param_1->m_vecFront.y;
    pfVar1 = &param_1->m_vecSource.x;
    local_8 = 0.0;
    local_14.z = fVar3 * param_1->m_vecFront.z;
    param_1->m_vecSource = local_24 - local_14;
    param_1->m_vecTargetCoorsForFudgeInter = local_24;
    gIgnoredEntity = this->m_pCamTargetEntity;
    cVar6 = (int)ProcessLineOfSight(&local_24, (CVector*)pfVar1, &local_b4, &pHitEnt, 1, 1, 1, 1, 0, 0, 1, 0);
    if (cVar6 != '\0') {
        CVector toHit = local_24 - local_b4.point;
        fVar5 = 0.6f;
        fVar2 = toHit.Magnitude();
        if (((pHitEnt->m_typeStatus & 7) != 3) || (fVar3 - fVar2 <= (float)0.4000000059604645)) {
            *pfVar1 = local_b4.point.x;
            param_1->m_vecSource.y = local_b4.point.y;
            param_1->m_vecSource.z = local_b4.point.z;
            if (fVar2 < fVar5) {
                fVar2 = fVar2 - (float)0.30000001192092896;
                if (fVar2 < (float)0.05000000074505806) {
                    fVar2 = (float)0.05000000074505806;
                }
                RwCameraSetNearClipPlane(gRwCamera, fVar2);
            }
        } else {
            cVar6 = (int)ProcessLineOfSight(&local_b4.point, (CVector*)pfVar1, &local_b4, &pHitEnt, 1, 1, 1, 1, 0, 0, 1, 0);
            if (cVar6 == '\0') {
                fVar3 = (fVar3 - fVar2) - (float)0.3499999940395355;
                if ((float)0.8999999761581421 < fVar3) {
                    fVar3 = (float)0.8999999761581421;
                }
                RwCameraSetNearClipPlane(gRwCamera, fVar3);
            } else {
                local_30.x = local_24.x - local_b4.point.x;
                local_30.y = local_24.y - local_b4.point.y;
                local_30.z = local_24.z - local_b4.point.z;
                fVar11 = (double)local_30.Magnitude();
                bVar4 = (float)fVar11 < 0.6f;
                *pfVar1 = local_b4.point.x;
                param_1->m_vecSource.y = local_b4.point.y;
                param_1->m_vecSource.z = local_b4.point.z;
                if (bVar4) {
                    fVar3 = (float)fVar11 - (float)0.30000001192092896;
                    if (fVar3 < (float)0.05000000074505806) {
                        fVar3 = (float)0.05000000074505806;
                    }
                    RwCameraSetNearClipPlane(gRwCamera, fVar3);
                }
            }
        }
    }
    iVar9 = 0;
    gIgnoredEntity = 0;
    fVar11 = (double)tan((float)(param_1->m_fFOV * (float)3.1415927410125732 / 180.0 * 0.5));
    fVar3 = gAspectRatio * (float)1.100000023841858 * (float)fVar11;
    local_34 = gRwCamera->nearPlane;
    local_14 = local_34 * param_1->m_vecFront + param_1->m_vecSource;
    sphereCentre = local_14;
    pSphereHit = TestSphereAgainstWorld(sphereCentre, local_34 * fVar3, 0, 1, 1, 0, 1, 0, 0);
    do {
        if (pSphereHit == 0) break;
        CVector hitDelta = gaTempSphereColPoints[0].point - param_1->m_vecSource;
        param_3 = hitDelta.x * param_1->m_vecFront.x + hitDelta.y * param_1->m_vecFront.y + hitDelta.z * param_1->m_vecFront.z;
        CVector perp = hitDelta - param_1->m_vecFront * param_3;
        param_3 = perp.Magnitude() / fVar3;
        local_14.z = param_3;
        if (local_34 < param_3) {
            local_14.z = local_34;
        }
        if ((float)0.1f <= local_14.z) {
            if (local_34 < param_3) {
                param_3 = local_34;
            }
        } else {
            param_3 = 0.1f;
        }
        if (param_3 < local_34) {
            RwCameraSetNearClipPlane(gRwCamera, param_3);
        }
        if ((float)0.1f == param_3) {
            CVector toTarget = local_24 - param_1->m_vecSource;
            param_1->m_vecSource = toTarget * (float)0.30000001192092896 + param_1->m_vecSource;
        }
        local_34 = gRwCamera->nearPlane;
        fVar11 = (double)tan((float)(param_1->m_fFOV * (float)3.1415927410125732 / 180.0 * 0.5));
        local_30 = local_34 * param_1->m_vecFront + param_1->m_vecSource;
        sphereCentre = local_30;
        pSphereHit = TestSphereAgainstWorld(sphereCentre,
                                    local_34 * (float)fVar11 * (float)1.100000023841858 * gAspectRatio, 0, 1, 1, 0, 1,
                                    0, 0);
        iVar9 = iVar9 + 1;
    } while (iVar9 < 6);
    local_30 = local_24 - param_1->m_vecSource;
    fVar3 = local_30.Magnitude();
    if (param_1->m_fDistance <= fVar3) {
        fVar11 = pow(0.9200000166893005, (double)gTimeStep);
        fVar2 = fVar3 * (1.0 - (float)fVar11) + param_1->m_fDistance * (float)fVar11;
        param_1->m_fDistance = fVar2;
        if ((float)0.05000000074505806 < fVar3) {
            local_30.z = 1.0 / fVar3;
            local_30 = (local_30.z * fVar2) * (param_1->m_vecSource - local_24);
            param_1->m_vecSource = local_30 + local_24;
        }
        fVar2 = fVar2 - fRangePlayerRadius;
        if (fVar2 < gRwCamera->nearPlane) {
            if (fVar2 <= (float)0.1f) {
                fVar2 = 0.1f;
            }
            RwCameraSetNearClipPlane(gRwCamera, fVar2);
        }
    } else {
        param_1->m_fDistance = fVar3;
    }
    gCamera.m_bCamDirectlyBehind = 0; // the original stores one word over both flags
    gCamera.m_bCamDirectlyInFront = 0;
    param_1->GetVectorsReadyForRW();
    if (((gCamera.m_bFading != '\0') && (gCamera.m_nFadeInOutFlag == 1)) && (0x80 < gFadeValue)) {
        fVar11 = atan2(-(double)param_1->m_vecFront.x, (double)param_1->m_vecFront.y);
        fVar3 = (float)fVar11;
        ((CPed*)gCamera.m_pFollowedEntity)->m_fCurrentRotation = fVar3;
        ((CPed*)gCamera.m_pFollowedEntity)->m_fAimingRotation = fVar3;
        if (gCamera.m_pFollowedEntity->m_matrix == 0) {
            gCamera.m_pFollowedEntity->m_placement.heading = fVar3;
        } else {
            gCamera.m_pFollowedEntity->m_matrix->SetRotateZOnly(fVar3);
        }
        if (gCamera.m_pFollowedEntity->m_rwObject != 0) {
            RwMatrix* rwMat = &gCamera.m_pFollowedEntity->m_rwObject->parent->modelling;
            if (gCamera.m_pFollowedEntity->m_matrix != 0) {
                gCamera.m_pFollowedEntity->m_matrix->UpdateRwMatrix(rwMat);
                return;
            }
            gCamera.m_pFollowedEntity->m_placement.UpdateRwMatrix(rwMat);
        }
    }
    return;
}

// 0x51d100
void CCam::Process_M16_1stPerson(CVector* param_2_v, float, float, float) {
    static float alphaLimHeliCam = 1.2f; // 0x93f3d8
    static float M16_1STPERSON_STICK_RATE_DOWN = 0.5f; // 0x93f3dc
    static float M16_1STPERSON_STICK_RATE_UP = 0.8f; // 0x93f3e0
    static float TargetFOV; // 0xbfd360
    static char FailedTestTwelveFramesAgo; // 0xbfd36c

    CCam* param_1 = this;
    float fVar1;
    float fVar2;
    float fVar3;
    bool bVar4;
    float fVar5;
    char cVar6;
    char cVar7;
    short sVar8;
    int iBumpTime;
    int mouseKey8;
    int mouseKey9;
    CPed* ped;
    CEntity* att;
    CMatrixLink* mat;
    CAutomobile* heli;
    CPad* pad;
    RwMatrix* rwm;
    float fTmp2;
    float* pfVar11;
    double fVar12;
    double fVar13;
    unsigned int uVar14;
    CVector local_44;
    CVector local_38;
    float local_2c;
    float local_28;
    float local_24;
    float local_20;
    float local_1c;
    float local_18;
    float local_14;
    float local_10;
    float local_c;
    char local_5;

    if (this->m_pCamTargetEntity->m_type != 3) {
        return;
    }
    local_28 = 1.0471976f;
    cVar7 = '\0';
    local_2c = 1.4922565f;
    local_5 = '\0';
    local_24 = 0.1f;
    local_10 = 0.3f;
    cVar6 = (int)((CPed*)this->m_pCamTargetEntity)->IsPlayer();
    if ((cVar6 != '\0') && (((CPhysical*)this->m_pCamTargetEntity)->m_attachedTo != 0)) {
        local_5 = '\x01';
        cVar7 = '\x01';
    }
    fVar2 = (float)1.5707963705062866;
    local_44.x = param_2_v->x;
    local_44.y = param_2_v->y;
    local_44.z = param_2_v->z;
    if (m_bResetStatics != '\0') {
        fVar1 = gCameraHeadingWhenPlayerIsAttached;
        if ((gUseMouse3rdPerson == '\0') || (((CPed*)this->m_pCamTargetEntity)->m_pTargetedObject != 0)) {
            if (cVar7 == '\0') {
                fVar1 = ((CPed*)this->m_pCamTargetEntity)->m_fCurrentRotation - fVar2;
            }
        LAB_0051d1ca:
            param_1->m_fHorizontalAngle = fVar1;
            this->m_fVerticalAngle = 0.0f;
        } else if (cVar7 != '\0') goto LAB_0051d1ca;
        fVar1 = ((CPed*)this->m_pCamTargetEntity)->m_fCurrentRotation;
        m_bResetStatics = 0;
        FailedTestTwelveFramesAgo = '\0';
        m_bCollisionChecksOn = 1;
        param_1->m_fInitialPlayerOrientation = fVar1 - fVar2;
        gM16ResetOnlyFloat2 = 0;
        gM16ResetOnlyFloat1 = 0;
        this->m_fFOVSpeed = 0.0f;
        TargetFOV = param_1->m_fFOV;
        this->m_fAlphaSpeed = 0.0f;
        this->m_fBetaSpeed = 0.0f;
    }
    if ((GetMode() == 7) || (GetMode() == 0x2e)) {
        bVar4 = false;
        mouseKey8 = gControls.GetMouseBindingKey(8);
        mouseKey9 = gControls.GetMouseBindingKey(9);
        CPad::GetPad(0);
        if (((0.0 < gMouseCur.z) && (mouseKey9 == 4)) ||
            ((intptr_t)CPad::GetPad(0), gMouseCur.z < 0.0 && (mouseKey9 == 5))) {
            CPad::GetPad(0);
            TargetFOV =
                ((ABS(gMouseCur.z) * (float)7.0 + (float)10000.0) / (float)10000.0) * TargetFOV;
        LAB_0051d341:
            bVar4 = true;
        } else {
            CPad::GetPad(0);
            if (((0.0 < gMouseCur.z) && (mouseKey8 == 4)) ||
                ((intptr_t)CPad::GetPad(0), gMouseCur.z < 0.0 && (mouseKey8 == 5))) {
                CPad::GetPad(0);
                TargetFOV =
                    TargetFOV /
                    ((ABS(gMouseCur.z) * (float)7.0 + (float)10000.0) /
                     (float)10000.0);
                goto LAB_0051d341;
            }
        }
        cVar7 = CPad::GetPad(0)->SniperZoomOut();
        if ((cVar7 == '\0') || bVar4) {
            cVar7 = CPad::GetPad(0)->SniperZoomIn();
            fVar2 = TargetFOV;
            if ((cVar7 != '\0') && (!bVar4)) {
                fVar2 = param_1->m_fFOV /
                        ((gTimeStep * (float)255.0 + (float)10000.0) /
                         (float)10000.0);
                goto LAB_0051d3c2;
            }
            if (ABS(TargetFOV - param_1->m_fFOV) <= 0.5f) {
                this->m_fFOVSpeed = 0.0f;
            } else {
                WellBufferMe(TargetFOV, (&param_1->m_fFOV), &param_1->m_fFOVSpeed, 0.5f, 0.25f, 0);
                fVar2 = TargetFOV;
            }
        } else {
            fVar2 = ((gTimeStep * (float)255.0 + (float)10000.0) / (float)10000.0) * param_1->m_fFOV;
        LAB_0051d3c2:
            param_1->m_fFOV = fVar2;
            this->m_fFOVSpeed = 0.0f;
            TargetFOV = param_1->m_fFOV;
            fVar2 = TargetFOV;
        }
        fVar1 = 70.0f;
        pfVar11 = &param_1->m_fFOV;
        if (70.0f < *pfVar11) {
            *pfVar11 = 70.0f;
        }
        fVar3 = 3.0f;
        if (fVar2 <= fVar1) {
            if (GetMode() == 0x2e) {
                if (*pfVar11 < 3.0f) {
                    *pfVar11 = 3.0f;
                }
                if (fVar2 < fVar3) {
                    TargetFOV = fVar3;
                }
            } else {
                fVar1 = (float)15.0;
                if (*pfVar11 < fVar1) {
                    *pfVar11 = 15.0f;
                }
                if (fVar2 < fVar1) {
                    TargetFOV = 15.0f;
                }
            }
        } else {
            TargetFOV = fVar1;
        }
        gCamera.m_nBlurRed = 0xb4;
        gCamera.m_nBlurGreen = 0xff;
        gCamera.m_nBlurBlue = 0xb4;
        gCamera.m_nBlurAlpha = 1;
        gCamera.m_nMotionBlur = 0x78;
        cVar7 = local_5;
    } else {
        param_1->m_fFOV = 70.0f;
    }
    pfVar11 = &param_1->m_fFOV;
    if ((cVar7 != '\0') && (gCameraHeadingStepWhenPlayerIsAttached > 0.0)) {
        fVar2 = param_1->m_fHorizontalAngle - gCameraHeadingWhenPlayerIsAttached;
        if (fVar2 < 0.0) {
            fVar2 = fVar2 + (float)6.2831854820251465;
        }
        fVar1 = (float)6.2831854820251465 - fVar2;
        if (fVar2 < gCameraHeadingStepWhenPlayerIsAttached) {
            param_1->m_fHorizontalAngle = gCameraHeadingWhenPlayerIsAttached;
            gCameraHeadingStepWhenPlayerIsAttached = 0.0;
        } else if (fVar1 < gCameraHeadingStepWhenPlayerIsAttached) {
            param_1->m_fHorizontalAngle = gCameraHeadingWhenPlayerIsAttached;
            gCameraHeadingStepWhenPlayerIsAttached = 0.0;
        } else if (fVar2 <= fVar1) {
            param_1->m_fHorizontalAngle = param_1->m_fHorizontalAngle - gCameraHeadingStepWhenPlayerIsAttached;
        } else {
            param_1->m_fHorizontalAngle = gCameraHeadingStepWhenPlayerIsAttached + param_1->m_fHorizontalAngle;
        }
    }
    CPad::GetPad(0);
    local_1c = gMouseCur.x;
    local_18 = gMouseCur.y;
    if ((gMouseCur.x == 0.0) && (gMouseCur.y == 0.0)) {
        sVar8 = CPad::GetPad(0)->FirstPersonAimLeftRight((CPed*)this->m_pCamTargetEntity);
        fVar2 = (float)-(int)sVar8;
        sVar8 = CPad::GetPad(0)->FirstPersonAimUpDown((CPed*)this->m_pCamTargetEntity);
        fVar1 = (float)(int)sVar8;
        if (cVar7 == '\0') {
            local_18 = 1.0;
            local_c = 1.0;
            if (fVar2 < 0.0) {
                local_18 = -1.0f;
            }
            if (fVar1 < 0.0) {
                local_c = -1.0f;
            }
            fVar3 = (*pfVar11 / (float)80.0) * (float)0.05714285746216774 *
                    ((fVar2 * (fVar2 / (float)100.0)) / (float)100.0) * local_18;
            local_c = (*pfVar11 / (float)80.0) * (float)0.0714285746216774 *
                      ((fVar1 * (fVar1 / (float)150.0)) / (float)150.0) * local_c;
        } else {
            fVar3 = fVar2 * (float)0.0078125;
            fVar3 = (*pfVar11 / (float)80.0) * (float)0.03999999910593033 * fVar3 * ABS(fVar3);
            fVar5 = fVar1 * (float)0.0078125;
            local_c = (*pfVar11 / (float)80.0) * (float)0.034285712987184525 * fVar5 * ABS(fVar5);
        }
        local_c = gTimeStep * local_c;
        fTmp2 = gTimeStep * fVar3;
        local_14 = M16_1STPERSON_STICK_RATE_UP;
        local_18 = ABS(fVar2);
        if ((local_18 < 2.0f) && (local_18 = ABS(fVar1), local_18 < 2.0f)) {
            local_14 = M16_1STPERSON_STICK_RATE_DOWN;
        }
        fVar12 = (double)(float)pow((double)local_14, (double)gTimeStep); // base picked above, exponent = the frame time
        local_18 = (float)fVar12;
        fTmp2 = fTmp2 * (1.0 - local_18) + local_18 * param_1->m_fBetaSpeed;
        this->m_fBetaSpeed = fTmp2;
        local_c = param_1->m_fAlphaSpeed * local_18 + local_c * (1.0 - local_18);
        param_1->m_fAlphaSpeed = local_c;
        local_14 = local_18;
    } else {
        fTmp2 = -gMouseCur.x * (float)3.0;
        local_14 = gMouseCur.y * (float)3.0;
        pad = CPad::GetPad(0);
        if ((pad->DisablePlayerControls != 0) ||
            (pad = CPad::GetPad(0), pad->JustOutOfFrontEnd != '\0' || (gTimeStep <= 0.0))) {
            fTmp2 = 0.0f;
            local_14 = 0.0;
        }
        fTmp2 = CCamera::m_fMouseAccelHorzntl * fTmp2 * (*pfVar11 / (float)80.0);
        local_c = CCamera::m_fMouseAccelVertical * local_14 * (*pfVar11 / (float)80.0);
        this->m_fAlphaSpeed = 0.0f;
        this->m_fBetaSpeed = 0.0f;
    }
    fVar2 = fTmp2 + param_1->m_fHorizontalAngle;
    param_1->m_fHorizontalAngle = fVar2;
    fVar1 = local_c + param_1->m_fVerticalAngle;
    param_1->m_fVerticalAngle = fVar1;
    if (fVar2 <= (float)3.1415927410125732) {
        if (fVar2 < (float)-3.1415927410125732) {
            fVar2 = param_1->m_fHorizontalAngle + (float)6.2831854820251465;
            goto LAB_0051d8e5;
        }
    } else {
        fVar2 = fVar2 - (float)6.2831854820251465;
    LAB_0051d8e5:
        param_1->m_fHorizontalAngle = fVar2;
    }
    iBumpTime = this->m_nCamBumpedTime;
    if (0 < iBumpTime) {
        fVar2 = (float)(int)(gTimeMs - iBumpTime);
        if ((int)(gTimeMs - iBumpTime) < 0) {
            fVar2 = fVar2 + 4294967300.0f;
        }
        local_18 = (fVar2 / CAM_BUMPED_SWING_PERIOD) * (float)6.2831854820251465;
        fVar12 = cos(local_18);
        local_18 = (float)fVar12;
        param_1->m_fHorizontalAngle =
            local_18 * CAM_BUMPED_MOVE_MULT * param_1->m_fCamBumpedHorz + param_1->m_fHorizontalAngle;
        param_1->m_fVerticalAngle = local_18 * CAM_BUMPED_MOVE_MULT * param_1->m_fCamBumpedVert + fVar1;
        fVar12 = pow((double)CAM_BUMPED_DAMP_RATE, (double)gTimeStep);
        param_1->m_fCamBumpedHorz = (float)fVar12 * param_1->m_fCamBumpedHorz;
        fVar12 = pow((double)CAM_BUMPED_DAMP_RATE, (double)gTimeStep);
        param_1->m_fCamBumpedVert = (float)fVar12 * param_1->m_fCamBumpedVert;
        if ((unsigned int)(iBumpTime + CAM_BUMPED_END_TIME) < gTimeMs) {
            this->m_nCamBumpedTime = 0;
        }
    }
    ped = (CPed*)this->m_pCamTargetEntity;
    if ((ped->m_nPedFlags & 0x4000000) != 0) {
        local_10 = 0.8f;
    }
    if (local_5 == '\0') {
        if (param_1->m_fVerticalAngle <= 1.0471976f) {
            if (param_1->m_fVerticalAngle < -1.4922565f) {
                param_1->m_fVerticalAngle = -1.4922565f;
            }
        } else {
            param_1->m_fVerticalAngle = 1.0471976f;
        }
        if (ped->m_rwObject != 0) {
            rwm = &ped->m_rwObject->parent->modelling;
            if (ped->m_matrix == 0) {
                ped->m_placement.UpdateRwMatrix(rwm);
            } else {
                ped->m_matrix->UpdateRwMatrix(rwm);
            }
        }
        ped->UpdateRwFrame();
        ped->UpdateRpHAnim();
        local_38.x = 0.0;
        local_38.y = 0.0;
        local_38.z = 0.0;
        ((CPed*)this->m_pCamTargetEntity)->GetBonePosition(&local_38, 5, 1);
        ped = (CPed*)this->m_pCamTargetEntity;
        pfVar11 = &param_1->m_vecSource.x;
        *pfVar11 = local_38.x;
        param_1->m_vecSource.y = local_38.y;
        param_1->m_vecSource.z = local_38.z;
        param_1->m_vecSource.z = param_1->m_vecSource.z + (float)0.1f;
        if ((ped->m_nPedFlags & 0x4000000) == 0) {
            if (ped->m_matrix == 0) {
                ped->AllocateMatrix();
                ped->m_placement.UpdateMatrix(ped->m_matrix);
            }
            ped = (CPed*)this->m_pCamTargetEntity;
            *pfVar11 = *pfVar11 - ped->m_matrix->up.x * local_10;
            if (ped->m_matrix == 0) {
                ped->AllocateMatrix();
                ped->m_placement.UpdateMatrix(ped->m_matrix);
            }
            param_1->m_vecSource.y =
                param_1->m_vecSource.y - ped->m_matrix->up.y * local_10;
        } else {
            if (ped->m_matrix == 0) {
                ped->AllocateMatrix();
                ped->m_placement.UpdateMatrix(ped->m_matrix);
            }
            ped = (CPed*)this->m_pCamTargetEntity;
            *pfVar11 = *pfVar11 - ped->m_matrix->up.x * fDuckingBackOffset;
            if (ped->m_matrix == 0) {
                ped->AllocateMatrix();
                ped->m_placement.UpdateMatrix(ped->m_matrix);
            }
            ped = (CPed*)this->m_pCamTargetEntity;
            param_1->m_vecSource.y =
                param_1->m_vecSource.y - ped->m_matrix->up.y * fDuckingBackOffset;
            if (ped->m_matrix == 0) {
                ped->AllocateMatrix();
                ped->m_placement.UpdateMatrix(ped->m_matrix);
            }
            ped = (CPed*)this->m_pCamTargetEntity;
            *pfVar11 = *pfVar11 - ped->m_matrix->right.x * fDuckingRightOffset;
            if (ped->m_matrix == 0) {
                ped->AllocateMatrix();
                ped->m_placement.UpdateMatrix(ped->m_matrix);
            }
            param_1->m_vecSource.y =
                param_1->m_vecSource.y - ped->m_matrix->right.y * fDuckingRightOffset;
        }
    } else {
        switch ((unsigned short)ped->m_attachType) {
            default:
                att = ped->m_attachedTo;
                if (att->m_matrix == 0) {
                    att->AllocateMatrix();
                    att->m_placement.UpdateMatrix(att->m_matrix);
                }
                if (att->m_matrix->up.z <= (float)1.0) {
                    att = ped->m_attachedTo;
                    if (att->m_matrix == 0) {
                        att->AllocateMatrix();
                        att->m_placement.UpdateMatrix(att->m_matrix);
                    }
                    fVar2 = att->m_matrix->up.z;
                } else {
                    fVar2 = 1.0;
                }
                if ((float)-1.0 <= fVar2) {
                    att = ped->m_attachedTo;
                    if (att->m_matrix == 0) {
                        att->AllocateMatrix();
                        att->m_placement.UpdateMatrix(att->m_matrix);
                    }
                    if (att->m_matrix->up.z <= (float)1.0) {
                        fVar2 = ped->m_attachedTo->GetMatrix()->up.z;
                    } else {
                        fVar2 = 1.0;
                    }
                } else {
                    fVar2 = -1.0f;
                }
                fVar12 = asin(fVar2);
                local_18 = (float)fVar12;
                if (ped->m_attachedTo->m_matrix == 0) {
                    fVar2 = ped->m_attachedTo->m_placement.heading;
                } else {
                    fVar12 = atan2(-(double)ped->m_attachedTo->m_matrix->up.x, (double)ped->m_attachedTo->m_matrix->up.y);
                    fVar2 = (float)fVar12;
                }
                fVar12 = (double)fVar2 - 1.5707963705062866;
                break;
            case 1:
                mat = ped->m_attachedTo->GetMatrix();
                if (-mat->right.z <= (float)1.0) {
                    mat = ped->m_attachedTo->GetMatrix();
                    fVar2 = -mat->right.z;
                } else {
                    fVar2 = 1.0;
                }
                if ((float)-1.0 <= fVar2) {
                    mat = ped->m_attachedTo->GetMatrix();
                    if (-mat->right.z <= (float)1.0) {
                        fVar2 = -ped->m_attachedTo->GetMatrix()->right.z;
                    } else {
                        fVar2 = 1.0;
                    }
                } else {
                    fVar2 = -1.0f;
                }
                fVar12 = asin(fVar2);
                local_18 = (float)fVar12;
                fVar12 = (double)ped->m_attachedTo->GetHeading();
                break;
            case 2:
                mat = ped->m_attachedTo->GetMatrix();
                if (-mat->up.z <= (float)1.0) {
                    mat = ped->m_attachedTo->GetMatrix();
                    fVar2 = -mat->up.z;
                } else {
                    fVar2 = 1.0;
                }
                if ((float)-1.0 <= fVar2) {
                    mat = ped->m_attachedTo->GetMatrix();
                    if (-mat->up.z <= (float)1.0) {
                        fVar2 = -ped->m_attachedTo->GetMatrix()->up.z;
                    } else {
                        fVar2 = 1.0;
                    }
                } else {
                    fVar2 = -1.0f;
                }
                fVar12 = asin(fVar2);
                local_18 = (float)fVar12;
                fVar12 = (double)ped->m_attachedTo->GetHeading();
                fVar12 = fVar12 + 1.5707963705062866;
                break;
            case 3:
                mat = ped->m_attachedTo->GetMatrix();
                if (mat->right.z <= (float)1.0) {
                    mat = ped->m_attachedTo->GetMatrix();
                    fVar2 = mat->right.z;
                } else {
                    fVar2 = 1.0;
                }
                if ((float)-1.0 <= fVar2) {
                    mat = ped->m_attachedTo->GetMatrix();
                    if (mat->right.z <= (float)1.0) {
                        fVar2 = ped->m_attachedTo->GetMatrix()->right.z;
                    } else {
                        fVar2 = 1.0;
                    }
                } else {
                    fVar2 = -1.0f;
                }
                fVar12 = asin(fVar2);
                local_18 = (float)fVar12;
                fVar12 = (double)ped->m_attachedTo->GetHeading();
                fVar12 = fVar12 - 3.1415927410125732;
        }
        local_c = (float)fVar12;
        ped->PositionOnAttachedEntity();
        if (ped->m_rwObject != 0) {
            rwm = &ped->m_rwObject->parent->modelling;
            if (ped->m_matrix == 0) {
                ped->m_placement.UpdateRwMatrix(rwm);
            } else {
                ped->m_matrix->UpdateRwMatrix(rwm);
            }
        }
        this->m_pCamTargetEntity->UpdateRwFrame();
        this->m_pCamTargetEntity->UpdateRpHAnim();
        local_38.x = 0.0;
        local_38.y = 0.0;
        local_38.z = 0.0;
        if (((ped->m_attachedTo->m_typeStatus & 7) == 2) &&
            (((CVehicle*)ped->m_attachedTo)->m_nVehicleType == 9)) {
            local_24 = 0.0;
            local_10 = 0.0;
            ((CPed*)this->m_pCamTargetEntity)->GetBonePosition(&local_38, 5, 1);
            local_28 = ped->m_attachPitchRange;
            local_2c = ped->m_attachPitchRange;
        } else {
            ((CPed*)this->m_pCamTargetEntity)->GetBonePosition(&local_38, 5, 1);
        }
        pfVar11 = &param_1->m_vecSource.x;
        *pfVar11 = local_38.x;
        param_1->m_vecSource.y = local_38.y;
        param_1->m_vecSource.z = local_38.z;
        ped = (CPed*)this->m_pCamTargetEntity;
        if (ped->m_matrix == 0) {
            ped->AllocateMatrix();
            ped->m_placement.UpdateMatrix(ped->m_matrix);
        }
        mat = ped->m_matrix;
        fVar2 = mat->at.y;
        fVar1 = mat->at.z;
        *pfVar11 = *pfVar11 + local_24 * mat->at.x;
        param_1->m_vecSource.y = fVar2 * local_24 + param_1->m_vecSource.y;
        param_1->m_vecSource.z = local_24 * fVar1 + param_1->m_vecSource.z;
        ped = (CPed*)this->m_pCamTargetEntity;
        if (ped->m_matrix == 0) {
            ped->AllocateMatrix();
            ped->m_placement.UpdateMatrix(ped->m_matrix);
        }
        mat = ped->m_matrix;
        fVar2 = mat->up.y;
        fVar1 = mat->up.z;
        *pfVar11 = *pfVar11 - local_10 * mat->up.x;
        param_1->m_vecSource.y = param_1->m_vecSource.y - fVar2 * local_10;
        param_1->m_vecSource.z = param_1->m_vecSource.z - local_10 * fVar1;
        fVar2 = ped->m_attachHeadingRange * (float)0.75;
        local_14 = ped->m_attachHeadingRange * (float)0.25;
        fVar1 = local_c - param_1->m_fHorizontalAngle;
        if (fVar1 <= (float)3.1415927410125732) {
            if (fVar1 < (float)-3.1415927410125732) {
                local_c = local_c + (float)6.2831854820251465;
            }
        } else {
            local_c = local_c - (float)6.2831854820251465;
        }
        att = ped->m_attachedTo;
        heli = 0;
        if (((att->m_typeStatus & 7) == 2) && (((CVehicle*)att)->m_nVehicleSubType == 3)) {
            heli = (CAutomobile*)att;
        }
        local_c = local_c - param_1->m_fHorizontalAngle;
        if (local_c <= fVar2) {
            if (local_c < -fVar2) {
                local_c = fVar2 + local_c;
                local_10 = ABS(local_c);
                fTmp2 = local_10 * (float)0.05000000074505806 * gTimeStep;
                if (local_14 + fTmp2 < local_10) {
                    fTmp2 = local_10 - local_14;
                }
                if ((heli != 0) && (heli->m_fForcedOrientation > 0.0)) {
                    local_24 = heli->m_fForcedOrientation - local_c * (float)0.1f * gTimeStep;
                    heli->SetHeliOrientation(local_24);
                }
                goto LAB_0051dff6;
            }
        } else {
            local_c = local_c - fVar2;
            local_10 = ABS(local_c);
            fTmp2 = local_10 * (float)0.05000000074505806 * gTimeStep;
            if (local_14 + fTmp2 < local_10) {
                fTmp2 = local_10 - local_14;
            }
            if ((heli != 0) && (heli->m_fForcedOrientation > 0.0)) {
                local_24 = heli->m_fForcedOrientation - local_c * (float)0.1f * gTimeStep;
                heli->SetHeliOrientation(local_24);
            }
        LAB_0051dff6:
            if (local_c != 0.0) {
                if (0.0 <= local_c) {
                    param_1->m_fHorizontalAngle = fTmp2 + param_1->m_fHorizontalAngle;
                } else {
                    param_1->m_fHorizontalAngle = param_1->m_fHorizontalAngle - fTmp2;
                }
            }
        }
        local_10 = (float)0.75;
        fVar2 = local_28 * local_10;
        local_14 = (float)0.25;
        fVar1 = local_28 * local_14;
        if ((local_18 + fVar2 < param_1->m_fVerticalAngle) &&
            (local_c = local_18 - param_1->m_fVerticalAngle, local_c < -fVar2)) {
            local_c = local_c + fVar2;
            fVar2 = ABS(local_c);
            fVar3 = fVar2 * gTimeStep * (float)0.05000000074505806;
            if (fVar2 <= fVar1 + fVar3) {
                param_1->m_fVerticalAngle = param_1->m_fVerticalAngle - fVar3;
            } else {
                param_1->m_fVerticalAngle = param_1->m_fVerticalAngle - (fVar2 - fVar1);
            }
        }
        local_10 = local_2c * local_10;
        local_14 = local_2c * local_14;
        if ((param_1->m_fVerticalAngle < local_18 - local_10) &&
            (local_c = local_18 - param_1->m_fVerticalAngle, local_10 < local_c)) {
            local_c = local_c - local_10;
            local_10 = ABS(local_c);
            fVar2 = local_10 * gTimeStep * (float)0.05000000074505806;
            if (local_10 <= local_14 + fVar2) {
                param_1->m_fVerticalAngle = fVar2 + param_1->m_fVerticalAngle;
            } else {
                param_1->m_fVerticalAngle = (local_10 - local_14) + param_1->m_fVerticalAngle;
            }
        }
    }
    pfVar11 = &param_1->m_vecSource.x;
    if (-alphaLimHeliCam <= param_1->m_fVerticalAngle) {
        if (alphaLimHeliCam < param_1->m_fVerticalAngle) {
            param_1->m_fVerticalAngle = alphaLimHeliCam;
        }
    } else {
        param_1->m_fVerticalAngle = -alphaLimHeliCam;
    }
    fVar12 = cos(param_1->m_fVerticalAngle);
    fVar13 = cos(param_1->m_fHorizontalAngle);
    local_2c = (float)fVar13;
    fVar2 = -local_2c;
    fVar13 = sin(param_1->m_fHorizontalAngle);
    local_2c = (float)fVar13;
    fVar1 = -local_2c;
    fVar13 = sin(param_1->m_fVerticalAngle);
    param_1->m_vecFront.x = fVar2 * (float)fVar12;
    param_1->m_vecFront.y = fVar1 * (float)fVar12;
    param_1->m_vecFront.z = (float)fVar13;
    fVar2 = (float)3.0;
    local_44.x = *pfVar11 + param_1->m_vecFront.x * fVar2;
    local_44.y = param_1->m_vecFront.y * fVar2 + param_1->m_vecSource.y;
    local_44.z = fVar2 * param_1->m_vecFront.z + param_1->m_vecSource.z;
    fVar2 = (float)0.4000000059604645;
    *pfVar11 = *pfVar11 + param_1->m_vecFront.x * fVar2;
    param_1->m_vecSource.y = param_1->m_vecFront.y * fVar2 + param_1->m_vecSource.y;
    param_1->m_vecSource.z = fVar2 * param_1->m_vecFront.z + param_1->m_vecSource.z;
    local_38.x = local_44.x;
    local_38.y = local_44.y;
    local_38.z = local_44.z;
    if (m_bCollisionChecksOn == '\x01') {
        cVar7 = (int)IsLineOfSightClear(&local_44, (CVector*)pfVar11, 1, 1, 0, 1, 0, 1, 1);
        if (cVar7 == '\0') {
            RwCameraSetNearClipPlane(gRwCamera, 0.3f);
            FailedTestTwelveFramesAgo = '\x01';
            goto LAB_0051e7a1;
        }
        local_2c = param_1->m_fHorizontalAngle + (float)0.6108652949333191;
        local_14 = param_1->m_fVerticalAngle - (float)0.3490658700466156;
        fVar12 = cos(local_14);
        fVar13 = cos(local_2c);
        local_28 = (float)fVar13;
        fVar2 = local_28 * (float)fVar12;
        fVar13 = sin(local_2c);
        local_2c = (float)fVar13;
        fVar1 = local_2c * (float)fVar12;
        fVar12 = sin(local_14);
        fVar3 = (float)3.0;
        local_38.x = *pfVar11 + fVar2 * fVar3;
        local_38.y = fVar1 * fVar3 + param_1->m_vecSource.y;
        local_38.z = fVar3 * (float)fVar12 + param_1->m_vecSource.z;
        cVar7 = (int)IsLineOfSightClear(&local_38, (CVector*)pfVar11, 1, 1, 0, 1, 0, 1, 1);
        if (cVar7 == '\0') {
            RwCameraSetNearClipPlane(gRwCamera, 0.3f);
            FailedTestTwelveFramesAgo = '\x01';
            goto LAB_0051e7a1;
        }
        local_2c = param_1->m_fHorizontalAngle - (float)0.6108652949333191;
        local_14 = param_1->m_fVerticalAngle - (float)0.3490658700466156;
        fVar12 = cos(local_14);
        fVar13 = cos(local_2c);
        local_28 = (float)fVar13;
        fVar2 = local_28 * (float)fVar12;
        fVar13 = sin(local_2c);
        local_2c = (float)fVar13;
        fVar1 = local_2c * (float)fVar12;
        fVar12 = sin(local_14);
        local_18 = (float)3.0;
        local_20 = fVar2 * local_18;
        local_1c = fVar1 * local_18;
        local_18 = local_18 * (float)fVar12;
        local_38.x = local_20 + *pfVar11;
        local_38.y = local_1c + param_1->m_vecSource.y;
        local_38.z = local_18 + param_1->m_vecSource.z;
        cVar7 = (int)IsLineOfSightClear(&local_38, (CVector*)pfVar11, 1, 1, 0, 1, 0, 1, 1);
        if (cVar7 == '\0') {
            RwCameraSetNearClipPlane(gRwCamera, 0.3f);
            FailedTestTwelveFramesAgo = '\x01';
            goto LAB_0051e7a1;
        }
        FailedTestTwelveFramesAgo = '\0';
    } else if (FailedTestTwelveFramesAgo != '\0') goto LAB_0051e7a1;
    if (GetMode() == 0x2e) {
        fVar2 = 15.0f;
        if (param_1->m_fFOV <= (float)15.0) {
            fVar2 = param_1->m_fFOV;
        }
        RwCameraSetNearClipPlane(gRwCamera,
                           (((float)15.0 - fVar2) * (float)0.15000000596046448 + (float)1.0) *
                               (float)0.30000001192092896);
    }
LAB_0051e7a1:
    fVar2 = (float)0.4000000059604645;
    *pfVar11 = *pfVar11 - param_1->m_vecFront.x * fVar2;
    param_1->m_vecSource.y = param_1->m_vecSource.y - param_1->m_vecFront.y * fVar2;
    param_1->m_vecSource.z = param_1->m_vecSource.z - fVar2 * param_1->m_vecFront.z;
    param_1->GetVectorsReadyForRW();
    fVar12 = atan2(-(double)param_1->m_vecFront.x, (double)param_1->m_vecFront.y);
    ((CPed*)gCamera.m_pFollowedEntity)->m_fCurrentRotation = (float)fVar12;
    ((CPed*)gCamera.m_pFollowedEntity)->m_fAimingRotation = (float)fVar12;
    return;
}

// 0x51e840
void CCam::Process_Rocket(CVector*, float, float, float, char in_stack_00000014) { // ret 0x14: only the fifth arg is read
    static float rocketNearClip = 0.15f; // 0x93f3e4
    static unsigned int FailedTestTwelveFramesAgo; // 0xbfd378 TODO: byte store at 0x51e8ac

    CCam* param_1 = this;
    unsigned char bVar1;
    CPed* iVar2;
    unsigned int uVar3;
    float fVar4;
    unsigned char bVar5;
    short sVar6;
    CPlayerPed* iVar7;
    CEntity* iVar8;
    RwMatrix* pRwMatrix;
    CPlayerPedData* pPlayerData;
    CVector* pPosPlayer;
    CVector* pPosTarget;
    int iVar10;
    CVector* puVar11;
    double fVar12;
    unsigned int uVar13;
    CVector local_34;
    float local_28;
    float local_24;
    float local_20;
    float local_1c;
    float local_18;
    float local_14;
    float local_10;
    float local_c;
    unsigned char local_5;

    iVar2 = (CPed*)this->m_pCamTargetEntity;
    if ((iVar2->m_typeStatus & 7) != 3) goto LAB_0051ee24;
    this->m_fFOV = 70.0f;
    if (m_bResetStatics != '\0') {
        if ((gUseMouse3rdPerson == '\0') || (iVar2->m_pTargetedObject != 0)) {
            param_1->m_fHorizontalAngle = iVar2->m_fCurrentRotation - (float)1.5707963705062866;
            this->m_fVerticalAngle = 0.0f;
        }
        m_bResetStatics = 0;
        this->m_fInitialPlayerOrientation = this->m_fHorizontalAngle;
        FailedTestTwelveFramesAgo = 0;
        m_bCollisionChecksOn = 1;
        gRocketResetOnlyFloat2 = 0;
        gRocketResetOnlyFloat1 = 0;
    }
    if (iVar2->m_rwObject != 0) {
        pRwMatrix = &iVar2->m_rwObject->parent->modelling;
        if (iVar2->m_matrix == 0) {
            iVar2->m_placement.UpdateRwMatrix(pRwMatrix);
        } else {
            iVar2->m_matrix->UpdateRwMatrix(pRwMatrix);
        }
    }
    ((CEntity*)(intptr_t)this->m_pCamTargetEntity)->UpdateRwFrame();
    ((CEntity*)(intptr_t)this->m_pCamTargetEntity)->UpdateRpHAnim();
    ((CPed*)this->m_pCamTargetEntity)->GetBonePosition(&local_34, 5, 1);
    this->m_vecSource.x = local_34.x;
    this->m_vecSource.y = local_34.y;
    this->m_vecSource.z = local_34.z;
    param_1->m_vecSource.z = param_1->m_vecSource.z + (float)0.1f;
    CPad::GetPad(0);
    local_1c = gMouseCur.x;
    local_18 = gMouseCur.y;
    if ((gMouseCur.x == 0.0) && (gMouseCur.y == 0.0)) {
        sVar6 = CPad::GetPad(0)->FirstPersonAimLeftRight((CPed*)this->m_pCamTargetEntity);
        local_18 = (float)-(int)sVar6;
        local_c = (float)(int)local_18;
        sVar6 = CPad::GetPad(0)->FirstPersonAimUpDown((CPed*)this->m_pCamTargetEntity);
        local_10 = (float)(int)sVar6;
        local_14 = 1.0;
        local_18 = 1.0;
        if (local_c < 0.0) {
            local_14 = -1.0f;
        }
        if (local_10 < 0.0) {
            local_18 = -1.0f;
        }
        fVar4 = param_1->m_fFOV / (float)80.0;
        local_14 = gTimeStep *
                   (float)0.05714285746216774 * fVar4 *
                   local_14 * (((local_c / (float)100.0) * local_c) / (float)100.0);
        local_18 = gTimeStep *
                   fVar4 * (float)0.0714285746216774 *
                   local_18 * (((local_10 / (float)150.0) * local_10) / (float)150.0);
    } else {
        local_c = -gMouseCur.x * (float)3.0;
        local_10 = gMouseCur.y * (float)4.0;
        local_18 = param_1->m_fFOV / (float)80.0;
        local_14 = CCamera::m_fMouseAccelHorzntl * local_c * local_18;
        local_18 = CCamera::m_fMouseAccelVertical * local_10 * local_18;
    }
    local_14 = param_1->m_fHorizontalAngle + local_14;
    param_1->m_fHorizontalAngle = local_14;
    local_18 = param_1->m_fVerticalAngle + local_18;
    param_1->m_fVerticalAngle = local_18;
    if (local_14 <= (float)3.1415927410125732) {
        if (local_14 < (float)-3.1415927410125732) {
            fVar4 = param_1->m_fHorizontalAngle + (float)6.2831854820251465;
            goto LAB_0051eaff;
        }
    } else {
        fVar4 = local_14 - (float)6.2831854820251465;
    LAB_0051eaff:
        param_1->m_fHorizontalAngle = fVar4;
    }
    if (local_18 <= (float)1.0471975803375244 + 0.0) {
        if (local_18 < 0.0 - (float)PI) {
            param_1->m_fVerticalAngle = 0.0 - (float)PI;
        }
    } else {
        param_1->m_fVerticalAngle = (float)1.0471975803375244 + 0.0;
    }
    fVar12 = cos(param_1->m_fVerticalAngle);
    local_18 = (float)fVar12;
    fVar12 = cos(param_1->m_fHorizontalAngle);
    local_14 = (float)fVar12;
    local_28 = -local_14 * local_18;
    fVar12 = sin(param_1->m_fHorizontalAngle);
    local_14 = (float)fVar12;
    local_24 = -local_14 * local_18;
    fVar12 = sin(param_1->m_fVerticalAngle);
    local_20 = (float)fVar12;
    param_1->m_vecFront.x = local_28;
    param_1->m_vecFront.y = local_24;
    param_1->m_vecFront.z = local_20;
    local_18 = local_20;
    ((CCam*)(intptr_t)(this))->GetVectorsReadyForRW();
    fVar12 = (double)GetATanOfXY(this->m_vecFront.x, this->m_vecFront.y);
    local_18 = (float)(fVar12 - 1.5707963705062866);
    ((CPed*)gCamera.m_pFollowedEntity)->m_fCurrentRotation = local_18;
    ((CPed*)gCamera.m_pFollowedEntity)->m_fAimingRotation = local_18;
    if (in_stack_00000014 == '\0') goto LAB_0051ee24;
    iVar7 = FindPlayerPed(0xffffffff);
    pPlayerData = iVar7->m_playerData;
    if (pPlayerData->m_nFireHSMissilePressedTime == 0) {
        pPlayerData->m_nFireHSMissilePressedTime = gTimeMs;
    }
    iVar8 = PickTargetForHeatSeekingMissile(this->m_vecSource, this->m_vecFront, 1.2f, iVar7, 0, pPlayerData->m_LastHSMissileTarget);
    if ((iVar8 == 0) ||
        (uVar3 = pPlayerData->m_nLastHSMissileLOSBits, gTimeMs - ((uVar3 & 0x7fffffff) == 0) < 0x3e9)) {
        bVar5 = (unsigned char)(pPlayerData->m_nLastHSMissileLOSBits >> 0x1f);
    } else {
        pPlayerData->m_nLastHSMissileLOSBits = (1 < gTimeMs ^ uVar3) & 0x7fffffff ^ uVar3;
        bVar1 = (unsigned char)iVar7->m_flags;
        local_5 = iVar8->m_flags & 1;
        iVar7->m_flags = iVar7->m_flags & 0xfffffffe;
        iVar8->m_flags = iVar8->m_flags & 0xfffffffe;
        pPosTarget = iVar8->m_matrix ? &iVar8->m_matrix->pos : iVar8->m_placement.GetPos();
        if (iVar7->m_matrix == 0) {
            pPosPlayer = iVar7->m_placement.GetPos();
        } else {
            pPosPlayer = &iVar7->m_matrix->pos;
        }
        iVar10 = (int)IsLineOfSightClear(pPosPlayer, pPosTarget, 1, 1, 0, 1, 0, 1, 0);
        bVar5 = (unsigned char)iVar10;
        iVar7->m_flags =
            iVar7->m_flags ^ ((unsigned int)(bVar1 & 1) ^ iVar7->m_flags) & 1;
        iVar8->m_flags = iVar8->m_flags ^ ((unsigned int)local_5 ^ iVar8->m_flags) & 1;
        pPlayerData->m_nLastHSMissileLOSBits = iVar10 << 0x1f | pPlayerData->m_nLastHSMissileLOSBits & 0x7fffffff;
    }
    if (bVar5 == 0) {
        iVar8 = 0;
    LAB_0051ed7d:
        pPlayerData->m_nFireHSMissilePressedTime = gTimeMs;
    } else if ((iVar8 == 0) || (iVar8 != pPlayerData->m_LastHSMissileTarget)) goto LAB_0051ed7d;
    if (iVar8 != 0) {
        puVar11 = iVar8->m_matrix ? &iVar8->m_matrix->pos : iVar8->m_placement.GetPos();
        {
            CVector v775f30;
            v775f30.x = puVar11->x;
            v775f30.y = puVar11->y;
            v775f30.z = puVar11->z;
            MarkTarget(0, v775f30, 0xff, 0xff, 0xff, 100, 1.3f, 1);
        }
    }
    gCrossHair[0].m_TimeWhenToDeactivate = 0;
    if (gTimeMs - pPlayerData->m_nFireHSMissilePressedTime < 0x5dd) {
        gCrossHair[0].m_IsLockedOn = 0;
        gCrossHair[0].m_Color.r = 0xff; // was a 16-bit store of 0xffff (r, g) plus a byte store (b)
        gCrossHair[0].m_Color.g = 0xff;
        gCrossHair[0].m_Color.b = 0xff;
    } else {
        gCrossHair[0].m_IsLockedOn = 0x3f800000;
        gCrossHair[0].m_Color.r = 0xff;
        gCrossHair[0].m_Color.g = 0;
        gCrossHair[0].m_Color.b = 0;
    }
    pPlayerData->m_LastHSMissileTarget = iVar8;
LAB_0051ee24:
    RwCameraSetNearClipPlane(gRwCamera, rocketNearClip);
    return;
}

// 0x51ee50
unsigned int CCam::Process_WheelCam(CVector*, float, float, float) {
    CCam* param_1 = this;
    float fVar1;
    float fVar2;
    char cVar3;
    float* pfVar4;
    CVector* puVar5;
    float uVar6;
    int iVar7;
    float* pfVar8;
    float* pfVar9;
    double fVar10;
    CEntity* pEnt;
    CVehicle* pVeh;
    CMatrixLink* pMat;
    CVector* pPos;
    CEntity* local_5c;
    float local_58;
    CVector local_54;
    float local_48;
    CVector local_44;
    CVector local_38;
    CVector local_2c;
    CVector local_20;
    CVector local_14;
    float local_8;
    CColPoint local_88;

    pEnt = this->m_pCamTargetEntity;
    param_1->m_fFOV = 70.0f;
    if ((pEnt->m_typeStatus & 7) == 3) {
        local_14.x = -0.3f;
        local_14.y = -0.5f;
        local_14.z = 0.1f;
        if (pEnt->m_matrix == 0) {
            pEnt->AllocateMatrix();
            pEnt->m_placement.UpdateMatrix(pEnt->m_matrix);
        }
        param_1->m_vecSource = *Multiply3x3_MV(&local_2c, pEnt->m_matrix, &local_14);
        pfVar8 = &param_1->m_vecSource.x;
        pMat = this->m_pCamTargetEntity->m_matrix;
        if (pMat == 0) {
            pfVar4 = &this->m_pCamTargetEntity->m_placement.x;
        } else {
            pfVar4 = &pMat->pos.x;
        }
        *pfVar8 = *pfVar4 + *pfVar8;
        param_1->m_vecSource.y = pfVar4[1] + param_1->m_vecSource.y;
        param_1->m_vecSource.z = pfVar4[2] + param_1->m_vecSource.z;
        local_20.x = 1.0;
        local_20.y = 0.0;
        this->m_vecFront.x = 1.0f;
        local_20.z = 0.0;
        uVar6 = 0.0f;
        this->m_vecFront.y = 0.0f;
    } else {
        CColModel* colModel = ((CBike*)(intptr_t)this->m_pCamTargetEntity)->GetColModel();
        pEnt = this->m_pCamTargetEntity;
        local_54.x = colModel->m_vecMin.x - fWheelCamCarXOffset;
        local_54.y = -2.3f;
        local_54.z = 0.3f;
        if (pEnt->m_matrix == 0) {
            pEnt->AllocateMatrix();
            pEnt->m_placement.UpdateMatrix(pEnt->m_matrix);
        }
        puVar5 = MultiplyMatrixWithVector(&local_14, pEnt->m_matrix, &local_54);
        pEnt = this->m_pCamTargetEntity;
        this->m_vecSource = *puVar5;
        if (pEnt->m_matrix == 0) {
            pEnt->AllocateMatrix();
            pEnt->m_placement.UpdateMatrix(pEnt->m_matrix);
        }
        pMat = pEnt->m_matrix;
        this->m_vecFront.x = pMat->up.x;
        this->m_vecFront.y = pMat->up.y;
        uVar6 = pMat->up.z;
    }
    pfVar4 = &param_1->m_vecSource.x;
    pfVar8 = &param_1->m_vecFront.x;
    this->m_vecFront.z = uVar6;
    if ((this->m_pCamTargetEntity->m_type == 2) &&
        (iVar7 = ((CVehicle*)(intptr_t)this->m_pCamTargetEntity)->GetVehicleAppearance(), iVar7 == 3 || (iVar7 = ((CVehicle*)(intptr_t)this->m_pCamTargetEntity)->GetVehicleAppearance(), iVar7 == 5))) {
        pVeh = (CVehicle*)param_1->m_pCamTargetEntity;
        if (pVeh->m_matrix == 0) {
            pVeh->AllocateMatrix();
            pVeh->m_placement.UpdateMatrix(pVeh->m_matrix);
        }
        pfVar8 = &pVeh->m_matrix->right.x;
        local_44.x = *pfVar8;
        local_44.y = pfVar8[1];
        local_44.z = pfVar8[2];
        pVeh = (CVehicle*)param_1->m_pCamTargetEntity;
        if (pVeh->m_matrix == 0) {
            pVeh->AllocateMatrix();
            pVeh->m_placement.UpdateMatrix(pVeh->m_matrix);
        }
        pMat = pVeh->m_matrix;
        local_38.x = pMat->at.x;
        local_38.y = pMat->at.y;
        local_38.z = pMat->at.z;
        local_54.x = -1.55f;
        pVeh = (CVehicle*)param_1->m_pCamTargetEntity;
        if (pVeh->m_matrix == 0) {
            pVeh->AllocateMatrix();
            pVeh->m_placement.UpdateMatrix(pVeh->m_matrix);
        }
        pfVar8 = (float*)(intptr_t)MultiplyMatrixWithVector(&local_14, pVeh->m_matrix, &local_54);
        *pfVar4 = *pfVar8;
        param_1->m_vecSource.y = pfVar8[1];
        param_1->m_vecSource.z = pfVar8[2];
        goto LAB_0051f616;
    }
    pEnt = param_1->m_pCamTargetEntity;
    if ((pEnt->m_typeStatus & 7) == 2) {
        pVeh = (CVehicle*)pEnt;
        if (pVeh->m_nVehicleType == 5) {
            local_20.x = 0.0;
            local_20.y = 0.0;
            local_38.x = 0.0;
            local_20.z = 1.0;
            local_38.y = 0.0;
            local_38.z = 1.0;
            local_44 = *CrossProductPtr(&local_14, (const CVector*)pfVar8, &local_38);
            local_44.Normalise();
            local_38 = *CrossProductPtr(&local_14, &local_44, (const CVector*)pfVar8);
            local_38.Normalise();
            local_20.x = 0.0;
            local_20.y = 0.0;
            local_20.z = 0.0;
            if (((CVehicle*)this->m_pCamTargetEntity)->m_driver == 0) {
                param_1->m_vecSource.z = gWheelCamBoatOffsetZ + gWheelCamBoatOffsetZ + param_1->m_vecSource.z;
            } else {
                ((CVehicle*)this->m_pCamTargetEntity)->m_driver->GetBonePosition(&local_20, 5, 1);
                pVeh = (CVehicle*)param_1->m_pCamTargetEntity;
                local_2c.x = gWheelCamBoatOffsetX * local_44.x;
                local_2c.y = local_44.y * gWheelCamBoatOffsetX;
                local_2c.z = gWheelCamBoatOffsetX * local_44.z;
                local_20.x = local_2c.x + gTimeStep * pVeh->m_vecMoveSpeed.x + local_20.x;
                local_20.y = local_2c.y + pVeh->m_vecMoveSpeed.y * gTimeStep + local_20.y;
                local_20.z = local_2c.z + gTimeStep * pVeh->m_vecMoveSpeed.z + local_20.z;
                if (pVeh->m_matrix == 0) {
                    pVeh->AllocateMatrix();
                    pVeh->m_placement.UpdateMatrix(pVeh->m_matrix);
                }
                pMat = pVeh->m_matrix;
                local_2c.x = gWheelCamBoatOffsetY * pMat->up.x;
                local_2c.y = pMat->up.y * gWheelCamBoatOffsetY;
                local_2c.z = gWheelCamBoatOffsetY * pMat->up.z;
                local_20.x = local_2c.x + local_20.x;
                local_20.y = local_2c.y + local_20.y;
                local_8 = local_2c.z + local_20.z;
                local_20.z = local_8 + gWheelCamBoatOffsetZ;
                if (this->m_pCamTargetEntity->m_modelIndex == 0x1ae) {
                    local_2c.x = gWheelCamBoatOffsetAltX * local_44.x;
                    local_2c.y = local_44.y * gWheelCamBoatOffsetAltX;
                    local_2c.z = gWheelCamBoatOffsetAltX * local_44.z;
                    local_20.x = local_2c.x + local_20.x;
                    local_20.y = local_2c.y + local_20.y;
                    local_20.z = local_2c.z + local_20.z;
                    pMat = this->m_pCamTargetEntity->GetMatrix();
                    local_2c.x = gWheelCamBoatAltForwardScale * pMat->up.x;
                    local_2c.y = pMat->up.y * gWheelCamBoatAltForwardScale;
                    local_2c.z = gWheelCamBoatAltForwardScale * pMat->up.z;
                    local_14.x = gWheelCamBoatOffsetAltY * local_2c.x;
                    local_14.y = local_2c.y * gWheelCamBoatOffsetAltY;
                    local_14.z = gWheelCamBoatOffsetAltY * local_2c.z;
                    local_20.x = local_14.x + local_20.x;
                    local_20.y = local_20.y + local_14.y;
                    local_20.z = gWheelCamBoatAltHeightScale * gWheelCamBoatOffsetAltZ + local_14.z + local_20.z;
                }
                *pfVar4 = local_20.x;
                param_1->m_vecSource.y = local_20.y;
                param_1->m_vecSource.z = local_20.z;
            }
            goto LAB_0051f616;
        }
        if (pVeh->m_nVehicleType == 9) {
            if (pVeh->m_matrix == 0) {
                pVeh->AllocateMatrix();
                pVeh->m_placement.UpdateMatrix(pVeh->m_matrix);
            }
            pfVar9 = &pVeh->m_matrix->right.x;
            local_14.x = 0.0;
            local_44.x = *pfVar9;
            local_14.y = 0.0;
            local_44.y = pfVar9[1];
            local_14.z = 1.0;
            local_44.z = pfVar9[2];
            local_38.y = 0.0;
            local_38.x = 0.0;
            local_38.z = 1.0;
            pfVar9 = &CrossProductPtr(&local_14, &param_1->m_vecUp, &local_44)->x;
            *pfVar8 = *pfVar9;
            param_1->m_vecFront.y = pfVar9[1];
            param_1->m_vecFront.z = pfVar9[2];
            param_1->m_vecFront.Normalise();
            pVeh = (CVehicle*)param_1->m_pCamTargetEntity;
            local_54.x = (fWheelCamCarXOffset - fWheelCamBikeXOffset) + local_54.x;
            if (pVeh->m_matrix == 0) {
                pfVar9 = &pVeh->m_placement.x;
            } else {
                pfVar9 = &pVeh->m_matrix->pos.x;
            }
            *pfVar4 = *pfVar9;
            param_1->m_vecSource.y = pfVar9[1];
            param_1->m_vecSource.z = pfVar9[2];
            if (pVeh->m_matrix == 0) {
                pVeh->AllocateMatrix();
                pVeh->m_placement.UpdateMatrix(pVeh->m_matrix);
            }
            pfVar9 = &pVeh->m_matrix->right.x;
            fVar1 = pfVar9[1];
            fVar2 = pfVar9[2];
            *pfVar4 = local_54.x * *pfVar9 + *pfVar4;
            param_1->m_vecSource.y = param_1->m_vecSource.y + fVar1 * local_54.x;
            param_1->m_vecSource.z = param_1->m_vecSource.z + local_54.x * fVar2;
            *pfVar4 = local_54.y * *pfVar8 + *pfVar4;
            param_1->m_vecSource.y =
                param_1->m_vecSource.y + param_1->m_vecFront.y * local_54.y;
            param_1->m_vecSource.z =
                param_1->m_vecSource.z + local_54.y * param_1->m_vecFront.z;
            local_14.x = local_54.z * param_1->m_vecUp.x;
            local_14.y = param_1->m_vecUp.y * local_54.z;
            local_14.z = local_54.z * param_1->m_vecUp.z;
            *pfVar4 = local_14.x + *pfVar4;
            param_1->m_vecSource.y = param_1->m_vecSource.y + local_14.y;
            param_1->m_vecSource.z = param_1->m_vecSource.z + local_14.z;
            goto LAB_0051f616;
        }
        if ((pVeh->m_nVehicleType == 6) &&
            (local_8 = pVeh->m_vecMoveSpeed.z * param_1->m_vecFront.z +
                       pVeh->m_vecMoveSpeed.x * *pfVar8 +
                       pVeh->m_vecMoveSpeed.y * param_1->m_vecFront.y,
             local_8 < 0.0)) {
            *pfVar8 = -*pfVar8;
            param_1->m_vecFront.y = -param_1->m_vecFront.y;
            param_1->m_vecFront.z = -param_1->m_vecFront.z;
        }
    }
    local_14.z = 1.0;
    local_14.y = 0.0;
    local_14.x = 0.0;
    local_38.z = 1.0;
    local_38.y = 0.0;
    local_38.x = 0.0;
    local_44 = *CrossProductPtr(&local_14, (const CVector*)pfVar8, &local_38);
    local_44.Normalise();
    local_38 = *CrossProductPtr(&local_14, &local_44, (const CVector*)pfVar8);
    local_38.Normalise();
LAB_0051f616:
    local_58 = 0.0;
    cVar3 = (int)GetWaterLevel(*pfVar4, this->m_vecSource.y, this->m_vecSource.z, (&local_58), 1, (CVector*)0);
    if ((cVar3 != '\0') && (param_1->m_vecSource.z < local_58 - (float)0.30000001192092896)) {
        // sum in the original's order: (w1*w1 + w0*w0) + w2*w2
        local_8 = gCurColours.m_fWater[1] * gCurColours.m_fWater[1] +
                  gCurColours.m_fWater[0] * gCurColours.m_fWater[0] + gCurColours.m_fWater[2] * gCurColours.m_fWater[2];
        fVar10 = sqrt((double)local_8);
        local_8 = (float)fVar10;
        if (local_8 <= BOAT_UNDERWATER_CAM_COLORMAG_LIMIT) {
            gCamera.m_nBlurRed = (int)gCurColours.m_fWater[0];
            gCamera.m_nBlurGreen = (int)gCurColours.m_fWater[1];
            gCamera.m_nBlurBlue = (int)gCurColours.m_fWater[2];
        } else {
            local_8 = BOAT_UNDERWATER_CAM_COLORMAG_LIMIT / local_8;
            gCamera.m_nBlurRed = (int)(local_8 * gCurColours.m_fWater[0]);
            gCamera.m_nBlurGreen = (int)(local_8 * gCurColours.m_fWater[1]);
            gCamera.m_nBlurBlue = (int)(local_8 * gCurColours.m_fWater[2]);
        }
        gCamera.m_nBlurAlpha = 2;
        gCamera.m_nMotionBlur = BOAT_UNDERWATER_CAM_BLUR;
    }
    local_8 = (float)(gTimeMs & 0x1ffff) * (float)0.00004793690095539205;
    fVar10 = cos(local_8);
    local_8 = (float)fVar10 * (float)0.4000000059604645;
    fVar10 = sin(local_8);
    local_48 = (float)fVar10;
    local_2c.x = local_48 * local_44.x;
    local_2c.y = local_44.y * local_48;
    local_2c.z = local_48 * local_44.z;
    fVar10 = cos(local_8);
    local_48 = (float)fVar10;
    local_14.x = local_48 * local_38.x;
    local_14.y = local_48 * local_38.y;
    local_14.z = local_48 * local_38.z;
    local_20.x = local_14.x + local_2c.x;
    param_1->m_vecUp.x = local_20.x;
    local_20.y = local_14.y + local_2c.y;
    param_1->m_vecUp.y = local_20.y;
    local_20.z = local_14.z + local_2c.z;
    param_1->m_vecUp.z = local_20.z;
    param_1->m_vecUp.Normalise();
    param_1->m_vecFront.Normalise();
    gIgnoredEntity = this->m_pCamTargetEntity;
    local_5c = 0;
    pMat = this->m_pCamTargetEntity->m_matrix;
    if (pMat == 0) {
        pPos = this->m_pCamTargetEntity->m_placement.GetPos();
    } else {
        pPos = &pMat->pos;
    }
    cVar3 = (int)ProcessLineOfSight((CVector*)pfVar4, pPos, &local_88, &local_5c, 1, 0, 0, 1, 0, 0, 1, 0);
    gIgnoredEntity = 0;
    if (cVar3 == '\0') {
        return 1;
    }
    return 0;
}

// 0x51f890
void CCam::Process_AttachedCam() {
    CCam* param_1 = this;
    float fVar1;
    char cVar2;
    CVector* puVar3;
    float* pfVar4;
    float* pfVar5;
    CMatrixLink** ppMat;
    double fVar6;
    CVector local_3c;
    float local_30;
    float local_2c;
    float local_28;
    CVector local_24;
    CVector local_18;
    float local_c;
    float local_8;

    this->m_fFOV = 70.0f;
    ppMat = &gCamera.m_pAttachedEntity->m_matrix;
    local_c = (gCamera.m_fAttachedCamAngle * (float)3.1415927410125732) / (float)180.0;
    if (gCamera.m_pAttachedEntity->m_matrix == 0) {
        gCamera.m_pAttachedEntity->AllocateMatrix();
        gCamera.m_pAttachedEntity->m_placement.UpdateMatrix(*ppMat);
    }
    puVar3 = Multiply3x3_MV(&local_3c, (CMatrix*)(*ppMat), &gCamera.m_vecAttachedCamOffset);
    this->m_vecSource = *puVar3;
    if (gCamera.m_pAttachedEntity->m_matrix == 0) {
        pfVar4 = &gCamera.m_pAttachedEntity->m_placement.x;
    } else {
        pfVar4 = &gCamera.m_pAttachedEntity->m_matrix->pos.x;
    }
    param_1->m_vecSource.x = *pfVar4 + param_1->m_vecSource.x;
    param_1->m_vecSource.y = pfVar4[1] + param_1->m_vecSource.y;
    param_1->m_vecSource.z = pfVar4[2] + param_1->m_vecSource.z;
    if (gCamera.m_bLookingAtVector == '\0') {
        if (gCamera.m_pFollowedEntity->m_matrix == 0) {
            pfVar4 = &gCamera.m_pFollowedEntity->m_placement.x;
        } else {
            pfVar4 = &gCamera.m_pFollowedEntity->m_matrix->pos.x;
        }
        local_30 = *pfVar4 - param_1->m_vecSource.x;
        local_2c = pfVar4[1] - param_1->m_vecSource.y;
        local_28 = pfVar4[2] - param_1->m_vecSource.z;
        param_1->m_vecFront.x = local_30;
        param_1->m_vecFront.y = local_2c;
        param_1->m_vecFront.z = local_28;
    } else {
        ppMat = &gCamera.m_pAttachedEntity->m_matrix;
        if (gCamera.m_pAttachedEntity->m_matrix == 0) {
            gCamera.m_pAttachedEntity->AllocateMatrix();
            gCamera.m_pAttachedEntity->m_placement.UpdateMatrix(*ppMat);
        }
        puVar3 = Multiply3x3_MV(&local_3c, (CMatrix*)(*ppMat), &gCamera.m_vecAttachedCamLookAt);
        this->m_vecFront.x = puVar3->x;
        pfVar4 = &param_1->m_vecFront.x;
        this->m_vecFront.y = puVar3->y;
        this->m_vecFront.z = puVar3->z;
        if (gCamera.m_pAttachedEntity->m_matrix == 0) {
            pfVar5 = &gCamera.m_pAttachedEntity->m_placement.x;
        } else {
            pfVar5 = &gCamera.m_pAttachedEntity->m_matrix->pos.x;
        }
        *pfVar4 = *pfVar5 + *pfVar4;
        param_1->m_vecFront.y = pfVar5[1] + param_1->m_vecFront.y;
        param_1->m_vecFront.z = pfVar5[2] + param_1->m_vecFront.z;
        *pfVar4 = *pfVar4 - param_1->m_vecSource.x;
        param_1->m_vecFront.y = param_1->m_vecFront.y - param_1->m_vecSource.y;
        param_1->m_vecFront.z = param_1->m_vecFront.z - param_1->m_vecSource.z;
    }
    param_1->m_vecFront.Normalise();
    local_30 = 0.0;
    local_2c = 0.0;
    local_18.x = 0.0;
    local_28 = 1.0;
    local_18.y = 0.0;
    local_18.z = 1.0;
    pfVar4 = (float*)(intptr_t)(&(local_3c = CrossProduct(param_1->m_vecFront, local_18)));
    local_24.x = *pfVar4;
    local_24.y = pfVar4[1];
    local_24.z = pfVar4[2];
    local_24.Normalise();
    pfVar4 = (float*)(intptr_t)(&(local_3c = CrossProduct(local_24, param_1->m_vecFront)));
    local_18.x = *pfVar4;
    local_18.y = pfVar4[1];
    local_18.z = pfVar4[2];
    local_18.Normalise();
    local_8 = 0.0;
    cVar2 = (int)GetWaterLevel(this->m_vecSource.x, this->m_vecSource.y, this->m_vecSource.z, (&local_8), 1, (CVector*)0);
    if ((cVar2 != '\0') && (param_1->m_vecSource.z < local_8 - (float)0.30000001192092896)) {
        // sum in the original's order: (w1*w1 + w0*w0) + w2*w2
        local_8 = gCurColours.m_fWater[1] * gCurColours.m_fWater[1] +
                  gCurColours.m_fWater[0] * gCurColours.m_fWater[0] + gCurColours.m_fWater[2] * gCurColours.m_fWater[2];
        fVar6 = sqrt((double)local_8);
        local_8 = (float)fVar6;
        if (local_8 <= BOAT_UNDERWATER_CAM_COLORMAG_LIMIT) {
            gCamera.m_nBlurRed = (int)gCurColours.m_fWater[0];
            gCamera.m_nBlurGreen = (int)gCurColours.m_fWater[1];
            gCamera.m_nBlurBlue = (int)gCurColours.m_fWater[2];
        } else {
            local_8 = BOAT_UNDERWATER_CAM_COLORMAG_LIMIT / local_8;
            gCamera.m_nBlurRed = (int)(local_8 * gCurColours.m_fWater[0]);
            gCamera.m_nBlurGreen = (int)(local_8 * gCurColours.m_fWater[1]);
            gCamera.m_nBlurBlue = (int)(local_8 * gCurColours.m_fWater[2]);
        }
        gCamera.m_nBlurAlpha = 2;
        gCamera.m_nMotionBlur = BOAT_UNDERWATER_CAM_BLUR;
    }
    fVar6 = sin(local_c);
    local_8 = (float)fVar6;
    local_3c.x = local_8 * local_24.x;
    local_3c.y = local_24.y * local_8;
    local_3c.z = local_8 * local_24.z;
    fVar6 = cos(local_c);
    fVar1 = (float)fVar6;
    param_1->m_vecUp.x = fVar1 * local_18.x + local_3c.x;
    param_1->m_vecUp.y = local_18.y * fVar1 + local_3c.y;
    param_1->m_vecUp.z = fVar1 * local_18.z + local_3c.z;
    gIgnoredEntity = 0;
    return;
}

static inline float BustedCamRandomInRange(double lo, double hi) { return (float)(lo + (hi - lo) * (float)(rand() / 32767.0)); } // inline helper, guessed shape

// 0x51fca0
unsigned char CCam::ProcessDWBustedCam1(CEntity* subject, char param_3) {
    float param_2;
    float fVar2;
    char cVar4;
    CVector* pos;
    CVector* src;
    CVector* front;
    CVector* up;
    CVector saved;
    CVector local_20;
    float tmp;

    if (param_3 != '\0') {
        float r = BustedCamRandomInRange(0.0f, 1.0f);
        if (r > 0.65f) {
            return 0;
        }
    }
    CEntity* followed = gCamera.m_pFollowedEntity;
    if (((followed->m_typeStatus & 7) != 3) || (subject == 0)) {
        return 0;
    }
    fVar2 = (float)(unsigned int)gTimeMs;
    fVar2 = fVar2 - gTimeDWBustedCamStarted;
    param_2 = (fVar2 - gTimeToStartDWBustedMotion) / gTimeToApplyMotion;
    if (param_2 > 1.0f) {
        param_2 = 1.0f;
        goto LAB_0051fd6a;
    }
    if (param_2 < 0.0f) {
        param_2 = 0.0f;
        goto LAB_0051fd7a;
    }
    if (!(param_2 >= 1.0f)) goto LAB_0051fd7a;
LAB_0051fd6a:
    cVar4 = gbKickOffBustedText;
    gbKickOffBustedText = 0;
    if (cVar4) goto LAB_0051fd81;
LAB_0051fd7a:
    gbKickOffBustedText = 1;
LAB_0051fd81:
    if ((gBustedOffsetsInitFlags & 1) == 0) {
        gBustedOffsetLookAt2X = 0;
        gBustedOffsetsInitFlags = gBustedOffsetsInitFlags | 1;
        gBustedOffsetLookAt2Y = 0;
        gBustedOffsetLookAt2Z = 0;
    }
    if ((gBustedOffsetsInitFlags & 2) == 0) {
        gBustedOffsetPosAt2X = 0.0;
        gBustedOffsetsInitFlags = gBustedOffsetsInitFlags | 2;
        gBustedOffsetPosAt2Y = 0.0;
        gBustedOffsetPosAt2Z = -0.5f;
    }
    src = &m_vecSource;
    saved = *src;
    pos = PLACEABLE_POS(followed);
    *src = *pos;
    this->m_fFOV = 100.0f;
    RpHAnimHierarchy* pHier = (RpHAnimHierarchy*)GetAnimHierarchyFromSkinClump((void*)subject->m_rwObject);
    int iVar7 = RpHAnimIDGetIndex(pHier, 5);
    RwMatrix* pMatrices = RpHAnimHierarchyGetMatrixArray(pHier);
    CVector local_14 = pMatrices[iVar7].pos;
    tmp = headZOff + local_14.z;
    front = &m_vecFront;
    local_14.z = tmp - gBustedCamHeadDrop * param_2;
    src->x = src->x + gBustedOffsetPosAt2X;
    src->y = gBustedOffsetPosAt2Y + src->y;
    src->z = gBustedOffsetPosAt2Z + src->z;
    local_20.x = local_14.x - src->x;
    local_20.y = local_14.y - src->y;
    local_20.z = local_14.z - src->z;
    *front = local_20;
    front->Normalise();
    local_20.x = 0.0f;
    up = &m_vecUp;
    local_20.y = 0.0f;
    local_20.z = 1.0f;
    *up = local_20;
    CVector local_38 = CrossProduct(*front, *up);
    local_38.Normalise();
    *up = CrossProduct(local_38, *front);
    if (param_3 != '\0') {
        cVar4 = (int)IsLineOfSightClear(src, &local_14, 1, 1, 0, 1, 0, 0, 1);
        if (cVar4 == '\0') {
            return 0;
        }
        cVar4 = (int)IsLineOfSightClear(src, &local_14, 1, 0, 0, 1, 0, 0, 0);
        if (cVar4 == '\0') {
            *src = saved;
        }
    }
    gCamera.m_pFollowedEntity->m_flags = gCamera.m_pFollowedEntity->m_flags & 0xffffff7f;
    return 1;
}

// 0x51ffa0
bool CCam::Process_Cam_TwoPlayer_TestLOSs(CVector pos) {
    char cVar1;
    CColPoint local_34;
    CEntity* local_8;

    local_8 = 0;
    gCurCamColVars = 5;
    CPlayerPed* a = gPlayerInfos[0].m_ped;
    CVector* aPos;
    if (a->m_matrix == 0) {
        aPos = a->m_placement.GetPos();
    } else {
        aPos = &a->m_matrix->pos;
    }
    cVar1 = (int)ProcessLineOfSight((&pos), aPos, &local_34, &local_8, 1, 0, 0, 0, 0, 1, 1, 0);
    if (cVar1 != '\0') {
        return false;
    }
    CPlayerPed* b = gPlayerInfos[1].m_ped;
    CVector* bPos;
    if (b->m_matrix != 0) {
        bPos = &b->m_matrix->pos;
    } else {
        bPos = b->m_placement.GetPos();
    }
    cVar1 = (int)ProcessLineOfSight((&pos), bPos, &local_34, &local_8, 1, 0, 0, 0, 0, 1, 1, 0);
    return cVar1 == '\0';
}

// Single int3 (no ret): CAETwinLoopSoundEntity vtable slot 0x520044 points into int3 padding.
// 0x520044
// target: ?__break@@YAXXZ
void __break(void){__asm int 3}

// 0x520050
void CCam::Process_Cam_TwoPlayer_CalcSource(float param_1, float* param_2, float* param_3, float* param_4) {
    float cac = cos(this->m_fVerticalAngle);
    float cp = cos(param_1);
    float t20 = -cp * cac;
    param_1 = sin(param_1);
    float t1c = -param_1 * cac;
    param_1 = sin(this->m_fVerticalAngle);
    param_3[0] = t20;
    param_3[1] = t1c;
    param_3[2] = param_1;
    float* out = param_3;
    CVector n;
    n.x = out[0];
    n.y = out[1];
    n.z = 0.0f;
    n.Normalise();
    CMatrixLink* iVar7 = gPlayerInfos[1].m_ped->m_matrix;
    float* pA = (iVar7 == 0) ? &gPlayerInfos[1].m_ped->m_placement.x : &iVar7->pos.x;
    float* pB = (gPlayerInfos[0].m_ped->m_matrix == 0) ? &gPlayerInfos[0].m_ped->m_placement.x : &gPlayerInfos[0].m_ped->m_matrix->pos.x;
    float dx = pB[0] - pA[0];
    float dy = pB[1] - pA[1];
    float dz = pB[2] - pA[2];
    param_1 = dx * dx + dy * dy + dz * dz;
    param_1 = sqrt(param_1);
    *(float*)&param_3 = (float)(param_1 * 0.6700000166893005 + 7.0);
    pA = (gPlayerInfos[1].m_ped->m_matrix == 0) ? &gPlayerInfos[1].m_ped->m_placement.x : &gPlayerInfos[1].m_ped->m_matrix->pos.x;
    pB = (gPlayerInfos[0].m_ped->m_matrix == 0) ? &gPlayerInfos[0].m_ped->m_placement.x : &gPlayerInfos[0].m_ped->m_matrix->pos.x;
    param_1 = pB[1] - pA[1];
    CVector w;
    w.x = pB[0] - pA[0];
    w.y = param_1;
    w.z = 0.0f;
    w.Normalise();
    float dot = w.x * n.x + w.y * n.y + n.z * w.z;
    param_1 = (float)(0.5 - dot * 0.25);
    float d = param_1;
    pA = (gPlayerInfos[1].m_ped->m_matrix == 0) ? &gPlayerInfos[1].m_ped->m_placement.x : &gPlayerInfos[1].m_ped->m_matrix->pos.x;
    param_1 = (float)(1.0 - d);
    float t38 = pA[0] * param_1;
    float t34 = pA[1] * param_1;
    float t30 = pA[2] * param_1;
    pB = (gPlayerInfos[0].m_ped->m_matrix == 0) ? &gPlayerInfos[0].m_ped->m_placement.x : &gPlayerInfos[0].m_ped->m_matrix->pos.x;
    float t2c = pB[0] * d;
    float t28 = pB[1] * d;
    float t24 = pB[2] * d;
    param_4[0] = t2c + t38;
    param_4[1] = t28 + t34;
    param_4[2] = t24 + t30;
    float r = *(float*)&param_3;
    float qx = param_4[0] - out[0] * r;
    float qy = param_4[1] - out[1] * r;
    float qz = param_4[2] - out[2] * r;
    param_2[0] = qx;
    param_2[1] = qy;
    param_2[2] = qz;
    param_2[2] = (float)(r * 0.1f + param_2[2]);
}

// 0x5202c0
void CCam::Process_Cam_TwoPlayer_Separate_Cars() {
    CCam* param_1 = this;
    CVehicle* iVar1;
    CVehicle* iVar2;
    CMatrixLink* iVar3;
    unsigned int uVar4;
    float fVar5;
    float fVar6;
    float fVar7;
    float fVar8;
    float fVar9;
    float* pfVar10;
    float* pfVar11;
    float* pfPos;
    CVector* pUp;
    CVector* pCross;
    double fVar14;
    CVector local_98;
    CVector local_8c;
    CVector local_80;
    CVector local_74;
    CVector local_68;
    CVector local_5c;
    CVehicle* local_50;
    float local_4c;
    float local_48;
    float local_44;
    float local_40;
    float local_3c;
    float local_38;
    float local_34;
    float local_30;
    float local_2c;
    float local_28;
    float local_24;
    CVector local_20;
    float local_14;
    float local_10;
    float local_c;
    float local_8;

    this->m_fFOV = 80.0f;
    iVar1 = gPlayerInfos[0].m_ped->m_pVehicle;
    iVar2 = gPlayerInfos[1].m_ped->m_pVehicle;
    pfVar11 = &iVar1->m_matrix->pos.x;
    if (iVar1->m_matrix == 0) {
        pfVar11 = &iVar1->m_placement.x;
    }
    if ((intptr_t)iVar2->m_matrix == 0) {
        pfVar10 = &iVar2->m_placement.x;
    } else {
        pfVar10 = &iVar2->m_matrix->pos.x;
    }
    local_8c.y = pfVar10[1] - pfVar11[1];
    local_8c.z = pfVar10[2] - pfVar11[2];
    local_8c.x = *pfVar10 - *pfVar11;
    local_50 = iVar2;
    local_4c = local_8c.y;
    local_8 = local_8c.z;
    local_8c.Normalise();
    if (iVar1->m_matrix == 0) {
        pfVar11 = &iVar1->m_placement.x;
    } else {
        pfVar11 = &iVar1->m_matrix->pos.x;
    }
    iVar3 = iVar2->m_matrix;
    pfVar10 = &iVar3->pos.x;
    fVar5 = (float)6.0;
    local_8 = local_8c.z * fVar5;
    local_3c = *pfVar11 - local_8c.x * fVar5;
    local_38 = pfVar11[1] - local_8c.y * fVar5;
    local_34 = (pfVar11[2] +
                gModelInfos[iVar1->m_modelIndex]->m_pColModel->m_vecMax.z + 1.0) -
               local_8;
    if (iVar3 == 0) {
        pfVar10 = &iVar2->m_placement.x;
    }
    local_48 = local_8c.x * fVar5 + *pfVar10;
    local_44 = local_8c.y * fVar5 + pfVar10[1];
    local_40 = local_8 + pfVar10[2] +
               gModelInfos[iVar2->m_modelIndex]->m_pColModel->m_vecMax.z + 1.0;
    if (iVar3 == 0) {
        pfVar11 = &iVar2->m_placement.x;
    } else {
        pfVar11 = &iVar3->pos.x;
    }
    local_80.x = *pfVar11 - local_3c;
    local_80.y = pfVar11[1] - local_38;
    local_80.z = pfVar11[2] - local_34;
    local_14 = local_80.x;
    local_10 = local_80.y;
    local_c = local_80.z;
    local_80.Normalise();
    if (iVar1->m_matrix == 0) {
        pfVar11 = &iVar1->m_placement.x;
    } else {
        pfVar11 = &iVar1->m_matrix->pos.x;
    }
    local_74.x = *pfVar11 - local_48;
    local_74.y = pfVar11[1] - local_44;
    local_74.z = pfVar11[2] - local_40;
    local_14 = local_74.x;
    local_10 = local_74.y;
    local_c = local_74.z;
    local_74.Normalise();
    local_5c.x = local_38 - local_44;
    local_5c.y = local_48 - local_3c;
    local_5c.z = 0.0;
    local_5c.Normalise();
    local_5c.z = -0.1f;
    local_5c.Normalise();
    local_4c = param_1->CarWeAreFocussingOnI * (float)3.1415927410125732;
    fVar14 = sin(local_4c);
    local_24 = (float)fVar14;
    local_8 = local_24;
    fVar14 = cos(local_4c);
    local_4c = (float)0.5 + (float)fVar14 * (float)0.5;
    if ((intptr_t)iVar2->m_matrix == 0) {
        pfVar11 = &iVar2->m_placement.x;
    } else {
        pfVar11 = &iVar2->m_matrix->pos.x;
    }
    if (iVar1->m_matrix == 0) {
        pfVar10 = &iVar1->m_placement.x;
    } else {
        pfVar10 = &iVar1->m_matrix->pos.x;
    }
    local_14 = *pfVar10 - *pfVar11;
    local_10 = pfVar10[1] - pfVar11[1];
    local_c = pfVar10[2] - pfVar11[2];
    local_8 = local_10 * local_10 + local_14 * local_14 + local_c * local_c;
    fVar14 = sqrt((double)local_8);
    local_8 = (float)fVar14;
    fVar7 = local_24 * local_5c.x;
    fVar6 = local_24 * local_5c.y;
    fVar5 = local_24 * local_5c.z;
    fVar9 = (float)0.75;
    fVar8 = 1.0 - local_4c;
    param_1->m_vecSource.x = (local_4c * local_3c + fVar8 * local_48) - local_8 * fVar7 * fVar9;
    param_1->m_vecSource.y = (local_4c * local_38 + fVar8 * local_44) - fVar6 * local_8 * fVar9;
    param_1->m_vecSource.z = (local_4c * local_34 + fVar8 * local_40) - fVar9 * local_8 * fVar5;
    local_14 = local_80.x * local_4c + local_74.x * fVar8;
    local_10 = local_80.y * local_4c + local_74.y * fVar8;
    local_c = local_4c * local_80.z + local_74.z * fVar8;
    local_24 = 1.0 - local_24;
    local_20.x = local_24 * local_14;
    local_20.y = local_10 * local_24;
    local_20.z = local_24 * local_c;
    local_30 = local_20.x + fVar7;
    local_2c = local_20.y + fVar6;
    local_28 = local_20.z + fVar5;
    pfVar11 = &param_1->m_vecFront.x;
    *pfVar11 = local_30;
    param_1->m_vecFront.y = local_2c;
    param_1->m_vecFront.z = local_28;
    local_3c = fVar7;
    local_38 = fVar6;
    local_34 = fVar5;
    (&param_1->m_vecFront)->Normalise();
    if (this->CarWeAreFocussingOn == 0) {
        if ((intptr_t)local_50->m_matrix == 0) {
            pfPos = &local_50->m_placement.x;
        } else {
            pfPos = &local_50->m_matrix->pos.x;
        }
    } else if (iVar1->m_matrix == 0) {
        pfPos = &iVar1->m_placement.x;
    } else {
        pfPos = &iVar1->m_matrix->pos.x;
    }
    this->m_vecTargetCoorsForFudgeInter.x = *pfPos;
    local_20.x = 0.0;
    local_20.y = 0.0;
    this->m_vecTargetCoorsForFudgeInter.y = pfPos[1];
    local_20.z = 1.0;
    float targetZ = pfPos[2];
    pUp = &param_1->m_vecUp;
    pUp->x = 0.0f;
    this->m_vecTargetCoorsForFudgeInter.z = targetZ;
    this->m_vecUp.y = 0.0f;
    this->m_vecUp.z = 1.0f;
    (&param_1->m_vecUp)->Normalise();
    local_98 = CrossProduct(*((const CVector*)pUp), *((const CVector*)pfVar11));
    local_98.Normalise();
    pCross = (&(local_20 = CrossProduct(*((const CVector*)pfVar11), *((const CVector*)&local_98))));
    pUp->x = pCross->x;
    this->m_vecUp.y = pCross->y;
    this->m_vecUp.z = pCross->z;
    (&param_1->m_vecUp)->Normalise();
    iVar1 = gPlayerInfos[this->CarWeAreFocussingOn].m_ped->m_pVehicle;
    local_20.x = iVar1->m_vecMoveSpeed.x;
    iVar2 = gPlayerInfos[(this->CarWeAreFocussingOn - 1U & 1)].m_ped->m_pVehicle;
    local_20.y = iVar1->m_vecMoveSpeed.y;
    local_20.z = iVar1->m_vecMoveSpeed.z;
    local_68.x = *pfVar11;
    local_68.y = param_1->m_vecFront.y;
    local_68.z = 0.0;
    local_68.Normalise();
    fVar5 = local_68.y * local_20.y + local_68.x * local_20.x + local_68.z * local_20.z;
    if ((fVar5 < -0.13f) &&
        (fVar5 < iVar2->m_vecMoveSpeed.z * -local_68.z +
                     -local_68.x * iVar2->m_vecMoveSpeed.x + iVar2->m_vecMoveSpeed.y * -local_68.y)) {
        this->CarWeAreFocussingOn = this->CarWeAreFocussingOn - 1U & 1;
    }
    if (this->CarWeAreFocussingOn == 0) {
        fVar5 = param_1->CarWeAreFocussingOnI - gTimeStep * gTwoPlayerCarFocusRate;
        uVar4 = 0;
        if (fVar5 <= 0.0) goto LAB_00520945;
    } else {
        fVar5 = gTimeStep * gTwoPlayerCarFocusRate + param_1->CarWeAreFocussingOnI;
        uVar4 = 0x3f800000;
        if (1.0 <= fVar5) {
        LAB_00520945:
            this->CarWeAreFocussingOnI = uVar4 ? 1.0f : 0.0f; // uVar4 is 0 or 0x3f800000 (1.0f bits)
            return;
        }
    }
    param_1->CarWeAreFocussingOnI = fVar5;
    return;
}

// 0x520960
void CCam::Process_Cam_TwoPlayer_Separate_Cars_TopDown() {
    static float TOPDOWNANGLE = 0.4f; // 0x93f400

    CCam* param_1 = this;
    float fVar1;
    float fVar2;
    float fVar3;
    float fVar4;
    float fVar5;
    float fVar6;
    float fVar7;
    CVehicle* iVar8;
    CVehicle* iVar9;
    float fVar10;
    float fVar11;
    float fVar12;
    float fVar13;
    float* pfVar14;
    float* pfVar15;
    CPlayerPed* iVar16;
    double fVar17;
    float local_c;
    CEntity* local_8;

    this->m_fFOV = 80.0f;
    iVar8 = gPlayerInfos[0].m_ped->m_pVehicle;
    local_8 = iVar8;
    if (iVar8 == 0) {
        local_8 = gPlayerInfos[0].m_ped;
    }
    iVar9 = gPlayerInfos[1].m_ped->m_pVehicle;
    iVar16 = (CPlayerPed*)iVar9;
    if (iVar9 == 0) {
        iVar16 = gPlayerInfos[1].m_ped;
    }
    pfVar15 = &iVar16->m_matrix->pos.x;
    if ((intptr_t)iVar16->m_matrix == 0) {
        pfVar15 = &iVar16->m_placement.x;
    }
    if (((intptr_t)local_8->m_matrix) == 0) {
        pfVar14 = &local_8->m_placement.x;
    } else {
        pfVar14 = &local_8->m_matrix->pos.x;
    }
    fVar1 = *pfVar14;
    fVar2 = *pfVar15;
    fVar3 = pfVar14[1];
    fVar4 = pfVar15[1];
    fVar5 = pfVar14[2];
    fVar6 = pfVar15[2];
    fVar12 = (float)0.5;
    // the three differences were dropped by the draft (asm: [pfVar14] - [pfVar15], y first)
    fVar17 = sqrt((double)((fVar3 - fVar4) * (fVar3 - fVar4) + (fVar1 - fVar2) * (fVar1 - fVar2) + (fVar5 - fVar6) * (fVar5 - fVar6)));
    if (iVar8 == 0) {
    LAB_00520a71:
        fVar10 = 0.45f;
        if (iVar9 == 0) goto LAB_00520a85;
    } else {
        if (iVar9 != 0) {
            fVar10 = 1.0;
            goto LAB_00520a85;
        }
        if (iVar8 == 0) goto LAB_00520a71;
    }
    fVar10 = 0.75f;
LAB_00520a85:
    fVar7 = fVar10 - param_1->m_fCameraHeightMultiplier;
    fVar11 = gTimeStep * (float)0.004999999888241291;
    local_c = fVar7;
    if (fVar7 < 0.0) {
        local_c = -fVar7;
    }
    if (fVar11 <= local_c) {
        if (0.0 <= fVar7) {
            fVar10 = param_1->m_fCameraHeightMultiplier + fVar11;
        } else {
            fVar10 = param_1->m_fCameraHeightMultiplier - fVar11;
        }
    }
    param_1->m_fCameraHeightMultiplier = fVar10;
    fVar10 = (float)fVar17 + (float)10.0;
    if ((float)fVar17 + (float)10.0 < (float)30.0) {
        fVar10 = 30.0f;
    }
    fVar10 = param_1->m_fCameraHeightMultiplier * fVar10;
    fVar17 = sin(TOPDOWNANGLE);
    fVar7 = (float)fVar17;
    fVar17 = cos(TOPDOWNANGLE);
    fVar11 = -(float)fVar17;
    this->m_vecFront.x = 0.0f;
    param_1->m_vecFront.y = fVar7;
    fVar13 = (float)0.0;
    param_1->m_vecFront.z = fVar11;
    fVar1 = (fVar1 + fVar2) * fVar12 - fVar13 * fVar10;
    param_1->m_vecSource.x = fVar1;
    fVar2 = (fVar3 + fVar4) * fVar12 - fVar7 * fVar10;
    param_1->m_vecTargetCoorsForFudgeInter.x = fVar1;
    param_1->m_vecSource.y = fVar2;
    fVar1 = fVar12 * (fVar5 + fVar6) - fVar11 * fVar10;
    param_1->m_vecTargetCoorsForFudgeInter.y = fVar2;
    param_1->m_vecSource.z = fVar1;
    param_1->m_vecTargetCoorsForFudgeInter.z = fVar1;
    this->m_vecUp.x = 0.0f;
    param_1->m_vecUp.y = -fVar11;
    param_1->m_vecUp.z = fVar7;
    return;
}

// 0x520c10
CPed* CCam::Get_TwoPlayer_AimVector(CVector* param_2_v) {
    CPlayerPed* iVar9 = gPlayerInfos[0].m_ped;
    if ((gPlayerInfos[0].m_ped->m_pVehicle != 0) &&
        (gPlayerInfos[0].m_ped->m_pVehicle->m_driver != gPlayerInfos[0].m_ped)) {
        iVar9 = gPlayerInfos[1].m_ped;
    }
    unsigned int uVar1 = (unsigned int)iVar9->m_weapons[iVar9->m_currentWeaponSlot].type;
    CWeaponInfo* iVar4 = GetWeaponInfo(uVar1, iVar9->GetCurrentWeaponSkill());
    float* pfPos;
    if (((intptr_t)iVar9->m_matrix) != 0) {
        pfPos = &iVar9->m_matrix->pos.x;
    } else {
        pfPos = &iVar9->m_placement.x;
    }
    float range2 = iVar4->range;
    range2 += range2;
    CPed* target = FindNearestTargetEntityWithScreenCoors(this->m_fX_Targetting, this->m_fY_Targetting, range2, *(CVector*)pfPos, 0, 0);
    CVector r;
    if (target != 0) {
        float* pfVar5;
        if (((intptr_t)target->m_matrix) != 0) {
            pfVar5 = &target->m_matrix->pos.x;
        } else {
            pfVar5 = &target->m_placement.x;
        }
        float rx = pfVar5[0] - m_vecSource.x;
        param_2_v->x = rx;
        r.y = pfVar5[1] - m_vecSource.y;
        r.z = pfVar5[2] - m_vecSource.z;
    } else {
        CVector up;
        CVector cross;
        cross = CrossProduct(m_vecFront, m_vecUp);
        float angle = m_fFOV * 0.01745329238474369 * 0.5;
        float fTan = tan(angle);
        float f2 = (m_fY_Targetting * fTan) / gAspectRatio;
        up.x = m_vecUp.x * f2;
        up.y = m_vecUp.y * f2;
        up.z = m_vecUp.z * f2;
        CVector s;
        s.x = cross.x * m_fX_Targetting;
        s.y = cross.y * m_fX_Targetting;
        s.z = cross.z * m_fX_Targetting;
        s.x *= fTan;
        s.y *= fTan;
        s.z *= fTan;
        CVector sum;
        sum.x = m_vecFront.x + s.x;
        sum.y = m_vecFront.y + s.y;
        sum.z = m_vecFront.z + s.z;
        param_2_v->x = sum.x - up.x;
        r.y = sum.y - up.y;
        r.z = sum.z - up.z;
    }
    param_2_v->y = r.y;
    param_2_v->z = r.z;
    param_2_v->Normalise();
    return target;
}

// name: Android CCamera::AvoidTheGeometry(camPos, targetPos, result, fov)
// 0x520e50
void CCamera::AvoidTheGeometry(float* param_2, float* param_3, float* param_4, float param_5) {
    CCamera* param_1 = this;
    float fParam2; // the float that param_2's slot holds after the pointer reads (0.0 / 1.0 bits)
    float fVar1;
    char cVar2;
    CEntity* pSphereHit; // TestSphereAgainstWorld's result (was int iVar3)
    CEntity* ent;
    CMatrixLink* mtx;
    CVector* pCross;
    float* pfVar4;
    double fVar5;
    double fVar6;
    float fVar7;
    CVector v18;
    CVector v24;
    CVector local_30;
    CVector local_3c;
    CVector local_48;
    CColPoint colPoint; // ProcessLineOfSight's col point (was local_74/70/6c inside a float slot; the point's x/y/z)
    CEntity* local_c; // the hit entity out-param of ProcessLineOfSight (CEntity**): a pointer, not an unsigned int
    float local_8;

    local_8 = 0.0;
    local_3c.x = *param_3 - *param_2;
    local_3c.y = param_3[1] - param_2[1];
    local_3c.z = param_3[2] - param_2[2];
    local_30.x = 0.0;
    local_30.y = 0.0;
    local_30.z = 0.0;
    this->m_vecClearGeometryVec = local_30;
    v18.y = local_3c.x * local_3c.x + local_3c.y * local_3c.y;
    fVar5 = sqrt((double)(local_3c.x * local_3c.x + local_3c.y * local_3c.y + local_3c.z * local_3c.z));
    v24.z = (float)fVar5;
    fVar5 = sqrt((double)(local_3c.x * local_3c.x + local_3c.y * local_3c.y));
    fVar1 = local_3c.x;
    fVar7 = local_3c.y;
    if ((local_3c.x == 0.0) && (local_3c.y == 0.0)) {
        fVar1 = param_1->m_cameraMatrix.up.x;
        fVar7 = param_1->m_cameraMatrix.up.y;
    }
    float yaw = GetATanOfXY(fVar1, fVar7); // the draft dropped this result ([ebp+0xc])
    if (((float)fVar5 != 0.0) || (local_3c.z != 0.0)) {
        fVar5 = (double)GetATanOfXY((float)fVar5, local_3c.z);
        local_8 = (float)fVar5;
    }
    fVar5 = cos(local_8);
    fVar6 = cos(yaw);
    local_30.x = (float)fVar6 * (float)fVar5;
    v18.z = (float)fVar6;
    fVar6 = sin(yaw);
    local_30.y = (float)fVar6 * (float)fVar5;
    fVar5 = sin(local_8);
    local_30.z = (float)fVar5;
    local_3c.x = v24.z * local_30.x;
    local_3c.y = local_30.y * v24.z;
    local_3c.z = v24.z * local_30.z;
    v24.x = *param_3 - local_3c.x;
    fVar1 = param_3[1];
    fVar7 = param_3[2];
    *param_4 = v24.x;
    param_4[1] = fVar1 - local_3c.y;
    v24.z = fVar7 - local_3c.z;
    v24.y = fVar1 - local_3c.y;
    param_4[2] = fVar7 - local_3c.z;
    local_30.Normalise();
    gIgnoredEntity = this->m_pFollowedEntity;
    local_c = 0;
    cVar2 = (int)ProcessLineOfSight((CVector*)param_3, (CVector*)param_4, &colPoint, (CEntity**)(&local_c), 1, 0, 0, 1, 0, 0, 1, 0);
    if (cVar2 != '\0') {
        *param_4 = colPoint.point.x;
        param_4[1] = colPoint.point.y;
        param_4[2] = colPoint.point.z;
        local_3c.x = colPoint.point.x;
        local_3c.y = colPoint.point.y;
        local_3c.z = colPoint.point.z;
        if ((gAvoidTest1 != '\0') &&
            (cVar2 = (int)ProcessLineOfSight((CVector*)param_4, (CVector*)param_3, &colPoint, (CEntity**)(&local_c), 0, 1, 1, 1, 0, 0, 1, 0), cVar2 != '\0')) {
            v24.x = *param_4 - colPoint.point.x;
            v24.z = param_4[2] - colPoint.point.z;
            v24.y = param_4[1] - colPoint.point.y;
            fVar5 = sqrt((double)(v24.y * v24.y + v24.x * v24.x + v24.z * v24.z));
            if (gRwCamera->nearPlane <= (float)fVar5) {
                v24.x = *param_4 - local_3c.x;
                v24.z = param_4[2] - local_3c.z;
                v24.y = param_4[1] - local_3c.y;
                fVar5 = sqrt((double)(v24.y * v24.y + v24.x * v24.x + v24.z * v24.z));
                if ((float)fVar5 < gRwCamera->nearPlane) {
                    *param_4 = local_3c.x;
                    param_4[1] = local_3c.y;
                    param_4[2] = local_3c.z;
                }
            } else {
                *param_4 = colPoint.point.x;
                param_4[1] = colPoint.point.y;
                param_4[2] = colPoint.point.z;
            }
        }
    }
    gIgnoredEntity = 0;
    local_3c.x = *param_3 - *param_4;
    local_3c.y = param_3[1] - param_4[1];
    local_3c.z = param_3[2] - param_4[2];
    CPlayerPed* player = FindPlayerPed(0xffffffff);
    if (player != 0) {
        fVar5 = sqrt((double)(local_3c.y * local_3c.y + local_3c.x * local_3c.x + local_3c.z * local_3c.z));
        fVar1 = (float)fVar5 - fRangePlayerRadius;
        if (fVar1 < gRwCamera->nearPlane) {
            fVar7 = fCloseNearClipLimit;
            if (fCloseNearClipLimit < fVar1) {
                fVar7 = fVar1;
            }
            RwCameraSetNearClipPlane(gRwCamera, fVar7);
        }
    }
    fVar5 = (double)tan((float)(param_5 * (float)3.1415927410125732 / 180.0 * 0.5));
    local_3c.z = gRwCamera->nearPlane;
    fVar1 = local_3c.z * gAspectRatio * fAvoidTweakFOV * (float)fVar5;
    local_3c.x = local_30.x * local_3c.z;
    local_3c.y = local_30.y * local_3c.z;
    local_3c.z = local_3c.z * local_30.z;
    v24.x = local_3c.x + *param_4;
    v24.y = local_3c.y + param_4[1];
    v24.z = local_3c.z + param_4[2];
    fParam2 = 0.0f;
    pSphereHit = TestSphereAgainstWorld(v24, fVar1, 0, 1, 0, 0, 1, 0, 1);
    if (pSphereHit == 0) goto LAB_005216c9;
    local_3c.x = gaTempSphereColPoints[0].point.x - v24.x;
    local_3c.y = gaTempSphereColPoints[0].point.y - v24.y;
    local_3c.z = gaTempSphereColPoints[0].point.z - v24.z;
    v24.x = gaTempSphereColPoints[0].point.x - *param_4;
    v24.z = gaTempSphereColPoints[0].point.z - param_4[2];
    v24.y = gaTempSphereColPoints[0].point.y - param_4[1];
    fVar7 = (gaTempSphereColPoints[0].point.z - param_4[2]) * local_30.z +
            v24.x * local_30.x + (gaTempSphereColPoints[0].point.y - param_4[1]) * local_30.y;
    if ((fVar7 <= fCloseNearClipLimit) || ((float)0.8999999761581421 <= fVar7)) {
        if (fVar7 < fCloseNearClipLimit) {
            RwCameraSetNearClipPlane(gRwCamera, fCloseNearClipLimit);
        }
    } else if (fVar7 < gRwCamera->nearPlane) {
        RwCameraSetNearClipPlane(gRwCamera, fVar7);
    }
    v24.y = fVar1;
    fVar5 = sqrt((double)(local_3c.x * local_3c.x + local_3c.y * local_3c.y + local_3c.z * local_3c.z));
    fVar1 = v24.y - (float)fVar5;
    local_3c.Normalise();
    v18 = gaTempSphereColPoints[0].normal;
    v18.Normalise();
    if (v18.z * -local_3c.z + v18.y * -local_3c.y + v18.x * -local_3c.x < 0.0) {
        v18.x = -v18.x;
        v18.y = -v18.y;
        v18.z = -v18.z;
    }
    ent = this->m_pFollowedEntity;
    v24.x = -(fVar1 * local_3c.x);
    v24.y = -(local_3c.y * fVar1);
    v24.z = -(local_3c.z * fVar1);
    local_48.z = v24.z * v18.z +
               v24.x * v18.x + v24.y * v18.y;
    local_48.x = local_48.z * v18.x;
    param_1->m_vecClearGeometryVec.x = local_48.x;
    local_48.y = v18.y * local_48.z;
    param_1->m_vecClearGeometryVec.y = local_48.y;
    local_48.z = local_48.z * v18.z;
    param_1->m_vecClearGeometryVec.z = local_48.z;
    fParam2 = 1.0f;
    if (((ent == 0) || ((ent->m_typeStatus & 7) != 3)) ||
        (fCloseNearClipLimit + fCloseNearClipLimit <= gRwCamera->nearPlane)) goto LAB_005216c9;
    if (ent->m_matrix == 0) {
        ent->AllocateMatrix();
        ent->m_placement.UpdateMatrix(ent->m_matrix);
    }
    mtx = ent->m_matrix;
    if (0.0 <= v18.z * mtx->up.z +
                   mtx->up.y * v18.y + mtx->up.x * v18.x) {
        mtx = this->m_pFollowedEntity->GetMatrix();
        if (0.5f <
            mtx->up.z * v18.z +
                mtx->up.x * v18.x + mtx->up.y * v18.y) {
            if (param_1->m_fAvoidTheGeometryProbsTimer > 0.5f) {
                this->m_fAvoidTheGeometryProbsTimer = 0;
            }
            fVar1 = param_1->m_fAvoidTheGeometryProbsTimer - gTimeStep;
            goto LAB_0052163d;
        }
    } else {
        if (0.0 <= param_1->m_fAvoidTheGeometryProbsTimer) {
            fVar1 = param_1->m_fAvoidTheGeometryProbsTimer + gTimeStep;
        } else {
            this->m_fAvoidTheGeometryProbsTimer = 0;
            fVar1 = param_1->m_fAvoidTheGeometryProbsTimer + gTimeStep;
        }
    LAB_0052163d:
        param_1->m_fAvoidTheGeometryProbsTimer = fVar1;
    }
    if (this->m_nAvoidTheGeometryProbsDirn == 0) {
        mtx = this->m_pFollowedEntity->m_matrix;
        if (mtx == 0) {
            pfVar4 = &this->m_pFollowedEntity->m_placement.x;
        } else {
            pfVar4 = &mtx->pos.x;
        }
        local_48.y = pfVar4[1] - param_4[1];
        local_48.z = pfVar4[2] - param_4[2];
        local_48.x = *pfVar4 - *param_4;
        pCross = (&(v24 = CrossProduct(local_48, v18)));
        if (pCross->z <= 0.0) {
            this->m_nAvoidTheGeometryProbsDirn = 1;
        } else {
            this->m_nAvoidTheGeometryProbsDirn = 0xffff;
        }
    }
LAB_005216c9:
    fVar5 = pow((double)fAvoidProbTimerDamp, (double)gTimeStep);
    param_1->m_fAvoidTheGeometryProbsTimer = (float)fVar5 * param_1->m_fAvoidTheGeometryProbsTimer;
    WellBufferMe(fParam2, &AvoidTheWallsFraction, &AvoidTheWallsFractionSpeed, 0.2f, 0.05f, false);
    fVar1 = param_1->m_vecClearGeometryVec.y * AvoidTheWallsFraction;
    fVar7 = AvoidTheWallsFraction * param_1->m_vecClearGeometryVec.z;
    param_1->m_vecClearGeometryVec.x = AvoidTheWallsFraction * param_1->m_vecClearGeometryVec.x;
    param_1->m_vecClearGeometryVec.y = fVar1;
    this->m_bMoveCamToAvoidGeom = 1;
    param_1->m_vecClearGeometryVec.z = fVar7;
    return;
}

// black bars above and below the picture (alpha +0xa4 = 0x50 in modes +0x90 0 / 2)
// 0x521770
void CCamera::DrawBorders() {
    CRect r;
    r.top = 1000000.0f;
    r.bottom = -1000000.0f;
    r.left = 1000000.0f;
    r.right = -1000000.0f;
    GetScreenRect(&r);
    if (m_nBlurAlpha == 0 || m_nBlurAlpha == 2)
        m_nMotionBlurAddAlpha = 0x50;
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(1, (void*)0);
    CRect b;
    b.left = -5.0f;
    b.top = r.bottom;
    b.right = (float)(gScreenW + 5);
    b.bottom = -5.0f;
    DrawRect(b, CRGBA(0, 0, 0, 0xff));
    b.left = -5.0f;
    b.top = (float)(gScreenH + 5);
    b.right = (float)(gScreenW + 5);
    b.bottom = r.top;
    DrawRect(b, CRGBA(0, 0, 0, 0xff));
}

// 0x521860
void CCamera::FinishCutscene() {
    SetPercentAlongCutScene(100.0f);
    m_fPositionAlongSpline = 1.0f;
    m_bCutsceneFinished = 1;
}

// 0x521880
bool CCamera::Find3rdPersonCamTargetVector(float range, CVector at, float* start, float* end) {
    CCam* pCam = &m_cams[m_nActiveCam];
    float local_8 = (float)(pCam->m_fFOV * 0.5 * 3.1415927410125732 / 180.0);
    float tn = tan(local_8);
    local_8 = (float)(tn * (CCamera::m_f3rdPersonCHairMultX - 0.5) * 2.0);
    *(CVector*)start = pCam->m_vecSource;
    float local_c = (float)((1.0 / gAspectRatio) * ((0.5 - CCamera::m_f3rdPersonCHairMultY) * 2.0) * tn);
    pCam = &m_cams[m_nActiveCam];
    *(CVector*)end = pCam->m_vecFront;
    pCam = &m_cams[m_nActiveCam];
    if (pCam->GetMode() == 0x31) {
        pCam->Get_TwoPlayer_AimVector((CVector*)end);
    } else {
        float ox = local_c * pCam->m_vecUp.x;
        float oy = pCam->m_vecUp.y * local_c;
        float oz = local_c * pCam->m_vecUp.z;
        end[0] = end[0] + ox;
        end[1] = end[1] + oy;
        end[2] = oz + end[2];
        CVector cross;
        CVector* pCross = (&(cross = CrossProduct(m_cams[m_nActiveCam].m_vecFront, m_cams[m_nActiveCam].m_vecUp)));
        ox = local_8 * pCross->x;
        oy = pCross->y * local_8;
        oz = local_8 * pCross->z;
        end[0] = end[0] + ox;
        end[1] = end[1] + oy;
        end[2] = oz + end[2];
        ((CVector*)end)->Normalise();
    }
    float dx = at.x - start[0];
    float dy = at.y - start[1];
    float dz = at.z - start[2];
    float dot = dx * end[0] + dy * end[1] + dz * end[2];
    float tx = dot * end[0];
    float ty = end[1] * dot;
    float tz = dot * end[2];
    float rx = range * end[0];
    float ry = end[1] * range;
    float rz = range * end[2];
    start[0] = start[0] + tx;
    start[1] = start[1] + ty;
    start[2] = tz + start[2];
    end[0] = start[0] + rx;
    end[1] = start[1] + ry;
    end[2] = start[2] + rz;
    return true;
}

// heights under this entity from a vertical line test (redone after it moved more than 20 on
// an axis): which 2 = the hit model's bbox top, 1 = the hit z, else the ground z
// 0x521af0
float CCamera::CalculateGroundHeight(int which) {
    static float fGroundHeightBase; // 0xbfd3a0 ground z (hit z, or the bbox bottom of a small hit model), >= 0
    static float fGroundHeightTop; // 0xbfd3a4 the hit model's bbox top
    static float fGroundHeight; // 0xbfd3a8 the hit z

    static CVector fLastPosnCalcuation(0.0f, 0.0f, 0.0f); // 0xbfd3ac
    CVector* p = m_matrix ? &m_matrix->pos : (CVector*)&m_placement;
    CVector pos = *p;
    if (fabs(fLastPosnCalcuation.x - pos.x) > 20.0f || fabs(fLastPosnCalcuation.y - pos.y) > 20.0f || fabs(fLastPosnCalcuation.z - pos.z) > 20.0f) {
        pos.z = 1000.0f;
        CColPoint colPoint;
        CEntity* hit;
        if (ProcessVerticalLine(&pos, -1000.0f, &colPoint, &hit, true, false, false, false, true, false, false)) {
            float z = colPoint.point.z;
            fGroundHeight = z;
            CEntity* h = hit;
            CVector* hp = h->m_matrix ? &h->m_matrix->pos : (CVector*)&h->m_placement;
            float* bb = (*(float**)&gModelInfos[h->m_modelIndex]->m_pColModel); // col model: min, max
            fGroundHeightTop = bb[5] + hp->z;
            if (bb[3] - bb[0] <= 120.0 && bb[4] - bb[1] <= 120.0)
                z = bb[2] + hp->z;
            fGroundHeightBase = z;
            if (fGroundHeightBase < 0.0f)
                fGroundHeightBase = 0.0f;
        }
        fLastPosnCalcuation = *(m_matrix ? &m_matrix->pos : (CVector*)&m_placement);
    }
    if (which == 2)
        return fGroundHeightTop;
    if (which == 1)
        return fGroundHeight;
    return fGroundHeightBase;
}

// The four frustum plane normals (+0xb24, camera space) from the fov, through the camera
// matrix into +0xb54 (or +0xb84), and each one's dot with the camera position into +0xbb4 (+0xbc4).
// 0x521d00
void CCamera::CalculateFrustumPlanes(bool second) {
    float a = (float)(gFov * 0.017452778f * 0.5);
    float c = cos(a);
    float s = sin(a);
    CVector p0 = CVector(c, -s, 0.0f);
    CVector* pl = &this->m_avecFrustumNormals[0];
    *pl = p0;
    CVector p1 = CVector(-c, -s, 0.0f);
    this->m_avecFrustumNormals[1] = p1;
    float r = (float)gScreenH / gScreenW;
    float cr = c * r, sr = -(s * r);
    CVector p2 = CVector(0.0f, sr, -cr);
    this->m_avecFrustumNormals[2] = p2;
    CVector p3 = CVector(0.0f, sr, cr);
    this->m_avecFrustumNormals[3] = p3;
    CVector* out = second ? this->m_vecFrustumWorldNormals_Mirror : this->m_vecFrustumWorldNormals;
    float* d = second ? this->m_fFrustumPlaneOffsets_Mirror : this->m_fFrustumPlaneOffsets;
    TransformVectors(out, 4, &this->m_cameraMatrix, &this->m_avecFrustumNormals[0]);
    for (int i = 0; i < 4; i++, out++) {
        CVector n = *out;
        CVector* p = ((CPlaceable*)this)->GetPosition();
        d[i] = p->y * n.y + p->x * n.x + p->z * n.z;
    }
}

// The inverse of the camera matrix into +0xa4c, the frustum planes (0x521d00), the forward
// direction normalised in 2d into +0xdc (with the heading into +0x150 on request).
// 0x521f00
void CCamera::CalculateDerivedValues(bool second, bool setHeading) {
    this->m_matInverse = InvertByValue(&this->m_cameraMatrix);
    CalculateFrustumPlanes(second);
    if (this->m_cameraMatrix.up.x == 0.0f && this->m_cameraMatrix.up.y == 0.0f)
        this->m_cameraMatrix.up.x = 0.0001f;
    else if (setHeading)
        this->Orientation = atan2(this->m_cameraMatrix.up.x, this->m_cameraMatrix.up.y);
    float x = this->m_cameraMatrix.up.x;
    this->CamFrontXNorm = x;
    float y = this->m_cameraMatrix.up.y;
    this->CamFrontYNorm = y;
    float len = sqrt(y * y + x * x);
    if (len == 0.0f) {
        this->CamFrontXNorm = 1.0f;
        return;
    }
    this->CamFrontXNorm = x / len;
    this->CamFrontYNorm = y / len;
}

// 0x522050
void CCamera::StartTransition(int requestedMode) {
    static float fTestSyphonPedCatchUp = 1.0f; // 0x93f404
    static int fTestSyphonPedDuration = 400; // 0x93f408
    static float fTestFixedSyphonPedCatchUp = 0.8f; // 0x93f40c
    static int fTestFixedSyphonPedDuration = 1000; // 0x93f410
    static float fTestFixedSyphonPedMoving = 0.2f; // 0x93f414
    static float fTestSyphonPedMoving; // 0xbfd3bc

    CCam* active = &m_cams[m_nActiveCam];
    short oldMode = active->m_nMode;
    short mode = (short)requestedMode;
    CEntity* target = m_pFollowedEntity;
    const double halfPi = (double)HALF_PI;
    const double pi = (double)PI;
    this->m_fFractionInterToStopMoving = 0.25f;
    this->m_fFractionInterToStopCatchUp = 0.75f;
    this->m_bItsOkToLookJustAtThePlayer = 0;
    this->m_bUseTransitionBeta = 0;
    if (CameraModeUsesTargetHeading(oldMode) && (target->m_type == 3)) {
        float heading = (float)(GetATanOfXY(active->m_vecFront.x, active->m_vecFront.y) - halfPi);
        ((CPed*)target)->m_fCurrentRotation = heading;
        ((CPed*)target)->m_fAimingRotation = heading;
    }
    active->m_vecCamFixedModeVector = this->m_vecFixedModeVector;
    SetTransitionTarget(&m_cams[m_nActiveCam], target);
    active->m_vecCamFixedModeSource = this->m_vecFixedModeSource;
    active->m_vecCamFixedModeUpOffSet = this->m_vecFixedModeUpOffSet;
    active->m_bCamLookingAtVector = this->m_bLookingAtVector;
    if (mode == 3 || mode == 0x16) {
        active->m_fBetaSpeed = 0.0f;
    } else if (mode == 4) {
        if (this->m_bJustCameOutOfGarage) {
            active->m_fHorizontalAngle =
                (float)(GetATanOfXY(active->m_vecFront.x, active->m_vecFront.y) + pi);
            active->m_fTransitionBeta = 0.0f;
        }
        if (this->m_bTargetJustCameOffTrain)
            this->m_bCamDirectlyInFront = 1;
        if (oldMode == 0x12) {
            this->m_bUseTransitionBeta = 1;
            float heading = GetATanOfXY(active->m_vecFront.x, active->m_vecFront.y);
            // sic: the original compares this heading with itself.
            float delta = heading - heading;
            if (fabsf(delta) <= halfPi)
                heading = (float)(heading + pi + 0.9599310755729675);
            else
                heading = (float)(heading + 0.9599310755729675);
            active->m_fTransitionBeta = heading;
        }
    } else if (CameraModeUsesTargetHeading(mode)) {
        CEntity* subject = ((CEntity*)FindPlayerVehicle(-1, false));
        if (!subject)
            subject = (CEntity*)FindPlayerPed(-1);
        CVector& front = subject->m_matrix->up;
        active->m_fHorizontalAngle = atan2f(front.x, front.y);
        active->m_fVerticalAngle = 0.0f;
    } else if (mode == 0x12 && this->m_bLookingAtPlayer == 1 && !this->m_bJustCameOutOfGarage) {
        this->m_bUseTransitionBeta = 1;
        active->m_fTransitionBeta = GetATanOfXY(active->m_vecFront.x, active->m_vecFront.y);
    } else if (mode == 0x1d) {
        active->m_fVerticalAngle = (PI / 12.0f);
    }

    if (!((oldMode == 4 && mode == 0x12) || (oldMode == 0x12 && mode == 4))) {
        float angle = active->m_fHorizontalAngle;
        active->Init();
        active = &m_cams[m_nActiveCam];
        active->m_fHorizontalAngle = angle;
    }
    active->m_nMode = mode;

    this->m_nTransitionDuration = 1350;
    bool fastBlend = false;
    bool oldFast = oldMode == 0x1c || oldMode == 4 || oldMode == 0xb || oldMode == 0x35;
    if (mode == 0xb && oldMode == 0x1c) {
        this->m_nTransitionDuration = 1800;
    } else if (mode == 0x12 && (oldFast || oldMode == 0x23)) {
        this->m_nTransitionDuration = 750;
        this->m_fFractionInterToStopMoving = 0.1f;
        this->m_fFractionInterToStopCatchUp = 0.9f;
    } else if (oldMode == 0x23) {
        this->m_fFractionInterToStopMoving = fTestFixedSyphonPedMoving;
        this->m_nTransitionDuration = fTestFixedSyphonPedDuration;
        this->m_fFractionInterToStopCatchUp = fTestFixedSyphonPedCatchUp;
    } else if (oldMode == 0xf) {
        this->m_fFractionInterToStopMoving = 0.05f;
        this->m_fFractionInterToStopCatchUp = 0.95f;
    } else if (this->m_bPlayerWasOnBike && mode == 4 && oldMode == 0x12) {
        this->m_nTransitionDuration = 800;
        this->m_fFractionInterToStopMoving = 0.02f;
        this->m_fFractionInterToStopCatchUp = 0.98f;
    } else if ((mode == 0x12 || mode == 0x16) &&
               (oldMode == 0x27 || oldMode == 0x28 || oldMode == 0x29 || oldMode == 0x2a ||
                oldMode == 0x2b || oldMode == 0x2e || oldMode == 0x34)) {
        this->m_nTransitionDuration = 1;
        this->m_fFractionInterToStopMoving = 0.0f;
        this->m_fFractionInterToStopCatchUp = 1.0f;
    } else if (mode == 0x35) {
        this->m_fFractionInterToStopMoving = fTestSyphonPedMoving;
        this->m_nTransitionDuration = fTestSyphonPedDuration;
        this->m_fFractionInterToStopCatchUp = fTestSyphonPedCatchUp;
        fastBlend = true;
    } else if (oldFast && (mode == 4 || mode == 0x1c || mode == 0xb || mode == 0x23)) {
        this->m_nTransitionDuration = 350;
        this->m_fFractionInterToStopMoving = 0.1f;
        this->m_fFractionInterToStopCatchUp = 0.9f;
        fastBlend = true;
    }

    this->m_bTransitionState = 1;
    this->m_nTimeTransitionStart = gTimeMs;
    this->m_uiTransitionJUSTStarted = 1;
    if (!this->m_bDoingSpecialInterp) {
        this->m_cvecStartingSourceForInterPol = active->m_vecSource;
        this->m_cvecStartingTargetForInterPol = active->m_vecTargetCoorsForFudgeInter;
        this->m_cvecStartingUpForInterPol = active->m_vecUp;
        m_fStartingAlphaForInterPol = active->m_fTrueAlpha;
        m_fStartingBetaForInterPol = active->m_fTrueBeta;
    } else {
        m_cvecStartingSourceForInterPol = SourceDuringInter;
        m_cvecStartingTargetForInterPol = TargetDuringInter;
        m_cvecStartingUpForInterPol = UpDuringInter;
        m_fStartingAlphaForInterPol = this->m_fAlphaDuringInterPol;
        m_fStartingBetaForInterPol = this->m_fBetaDuringInterPol;
    }
    active->m_bCamLookingAtVector = this->m_bLookingAtVector;
    active->m_vecCamFixedModeVector = m_vecFixedModeVector;
    active->m_vecCamFixedModeSource = m_vecFixedModeSource;
    active->m_vecCamFixedModeUpOffSet = m_vecFixedModeUpOffSet;
    active->m_nMode = mode;
    SetTransitionTarget(&m_cams[m_nActiveCam], m_pFollowedEntity);
    this->m_bTransitionState = 1;
    this->m_nTimeTransitionStart = gTimeMs;
    this->m_uiTransitionJUSTStarted = 1;
    this->m_fStartingFOVForInterPol = active->m_fFOV;
    m_cvecSourceSpeedAtStartInter.x = active->m_deltas.pos.x;
    m_cvecSourceSpeedAtStartInter.y = active->m_deltas.pos.y;
    m_cvecSourceSpeedAtStartInter.z = active->m_deltas.pos.z;
    m_cvecTargetSpeedAtStartInter = active->m_deltas.target;
    m_cvecUpSpeedAtStartInter = active->m_deltas.up;
    this->m_fAlphaSpeedAtStartInter = active->m_fAlphaSpeedOverOneFrame;
    this->m_fBetaSpeedAtStartInter = active->m_fBetaSpeedOverOneFrame;
    this->m_fFOVSpeedAtStartInter = active->m_fFovSpeedOverOneFrame;

    if (this->m_bLookingAtPlayer) {
        this->m_fFractionInterToStopMovingTarget = 0.0f;
        this->m_fFractionInterToStopCatchUpTarget = 1.0f;
        this->m_nTransitionDurationTargetCoors = fastBlend ? 350 : 600;
        return;
    }
    if (this->m_bScriptParametersSetForInterPol == 1) {
        this->m_fFractionInterToStopMoving = this->m_fScriptPercentageInterToStopMoving;
        this->m_nTransitionDuration = this->m_nScriptTimeForInterpolation;
        this->m_fFractionInterToStopCatchUp = this->m_fScriptPercentageInterToCatchUp;
    }
    this->m_fFractionInterToStopMovingTarget = this->m_fFractionInterToStopMoving;
    this->m_nTransitionDurationTargetCoors = this->m_nTransitionDuration;
    this->m_fFractionInterToStopCatchUpTarget = this->m_fFractionInterToStopCatchUp;
}

// 0x522b20
void CCamera::StartTransitionWhenNotFinishedInter(int a0) {
    m_bDoingSpecialInterp = 1;
    StartTransition(a0);
}

// three timed blends: while now <= end, progress (now - start) / (end - start) to a setter; after
// the end, a flag when the done-flag is set
// Every 12th frame, the height of the ground above a point ahead of the camera (+0x15c, 20 when
// none; previous in +0x160), blended over the frames in between into +0x158.
// 0x522b30
void CCamera::CameraPedModeSpecialCases() {
    short mode = (short)this->m_cams[this->m_nActiveCam].m_nMode;
    CVector* cp = m_matrix ? &m_matrix->pos : (CVector*)&m_placement;
    CVector p;
    if ((mode == 0x10 || mode == 7 || mode == 0x27 || mode == 0x28 || mode == 0x34 || mode == 0x2a || mode == 0x2b || mode == 0x29 || mode == 0x2d || mode == 0x2e || mode == 0x22 || mode == 8 || mode == 0x33) && (this->m_pFollowedEntity->m_typeStatus & 7) == 3) {
        p.x = cp->x + this->m_cameraMatrix.up.x * 0.5;
        p.y = cp->y + this->m_cameraMatrix.up.y * 0.5;
        p.z = cp->z + this->m_cameraMatrix.up.z * 0.5;
    } else {
        p.x = cp->x + this->m_cameraMatrix.up.x * 5.0;
        p.y = cp->y + this->m_cameraMatrix.up.y * 5.0;
        p.z = cp->z + this->m_cameraMatrix.up.z * 5.0;
    }
    short n = (short)(gFrameCounter % 12);
    if (n == 0) {
        this->SoundDistUpAsReadOld = this->SoundDistUpAsRead;
        CColPoint col;
        CEntity* hit;
        this->SoundDistUpAsRead = ProcessVerticalLine(&p, p.z + 20.0, &col, &hit, true, false, false, false, true, false, false)
                       ? col.point.z - p.z
                       : 20.0f;
    }
    float t = (float)(n + 1) / 6.0f;
    this->SoundDistUp = (1.0f - t) * this->SoundDistUpAsReadOld + this->SoundDistUpAsRead * t;
}

// 0x522d20
unsigned int CCam::GetLookOverShoulderPos(CEntity* param_1, CEntity* param_2, float* param_3, float* param_4) {
    float* pfVar3;
    CVector origin;
    CVector d;
    CVector up;
    CVector side;

    if ((param_1 != 0) && (param_2 != 0)) {
        CEntity* pEnt = param_2;
        if (pEnt->m_matrix != 0) {
            pfVar3 = &pEnt->m_matrix->pos.x;
        } else {
            pfVar3 = &pEnt->m_placement.x;
        }
        origin = *(CVector*)pfVar3;
        d.x = param_3[0] - origin.x;
        d.y = param_3[1] - origin.y;
        d.z = param_3[2] - origin.z;
        up.x = 0.0f;
        up.y = 0.0f;
        up.z = 1.0f;
        side = CrossProduct(d, up);
        side.Normalise();
        up.x = ARRESTDIST_RIGHTOF_COP * side.x;
        up.y = side.y * ARRESTDIST_RIGHTOF_COP;
        up.z = ARRESTDIST_RIGHTOF_COP * side.z;
        origin.x = up.x + origin.x;
        origin.y = up.y + origin.y;
        origin.z = up.z + origin.z;
        d.Normalise();
        if (-0.7071f > d.z) {
            d.z = -0.7071f;
            float fVar1 = sqrt(d.x * d.x + d.y * d.y);
            fVar1 = (float)(fVar1 / 0.707099974155426); // original divides by a double
            if (0.0f >= fVar1) {
                d.Normalise();
            } else {
                d.x = d.x / fVar1;
                d.y = d.y / fVar1;
                d.Normalise();
            }
        } else {
            if (0.0 < d.z) {
                d.z = 0.0;
                d.Normalise();
            }
        }
        CVector t;
        t.x = ARRESTDIST_BEHIND_COP * d.x;
        t.y = ARRESTDIST_BEHIND_COP * d.y;
        t.z = ARRESTDIST_BEHIND_COP * d.z;
        origin.x = origin.x - t.x;
        origin.y = origin.y - t.y;
        origin.z = origin.z - t.z;
        up.x = param_3[0] - origin.x;
        up.y = param_3[1] - origin.y;
        up.z = param_3[2] - origin.z;
        d = up;
        float fVar1 = sqrt(d.x * d.x + d.y * d.y + d.z * d.z);
        if ((fVar1 < ARRESTDIST_MINFROM_PLAYER) && (0.0f < fVar1)) {
            fVar1 = ARRESTDIST_MINFROM_PLAYER / fVar1;
            d.x = fVar1 * up.x;
            d.y = fVar1 * d.y;
            d.z = fVar1 * d.z;
        }
        param_4[0] = param_3[0] - d.x;
        param_4[1] = param_3[1] - d.y;
        param_4[2] = param_3[2] - d.z;
        return 1;
    }
    return 0;
}

// 0x522f90
bool CCam::GetLookAlongGroundPos(CEntity* param_1, CEntity* param_2, float* param_3, float* param_4) {
    float fVar1;
    float fVar2;
    float fVar3;

    if ((param_1 != 0) && (param_2 != 0)) {
        CVector pos = *PLACEABLE_POS(param_2);
        CVector local_10(param_3[0] - pos.x, param_3[1] - pos.y, 0.0f);
        local_10.Normalise();
        CVector v; v.x = local_10.x * ARRESTDIST_ALONG_GROUND; v.y = local_10.y * ARRESTDIST_ALONG_GROUND; v.z = local_10.z * ARRESTDIST_ALONG_GROUND;
        *(CVector*)param_4 = CVector(param_3[0] + v.x, param_3[1] + v.y, param_3[2] + v.z);
        CVector c = ARRESTDIST_SIDE_GROUND * CrossProduct(local_10, CVector(0.0f, 0.0f, 1.0f));
        param_4[0] = param_4[0] + c.x;
        param_4[1] = param_4[1] + c.y;
        param_4[2] = param_4[2] + c.z;
        fVar3 = param_3[2] + (float)5.0;
        param_4[2] = fVar3;
        bool bGround = false;
        float groundZ = GroundZ(param_4[0], param_4[1], fVar3, &bGround, (CEntity**)0);
        if (bGround) {
            param_4[2] = (float)(ARRESTDIST_ABOVE_GROUND + groundZ);
        }
        return true;
    }
    return false;
}

// 0x523100
bool CCam::GetLookFromLampPostPos(CEntity* param_1, CEntity* param_2, float* param_3, float* param_4) {
    CEntity** piVar1;
    CBike* iVar2;
    float fVar3;
    float* pfVar4;
    char cVar5;
    unsigned int uVar6;
    float* pfVar7;
    CColModel* pColModel;
    short nCount; // the count FindObjectsByPositionInRange stores (its out slot was param_3)
    double fVar9;
    CEntity* local_94[16];
    CVector local_54;
    CVector local_48;
    CEntity* local_30;
    float local_2c;
    unsigned int local_28;
    CVector local_24;
    CVector local_18;
    float local_c;
    float local_8;

    pfVar4 = param_3;
    local_30 = 0;
    FindObjectsByPositionInRange((CVector*)param_3, 30.0f, 1, &nCount, 0xf, (CEntity**)local_94, 0, 0, 0, 1, 1);
    local_2c = 10000.0f;
    local_28 = 0;
    if (0 < nCount) {
        do {
            iVar2 = (CBike*)local_94[(short)local_28];
            piVar1 = local_94 + (short)local_28;
            if (((iVar2->m_flags & 4) != 0) || ((iVar2->m_flags & 0x40000) != 0)) {
                if (((intptr_t)iVar2->m_matrix) == 0) {
                    ((CPlaceable*)iVar2)->AllocateMatrix();
                    iVar2->m_placement.UpdateMatrix((CMatrix*)((void*)((uintptr_t)iVar2->m_matrix)));
                }
                if ((float)0.8999999761581421 < iVar2->m_matrix->at.z) {
                    iVar2 = (CBike*)*piVar1;
                    cVar5 = bIsLampPost((int)iVar2->m_modelIndex);
                    if (cVar5 != '\0') {
                        pfVar7 = iVar2->m_matrix ? &iVar2->m_matrix->pos.x : &iVar2->m_placement.x;
                        local_48.x = *pfVar7 - *pfVar4;
                        local_48.y = pfVar7[1] - pfVar4[1];
                        local_c = local_48.x * local_48.x + local_48.y * local_48.y;
                        fVar9 = sqrt((double)local_c);
                        local_c = (float)fVar9;
                        if ((5.0f < local_c) &&
                            (local_8 = ARRESTCAM_LAMP_BEST_DIST - local_c, local_8 = ABS(local_8), local_8 < local_2c)) {
                            pColModel = iVar2->GetColModel();
                            local_18 = pColModel->m_vecMax;
                            iVar2 = (CBike*)*piVar1;
                            if (((intptr_t)iVar2->m_matrix) == 0) {
                                ((CPlaceable*)iVar2)->AllocateMatrix();
                                iVar2->m_placement.UpdateMatrix((CMatrix*)((void*)((uintptr_t)iVar2->m_matrix)));
                            }
                            pfVar7 = (float*)(intptr_t)MultiplyMatrixWithVector(&local_54, (CMatrix*)((uintptr_t)iVar2->m_matrix), &local_18);
                            local_18 = *(CVector*)pfVar7;
                            CVector tmpd = local_18 - *(CVector*)pfVar4;
                            local_24 = tmpd;
                            local_24.Normalise();
                            local_24.x = *pfVar4 + local_24.x;
                            local_24.y = pfVar4[1] + local_24.y;
                            local_24.z = pfVar4[2] + local_24.z;
                            cVar5 = (int)IsLineOfSightClear(&local_18, &local_24, 1, 0, 0, 0, 0, 1, 1);
                            if (cVar5 != '\0') {
                                local_8 = ARRESTCAM_LAMP_BEST_DIST - local_c;
                                local_30 = *piVar1;
                                *(CVector*)param_4 = local_18;
                                local_8 = ABS(local_8);
                                local_2c = local_8;
                            }
                        }
                    }
                }
            }
            local_28 = local_28 + 1;
        } while ((short)local_28 < nCount);
        if (local_30 != 0) {
            return true;
        }
    }
    return false;
}

// asm: +0xca0 = 1, +0xc90 = 1.0, +0xc94 = now, +0xc98 = now + the first argument; the four ints are unused
// 0x523380
void CCamera::AddShake(float duration, int unused0, int unused1, int unused2, int unused3) {
    float now;

    this->m_nShakeType = 1;
    this->m_fShakeIntensity = 1.0f;
    now = (float)gTimeMs;
    this->m_fStartShakeTime = now;
    this->m_fEndShakeTime = now + duration;
    return;
}

// 0x5233d0
void CCamera::ProcessVectorTrackLinearScript() {
    float now = (float)gTimeMs;
    if (now <= this->m_fTrackLinearEndTime)
        ProcessVectorTrackLinear((now - this->m_fTrackLinearStartTime) / (this->m_fTrackLinearEndTime - this->m_fTrackLinearStartTime));
    else if (this->m_bCameraPersistTrack)
        this->m_bVecTrackLinearProcessed = 1;
}

// 0x523440
void CCamera::ProcessVectorMoveLinearScript() {
    float now = (float)gTimeMs;
    if (now <= this->m_fMoveLinearEndTime)
        ProcessVectorMoveLinear((now - this->m_fMoveLinearStartTime) / (this->m_fMoveLinearEndTime - this->m_fMoveLinearStartTime));
    else if (this->m_bCameraPersistPosition)
        this->m_bVecMoveLinearProcessed = 1;
}

// 0x5234b0
void CCamera::ProcessFOVLerpScript() {
    float now = (float)gTimeMs;
    if (now <= this->m_fEndZoomTime)
        ProcessFOVLerp((now - this->m_FOVLerpStartTime) / (this->m_fEndZoomTime - this->m_FOVLerpStartTime));
    else if (this->m_bBlockZoom)
        this->m_bFOVLerpProcessed = 1;
}

// steps table entry +0xca0 with the strength +0xc90 and turns the active sub-camera's front by its
// matrix and its up by its roll (entries 1..5 get their parameters on the first call)
// 0x523520
void CCamera::ProcessShakeAtTime(float t) {
    static char gInitShakeCams; // 0xbfd3c0 the table below set up

    if (!gInitShakeCams) {
        gInitShakeCams = 1;
        SetShakePreset(1, 0.01f, 15, 0.001f);
        SetShakePreset(2, 0.04f, 20, 0.001f);
        SetShakePreset(3, 0.01f, 10, 0.0005f);
        SetShakePreset(4, 0.01f, 20, 0.002f);
        SetShakePreset(5, 0.01f, 2, 0.003f);
    }
    CHandShaker* e = &gHandShaker[this->m_nShakeType];
    e->Process(this->m_fShakeIntensity); // sic: t is not used
    float roll = e->angZ * this->m_fShakeIntensity;
    CVector* front = &m_cams[this->m_nActiveCam].m_vecFront;
    CVector* up = &m_cams[this->m_nActiveCam].m_vecUp;
    CVector tmp, side;
    *front = (tmp = Multiply3x3_VM(*front, e->resultMat));
    front->Normalise();
    up->x = sin(roll);
    up->y = 0.0f;
    up->z = cos(roll);
    side = (tmp = CrossProduct(*front, *up));
    side.Normalise();
    *up = (tmp = CrossProduct(side, *front));
    if (front->x == 0.0f && front->y == 0.0f) {
        front->x = 0.0001f;
        front->y = 0.0001f;
    }
    side = (tmp = CrossProduct(*front, *up));
    side.Normalise();
    *up = (tmp = CrossProduct(side, *front));
}

// 0x5239e0
void CCamera::ProcessScriptedCommands() {
    this->ProcessVectorMoveLinearScript();
    this->ProcessVectorTrackLinearScript();
    this->ProcessFOVLerpScript();
}

// 0x523a00
float CCamera::GetRoughDistanceToGround() {
    float groundZ = CalculateGroundHeight(0);
    const float sourceZ = m_cams[m_nActiveCam].m_vecSource.z;
    return sourceZ - groundZ;
}

// near clip plane for the frame: lowered for a distant a-b, near boats/planes (veh +0x594 4 or 3)
// and peds (in a vehicle: from the ped model's planes against the active sub-camera; else
// by tasks / water), then the peds around a are taken out of the sweep (0x413980)
// 0x523a30
void CCamera::ImproveNearClip(CEntity* veh, CEntity* ped, CVector* a, CVector* b) {
    static float neverMoreThanThisClip = 0.3f; // 0x93f418
    static float nearestMinClipDist = 0.02f; // 0x93f41c
    static float gAfroScaler = 1.0f; // 0x93f420
    static float gScaleOfDistToPedClip = 0.3f; // 0x93f424
    static float gFlyingPedNearClip = 2.0f; // 0x93f428
    static float gSwimClipUnderWater = 0.1f; // 0x93f42c
    static float gSwimClipCloseToWater = 0.1f; // 0x93f430
    static float gWaterSurfaceDeltaTolerance = 0.3f; // 0x93f434
    static float gCloseHeliClip = 0.1f; // 0x93f438
    static float gScaleOfDistToVehicleClip = 0.1f; // 0x93f43c
    static float gFlyingVehicleNearClip = 5.0f; // 0x93f440
    static float gDist2GroundHeightTrigger = 10.0f; // 0x93f444
    static float gIgnoreThisCollisionDist = 0.3f; // 0x93f448
    static float gNonVerticalNearClipTarget = 1.0f; // 0x93f44c
    static float gDistToImproveNonVerticalClip = 10.0f; // 0x93f450

    CCam& cam = m_cams[m_nActiveCam]; // the active sub-camera
    CVector d = CVector(a->x - b->x, a->y - b->y, a->z - b->z);
    float dist = sqrt(d.x * d.x + d.y * d.y + d.z * d.z);
    if (dist > gDistToImproveNonVerticalClip) {
        float n = gNonVerticalNearClipTarget * gCurDistForCam;
        if (gRwCamera->nearPlane < n)
            RwCameraSetNearClipPlane(gRwCamera, n);
    }
    float clip;
    if (veh) {
        int type = ((CVehicle*)veh)->m_nVehicleSubType;
        if (type != 4 && type != 3)
            goto done;
        if (gIgnoreThisCollisionDist < gCurDistForCam) {
            float h = cam.m_vecSource.z - CalculateGroundHeight(0); // = 0x523a00, called directly
            if (gDist2GroundHeightTrigger < h) {
                RwCamera* rwcam = gRwCamera;
                float cur = rwcam->nearPlane;
                CVector e = CVector(a->x - b->x, a->y - b->y, a->z - b->z);
                float n = gFlyingVehicleNearClip * gCurDistForCam;
                float m = sqrt(e.x * e.x + e.y * e.y + e.z * e.z) * gScaleOfDistToVehicleClip;
                if (n > m)
                    n = m;
                if (cur < n)
                    RwCameraSetNearClipPlane(rwcam, n);
            }
            goto done;
        }
        if (type != 3)
            goto done;
        clip = gCloseHeliClip;
    } else {
        if (!ped)
            goto done;
        if (((CPed*)ped)->m_pedFlagBytes[0] & 1) {
            float fovRad = (float)((float)(90.0 - (float)(gCamera.m_cams[gCamera.m_nActiveCam].m_fFOV * 0.5)) * PI / 180.0);
            float lim = sin(fovRad) * gLastRadiusUsedInCollisionPreventionOfCamera;
            float m = 999999.0f;
            CPedModelInfo* mi = (CPedModelInfo*)gModelInfos[ped->m_modelIndex];
            mi->AnimatePedColModelSkinnedWorld(ped->m_rwObject);
            CCam& ac = m_cams[m_nActiveCam];
            CVector& front = ac.m_vecFront;
            CVector& src = *ac.GetSource();
            CColSphere* pl = mi->m_pHitColModel->m_pColData->m_pSpheres; // the ped's 12 hit spheres (the 0x14-byte records at +0x8)
            float base = src.x * front.x + src.y * front.y + src.z * front.z;
            for (int i = 0; i < 12; i++) {
                float t = pl[i].m_center.x * front.x + pl[i].m_center.y * front.y + front.z * pl[i].m_center.z;
                t = t - base;
                t = t - pl[i].m_radius;
                if (pl[i].m_Surface.m_nPiece == 9)
                    t = t - gAfroScaler * pl[i].m_radius;
                if (m > t)
                    m = t;
            }
            if (lim < m)
                m = lim;
            else if (m < nearestMinClipDist)
                m = nearestMinClipDist;
            if (m > neverMoreThanThisClip)
                m = neverMoreThanThisClip;
            float r = (float)(m * 100.0);
            RwCameraSetNearClipPlane(gRwCamera, (float)((double)(int)r / 100.0));
            goto done;
        }
        CPedIntelligence* intel = ((CPed*)ped)->m_intelligence;
        bool para = intel->GetUsingParachute();
        CTaskSimpleSwim* t = (CTaskSimpleSwim*)intel->GetTaskSwim();
        if (!t) {
            if (!para && !intel->GetTaskJetPack())
                goto done;
            float h = GetRoughDistanceToGround();
            if (gDist2GroundHeightTrigger < h) {
                CVector e = CVector(a->x - b->x, a->y - b->y, a->z - b->z);
                float n = Min((e.Magnitude() * gScaleOfDistToPedClip), (gFlyingPedNearClip * gCurDistForCam));
                if (gRwCamera->nearPlane < n)
                    RwCameraSetNearClipPlane(gRwCamera, n);
            }
            goto done;
        }
        bool type4 = t->m_nSwimState == 4;
        float level = 0.0f;
        bool water = GetWaterLevel(a->x, a->y, a->z, &level, false, 0);
        bool close = fabs(level - a->z) < gWaterSurfaceDeltaTolerance;
        if (water && close) {
            RwCameraSetNearClipPlane(gRwCamera, gSwimClipCloseToWater);
            goto done;
        }
        if (!type4 || this->m_nPedZoom != 1)
            goto done;
        clip = gSwimClipUnderWater;
    }
    RwCameraSetNearClipPlane(gRwCamera, clip);
done:
    RemovePedsFromSweep(a, &this->m_cams[m_nActiveCam].m_vecFront);
}

// reads the camera target's pose into the caller's locals: the entity twice, its position, the saved vector at
// 0xbfd208, then at / right / up from its matrix (from the heading when it has none), the move and turn speeds with
// their lengths, and the bound sphere (names from the fields read)
// 0x524170
void CCam::GetCoreDataForDWCineyCamMode(CEntity** ent1, CEntity** ent2, CVector* pos, CVector* saved, CVector* at, CVector* right, CVector* up, CVector* moveSpeed, float* moveLength, CVector* turnSpeed, float* turnLength, CColSphere* sphere) {
    CEntity* ent = this->m_pCamTargetEntity;
    CVector v;
    *ent1 = ent;
    *ent2 = ent;
    CVector* p = ent->m_matrix ? &ent->m_matrix->pos : ent->m_placement.GetPos();
    *pos = *p;
    *saved = gCamSourceCopy;
    CMatrixLink* mtx = (*ent2)->m_matrix;
    if (mtx) {
        v = mtx->at;
    } else {
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 1.0f;
    }
    *at = v;
    ent = *ent2;
    mtx = ent->m_matrix;
    if (mtx) {
        v = mtx->right;
    } else {
        v.x = cos(ent->m_placement.heading);
        v.y = sin(ent->m_placement.heading);
        v.z = 0.0f;
    }
    *right = v;
    ent = *ent2;
    mtx = ent->m_matrix;
    if (mtx) {
        v = mtx->up;
    } else {
        v.x = -sin(ent->m_placement.heading);
        v.y = cos(ent->m_placement.heading);
        v.z = 0.0f;
    }
    *up = v;
    CPhysical* phys = (CPhysical*)*ent2;
    *moveSpeed = phys->m_vecMoveSpeed;
    *moveLength = sqrt(moveSpeed->x * moveSpeed->x + moveSpeed->y * moveSpeed->y + moveSpeed->z * moveSpeed->z);
    *turnSpeed = phys->m_vecTurnSpeed;
    *turnLength = sqrt(turnSpeed->x * turnSpeed->x + turnSpeed->y * turnSpeed->y + turnSpeed->z * turnSpeed->z);
    CVector centre;
    ent = *ent2;
    sphere->Set(gModelInfos[ent->m_modelIndex]->m_pColModel->m_boundSphere.m_radius, *ent->GetBoundCentre(&centre), 0, 0, 0xff);
    return;
}

// 0x524370
void CHandShaker::SetDefaults() {
    this->twitchFreq = 20;
    CVector v = CVector(0.02f, 0.02f, 0.01f);
    this->lim = v;
    v.x = 0.0002f;
    v.y = 0.0002f;
    v.z = 0.0001f;
    this->motion = v;
    v.x = 1.3f;
    v.y = 1.3f;
    v.z = 1.4f;
    this->slow = v;
    this->scaleReactionMin = 0.3f;
    this->scaleReactionMax = 1.0f;
    this->twitchVel = 0.001f;
    Reset();
}

// the defaults are set by CCamera::SetDefaultCamSettings, declared in CCamera (called through a CCamera pointer)
// 0x524420
CHeliCamSettings::CHeliCamSettings() { ((CCamera*)this)->SetDefaultCamSettings(); }

// 0x524430
bool CCam::IsTimeToExitThisDWCineyCamMode(int param_1, float* param_2, float* param_3, float param_4, char param_5) {
    bool bVar2;
    char cVar3;
    unsigned int uVar4;
    bool bVar5;
    CColPoint local_40;
    CEntity* hitEntity;
    CVector d;
    float fVar1;

    uVar4 = param_1;
    uVar4 -= 20;
    if ((&gbExitCam0)[uVar4] != '\0') { // the flag table at 0xbfc0a4 (0xbfc090 + param_1, param_1 from 0x14)
        return true;
    }
    d.x = param_3[0] - param_2[0];
    d.y = param_3[1] - param_2[1];
    d.z = param_3[2] - param_2[2];
    fVar1 = sqrt(d.x * d.x + d.y * d.y + d.z * d.z);
    bVar2 = (fVar1 >= gMovieCamDistanceLimits[uVar4]) && (fVar1 <= gMovieCamDistanceLimits[9 + uVar4]);
    bVar5 = true;
    if (param_5 != '\0') {
        gIgnoredEntity = this->m_pCamTargetEntity;
        cVar3 = (int)ProcessLineOfSight((CVector*)param_3, (CVector*)param_2, &local_40, &hitEntity, 1, 1, 0, 0, 0, 0, 0, 0);
        bVar5 = cVar3 == '\0';
        gIgnoredEntity = 0;
    }
    if (uVar4 > 8 || (bVar2 && bVar5 && gTimeMs <= gDWCineyCamEndTime))
        return false;
    return true;
}

// 0x524550
void CCam::Process_SpecialFixedForSyphon(CVector* param_2_v, float, float, float) {
    float* param_2 = &param_2_v->x;
    CCam* param_1 = this;
    float fVar1;
    float fVar2;
    CPed* iVar3;
    unsigned int uVar4;
    CMatrixLink* pTargetMat;
    unsigned char uVar6;
    float* pfVar7;
    CWeaponInfo* piVar8;
    float* pfVar9;
    double fVar10;

    this->m_vecSource = this->m_vecCamFixedModeSource;
    param_1->m_vecTargetCoorsForFudgeInter = *param_2_v;
    param_1->m_vecTargetCoorsForFudgeInter.z = param_1->m_vecTargetCoorsForFudgeInter.z + param_1->m_fSyphonModeTargetZOffSet;
    {
        CVector diff = *param_2_v - param_1->m_vecSource;
        param_1->m_vecFront = diff;
    }
    {
        CVector local_10 = param_1->m_vecCamFixedModeSource;
        gCamera.AvoidTheGeometry(&local_10.x, &param_1->m_vecTargetCoorsForFudgeInter.x, &param_1->m_vecSource.x, this->m_fFOV);
    }
    param_1->m_vecFront.z = param_1->m_vecFront.z + param_1->m_fSyphonModeTargetZOffSet;
    param_1->GetVectorsReadyForRW();
    pfVar7 = &param_1->m_vecUp.x;
    *pfVar7 = param_1->m_vecCamFixedModeUpOffSet.x + *pfVar7;
    pfVar7[1] = param_1->m_vecCamFixedModeUpOffSet.y + pfVar7[1];
    pfVar7[2] = param_1->m_vecCamFixedModeUpOffSet.z + pfVar7[2];
    (&param_1->m_vecUp)->Normalise();
    {
        CVector& local_1c = CrossProduct(param_1->m_vecUp, param_1->m_vecFront);
        local_1c.Normalise();
        param_1->m_vecFront = CrossProduct(local_1c, param_1->m_vecUp);
    }
    (&param_1->m_vecFront)->Normalise();
    this->m_fFOV = 70.0f;
    iVar3 = (CPed*)this->m_pCamTargetEntity;
    if (((iVar3 != 0) && ((iVar3->m_typeStatus & 7) == 3)) && (iVar3->m_pTargetedObject != 0)) {
        uVar4 = (unsigned int)iVar3->m_weapons[iVar3->m_currentWeaponSlot].type;
        piVar8 = GetWeaponInfo(uVar4, iVar3->GetCurrentWeaponSkill());
        if (((piVar8 != 0) &&
             (((unsigned char)(piVar8->flags >> 1) & 1) == 0 || ((iVar3->m_nPedFlags & 0x4000000) != 0))) &&
            (piVar8->fireType != 0)) {
            pfVar9 = &iVar3->m_matrix->pos.x;
            if ((intptr_t)iVar3->m_matrix == 0) {
                pfVar9 = &iVar3->m_placement.x;
            }
            pTargetMat = iVar3->m_pTargetedObject->m_matrix;
            if (pTargetMat != 0) {
                pfVar7 = &pTargetMat->pos.x;
            } else {
                pfVar7 = &iVar3->m_pTargetedObject->m_placement.x;
            }
            CVector local_10;
            local_10.x = *pfVar7 - *pfVar9;
            local_10.y = pfVar7[1] - pfVar9[1];
            fVar10 = atan2(-(double)local_10.x, (double)local_10.y);
            fVar1 = (float)fVar10;
            iVar3->m_fAimingRotation = fVar1;
            iVar3->m_fCurrentRotation = fVar1;
            iVar3->SetHeading(fVar1);
            iVar3->UpdateRW();
        }
    }
    return;
}

// 0x524790 target: ??0CCam@@QAE@XZ

// 0x5247a0
CHandShaker::CHandShaker() {
    SetDefaults();
}

// 0x5247c0
CIdleCam* CIdleCam::InitAndReturnSelf() {
    Init();
    return this;
}

// 0x5247d0
unsigned short CIdleCam::IsTargetValid(CEntity* param_2) {
    if (param_2 == 0)
        return 0;
    if ((intptr_t)param_2 == (intptr_t)FindPlayerPed(-1))
        return 1;
    float out[3];
    GetLookAtPositionOnTarget(param_2, (CVector*)out);
    CIdleCam* self = this;
    CCam* base = this->m_Cam;
    float d0 = base->m_vecSource.x - out[0];
    float d1 = base->m_vecSource.y - out[1];
    float d2 = base->m_vecSource.z - out[2];
    float s = d0 * d0 + d1 * d1 + d2 * d2;
    float dist = sqrt(s);
    CEntity* saved = gIgnoredEntity;
    if (dist < self->m_DistTooClose)
        return 0;
    if (self->m_DistTooFar < dist)
        return 0;
    float fVar1 = self->m_SlerpTime;
    if (!(1.0f <= fVar1))
        return 1;
    gIgnoredEntity = (CEntity*)(uintptr_t)((intptr_t)param_2);
    char cVar3 = (char)(int)IsLineOfSightClear(&base->m_vecSource, (CVector*)out, 1, 0, 0, 1, 0, 0, 1);
    gIgnoredEntity = (CEntity*)(uintptr_t)((intptr_t)saved);
    if (cVar3 == 0) {
        int old = this->m_TargetLOSCounter;
        this->m_TargetLOSCounter = old + 1;
        if (this->m_TargetLOSFramesToReject < old)
            return 0;
    }
    return 1;
}

// name from gta-reversed (CIdleCam::ProcessTarget: picks the interesting event's entity, else the player)
// 0x524900
void CIdleCam::ProcessTarget() {
    int iVar1;
    unsigned short uVar2;
    CEntity* player;
    TInterestingEvent* ev;
    CEntity* evEntity;
    float local_8;

    player = (CEntity*)FindPlayerPed(-1);
    local_8 = (float)gTimeMs;
    if (gTimeMs < 0) {
        local_8 = local_8 + 4294967300.0f;
    }
    local_8 = local_8 - this->m_TimeLastTargetSelected;
    if ((this->m_ZoomState != 3) && !(this->m_TargetLOSCounter > 0)) {
        local_8 = local_8 / this->m_IncreaseMinimumTimeFactorForZoomedIn;
    }
    if (!(local_8 <= this->m_TimeMinimumToLookAtSomething)) goto LAB_005249ad;
    gInterestingEvents.InvalidateNonVisibleEvents();
    ev = gInterestingEvents.GetInterestingEvent();
    if (ev == 0) {
        if (((this->m_Target != 0) && (uVar2 = IsTargetValid(this->m_Target), (char)uVar2 != '\0')) ||
            (this->m_Target == player)) goto LAB_005249ad;
        if (this->m_ZoomState == 3) {
            SetTarget((CEntity*)FindPlayerPed(-1));
        }
    } else {
        evEntity = ev->entity;
        if (this->m_Target == evEntity) {
            uVar2 = IsTargetValid(evEntity);
            if ((char)uVar2 == '\0') {
                gInterestingEvents.InvalidateEvent(ev);
            }
            goto LAB_005249ad;
        }
        uVar2 = IsTargetValid(evEntity);
        if ((char)uVar2 == '\0') goto LAB_005249ad;
        if (this->m_ZoomState == 3) {
            SetTarget(evEntity);
            goto LAB_005249ad;
        }
    }
    this->m_bForceAZoomOut = 1;
LAB_005249ad:
    if (this->m_Target == 0) {
        this->m_bForceAZoomOut = 1;
        this->m_Target = player;
        SetTarget((CEntity*)FindPlayerPed(-1));
        this->m_bForceAZoomOut = 1;
    }
    uVar2 = IsTargetValid(this->m_Target);
    if (((char)uVar2 == '\0') && (this->m_TimeMinimumToLookAtSomething < local_8)) {
        if (this->m_ZoomState == 3) {
            SetTarget((CEntity*)FindPlayerPed(-1));
        }
        this->m_bForceAZoomOut = 1;
        if (0 < this->m_TargetLOSCounter) {
            SetTarget((CEntity*)FindPlayerPed(-1));
            this->m_bForceAZoomOut = 1;
        }
    }
    if (this->m_TargetLOSCounter > this->m_TargetLOSFramesToReject) {
        SetTarget((CEntity*)FindPlayerPed(-1));
        this->m_bForceAZoomOut = 1;
    }
    return;
}

// 0x524aa0
double CIdleCam::ProcessSlerp(float* param_2, float* param_3) {
    CCam* iVar1;
    float fVar2;
    float fVar3;
    double fVar4;
    CVector local_40;
    float local_34;
    float local_30;
    float local_2c;
    float local_28;
    float local_24;
    float local_20;
    float local_1c;
    float local_18;
    float local_14;
    float local_10;
    float local_c;
    float local_8;

    local_1c = (float)gTimeMs;
    if (gTimeMs < 0) {
        local_1c = local_1c + 4294967300.0f;
    }
    GetLookAtPositionOnTarget(m_Target, &local_40);
    if (m_TargetLOSFramesToReject <= m_TargetLOSCounter) {
        local_40.x = m_LastIdlePos.x; // the asm loads floats here (a draft once converted ints)
        local_40.y = m_LastIdlePos.y;
        local_40.z = m_LastIdlePos.z;
    }
    iVar1 = m_Cam;
    local_28 = m_PositionToSlerpFrom.x - iVar1->m_vecSource.x;
    local_24 = m_PositionToSlerpFrom.y - iVar1->m_vecSource.y;
    local_20 = m_PositionToSlerpFrom.z - iVar1->m_vecSource.z;
    local_34 = local_40.x - iVar1->m_vecSource.x;
    local_30 = local_40.y - iVar1->m_vecSource.y;
    local_2c = local_40.z - iVar1->m_vecSource.z;
    fVar4 = (double)GetATanOfXY(local_28, local_24);
    local_18 = (float)(fVar4 + 3.1415927410125732);
    local_14 = local_24 * local_24 + local_28 * local_28;
    local_14 = sqrt(local_14);
    fVar4 = (double)GetATanOfXY(local_14, local_20);
    local_14 = (float)fVar4;
    fVar4 = (double)GetATanOfXY(local_34, local_30);
    local_c = (float)(fVar4 + 3.1415927410125732);
    local_10 = local_34 * local_34 + local_30 * local_30;
    local_10 = sqrt(local_10);
    fVar4 = (double)GetATanOfXY(local_10, local_2c);
    local_8 = (float)fVar4;
    fVar3 = (float)3.1415927410125732;
    fVar2 = (float)6.2831854820251465;
    if (local_8 - local_14 <= fVar3) {
        if (local_8 - local_14 < (float)-3.1415927410125732) {
            local_8 = local_8 + fVar2;
        }
    } else {
        local_8 = local_8 - fVar2;
    }
    if (local_c - local_18 <= fVar3) {
        if (local_c - local_18 < (float)-3.1415927410125732) {
            local_c = local_c + fVar2;
        }
    } else {
        local_c = local_c - fVar2;
    }
    local_10 = (local_1c - m_TimeLastTargetSelected) / m_SlerpDuration;
    if (1.0 < local_10) {
        local_10 = 1.0;
    }
    local_1c = (((float)270.0 - local_10 * (float)180.0) * fVar3) /
               (float)180.0;
    fVar4 = sin(local_1c);
    fVar2 = ((float)fVar4 + (float)1.0) * (float)0.5;
    *param_2 = (local_8 - local_14) * fVar2 + local_14;
    *param_3 = local_18 + (local_c - local_18) * fVar2;
    return (double)local_10;
}

// 0x524cf0
void CIdleCam::ProcessFOVZoom(float param_2) {
    CEntity* uVar1;
    char cVar2;
    CEntity* iVar3;
    bool bVar4;
    double fVar5;
    CVector local_28;
    float local_1c;
    float local_18;
    float local_14;
    float local_10;
    int zoomState; // an int copy of m_ZoomState (edx at 0x524ea5; the draft had it as float bits)
    float local_c;
    float local_8;

    local_c = (float)gTimeMs;
    if (gTimeMs < 0) {
        local_c = local_c + 4294967300.0f;
    }
    local_8 = m_ZoomNearest;
    bVar4 = false;
    iVar3 = 0;
    if (m_Target != 0) {
        GetLookAtPositionOnTarget(m_Target, &local_28);
        local_1c = m_Cam->m_vecSource.x - local_28.x;
        local_18 = m_Cam->m_vecSource.y - local_28.y;
        local_14 = m_Cam->m_vecSource.z - local_28.z;
        local_10 = local_18 * local_18 + local_1c * local_1c + local_14 * local_14;
        fVar5 = sqrt((double)local_10);
        local_10 = (float)fVar5;
        iVar3 = m_Target;
        bVar4 = false;
        if (((iVar3->m_typeStatus & 7) == 3) &&
            (((CPed*)iVar3)->m_pedType == 0x16 || (((CPed*)iVar3)->m_pedType == 5))) {
            bVar4 = true;
            local_8 = local_8 * (float)0.5;
            if (local_10 < 8.0f) {
                this->m_bForceAZoomOut = 1;
            }
        }
        if (m_DistStartFOVZoom < local_10) {
            bVar4 = true;
        }
    }
    uVar1 = gIgnoredEntity;
    if (NAN(param_2) || 1.0 < param_2 == (param_2 == 1.0)) goto LAB_00524ec9;
    zoomState = m_ZoomState;
    if (bVar4) {
        if (local_c - m_TimeLastZoomIn <= m_TimeBeforeNewZoomIn) goto LAB_00524ec9;
        cVar2 = '\x01';
        if (iVar3 != 0) {
            gIgnoredEntity = iVar3;
            GetLookAtPositionOnTarget(m_Target, &local_28);
            cVar2 = (int)IsLineOfSightClear(&m_Cam->m_vecSource, &local_28, 1, 0, 0, 1, 0, 0, 1);
        }
        gIgnoredEntity = (CEntity*)(uintptr_t)((intptr_t)uVar1);
        if ((10 < m_TargetLOSCounter) && (m_ZoomState == 2)) {
            m_ZoomState = 1;
        }
        if (((m_ZoomState != 3) || (m_bHasZoomedIn != '\0')) || (cVar2 == '\0'))
            goto LAB_00524ec9;
        m_ZoomTo = local_8;
        m_ZoomState = 0;
        bVar4 = zoomState == 0;
    } else {
        if (zoomState != 2) goto LAB_00524ec9;
        m_ZoomState = 1;
        m_ZoomTo = m_ZoomFarthest;
        bVar4 = false;
    }
    if (!bVar4) {
        m_TimeZoomStarted = local_c;
        m_ZoomFrom = m_CurFOV;
    }
LAB_00524ec9:
    if (m_ZoomState == 2) {
        m_TimeLastZoomIn = local_c;
    }
    if (((char)m_bForceAZoomOut != '\0') && (m_ZoomState == 2)) {
        m_ZoomState = 1;
        m_TimeZoomStarted = local_c;
        m_ZoomFrom = m_CurFOV;
        m_ZoomTo = m_ZoomFarthest;
    }
    this->m_bForceAZoomOut = 0;
    switch (m_ZoomState) {
        case 0:
            if (1.0 <= ABS(m_CurFOV - local_8)) {
                param_2 = (local_c - m_TimeZoomStarted) / m_DurationFOVZoom;
                param_2 = ((float)270.0 - param_2 * (float)180.0) * (float)3.1415927410125732 /
                          (float)180.0;
                fVar5 = sin(param_2);
                m_CurFOV = (m_ZoomTo - m_ZoomFrom) * ((float)fVar5 + (float)1.0) * (float)0.5 + m_ZoomFrom;
            } else {
                m_ZoomState = 2;
                m_CurFOV = local_8;
                m_bHasZoomedIn = 1;
            }
            break;
        case 1:
            if (1.0 <= ABS(m_CurFOV - m_ZoomFarthest)) {
                param_2 = (local_c - m_TimeZoomStarted) / m_DurationFOVZoom;
                param_2 = ((float)270.0 - param_2 * (float)180.0) * (float)3.1415927410125732 /
                          (float)180.0;
                fVar5 = sin(param_2);
                m_CurFOV = (m_ZoomTo - m_ZoomFrom) * ((float)fVar5 + (float)1.0) * (float)0.5 + m_ZoomFrom;
            } else {
                m_ZoomState = 3;
                m_CurFOV = m_ZoomFarthest;
            }
            break;
        case 2:
            m_CurFOV = local_8;
            break;
        case 3:
            m_CurFOV = m_ZoomFarthest;
    }
    m_Cam->m_fFOV = m_CurFOV;
    return;
}

// 0x525070
void CCam::Process_1stPerson(CVector* param_2_v, float param_3_f, float param_4_f, float param_5_f) {
    static float scaleSideVec = 1.0f; // 0x93f454
    static float timeMinimumForWheelieWheelCam = 3000.0f; // 0x93f458
    static float timeLastWheelieWheelCam = -1.0f; // 0x93f45c
    static float DontLookThroughWorldFixer; // 0xbfd3c4

    unsigned int param_5 = *(unsigned int*)&param_5_f;
    unsigned int param_4 = *(unsigned int*)&param_4_f;
    unsigned int param_3 = *(unsigned int*)&param_3_f;
    CCam* param_1 = this;
    unsigned char* pbVar1;
    float fVar3;
    float fVar4;
    char cVar5;
    CEntity* pEnt;
    CMatrix* pMat;
    CVehicleStructure* pVehStruct;
    CVector* pDummy;
    CVector* pSrc;
    CVector* pFront;
    CVector* pUp;
    CVector* pCross;
    CVector* pCross2;
    CMatrixLink* pLink;
    CPad* pPad;
    float* pfVar9;
    unsigned int uVar11;
    unsigned int uVar12;
    unsigned int uVar13;
    int iVar14;
    double fVar15;
    unsigned int uVar16;
    unsigned int uVar17;
    CVector local_5c;
    CVector local_50;
    CVector local_44;
    float local_38;
    float local_34;
    float local_30;
    CVector local_2c;
    CVector local_20;
    CVector local_14;
    float local_8;

    gbFirstPersonRunThisFrame = 1;
    this->m_fFOV = 70.0f;
    pEnt = this->m_pCamTargetEntity;
    if (pEnt->m_rwObject == 0) {
        return;
    }
    fVar3 = 0.0;
    if (m_bResetStatics != '\0') {
        this->m_fHorizontalAngle = param_3_f;
        this->m_fInitialPlayerOrientation = param_3_f;
        this->m_fVerticalAngle = 0.0f;
        gCamera.m_fAvoidTheGeometryProbsTimer = fVar3;
        DontLookThroughWorldFixer = fVar3;
        if ((pEnt->m_typeStatus & 7) == 3) {
            fVar4 = (float)1.5707963705062866;
            param_1->m_fHorizontalAngle = ((CPed*)pEnt)->m_fCurrentRotation + fVar4;
            this->m_fVerticalAngle = 0.0f;
            param_1->m_fInitialPlayerOrientation = ((CPed*)pEnt)->m_fCurrentRotation + fVar4;
        }
    }
    pEnt = this->m_pCamTargetEntity;
    if ((pEnt->m_typeStatus & 7) == 3) goto LAB_00525746;
    fVar4 = (float)gTimeMs;
    if (gTimeMs < 0) {
        fVar4 = fVar4 + 4294967300.0f;
    }
    if (fVar4 < timeLastWheelieWheelCam) {
        timeLastWheelieWheelCam = fVar3;
    }
    local_8 = fVar4 - timeLastWheelieWheelCam;
    if ((local_8 < timeMinimumForWheelieWheelCam) ||
        (((CVehicle*)pEnt)->m_nVehicleType == 9 &&
          ((((CBike*)pEnt)->m_bikeFlags & 0x80) != 0 || (0.0 < gCamera.m_fAvoidTheGeometryProbsTimer)))) {
        if (timeMinimumForWheelieWheelCam <= local_8) {
            timeLastWheelieWheelCam = fVar4;
        }
        pPad = CPad::GetPad(0);
        if ((pPad->NewState.LeftShoulder2 == 0) && (pPad = CPad::GetPad(0), pPad->NewState.RightShoulder2 == 0)) {
            cVar5 = this->Process_WheelCam(param_2_v, param_3_f, param_4_f, param_5_f);
            if (cVar5 != '\0') {
                if ((((CBike*)this->m_pCamTargetEntity)->m_bikeFlags & 0x80) != 0) {
                    gCamera.m_fAvoidTheGeometryProbsTimer = 50.0f;
                    return;
                }
                gCamera.m_fAvoidTheGeometryProbsTimer = gCamera.m_fAvoidTheGeometryProbsTimer - gTimeStep;
                pbVar1 = &((CBike*)this->m_pCamTargetEntity)->m_bikeFlags;
                *pbVar1 = *pbVar1 | 0x80;
                return;
            }
            timeLastWheelieWheelCam = 0.0;
            gCamera.m_fAvoidTheGeometryProbsTimer = 0.0;
            pbVar1 = &((CBike*)this->m_pCamTargetEntity)->m_bikeFlags;
            *pbVar1 = *pbVar1 & 0x7f;
        }
    }
    pEnt = this->m_pCamTargetEntity;
    if (pEnt->m_matrix == 0) {
        pEnt->AllocateMatrix();
        pEnt->m_placement.UpdateMatrix(pEnt->m_matrix);
    }
    pEnt = this->m_pCamTargetEntity;
    pMat = pEnt->m_matrix;
    if (((CVehicle*)pEnt)->m_nVehicleType == 9) {
        ((CBike*)this->m_pCamTargetEntity)->CalculateLeanMatrix();
        pEnt = this->m_pCamTargetEntity;
        pMat = &((CBike*)pEnt)->GetLeanMatrix();
    }
    pVehStruct = ((CVehicleModelInfo*)gModelInfos[pEnt->m_modelIndex])->m_pVehicleStruct;
    pDummy = &pVehStruct->m_avDummyPos[0];
    if (((CVehicleModelInfo*)gModelInfos[pEnt->m_modelIndex])->m_nVehicleType != 5) {
        pDummy = &pVehStruct->m_avDummyPos[4];
    }
    local_2c.x = 0;
    local_2c.y = pDummy->y + (float)0.07999999821186066;
    local_2c.z = pDummy->z + (float)0.6200000047683716;
    this->m_fFOV = 60.0f;
    pSrc = Multiply3x3_MV(&local_5c, pMat, &local_2c);
    this->m_vecSource = *pSrc;
    pLink = this->m_pCamTargetEntity->m_matrix;
    if (pLink == 0) {
        pfVar9 = &this->m_pCamTargetEntity->m_placement.x;
    } else {
        pfVar9 = &pLink->pos.x;
    }
    param_1->m_vecSource.x = param_1->m_vecSource.x + *pfVar9;
    param_1->m_vecSource.y = pfVar9[1] + param_1->m_vecSource.y;
    param_1->m_vecSource.z = pfVar9[2] + param_1->m_vecSource.z;
    iVar14 = ((CVehicle*)this->m_pCamTargetEntity)->m_nVehicleType;
    if (iVar14 == 5) {
        fVar3 = param_1->m_vecSource.z + (float)0.5;
    LAB_00525517:
        param_1->m_vecSource.z = fVar3;
    } else if ((iVar14 == 9) && (((CVehicle*)this->m_pCamTargetEntity)->m_driver != 0)) {
        local_14.x = 0.0;
        local_14.y = 0.0;
        local_14.z = 0.0;
        ((CVehicle*)this->m_pCamTargetEntity)->m_driver->GetBonePosition(&local_14, 4, 1);
        local_38 = gTimeStep * ((CPhysical*)this->m_pCamTargetEntity)->m_vecMoveSpeed.x;
        local_34 = ((CPhysical*)this->m_pCamTargetEntity)->m_vecMoveSpeed.y * gTimeStep;
        local_30 = gTimeStep * ((CPhysical*)this->m_pCamTargetEntity)->m_vecMoveSpeed.z;
        local_14.x = local_38 + local_14.x;
        local_14.y = local_34 + local_14.y;
        local_14.z = local_30 + local_14.z;
        param_1->m_vecSource.z = local_14.z + fBike1stPersonOffsetZ;
        local_20 = CrossProduct(param_1->m_vecFront, param_1->m_vecUp);
        local_20.x = scaleSideVec * local_20.x;
        local_20.y = local_20.y * scaleSideVec;
        local_20.z = scaleSideVec * local_20.z;
        local_5c.x = local_20.x + param_1->m_vecSource.x;
        local_5c.y = local_20.y + param_1->m_vecSource.y;
        local_5c.z = local_20.z + param_1->m_vecSource.z;
        local_50.x = param_1->m_vecSource.x - local_20.x;
        local_50.y = param_1->m_vecSource.y - local_20.y;
        local_50.z = param_1->m_vecSource.z - local_20.z;
        cVar5 = (int)IsLineOfSightClear(&local_5c, &local_50, 1, 0, 0, 0, 0, 0, 0);
        if (cVar5 == '\0') {
            pLink = this->m_pCamTargetEntity->m_matrix;
            if (pLink == 0) {
                pSrc = this->m_pCamTargetEntity->m_placement.GetPos();
            } else {
                pSrc = &pLink->pos;
            }
            fVar3 = (float)0.6200000047683716;
            this->m_vecSource = *pSrc;
            fVar3 = local_14.z + fVar3 + fBike1stPersonOffsetZ;
            goto LAB_00525517;
        }
    }
    cVar5 = ((CVehicle*)(intptr_t)this->m_pCamTargetEntity)->IsUpsideDown();
    if (cVar5 == '\0') {
        fVar3 = 0.0;
        if (DontLookThroughWorldFixer < 0.0) {
            fVar3 = DontLookThroughWorldFixer - (float)0.029999999329447746;
        }
    } else {
        fVar3 = 0.5f;
        if (DontLookThroughWorldFixer < 0.5f) {
            fVar3 = DontLookThroughWorldFixer + (float)0.029999999329447746;
        }
    }
    DontLookThroughWorldFixer = fVar3;
    pFront = &param_1->m_vecFront;
    param_1->m_vecSource.z = DontLookThroughWorldFixer + param_1->m_vecSource.z;
    pFront->x = pMat->up.x;
    this->m_vecFront.y = pMat->up.y;
    this->m_vecFront.z = pMat->up.z;
    pFront->Normalise();
    pUp = &param_1->m_vecUp;
    pUp->x = pMat->at.x;
    this->m_vecUp.y = pMat->at.y;
    this->m_vecUp.z = pMat->at.z;
    pUp->Normalise();
    pCross = (&(local_5c = CrossProduct(*pFront, *pUp)));
    local_44.x = pCross->x;
    local_44.y = pCross->y;
    local_44.z = pCross->z;
    local_44.Normalise();
    pCross2 = (&(local_5c = CrossProduct(local_44, *pFront)));
    pUp->x = pCross2->x;
    this->m_vecUp.y = pCross2->y;
    this->m_vecUp.z = pCross2->z;
    pUp->Normalise();
    local_8 = 0.0;
    cVar5 = (int)GetWaterLevel(this->m_vecSource.x, this->m_vecSource.y, this->m_vecSource.z, (&local_8), 1, (CVector*)0);
    if ((cVar5 != '\0') && (param_1->m_vecSource.z < local_8 - (float)0.30000001192092896)) {
        fVar15 = sqrt((double)(gCurColours.m_fWater[1] * gCurColours.m_fWater[1] + gCurColours.m_fWater[0] * gCurColours.m_fWater[0] + gCurColours.m_fWater[2] * gCurColours.m_fWater[2]));
        if (BOAT_UNDERWATER_CAM_COLORMAG_LIMIT < (float)fVar15) {
            float k = BOAT_UNDERWATER_CAM_COLORMAG_LIMIT / (float)fVar15;
            gCamera.SetMotionBlur((int)(k * gCurColours.m_fWater[0]), (int)(k * gCurColours.m_fWater[1]),
                                  (int)(k * gCurColours.m_fWater[2]), BOAT_UNDERWATER_CAM_BLUR, 2);
            m_bResetStatics = 0;
            return;
        }
        gCamera.SetMotionBlur((int)gCurColours.m_fWater[0], (int)gCurColours.m_fWater[1],
                              (int)gCurColours.m_fWater[2], BOAT_UNDERWATER_CAM_BLUR, 2);
        m_bResetStatics = 0;
        return;
    }
LAB_00525746:
    m_bResetStatics = 0;
    return;
}

// 0x525760
bool CCam::ProcessArrestCamOne() {
    CCam* param_1 = this;
    char cVar1;
    float* pfVar3;
    char* pText;
    float* pfVar5;
    float fVar6;
    CVector* pCross;
    unsigned char bVar9;
    int iVar10;
    CEntity* pEntity;
    CEntity* pSubject;
    CPed* pCop;
    CPed* pTargetPed;
    CPlayerPed* pPlayer;
    CTask* pTask;
    CEntity** pScanned;
    RwMatrix* pMatrices;
    RpHAnimHierarchy* pHier;
    int iVar12;
    CEntity* pSphereHit; // TestSphereAgainstWorld's result (was int iVar13)
    CVector sphereCentre;
    bool bVar12;
    double fVar13;
    CVector local_a4;
    CVector local_98;
    CVector local_8c;
    float local_80;
    float local_7c;
    float local_78;
    int local_74[6];
    CVector local_54;
    CVector local_44;
    float local_38;
    float local_34;
    float local_30;
    CVector local_2c; // was three floats local_2c/28/24, passed as a vector
    float local_20;
    float local_1c;
    float local_18;
    CVector local_14; // was three floats local_14/10/c, passed as a vector
    char local_5;

    param_1->m_fFOV = 45.0f;
    pEntity = gCamera.m_pFollowedEntity;
    pSubject = 0;
    local_5 = '\0';
    pCop = 0;
    local_74[0] = -1;
    local_74[1] = 0xffffffff;
    local_74[2] = 0xffffffff;
    local_74[3] = 0xffffffff;
    local_74[4] = 0xffffffff;
    local_74[5] = 0xffffffff;
    if (((char)param_1->m_bResetStatics) == '\0') {
        if (gArrestCamMode == 1) {
            gCamera.m_pFollowedEntity->m_flags = gCamera.m_pFollowedEntity->m_flags & 0xffffff7f;
            pPlayer = FindPlayerPed(0xffffffff);
            if ((pPlayer != 0) &&
                (pPlayer = FindPlayerPed(0xffffffff), pPlayer->m_playerData->m_pArrestingCop != 0)) {
                pSubject = FindPlayerPed(0xffffffff)->m_playerData->m_pArrestingCop;
            }
            cVar1 = this->ProcessDWBustedCam1(pSubject, 0);
            return cVar1 != '\0';
        }
        bVar9 = gCamera.m_pFollowedEntity->m_typeStatus & 7;
        if (bVar9 == 3) {
            ((CPed*)gCamera.m_pFollowedEntity)->GetBonePosition(&local_44, 3, 1);
        } else {
            if (bVar9 != 2) {
                return false;
            }
            if ((((CVehicle*)gCamera.m_pFollowedEntity)->m_driver == 0) || (cVar1 = ((CVehicle*)gCamera.m_pFollowedEntity)->m_driver->IsPlayer(), cVar1 == '\0')) {
                if (gCamera.m_pFollowedEntity->m_matrix == 0) {
                    pfVar3 = &gCamera.m_pFollowedEntity->m_placement.x;
                } else {
                    pfVar3 = &gCamera.m_pFollowedEntity->m_matrix->pos.x;
                }
                local_44.x = *pfVar3;
                local_44.y = pfVar3[1];
                local_44.z = pfVar3[2];
            } else {
                ((CVehicle*)gCamera.m_pFollowedEntity)->m_driver->GetBonePosition(&local_44, 3, 1);
            }
        }
        if (gArrestCamMode == 2) {
            if (gStoredCopPed != 0) {
                cVar1 = GetLookOverShoulderPos(gCamera.m_pFollowedEntity, gStoredCopPed, &local_44.x, &local_2c.x);
                fVar6 = gTimeStep * ARRESTCAM_S_ROTATION_UP + param_1->m_vecSource.z;
                if (fVar6 < local_2c.z) {
                    local_2c.z = fVar6;
                }
                if (cVar1 != '\0') goto LAB_005265ba;
            }
        } else if (gArrestCamMode - 4U < 4) {
            local_2c.x = param_1->m_vecSource.x;
            local_14.x = local_44.x - param_1->m_vecSource.x;
            local_2c.y = param_1->m_vecSource.y;
            local_2c.z = param_1->m_vecSource.z;
            local_14.y = local_44.y - param_1->m_vecSource.y;
            local_14.z = local_44.z - param_1->m_vecSource.z;
            param_1->m_vecFront.x = local_14.x;
            param_1->m_vecFront.y = local_14.y;
            param_1->m_vecFront.z = local_14.z;
            param_1->m_vecFront.Normalise();
            local_14.x = 0.0;
            local_14.y = 0.0;
            param_1->m_vecUp.x = 0.0f;
            local_14.z = 1.0;
            param_1->m_vecUp.y = 0.0f;
            param_1->m_vecUp.z = 1.0f;
            local_54 = CrossProduct(*((const CVector*)(&param_1->m_vecFront.x)), param_1->m_vecUp);
            local_a4.Normalise();
            if ((gArrestCamMode == 6) || (gArrestCamMode == 7)) {
                fVar6 = (float)-1.0;
                local_54.x = local_54.x * fVar6;
                local_54.y = local_54.y * fVar6;
                local_54.z = fVar6 * local_54.z;
            }
            local_14.z = (float)0.5;
            local_14.x = local_54.x * local_14.z;
            local_14.y = local_54.y * local_14.z;
            local_14.z = local_14.z * local_54.z;
            local_38 = param_1->m_vecSource.x + local_14.x;
            local_34 = param_1->m_vecSource.y + local_14.y;
            local_30 = param_1->m_vecSource.z + local_14.z;
            sphereCentre.x = local_38;
            sphereCentre.y = local_34;
            sphereCentre.z = local_30;
            pSphereHit = TestSphereAgainstWorld(sphereCentre, 0.4f, gCamera.m_pFollowedEntity, 1, 1, 0, 1, 0, 1);
            if (pSphereHit == 0) {
                local_14.x = ARRESTCAM_ROTATION_SPEED * local_54.x;
                local_14.y = local_54.y * ARRESTCAM_ROTATION_SPEED;
                local_14.z = ARRESTCAM_ROTATION_SPEED * local_54.z;
                local_38 = gTimeStep * local_14.x;
                local_34 = local_14.y * gTimeStep;
                local_30 = local_14.z * gTimeStep;
                local_2c.x = local_38 + local_2c.x;
                local_2c.y = local_2c.y + local_34;
                local_2c.z = local_2c.z + local_30;
                if ((gArrestCamMode == 5) || (gArrestCamMode == 7)) {
                    local_2c.z = gTimeStep * ARRESTCAM_ROTATION_UP + local_2c.z;
                } else {
                    local_5 = '\0';
                    fVar13 = (double)GroundZ(local_2c.x, local_2c.y, local_2c.z, (bool*)(&local_5), (CEntity**)0);
                    local_1c = (float)fVar13;
                    if (local_5 != '\0') {
                        local_2c.z = local_1c + ARRESTDIST_ABOVE_GROUND;
                    }
                }
            LAB_005265ba:
                pfVar3 = &param_1->m_vecSource.x;
                *pfVar3 = local_2c.x;
                param_1->m_vecSource.y = local_2c.y;
                param_1->m_vecSource.z = local_2c.z;
                local_14.z = local_2c.z;
                local_14.x = local_2c.x;
                local_14.y = local_2c.y;
                gCamera.AvoidTheGeometry(&local_14.x, (&local_44.x), (float*)((void*)pfVar3), param_1->m_fFOV);
                local_14.x = local_44.x - *pfVar3;
                local_14.y = local_44.y - param_1->m_vecSource.y;
                local_14.z = local_44.z - param_1->m_vecSource.z;
                pfVar3 = &param_1->m_vecFront.x;
                *pfVar3 = local_14.x;
                param_1->m_vecFront.y = local_14.y;
                param_1->m_vecFront.z = local_14.z;
                ((CVector*)(intptr_t)pfVar3)->Normalise();
                local_14.x = 0.0;
                local_14.y = 0.0;
                param_1->m_vecUp.x = 0.0f;
                local_14.z = 1.0;
                param_1->m_vecUp.y = 0.0f;
                param_1->m_vecUp.z = 1.0f;
                local_8c = CrossProduct(*((const CVector*)pfVar3), param_1->m_vecUp);
                local_8c.Normalise();
                pCross = (&(local_98 = CrossProduct(local_8c, *((const CVector*)pfVar3))));
                param_1->m_vecUp.x = pCross->x;
                param_1->m_vecUp.y = pCross->y;
                param_1->m_vecUp.z = pCross->z;
                return true;
            }
        } else if (gArrestCamMode == 8) {
            local_2c.x = param_1->m_vecSource.x;
            local_2c.y = param_1->m_vecSource.y;
            local_2c.z = param_1->m_vecSource.z;
            local_14.x = local_44.x - local_2c.x;
            pfVar3 = &param_1->m_vecFront.x;
            local_14.y = local_44.y - local_2c.y;
            *pfVar3 = local_14.x;
            param_1->m_vecFront.y = local_14.y;
            local_14.z = local_44.z - local_2c.z;
            param_1->m_vecFront.z = local_14.z;
            param_1->m_vecFront.z = 0.0f;
            ((CVector*)(intptr_t)pfVar3)->Normalise();
            local_14.x = 0.0;
            local_14.y = 0.0;
            param_1->m_vecUp.x = 0.0f;
            local_14.z = 1.0;
            param_1->m_vecUp.y = 0.0f;
            param_1->m_vecUp.z = 1.0f;
            local_54 = CrossProduct(*((const CVector*)pfVar3), param_1->m_vecUp);
            local_54.Normalise();
            local_38 = ARRESTCAM_LAMPPOST_ROTATEDIST * local_54.x;
            local_34 = local_54.y * ARRESTCAM_LAMPPOST_ROTATEDIST;
            local_30 = ARRESTCAM_LAMPPOST_ROTATEDIST * local_54.z;
            local_14.x = local_44.x - local_2c.x;
            local_14.y = local_44.y - local_2c.y;
            local_14.z = local_44.z - local_2c.z;
            local_80 = local_14.x + local_38;
            *pfVar3 = local_80;
            local_7c = local_14.y + local_34;
            param_1->m_vecFront.y = local_7c;
            local_78 = local_14.z + local_30;
            param_1->m_vecFront.z = local_78;
            param_1->m_vecFront.z = 0.0f;
            ((CVector*)(intptr_t)pfVar3)->Normalise();
            local_14.z = (float)0.5;
            local_14.x = *pfVar3 * local_14.z;
            local_14.y = param_1->m_vecFront.y * local_14.z;
            local_14.z = local_14.z * param_1->m_vecFront.z;
            local_38 = local_14.x + local_2c.x;
            local_34 = local_2c.y + local_14.y;
            local_30 = local_2c.z + local_14.z;
            sphereCentre.x = local_38;
            sphereCentre.y = local_34;
            sphereCentre.z = local_30;
            pSphereHit = TestSphereAgainstWorld(sphereCentre, 0.4f, gCamera.m_pFollowedEntity, 1, 1, 0, 1, 0, 1);
            if (pSphereHit == 0) {
                local_38 = gTimeStep * ARRESTCAM_LAMPPOST_TRANSLATE * *pfVar3;
                local_34 = param_1->m_vecFront.y * ARRESTCAM_LAMPPOST_TRANSLATE * gTimeStep;
                local_30 = gTimeStep * ARRESTCAM_LAMPPOST_TRANSLATE * param_1->m_vecFront.z;
                local_2c.x = local_2c.x + local_38;
                local_2c.y = local_2c.y + local_34;
                local_2c.z = local_2c.z + local_30;
                goto LAB_005265ba;
            }
        }
        local_14.x = param_1->m_vecSource.x;
        local_14.y = param_1->m_vecSource.y;
        local_14.z = param_1->m_vecSource.z;
        gCamera.AvoidTheGeometry(&local_14.x, (&local_44.x), &param_1->m_vecSource.x, param_1->m_fFOV);
        return true;
    }
    gArrestCamMode = 0;
    bVar9 = gCamera.m_pFollowedEntity->m_typeStatus & 7;
    if (bVar9 == 3) {
        pTargetPed = (CPed*)gCamera.m_pFollowedEntity;
        ((CPed*)gCamera.m_pFollowedEntity)->GetBonePosition(&local_44, 3, 1);
        pPlayer = FindPlayerPed(0xffffffff);
        if ((pPlayer != 0) &&
            (pPlayer = FindPlayerPed(0xffffffff), pPlayer->m_playerData->m_pArrestingCop != 0)) {
            pCop = FindPlayerPed(0xffffffff)->m_playerData->m_pArrestingCop;
            pSubject = pCop;
            if (pSubject != 0) {
                iVar12 = rand();
                local_20 = ((float)iVar12 / (float)32767.0) * 1.0 + 0.0;
                if (0.5f < local_20) {
                    local_74[0] = 1;
                    local_74[1] = 2;
                    local_74[2] = 3;
                    local_74[3] = 2;
                    local_74[4] = 8;
                    goto LAB_00525971;
                }
            }
        }
        local_74[0] = 1;
        local_74[3] = 8;
    } else {
        if (bVar9 != 2) {
            gArrestCamMode = 0;
            return false;
        }
        if ((((CVehicle*)gCamera.m_pFollowedEntity)->m_driver == 0) || (cVar1 = ((CVehicle*)gCamera.m_pFollowedEntity)->m_driver->IsPlayer(), cVar1 == '\0')) {
            pTargetPed = 0;
            if (pEntity->m_matrix == 0) {
                pfVar3 = &pEntity->m_placement.x;
            } else {
                pfVar3 = &pEntity->m_matrix->pos.x;
            }
            local_44.x = *pfVar3;
            local_44.y = pfVar3[1];
            local_44.z = pfVar3[2];
        } else {
            pTargetPed = ((CVehicle*)gCamera.m_pFollowedEntity)->m_driver;
            ((CVehicle*)gCamera.m_pFollowedEntity)->m_driver->GetBonePosition(&local_44, 3, 1);
        }
        pPlayer = FindPlayerPed(0xffffffff);
        if ((pPlayer != 0) &&
            (pPlayer = FindPlayerPed(0xffffffff), pPlayer->m_playerData->m_pArrestingCop != 0)) {
            pCop = FindPlayerPed(0xffffffff)->m_playerData->m_pArrestingCop;
            pSubject = pCop;
            if (pSubject != 0) {
                iVar12 = rand();
                local_20 = ((float)iVar12 / (float)32767.0) * 1.0 + 0.0;
                if (0.65f < local_20) {
                    local_74[0] = 2;
                    local_74[1] = 8;
                    local_74[2] = 3;
                    local_74[3] = 2;
                    goto LAB_00525971;
                }
            }
        }
        local_74[0] = 8;
    }
    local_74[2] = 2;
    local_74[1] = 3;
LAB_00525971:
    if (gBigMessage[2][0] == '\0') {
        pText = gText.Get("BUSTED");
        PrintBig(pText, 5000, 2);
    }
    int local_20i = 0;
    do {
        if (((gArrestCamMode != 0) || (5 < local_20i)) || (local_74[local_20i] < 1)) {
            pfVar3 = &param_1->m_vecSource.x;
            *pfVar3 = local_2c.x;
            param_1->m_vecSource.y = local_2c.y;
            param_1->m_vecSource.z = local_2c.z;
            gCamera.AvoidTheGeometry(&local_14.x, (&local_44.x), (float*)((void*)pfVar3), param_1->m_fFOV);
            local_14.x = local_44.x - *pfVar3;
            pfVar3 = &param_1->m_vecFront.x;
            local_14.y = local_44.y - param_1->m_vecSource.y;
            local_14.z = local_44.z - param_1->m_vecSource.z;
            *pfVar3 = local_14.x;
            param_1->m_vecFront.y = local_14.y;
            param_1->m_vecFront.z = local_14.z;
            local_54.Normalise();
            local_14.x = 0.0;
            local_14.y = 0.0;
            param_1->m_vecUp.x = 0.0f;
            local_14.z = 1.0;
            param_1->m_vecUp.y = 0.0f;
            param_1->m_vecUp.z = 1.0f;
            local_8c = CrossProduct(*((const CVector*)pfVar3), param_1->m_vecUp);
            local_8c.Normalise();
            pCross = (&(local_98 = CrossProduct(local_8c, *((const CVector*)pfVar3))));
            param_1->m_vecUp.x = pCross->x;
            param_1->m_vecUp.y = pCross->y;
            param_1->m_vecUp.z = pCross->z;
            if (gArrestCamMode == 0) {
                return true;
            }
            param_1->m_bResetStatics = 0;
            return true;
        }
        gStoredCopPed = 0;
        pEntity = gStoredCopPed;
        switch (local_74[local_20i]) {
            case 1:
                gTimeDWBustedCamStarted = (float)gTimeMs;
                if (gTimeMs < 0) {
                    gTimeDWBustedCamStarted = gTimeDWBustedCamStarted + 4294967300.0f;
                }
                iVar12 = rand();
                local_18 = ((float)iVar12 / (float)32767.0) * 1.0 + 0.0;
                pEntity = gStoredCopPed;
                if (((local_18 <= 0.65f) && ((gCamera.m_pFollowedEntity->m_typeStatus & 7) == 3)) &&
                    (pSubject != 0)) {
                    fVar6 = (float)gTimeMs;
                    if (gTimeMs < 0) {
                        fVar6 = fVar6 + 4294967300.0f;
                    }
                    local_18 = ((fVar6 - gTimeDWBustedCamStarted) - gTimeToStartDWBustedMotion) / gTimeToApplyMotion;
                    if (local_18 <= 1.0) {
                        if (0.0 <= local_18) {
                            if (1.0 <= local_18) goto LAB_00525ab8;
                        } else {
                            local_18 = 0.0;
                        }
                    LAB_00525ac8:
                        gbKickOffBustedText = '\x01';
                    } else {
                        local_18 = 1.0;
                    LAB_00525ab8:
                        bVar12 = gbKickOffBustedText == '\0';
                        gbKickOffBustedText = '\0';
                        if (bVar12) goto LAB_00525ac8;
                    }
                    if ((gBustedOffsetsInitFlags & 1) == 0) {
                        gBustedOffsetLookAt2X = 0;
                        gBustedOffsetsInitFlags = gBustedOffsetsInitFlags | 1;
                        gBustedOffsetLookAt2Y = 0;
                        gBustedOffsetLookAt2Z = 0;
                    }
                    if ((gBustedOffsetsInitFlags & 2) == 0) {
                        gBustedOffsetPosAt2X = 0.0;
                        gBustedOffsetsInitFlags = gBustedOffsetsInitFlags | 2;
                        gBustedOffsetPosAt2Y = 0.0;
                        gBustedOffsetPosAt2Z = -0.5f;
                    }
                    local_14.x = param_1->m_vecSource.x;
                    local_14.y = param_1->m_vecSource.y;
                    pfVar3 = &param_1->m_vecSource.x;
                    local_14.z = param_1->m_vecSource.z;
                    if (gCamera.m_pFollowedEntity->m_matrix == 0) {
                        pfVar5 = &gCamera.m_pFollowedEntity->m_placement.x;
                    } else {
                        pfVar5 = &gCamera.m_pFollowedEntity->m_matrix->pos.x;
                    }
                    *pfVar3 = *pfVar5;
                    param_1->m_vecSource.y = pfVar5[1];
                    fVar6 = pfVar5[2];
                    param_1->m_fFOV = 100.0f;
                    param_1->m_vecSource.z = fVar6;
                    pHier = (RpHAnimHierarchy*)GetAnimHierarchyFromSkinClump(pCop->m_rwObject);
                    iVar12 = RpHAnimIDGetIndex(pHier, 5);
                    pMatrices = RpHAnimHierarchyGetMatrixArray(pHier);
                    local_54.x = pMatrices[iVar12].pos.x;
                    local_54.y = pMatrices[iVar12].pos.y;
                    local_1c = pMatrices[iVar12].pos.z + headZOff;
                    pfVar5 = &param_1->m_vecFront.x;
                    local_54.z = local_1c - local_18 * gBustedCamHeadDrop;
                    *pfVar3 = *pfVar3 + gBustedOffsetPosAt2X;
                    param_1->m_vecSource.y = param_1->m_vecSource.y + gBustedOffsetPosAt2Y;
                    param_1->m_vecSource.z = param_1->m_vecSource.z + gBustedOffsetPosAt2Z;
                    local_80 = local_54.x - *pfVar3;
                    local_7c = local_54.y - param_1->m_vecSource.y;
                    local_78 = local_54.z - param_1->m_vecSource.z;
                    *pfVar5 = local_80;
                    param_1->m_vecFront.y = local_7c;
                    param_1->m_vecFront.z = local_78;
                    ((CVector*)(intptr_t)pfVar5)->Normalise();
                    local_38 = 0.0;
                    local_34 = 0.0;
                    param_1->m_vecUp.x = 0.0f;
                    local_30 = 1.0;
                    param_1->m_vecUp.y = 0.0f;
                    param_1->m_vecUp.z = 1.0f;
                    local_a4 = CrossProduct(*((const CVector*)pfVar5), param_1->m_vecUp);
                    local_8c.Normalise(); // sic: normalises the stale local_8c, not the local_a4 just written
                    pCross = (&(local_98 = CrossProduct(local_a4, *((const CVector*)pfVar5))));
                    param_1->m_vecUp.x = pCross->x;
                    param_1->m_vecUp.y = pCross->y;
                    param_1->m_vecUp.z = pCross->z;
                    cVar1 = (int)IsLineOfSightClear((CVector*)pfVar3, &local_54, 1, 1, 0, 1, 0, 0, 1);
                    pSubject = pCop;
                    pEntity = gStoredCopPed;
                    if (cVar1 != '\0') {
                        pfVar3 = &param_1->m_vecSource.x;
                        cVar1 = (int)IsLineOfSightClear((CVector*)pfVar3, &local_54, 1, 0, 0, 1, 0, 0, 0);
                        if (cVar1 == '\0') {
                            *pfVar3 = local_14.x;
                            param_1->m_vecSource.y = local_14.y;
                            param_1->m_vecSource.z = local_14.z;
                        }
                        gCamera.m_pFollowedEntity->m_flags = gCamera.m_pFollowedEntity->m_flags & 0xffffff7f;
                        gCamera.m_pFollowedEntity->m_flags = gCamera.m_pFollowedEntity->m_flags & 0xffffff7f;
                        gArrestCamMode = 1;
                        param_1->m_bResetStatics = 0;
                        return true;
                    }
                }
                break;
            case 2:
                if (pSubject != 0) {
                    local_5 = GetLookOverShoulderPos(gCamera.m_pFollowedEntity, pSubject, &local_44.x, &local_2c.x);
                    pEntity = 0;
                    pCop = 0;
                    gStoredCopPed = pSubject;
                    goto LAB_00525e2a;
                }
                if (pTargetPed != 0) {
                    pScanned = &pTargetPed->GetIntelligence()->m_pedScanner.m_apEntities[0];
                    iVar10 = 0;
                    do {
                        pEntity = pScanned[iVar10];
                        if ((pEntity != 0) && (pTask = ((CPed*)pEntity)->GetIntelligence()->GetTaskManager()->FindActiveTaskByType(0x44c), pTask != 0)) {
                            if (((CTaskSimpleArrestPed*)pTask)->m_Ped == FindPlayerPed(0xffffffff)) {
                                local_5 = GetLookOverShoulderPos(gCamera.m_pFollowedEntity, pEntity, &local_44.x, &local_2c.x);
                                pSubject = pCop;
                                if (local_5 != '\0') break;
                            }
                        }
                        iVar10 = iVar10 + 1;
                        pSubject = pCop;
                        pEntity = gStoredCopPed;
                    } while (iVar10 < 0x10);
                }
                break;
            case 3:
                if (pSubject != 0) {
                    local_5 = GetLookAlongGroundPos(gCamera.m_pFollowedEntity, pSubject, &local_44.x, &local_2c.x);
                    pEntity = 0;
                    pCop = 0;
                    gStoredCopPed = pSubject;
                    goto LAB_00525e2a;
                }
                if (pTargetPed != 0) {
                    pScanned = &pTargetPed->GetIntelligence()->m_pedScanner.m_apEntities[0];
                    iVar10 = 0;
                    do {
                        pEntity = pScanned[iVar10];
                        if ((pEntity != 0) && (pTask = ((CPed*)pEntity)->GetIntelligence()->GetTaskManager()->FindActiveTaskByType(0x44c), pTask != 0)) {
                            if (((CTaskSimpleArrestPed*)pTask)->m_Ped == FindPlayerPed(0xffffffff)) {
                                local_5 = GetLookOverShoulderPos(gCamera.m_pFollowedEntity, pEntity, &local_44.x, &local_2c.x);
                                pSubject = pCop;
                                if (local_5 != '\0') break;
                            }
                        }
                        iVar10 = iVar10 + 1;
                        pSubject = pCop;
                        pEntity = gStoredCopPed;
                    } while (iVar10 < 0x10);
                }
                break;
            case 8:
                local_5 = GetLookFromLampPostPos(gCamera.m_pFollowedEntity, pSubject, &local_44.x, &local_2c.x);
                pEntity = pSubject;
            LAB_00525e2a:
                pSubject = pEntity;
                pEntity = gStoredCopPed;
        }
        gStoredCopPed = pEntity;
        if (local_5 != '\0') {
            if (gStoredCopPed != 0) {
                gStoredCopPed->RegisterReference(&gStoredCopPed);
            }
            gArrestCamMode = local_74[local_20i];
            if (gArrestCamMode == 3) {
                iVar12 = rand();
                local_1c = ((float)5.0 - 0.0) * ((float)iVar12 / (float)32767.0) + 0.0;
                if (1.0 <= local_1c) {
                    if (2.0f <= local_1c) {
                        if (3.0f <= local_1c) {
                            if (4.0f <= local_1c) {
                                gArrestCamMode = 7;
                            } else {
                                gArrestCamMode = 6;
                            }
                        } else {
                            gArrestCamMode = 5;
                        }
                    } else {
                        gArrestCamMode = 4;
                    }
                } else {
                    gArrestCamMode = 3;
                }
            }
        }
        local_20i = local_20i + 1;
    } while (true);
}

// 0x526710
void CCam::ProcessPedsDeadBaby() {
    static float cameraRot; // 0xbfd3c8
    static float startTimeDWDeadCam; // 0xbfd3cc

    CCam* param_1 = this;
    CMatrixLink** piVar1;
    float fVar2;
    float uVar3;
    unsigned char bVar4;
    char cVar5;
    float* pfVar6;
    unsigned int* puVar7;
    CEntity* pSphereHit; // TestSphereAgainstWorld's result (was int iVar8)
    CVector sphereCentre;
    CColModel* pColModel;
    float fVar9;
    double fVar10;
    CVector local_64;
    CVector local_58;
    CVector local_4c;
    float local_40;
    float local_3c;
    float local_38;
    CVector local_34;
    CVector local_28;
    float local_1c;
    float local_18;
    float local_14;
    float local_10;
    float local_c;
    float local_8;

    bVar4 = gCamera.m_pFollowedEntity->m_typeStatus & 7;
    if (bVar4 == 3) {
        ((CPed*)gCamera.m_pFollowedEntity)->GetBonePosition(&local_34, 3, 1);
    } else {
        if (bVar4 != 2) {
            return;
        }
        if (gCamera.m_pFollowedEntity->m_matrix == 0) {
            pfVar6 = &gCamera.m_pFollowedEntity->m_placement.x;
        } else {
            pfVar6 = &gCamera.m_pFollowedEntity->m_matrix->pos.x;
        }
        local_34.x = *pfVar6;
        local_34.y = pfVar6[1];
        local_34.z = pfVar6[2];
        pColModel = gCamera.m_pFollowedEntity->GetColModel();
        local_34.z = pColModel->m_vecMax.z + local_34.z;
    }
    if (m_bResetStatics == '\0') {
        local_1c = param_1->m_vecSource.x;
        local_18 = param_1->m_vecSource.y;
        local_64.x = (float)0.20000000298023224 * 0.0;
        fVar9 = param_1->m_vecSource.z;
        local_4c.x = local_64.x + local_1c;
        local_4c.y = local_64.x + local_18;
        local_4c.z = (float)0.20000000298023224 + fVar9;
        local_64.y = local_64.x;
        local_14 = fVar9;
        local_c = local_64.x;
        sphereCentre.x = local_4c.x;
        sphereCentre.y = local_4c.y;
        sphereCentre.z = local_4c.z;
        pSphereHit = TestSphereAgainstWorld(sphereCentre, 0.3f, gCamera.m_pFollowedEntity, 1, 1, 0, 1, 0, 1);
        if (pSphereHit == 0) {
            fVar9 = gTimeStep * DEADCAM_HEIGHT_RATE + local_14;
            local_14 = fVar9;
        }
        local_64.x = 0.0;
        piVar1 = &gCamera.m_pFollowedEntity->m_matrix;
        local_64.y = 0.0;
        local_c = (float)(intptr_t)gCamera.m_pFollowedEntity;
        local_64.z = 1.0;
        if (*piVar1 == 0) {
            gCamera.m_pFollowedEntity->AllocateMatrix();
            gCamera.m_pFollowedEntity->m_placement.UpdateMatrix(*piVar1);
        }
        pfVar6 = (float*)(intptr_t)(&(local_58 = CrossProduct((*piVar1)->up, local_64)));
        local_28.x = *pfVar6;
        local_28.y = pfVar6[1];
        local_28.z = 0.0;
        local_28.Normalise();
        local_c = (float)((int)gTimeMs - gCamera.m_uiTimeLastChange);
        if ((int)gTimeMs - gCamera.m_uiTimeLastChange < 0) {
            local_c = local_c + 4294967300.0f;
        }
        local_8 = local_c;
        if ((float)1000.0 < local_c) {
            local_8 = 1000.0f;
        }
        local_10 = local_c / DEADCAM_WAFT_RATE;
        fVar10 = sin(local_10);
        local_10 = (local_8 / (float)1000.0) * (float)fVar10;
        local_64.x = DEADCAM_WAFT_AMPLITUDE * local_28.x;
        local_64.y = DEADCAM_WAFT_AMPLITUDE * local_28.y;
        local_40 = local_10 * local_64.x + local_34.x;
        local_3c = local_10 * local_64.y + local_34.y;
        local_38 = local_14;
        local_4c.x = local_40 - local_1c;
        local_4c.y = local_3c - local_18;
        local_4c.z = local_14 - local_14;
        (&param_1->m_vecFront)->Normalise();
        local_58.z = (float)0.20000000298023224;
        local_58.x = local_4c.x * local_58.z;
        local_58.y = local_4c.y * local_58.z;
        local_58.z = local_58.z * local_4c.z;
        local_64.x = local_58.x + local_1c;
        local_64.y = local_58.y + local_18;
        local_64.z = local_58.z + local_14;
        sphereCentre.x = local_64.x;
        sphereCentre.y = local_64.y;
        sphereCentre.z = local_64.z;
        pSphereHit = TestSphereAgainstWorld(sphereCentre, 0.3f, gCamera.m_pFollowedEntity, 1, 1, 0, 1, 0, 1);
        local_10 = local_c;
        uVar3 = -1.0f;
        if (pSphereHit == 0) {
            local_1c = local_40;
            local_18 = local_3c;
            fVar9 = local_38;
        }
        pfVar6 = &param_1->m_vecFront.x;
        local_64.x = 0.0;
        local_64.y = 0.0;
        local_64.z = (-1.0f);
        *pfVar6 = 0.0;
        fVar2 = (float)2000.0;
        this->m_vecFront.y = 0.0f;
        this->m_vecFront.z = uVar3;
        if (fVar2 < local_c) {
            local_c = 2000.0f;
        }
        local_10 = local_10 / DEADCAM_WAFT_RATE;
        fVar10 = cos(local_10);
        local_8 = (float)fVar10;
        local_10 = local_c / (float)2000.0;
        local_58.x = local_10 * DEADCAM_WAFT_TILT_AMP * local_28.x;
        local_58.y = local_28.y * DEADCAM_WAFT_TILT_AMP * local_10;
        local_58.z = local_10 * DEADCAM_WAFT_TILT_AMP * local_28.z;
        local_64.x = local_8 * local_58.x;
        local_64.y = local_58.y * local_8;
        local_64.z = local_8 * local_58.z;
        *pfVar6 = local_64.x + *pfVar6;
        param_1->m_vecFront.y = local_64.y + param_1->m_vecFront.y;
        param_1->m_vecFront.z = local_64.z + param_1->m_vecFront.z;
        (&param_1->m_vecUp)->Normalise();
        puVar7 = (unsigned int*)(intptr_t)(&(local_64 = CrossProduct(local_28, *((const CVector*)pfVar6))));
        this->m_vecUp = *(CVector*)puVar7;
        local_28.Normalise();
    } else {
        local_10 = gTimeMs;
        startTimeDWDeadCam = (float)(int)gTimeMs;
        if ((int)gTimeMs < 0) {
            startTimeDWDeadCam = startTimeDWDeadCam + 4294967300.0f;
        }
        cameraRot = 0;
        local_1c = local_34.x;
        local_14 = DEADCAM_HEIGHT_START + local_34.z;
        gCamera.m_uiTimeLastChange = gTimeMs;
        local_8 = 0.0;
        local_18 = local_34.y;
        cVar5 = (int)GetWaterLevelNoWaves(local_34.x, local_34.y, local_14, (&local_8), (float*)0, (float*)0);
        if ((cVar5 != '\0') && (local_14 < local_8 + (float)1.5)) {
            local_14 = local_8 + (float)1.5;
        }
        local_64.x = 0.0;
        piVar1 = &gCamera.m_pFollowedEntity->m_matrix;
        local_64.y = 0.0;
        local_64.z = 1.0;
        if (*piVar1 == 0) {
            gCamera.m_pFollowedEntity->AllocateMatrix();
            gCamera.m_pFollowedEntity->m_placement.UpdateMatrix(*piVar1);
        }
        pfVar6 = (float*)(intptr_t)(&(local_58 = CrossProduct((*piVar1)->up, local_64)));
        local_28.x = *pfVar6;
        local_28.y = pfVar6[1];
        local_28.z = 0.0;
        local_4c.Normalise();
        local_4c.x = local_34.x - local_1c;
        param_1->m_vecFront.x = local_4c.x;
        local_4c.y = local_34.y - local_18;
        param_1->m_vecFront.y = local_4c.y;
        local_4c.z = local_34.z - local_14;
        param_1->m_vecFront.z = local_4c.z;
        param_1->m_vecFront.Normalise();
        puVar7 = (unsigned int*)(intptr_t)(&(local_64 = CrossProduct(local_28, *((const CVector*)(&param_1->m_vecFront.x)))));
        this->m_vecUp = *(CVector*)puVar7;
        (&param_1->m_vecUp)->Normalise();
        m_bResetStatics = 0;
        fVar9 = local_14;
    }
    param_1->m_vecSource.x = local_1c;
    local_64.x = local_1c;
    param_1->m_vecSource.y = local_18;
    local_64.y = local_18;
    param_1->m_vecSource.z = fVar9;
    local_64.z = fVar9;
    gCamera.AvoidTheGeometry((&local_64.x), (&local_34.x), (float*)((void*)(&param_1->m_vecSource.x)), this->m_fFOV);
    gCamera.m_bMoveCamToAvoidGeom = 0;
    return;
}

// 0x526c90
void CCam::Process_Cam_TwoPlayer_InCarAndShooting() {
    static float gCam2PlayerGunFireShake = 0.03f; // 0x93f460
    static float TEST_CAM_ALPHA_RAISE_MULT = 0.3f; // 0x93f464

    CCam* param_1 = this;
    float fVar1;
    float fVar2;
    CVehicle* iVar3;
    unsigned int uVar4;
    float fVar5;
    unsigned int uVar6;
    unsigned char uVar7;
    char cVar8;
    short sVar9;
    CVector* pfVar10;
    int iVar11;
    CMatrixLink* pMatrix;
    CColModel* pCol;
    CEntity* pTarget;
    CVehicle* camVeh;
    int weaponType;
    float* pfVar12;
    CVector* puVar13;
    CPlayerPed* iVar14;
    double fVar15;
    CVector local_70;
    float local_64;
    float local_60;
    CPad* local_5c;
    float local_58;
    CVector v54;
    float local_48;
    float local_44;
    CWeaponInfo* pWeaponInfo;
    float local_40;
    float local_3c;
    CVector local_38;
    float local_2c;
    float local_28;
    float local_24;
    float local_20;
    float local_1c;
    float local_18;
    float local_14;
    CVector* pFront;
    float fSel;
    char driveByFlag;

    iVar14 = gPlayerInfos[0].m_ped;
    if (this->m_pCamTargetEntity->m_type == 2) {
        iVar3 = gPlayerInfos[0].m_ped->m_pVehicle;
        if (iVar3->m_matrix == 0) {
            pfVar10 = iVar3->m_placement.GetPos();
        } else {
            pfVar10 = &iVar3->m_matrix->pos;
        }
        local_38.x = pfVar10->x;
        local_38.y = pfVar10->y;
        local_38.z = pfVar10->z;
        camVeh = iVar3;
        if (iVar3->m_matrix == 0) {
            local_28 = iVar3->m_placement.heading;
        } else {
            local_1c = -iVar3->m_matrix->up.x;
            local_14 = iVar3->m_matrix->up.y;
            fVar15 = atan2(local_1c, local_14);
            local_28 = (float)fVar15;
            local_1c = local_28;
        }
        local_20 = local_28 - (float)1.5707963705062866;
        if (iVar3->m_driver == iVar14) {
            local_5c = CPad::GetPad(1);
            iVar14 = gPlayerInfos[1].m_ped;
        } else {
            local_5c = CPad::GetPad(0);
            iVar14 = gPlayerInfos[0].m_ped;
        }
        if ((iVar3->m_nVehicleSubType == 0) || (iVar3->m_nVehicleSubType == 9)) {
            pMatrix = iVar3->m_matrix;
            local_1c = pMatrix->up.z * iVar3->m_vecMoveSpeed.z +
                       pMatrix->up.x * iVar3->m_vecMoveSpeed.x +
                       pMatrix->up.y * iVar3->m_vecMoveSpeed.y;
            if (CAR_FOV_START_SPEED < local_1c) {
                local_1c = pMatrix->up.z * iVar3->m_vecMoveSpeed.z +
                           iVar3->m_vecMoveSpeed.x * pMatrix->up.x +
                           pMatrix->up.y * iVar3->m_vecMoveSpeed.y;
                param_1->m_fFOV =
                    (local_1c - CAR_FOV_START_SPEED) * gTimeStep + param_1->m_fFOV;
            }
        }
        if (70.0f < param_1->m_fFOV) {
            fVar15 = pow(0.98f, gTimeStep);
            local_1c = (float)fVar15;
            param_1->m_fFOV =
                (float)70.0 + local_1c * (param_1->m_fFOV - (float)70.0);
        }
        if (param_1->m_fFOV <= (float)100.0) {
            if (param_1->m_fFOV < 70.0f) {
                param_1->m_fFOV = 70.0f;
            }
        } else {
            this->m_fFOV = 100.0f;
        }
        sVar9 = ((CPad*)((intptr_t)local_5c))->AimWeaponLeftRight((CPed*)iVar14);
        local_1c = (float)(int)sVar9;
        local_14 = ((float)(int)local_1c);
        sVar9 = ((CPad*)((intptr_t)local_5c))->AimWeaponUpDown((CPed*)iVar14);
        local_58 = ABS(local_14);
        fVar1 = param_1->m_fFOV / (float)80.0;
        fVar2 = (float)0.000016000001519918478;
        param_1->m_fX_Targetting =
            param_1->m_fX_Targetting +
            gTimeStep * fVar1 * (float)0.0714285746216774 * local_58 * fVar2 * local_14;
        local_24 = ABS((float)-(int)sVar9);
        param_1->m_fY_Targetting =
            fVar1 * (float)0.04285714402794838 * (float)-(int)sVar9 * local_24 * fVar2 * gTimeStep +
            param_1->m_fY_Targetting;
        weaponType = iVar14->m_weapons[iVar14->m_currentWeaponSlot].type;
        v54.z = local_24;
        uVar7 = ((CPed*)((intptr_t)iVar14))->GetCurrentWeaponSkill();
        pWeaponInfo = GetWeaponInfo(weaponType, uVar7);
        if (iVar14->m_matrix == 0) {
            puVar13 = iVar14->m_placement.GetPos();
        } else {
            puVar13 = &iVar14->m_matrix->pos;
        }
        local_1c = pWeaponInfo->range + pWeaponInfo->range;
        pTarget = FindNearestTargetEntityWithScreenCoors(this->m_fX_Targetting, this->m_fY_Targetting, local_1c, *puVar13, &local_60, &local_64);
        if (((pTarget != 0) && (local_58 < (float)120.0)) &&
            (local_24 = v54.z, v54.z < (float)120.0)) {
            fVar15 = pow(0.85f, gTimeStep);
            local_14 = (local_60 - this->m_fX_Targetting);
            fVar1 = (1.0 - (float)fVar15) * local_14;
            local_48 = (float)0.009999999776482582 * gTimeStep;
            local_24 = local_48;
            if ((fVar1 <= local_48) &&
                (local_48 = gTimeStep * (float)-0.009999999776482582, local_24 = fVar1, fVar1 < local_48)) {
                local_24 = local_48;
            }
            param_1->m_fX_Targetting = param_1->m_fX_Targetting + local_24;
            fVar15 = pow(0.85f, gTimeStep);
            local_14 = (local_64 - this->m_fY_Targetting);
            fVar1 = (1.0 - (float)fVar15) * local_14;
            local_24 = (float)0.009999999776482582 * gTimeStep;
            if ((fVar1 <= local_24) && (local_24 = fVar1, fVar1 < gTimeStep * (float)-0.009999999776482582)) {
                local_24 = gTimeStep * (float)-0.009999999776482582;
            }
            param_1->m_fY_Targetting = param_1->m_fY_Targetting + local_24;
        }
        uVar4 = 0.9f;
        local_48 = 0.0;
        fVar1 = (float)0.8999999761581421;
        if (fVar1 < param_1->m_fX_Targetting) {
            local_48 = param_1->m_fX_Targetting - fVar1;
            this->m_fX_Targetting = 0.9f;
        }
        uVar6 = -0.9f;
        fVar2 = (float)-0.8999999761581421;
        if (param_1->m_fX_Targetting < fVar2) {
            local_48 = param_1->m_fX_Targetting + fVar1;
            this->m_fX_Targetting = -0.9f;
        }
        fVar5 = (float)0.5;
        if (fVar1 < param_1->m_fY_Targetting) {
            param_1->m_fVerticalAngle =
                param_1->m_fVerticalAngle -
                (param_1->m_fY_Targetting - fVar1) * fVar5 * gTimeStep;
            this->m_fY_Targetting = DBitsF(uVar4);
        }
        if (param_1->m_fY_Targetting < fVar2) {
            param_1->m_fVerticalAngle =
                param_1->m_fVerticalAngle -
                gTimeStep * (param_1->m_fY_Targetting + fVar1) * fVar5;
            this->m_fY_Targetting = DBitsF(uVar6);
        }
        local_24 = local_58;
        if (((local_58 < 1.0) && (local_24 = v54.z, v54.z < 1.0)) && (pTarget == 0)) {
            local_28 = param_1->m_fX_Targetting;
            local_2c = param_1->m_fY_Targetting - (float)-0.4000000059604645;
            local_14 = (local_28 * local_28 + local_2c * local_2c);
            fVar15 = sqrt(local_14);
            local_14 = ((float)fVar15);
            v54.z = gTimeStep * (float)0.0020000000949949026;
            if (v54.z <= local_14) {
                param_1->m_fX_Targetting =
                    param_1->m_fX_Targetting - (v54.z * local_28) / local_14;
                param_1->m_fY_Targetting =
                    param_1->m_fY_Targetting - (local_2c * v54.z) / local_14;
            } else {
                this->m_fX_Targetting = 0.0f;
                this->m_fY_Targetting = DBitsF(-0.4f);
            }
        }
        pCol = iVar3->GetColModel();
        local_28 = pCol->m_vecMax.z;
        pCol = iVar3->GetColModel();
        local_14 = (ABS(pCol->m_vecMin.y) + ABS(pCol->m_vecMin.y));
        local_58 = -0.34906587f;
        local_24 = local_14 + (float)0.5;
        iVar11 = iVar3->GetVehicleAppearance();
        if ((iVar11 == 3) && ((iVar3->m_typeStatus & 0xf8) != 0x40)) {
            pMatrix = iVar3->m_matrix;
            local_38.x = local_28 * fTestShiftHeliCamTarget * pMatrix->at.x + local_38.x;
            local_38.y = pMatrix->at.y * fTestShiftHeliCamTarget * local_28 + local_38.y;
            local_38.z = local_28 * fTestShiftHeliCamTarget * pMatrix->at.z + local_38.z;
        } else {
            fVar1 = CARCAM_SET[0][0] * local_28 - CARCAM_SET[0][2];
            if (fVar1 > 0.0) {
                local_38.z = local_38.z + fVar1;
                local_24 = fVar1 + local_24;
                local_58 = (fVar1 * TEST_CAM_ALPHA_RAISE_MULT) / local_24 - (float)0.3490658700466156;
            }
        }
        pfVar10 = &param_1->m_vecSource;
        local_14 = ((float)0.8999999761581421 * local_24);
        this->m_fCaMinDistance = local_14;
        local_28 = local_24 + (float)2.0;
        param_1->m_fCaMaxDistance = local_28;
        local_24 = pfVar10->x - local_38.x;
        local_2c = param_1->m_vecSource.y - local_38.y;
        v54.z = local_24 * local_24 + local_2c * local_2c;
        fVar15 = sqrt(v54.z);
        fVar1 = (float)fVar15;
        param_1->m_fDistanceBeforeChanges = fVar1;
        v54.z = fVar1;
        if (fVar1 < (float)0.002) {
            v54.z = 0.002f;
        }
        local_3c = -(local_38.x - pfVar10->x);
        local_18 = local_38.y - param_1->m_vecSource.y;
        fVar15 = atan2(local_3c, local_18);
        param_1->m_fHorizontalAngle = (float)fVar15 - (float)1.5707963705062866;
        fSel = local_28;
        if ((local_28 < v54.z) || (fSel = local_14, v54.z < local_14)) {
            pfVar10->x = local_24 * (fSel / v54.z) + local_38.x;
            param_1->m_vecSource.y = (fSel / v54.z) * local_2c + local_38.y;
        }
        local_18 = camVeh->m_vecMoveSpeed.x * camVeh->m_vecMoveSpeed.x;
        v54.y = local_18;
        if ((float)0.00009999999747378752 <
            camVeh->m_vecMoveSpeed.y * camVeh->m_vecMoveSpeed.y + local_18 +
                camVeh->m_vecMoveSpeed.z * camVeh->m_vecMoveSpeed.z) {
            local_18 = camVeh->m_vecMoveSpeed.y * camVeh->m_vecMoveSpeed.y + local_18;
            fVar15 = sqrt(local_18);
            local_3c = (float)fVar15;
            local_18 = camVeh->m_vecMoveSpeed.z;
            fVar15 = atan2(local_18, local_3c);
            local_2c = (float)fVar15;
            local_14 = 5.0f;
            if (camVeh->m_nVehicleSubType == 3) {
                local_14 = 3.0f;
            }
            local_18 = camVeh->m_vecMoveSpeed.y * camVeh->m_vecMoveSpeed.y +
                       v54.y +
                       camVeh->m_vecMoveSpeed.z * camVeh->m_vecMoveSpeed.z;
            fVar15 = sqrt(local_18);
            local_18 = ((float)fVar15 - (float)0.009999999776482582) * local_14;
            local_14 = local_18;
            if ((float)1.0 < local_18) {
                local_14 = 1.0f;
            }
            local_2c = local_14 * local_2c;
            local_58 = local_2c + local_58;
            fVar15 = pow(0.96f, gTimeStep);
            param_1->m_fVerticalAngle =
                (1.0 - (float)fVar15) * local_58 + param_1->m_fVerticalAngle * (float)fVar15;
        }
        local_14 = 0.5235988f;
        if (camVeh->m_nVehicleSubType == 3) {
            local_14 = 0.17453294f;
        }
        if (-1.0471976f <= param_1->m_fVerticalAngle) {
            if (local_14 < param_1->m_fVerticalAngle) {
                this->m_fVerticalAngle = local_14;
            }
        } else {
            param_1->m_fVerticalAngle = -1.0471976f;
        }
        local_18 = param_1->m_fVerticalAngle;
        fVar15 = sin(local_18);
        local_18 = (float)fVar15;
        param_1->m_vecSource.z = local_38.z - local_18 * local_28;
        ((CCam*)((intptr_t)this))->RotCamIfInFrontCar(&local_38, local_20);
        param_1->m_vecTargetCoorsForFudgeInter.x = local_38.x;
        param_1->m_vecTargetCoorsForFudgeInter.y = local_38.y;
        v54.x = pfVar10->x;
        param_1->m_vecTargetCoorsForFudgeInter.z = local_38.z;
        v54.y = this->m_vecSource.y;
        v54.z = this->m_vecSource.z;
        gCamera.AvoidTheGeometry(&v54.x, &param_1->m_vecTargetCoorsForFudgeInter.x, &pfVar10->x, this->m_fFOV);
        local_3c = pfVar10->x - local_38.x;
        local_18 = param_1->m_vecSource.y - local_38.y;
        fVar15 = cos(local_48);
        local_28 = (float)fVar15;
        local_14 = local_28;
        fVar15 = sin(local_48);
        fVar2 = local_3c * local_28;
        local_28 = local_14;
        fVar1 = local_18 * local_14;
        pfVar10->x = local_38.x + local_18 * (float)fVar15 + fVar2;
        pFront = &param_1->m_vecFront;
        param_1->m_vecSource.y = local_38.y + (fVar1 - (float)fVar15 * local_3c);
        local_38.x = local_38.x - pfVar10->x;
        local_38.y = local_38.y - param_1->m_vecSource.y;
        local_3c = local_38.z - param_1->m_vecSource.z;
        m_bResetStatics = 0;
        pFront->x = local_38.x;
        param_1->m_vecFront.y = local_38.y;
        param_1->m_vecFront.z = local_3c;
        local_38.z = local_3c;
        local_20 = local_38.x;
        local_18 = local_38.y;
        ((CCam*)(intptr_t)(this))->GetVectorsReadyForRW();
        cVar8 = ((CVehicle*)((intptr_t)iVar14->m_pVehicle))->CanPedLeanOut((CPed*)(intptr_t)iVar14);
        if (cVar8 == '\0') {
            iVar14->m_weapons[iVar14->m_currentWeaponSlot].Update(iVar14);
        }
        sVar9 = ((CPad*)((intptr_t)local_5c))->GetCarGunFired();
        if ((((sVar9 != 0) && (cVar8 = ((CVehicle*)((intptr_t)iVar14->m_pVehicle))->CanPedLeanOut((CPed*)(intptr_t)iVar14), cVar8 == '\0')) &&
             (cVar8 = iVar14->m_weapons[iVar14->m_currentWeaponSlot].IsTypeMelee(), cVar8 == '\0')) &&
            (iVar14->m_weapons[iVar14->m_currentWeaponSlot].state == 0)) {
            if (pTarget == 0) {
                local_70 = CrossProduct(*pFront, param_1->m_vecUp);
                local_20 = param_1->m_fFOV * (float)0.01745329238474369 * (float)0.5;
                local_1c = local_20;
                fVar15 = (double)tan(local_1c);
                fVar1 = ((float)fVar15 * param_1->m_fY_Targetting) / gAspectRatio;
                local_28 = fVar1 * param_1->m_vecUp.x;
                local_2c = param_1->m_vecUp.y * fVar1;
                local_20 = local_1c;
                v54.z = fVar1 * param_1->m_vecUp.z;
                fVar15 = (double)tan(local_20);
                fVar1 = (float)fVar15;
                fVar2 = param_1->m_fX_Targetting;
                local_1c = fVar2 * local_70.z;
                v54.x = (fVar1 * fVar2 * local_70.x + pFront->x) - local_28;
                local_18 = (pFront->y + fVar2 * local_70.y * fVar1) - local_2c;
                local_3c = (pFront->z + fVar1 * local_1c) - v54.z;
                v54.z = local_3c;
                v54.y = local_18;
                fVar1 = pWeaponInfo->range * (float)3.0;
                local_38.x = pfVar10->x + fVar1 * v54.x;
                local_38.y = param_1->m_vecSource.y + fVar1 * local_18;
                local_38.z = local_3c;
            } else {
                if (pTarget->m_matrix == 0) {
                    pfVar12 = &pTarget->m_placement.x;
                } else {
                    pfVar12 = &pTarget->m_matrix->pos.x;
                }
                local_38.x = *pfVar12;
                local_38.y = pfVar12[1];
                local_38.z = pfVar12[2];
            }
            driveByFlag = 1;
            if (iVar14 == camVeh->m_passengers[1]) {
                driveByFlag = 0;
            }
            local_20 = local_38.y - param_1->m_vecSource.y;
            local_40 = -(local_38.x - pfVar10->x);
            fVar15 = atan2(local_40, local_20);
            local_40 = (float)fVar15;
            fVar15 = (double)((CEntity*)(intptr_t)(this))->GetHeading();
            local_44 = (float)((double)local_40 - fVar15);
            fVar1 = (float)6.2831854820251465;
            if (local_44 <= (float)3.1415927410125732) {
                if (local_44 < (float)-3.1415927410125732) {
                    local_44 = local_44 + fVar1;
                }
            } else {
                local_44 = local_44 - fVar1;
            }
            local_28 = local_44 + (float)0.7853981852531433;
            if (local_28 < 0.0) {
                local_28 = local_28 + fVar1;
            }
            int quadrant = (int)(local_28 / 1.5707963267948966f); // 0x853e30 (_ftol); the aim quadrant, stored into the task's +0x14 after the ctor
            CTaskSimpleGangDriveBy driveBy((CEntity*)0, (CVector*)0, 100.0f, 100, 8, driveByFlag); // ctor at 0x641740, dtor 0x641820
            unsigned int wtype = (unsigned int)iVar14->m_weapons[iVar14->m_currentWeaponSlot].type;
            unsigned char wskill = ((CPed*)((intptr_t)iVar14))->GetCurrentWeaponSkill();
            driveBy.m_pWeaponInfo = GetWeaponInfo(wtype, wskill);
            driveBy.m_nFakeShootDirn = (char)quadrant;
            driveBy.FireGun((CPed*)(intptr_t)iVar14);
            CamShakeNoPos(&gCamera, gCam2PlayerGunFireShake);
        }
    }
    return;
}

// 0x527ae0
CCamera::CCamera() {
    m_fDuckCamMotionFactor = 0.0f;
    m_fDuckAimCamMotionFactor = 0.0f;
    m_nShakeType = 1;
    m_bMusicFadedOut = 0;
    m_matrix = (CMatrixLink*)&m_cameraMatrix; // sic: a plain CMatrix used as the placeable's matrix
    // Match-only: folds away (m_nShakeType == 1), but a call to a function from another unit that may
    // throw keeps the unwind entry for the +0xcf4 array, as the original's table has (10 entries, no
    // store of the last state). The callee here is a placeholder; the original's is unknown.
    if (m_nShakeType == 0)
        RestoreWithJumpCut();
    InitialiseScriptableComponents();
}

// 0x527bf0
void CCamera::SetCameraUpForMirror() {
    gSavedCameraMatrix = m_cameraMatrix;
    m_cameraMatrix = m_matMirror;
    CopyCameraMatrixToRWCam(1);
    CalculateDerivedValues(1, 0);
}

// 0x527c30
void CCamera::RestoreCameraAfterMirror() {
    SetMatrix(&gSavedCameraMatrix);
    CopyCameraMatrixToRWCam(1);
    CalculateDerivedValues(0, 0);
}

// 0x527c60
bool CCamera::ConeCastCollisionResolve(CVector* a, CVector* b, CVector* out, float r, float p, float* frac) {
    if (a->x == b->x && a->y == b->y && a->z == b->z)
        return false;
    CColSphere s2, s1;
    s1.Set(r, *b, 0, 0, 0xff);
    s2.Set(r, *a, 0, 0, 0xff);
    bool hit = CameraConeCastVsWorldCollision(&s1.m_center.x, &s2.m_center.x, frac, p);
    if (hit) {
        CVector d = SubtractCastVectors(*a, *b);
        r = *frac;
        CVector res = AddCastVectors(*b, ScaleCastVector(d, r));
        *out = res;
        return hit;
    }
    *out = *a;
    *frac = 1.0f;
    return hit;
}

// 0x527d90
void CCamera::ProcessShake() {
    float now = (float)gTimeMs;
    if (now <= this->m_fEndShakeTime)
        ProcessShakeAtTime((now - this->m_fStartShakeTime) / (this->m_fEndShakeTime - this->m_fStartShakeTime));
}

// 0x527df0
unsigned int CCam::Process_DW_HeliChaseCam(int) {
    static float slowDownDegree = 0.5f; // 0x93f468
    static int gTimeSlowTime = 100; // 0x93f46c
    static float buildingCheckRadius = 15.0f; // 0x93f470
    static float gHeliChaseSlowPosX; // 0xbfd3d0
    static float gHeliChaseSlowPosY; // 0xbfd3d4
    static float gHeliChaseSlowPosZ; // 0xbfd3d8
    static unsigned int gHeliChaseSlowPosInitFlags; // 0xbfd3dc

    gCamera.m_bUseNearClipScript = 0;
    CCam* local_90 = this;
    float local_30 = (rand() & 0xffff) * 0.000030517578125;
    int iVar7 = (int)((double)local_30 * -0.0); // sic: the multiplier in the exe (0x8adce0) is -0.0, so the random pick always lands on record 0
    CHeliCamSettings* settings = gHCM - iVar7; // sic: the records are indexed downwards from 0xbfd238 (0x9c bytes each)
    if (this->m_pCamTargetEntity == 0) {
        return 0;
    }
    if (this->m_pCamTargetEntity->m_type != 2) {
        return 0;
    }
    CEntity* local_68;
    CEntity* camEntity2;
    CVector entPos;
    CVector savedSrc;
    CVector entAt;
    CVector entRight;
    CVector entUp;
    CVector entMove;
    float local_8;
    CVector entTurn;
    float local_1c;
    CColSphere local_cc;
    this->GetCoreDataForDWCineyCamMode(&local_68, &camEntity2, &entPos, &savedSrc, &entAt, &entRight, &entUp, &entMove, &local_8, &entTurn, &local_1c, &local_cc);
    int now = gTimeMs;
    if ((gDWLastModeForCineyCam != 0x38) || (gLastFrameProcessedDWCineyCam < gFrameCounter - 1U)) {
        gbExitCam0 = '\0';
        gDWLastModeForCineyCam = 0x38;
        gDWCineyCamStartTime = now;
        gDWCineyCamEndTime = gDWHeliChaseMaxDurationMs + now;
        ((CCamera*)settings)->SetDefaultCamSettings();
        settings->gLockDestTimeOut = settings->gLockDestHeliTimeoutDefault;
        settings->gZoomOutFOV = settings->zoomFOVStart - settings->zoomFOVEnd;
        settings->gbLockDest = 0;
        settings->gbHeliCollided = 0;
        settings->gbWeLostTheCar = 0;
        settings->gbNoZoom = 0;
        settings->gFramesBeenOutOfSight = settings->gDefaultFramesOutOfSightBeforeWeLoseTheCar;
        settings->gZoomBackOut = 0;
        ((CCamera*)settings)->RandomizeCamSettings();
        gHandShaker[0].Reset();
        int i = 0;
        if (0 < settings->numAttemptsToFindAValidOne) {
            float* pfVar1 = &settings->heliMoveFromX;
            CVector* v0 = (CVector*)&settings->heliMoveToX;
            CVector* v1 = (CVector*)&settings->heliMoveFromX;
            do {
                CVector local_f;
                CColPoint local_f8;
                CEntity* local_94;
                float k1 = settings->behindStart;
                *v1 = entPos - entUp * k1;
                float k2 = settings->heliSpeed;
                *v0 = entUp * k2 + entPos;
                settings->heliMoveFromZ = settings->heliHeight + settings->heliMoveFromZ;
                settings->heliMoveToZ = settings->heliHeight + settings->heliMoveToZ;
                bool neg1 = rand() < 0x3fff;
                bool neg2 = rand() < 0x3fff;
                float sign1 = 1.0f;
                float sign2 = 1.0f;
                if (neg1) {
                    sign1 = -1.0f;
                }
                if (neg2) {
                    sign2 = -1.0f;
                }
                float k3 = settings->heliOutSideOfVehicle;
                CVector t5(entRight.x * k3, entRight.y * k3, k3 * 0.0f);
                entAt = t5 * sign1;
                *v1 += entAt;
                float k4 = settings->heliOutSideOfVehicle;
                entMove = CVector(entRight.x * k4, entRight.y * k4, k4 * 0.0f);
                entTurn = entMove * sign2;
                *v0 += entTurn;
                CVector sphereCentre = *v1;
                if (TestSphereAgainstWorld(sphereCentre, settings->gRadiusOfSphereAroundHeli, 0, 1, 1, 0, 0, 0, 0) == 0) {
                    gIgnoredEntity = local_68;
                    bool clear = ProcessLineOfSight(&entPos, (CVector*)pfVar1, &local_f8, &local_94, 1, 1, 0, 0, 0, 0, 0, 0) == 0;
                    gIgnoredEntity = 0;
                    if (clear) {
                        int r1 = rand();
                        settings->gbNoZoom = r1 < 0x3fff;
                        int r2 = rand();
                        settings->gZoomBackOut = r2 < 0x3fff;
                        goto LAB_00528218;
                    }
                }
                i = i + 1;
            } while (i < settings->numAttemptsToFindAValidOne);
        }
        settings->gbLockDest = 0;
        settings->gbHeliCollided = 0;
        settings->gZoomOutFOV = settings->zoomFOVStart - settings->zoomFOVEnd;
        settings->gbWeLostTheCar = 0;
        settings->gbNoZoom = 0;
        settings->gFramesBeenOutOfSight = settings->gDefaultFramesOutOfSightBeforeWeLoseTheCar;
        settings->gLockDestTimeOut = settings->gLockDestHeliTimeoutDefault;
        settings->gZoomBackOut = 0;
        gbExitCam0 = 1;
        return 0;
    }
LAB_00528218:
    if (gbExitCam0 != '\0') {
        return 0;
    }
    float local_c = (float)(int)(now - gDWCineyCamStartTime) / (int)(gDWCineyCamEndTime - gDWCineyCamStartTime);
    CVector local_64;
    local_64.x = (settings->heliMoveToX - settings->heliMoveFromX) * local_c + settings->heliMoveFromX;
    local_64.y = (settings->heliMoveToY - settings->heliMoveFromY) * local_c + settings->heliMoveFromY;
    local_64.z = (settings->heliMoveToZ - settings->heliMoveFromZ) * local_c + settings->heliMoveFromZ;
    savedSrc = local_64;
    CVector a = entUp * local_8;
    entMove = a * settings->heliSpeedLookInFrontMul;
    entTurn = entMove + entUp;
    entPos = entTurn + entPos;
    entUp.x = entPos.x - local_64.x;
    entUp.y = entPos.y - local_64.y;
    local_8 = entUp.x * entUp.x + entUp.y * entUp.y;
    float fVar12 = sqrt(local_8);
    float fVar2 = 1.0 / fVar12;
    entUp.x = fVar2 * entUp.x;
    entUp.y = fVar2 * entUp.y;
    if (fVar12 < settings->gLenToCarToPushCameraOut) {
        savedSrc.x = entPos.x - settings->gLenToCarToPushCameraOut * entUp.x;
        savedSrc.y = entPos.y - settings->gLenToCarToPushCameraOut * entUp.y;
    }
    float local_20 = settings->zoomFOVEnd;
    if ((local_c < settings->zoomInTime) && (settings->gbNoZoom == 0)) {
        local_8 = (((float)270.0 - (1.0 / settings->zoomInTime) * local_c * (float)180.0) * (float)3.1415927410125732) / (float)180.0;
        fVar12 = sin(local_8);
        local_20 = (settings->zoomFOVEnd - settings->zoomFOVStart) * ((float)fVar12 + (float)1.0) * (float)0.5 + settings->zoomFOVStart;
    }
    float local_4c = 0.0;
    entTurn.x = savedSrc.x - entPos.x;
    entTurn.y = savedSrc.y - entPos.y;
    entTurn.z = savedSrc.z - entPos.z;
    local_8 = entTurn.z * entTurn.z + entTurn.x * entTurn.x + entTurn.y * entTurn.y;
    fVar12 = sqrt(local_8);
    local_8 = (float)fVar12;
    if (settings->gHeliDistFOVZoomMore < local_8) {
        float fVar2b = (local_8 - settings->gHeliDistFOVZoomMore) / (settings->gHeliDistFOVZoomMoreMax - settings->gHeliDistFOVZoomMore);
        float fVar3 = 0.0;
        if ((0.0 <= fVar2b) && (fVar3 = fVar2b, 1.0 < fVar2b)) {
            fVar3 = 1.0;
        }
        local_8 = (((float)270.0 - fVar3 * (float)180.0) * (float)3.1415927410125732) / (float)180.0;
        fVar12 = sin(local_8);
        local_8 = (float)fVar12;
        local_4c = (local_8 + (float)1.0) * (float)0.5 * (settings->gLessFOV - 0.0) + 0.0;
    }
    local_20 = local_20 - local_4c;
    local_1c = settings->heliRollScale * local_c;
    if ((settings->gbHeliCollided != '\0') ||
        (TestSphereAgainstWorld(savedSrc, buildingCheckRadius, 0, 1, 1, 0, 0, 0, 0) != 0)) {
        if ((gHeliChaseSlowPosInitFlags & 1) == 0) {
            gHeliChaseSlowPosInitFlags = gHeliChaseSlowPosInitFlags | 1;
        }
        if (settings->gbHeliCollided == '\0') {
            settings->gbHeliCollided = 1;
            gTimeSlowTime = 100;
            gHeliChaseSlowPosX = savedSrc.x;
            gHeliChaseSlowPosY = savedSrc.y;
            gHeliChaseSlowPosZ = savedSrc.z;
        }
        if (gTimeSlowTime < 0) {
            gTimeSlowTime = gTimeSlowTime + -1;
            gbExitCam0 = 1;
            return 0;
        }
        entMove.x = slowDownDegree * (savedSrc.x - gHeliChaseSlowPosX);
        entMove.y = (savedSrc.y - gHeliChaseSlowPosY) * slowDownDegree;
        entMove.z = slowDownDegree * (savedSrc.z - gHeliChaseSlowPosZ);
        savedSrc.x = entMove.x + gHeliChaseSlowPosX;
        savedSrc.y = gHeliChaseSlowPosY + entMove.y;
        savedSrc.z = gHeliChaseSlowPosZ + entMove.z;
        gTimeSlowTime = gTimeSlowTime + -1;
        entTurn.x = savedSrc.x;
        entTurn.y = savedSrc.y;
        entTurn.z = savedSrc.z;
    }
    if (settings->gbLockDest == '\0') {
        CColPoint local_f8;
        CEntity* local_94;
        gIgnoredEntity = local_68;
        bool clear = ProcessLineOfSight(&entPos, &savedSrc, &local_f8, &local_94, 1, 1, 0, 0, 0, 0, 0, 0) == 0;
        gIgnoredEntity = 0;
        if (clear) {
            settings->gFramesBeenOutOfSight = settings->gFramesBeenOutOfSight + 1;
            if (settings->gDefaultFramesOutOfSightBeforeWeLoseTheCar < settings->gFramesBeenOutOfSight) {
                settings->gFramesBeenOutOfSight = settings->gDefaultFramesOutOfSightBeforeWeLoseTheCar;
            }
        } else {
            settings->gbWeLostTheCar = 1;
            if ((settings->gZoomBackOut == '\0') && (settings->gFramesBeenOutOfSight < settings->gDefaultFramesOutOfSightBeforeWeLoseTheCar / 4)) {
                settings->gFOVZoomBackOutFrom = local_20;
                settings->gZoomBackOut = 1;
                settings->gZoomBackOutTimeStart = now;
                settings->gZoomBackOutTimeEnd = settings->gZoomBackOutSpeed + now;
            }
            int iVar8 = settings->gFramesBeenOutOfSight;
            settings->gFramesBeenOutOfSight = iVar8 + -1;
            if (iVar8 == 0) {
                settings->gLockedDestX = entPos.x;
                settings->gLockedDestY = entPos.y;
                settings->gLockedDestZ = entPos.z;
                settings->gbLockDest = 1;
            }
        }
    } else {
        entPos.y = settings->gLockedDestY;
        entPos.x = settings->gLockedDestX;
        entPos.z = settings->gLockedDestZ;
        int iVar8 = settings->gLockDestTimeOut;
        settings->gLockDestTimeOut = iVar8 + -1;
        if (iVar8 == 0) {
            gbExitCam0 = 1;
            return 0;
        }
    }
    if (settings->gZoomBackOut == '\0') {
        if (settings->timeToZoomOut < local_c != (settings->timeToZoomOut == local_c)) {
            settings->gFOVZoomBackOutFrom = local_20;
            settings->gZoomBackOut = 1;
            settings->gZoomBackOutTimeStart = now;
            settings->gZoomBackOutTimeEnd = settings->gZoomBackOutSpeed + now;
        }
        if (settings->gZoomBackOut == '\0') goto LAB_005287ba;
    }
    {
        float fVar4 = ((float)now - (float)settings->gZoomBackOutTimeStart) / ((float)settings->gZoomBackOutTimeEnd - (float)settings->gZoomBackOutTimeStart);
        float fVar11 = 0.0;
        if ((0.0 <= fVar4) && (fVar11 = fVar4, 1.0 < fVar4)) {
            fVar11 = 1.0;
        }
        local_8 = (((float)270.0 - fVar11 * (float)180.0) * (float)3.1415927410125732) / (float)180.0;
        fVar12 = sin(local_8);
        local_8 = (float)fVar12;
        local_20 = (settings->zoomFOVStart - settings->gFOVZoomBackOutFrom) * (local_8 + (float)1.0) * (float)0.5 + settings->gFOVZoomBackOutFrom;
    }
LAB_005287ba:
    if (local_90->IsTimeToExitThisDWCineyCamMode(0x14, &savedSrc.x, &entPos.x, local_c, 0)) {
        gbExitCam0 = 1;
        return 0;
    }
    local_90->Finalise_DW_CineyCams(&savedSrc.x, &entPos.x, local_1c, local_20, settings->heliClip, 1.0f);
    return 1;
}

// 0x528820
bool CCam::Process_DW_CamManCam(int) {
    static float minTmLen = 0.2f; // 0x93f474
    static float tmMul = 8.0f; // 0x93f478
    static float startFOV = 70.0f; // 0x93f47c
    static float timeToZoomInAtStart = 0.1f; // 0x93f480
    static float nearFOV = 70.0f; // 0x93f484
    static float farFOV = 15.0f; // 0x93f488
    static float lenDiv = 30.0f; // 0x93f48c
    static float gRadiusAroundLampost = 1.0f; // 0x93f490
    static float heightToleranceToAcceptLampPosts = 6.0f; // 0x93f494
    static float distToAcceptLampPosts = 5.0f; // 0x93f498
    static float distToScanForLampPosts = 50.0f; // 0x93f49c
    static unsigned int gTimeOutDefault = 100; // 0x93f4a0

    CCam* param_1 = this;
    float fVar1;
    CBike* candidateEntity; /* the entity pointer: the draft kept it in a float, whose (int) read is 0 */
    float fVar2;
    float fVar3;
    char cVar4;
    float* pfVar5;
    int iVar6;
    CColModel* pColModel;
    CMatrixLink* uVar7;
    short sVar8;
    bool bVar9;
    double fVar10;
    float afStackY_200e8[32742];
    CColPoint local_114;
    CEntity* local_e8[16];
    CColSphere local_a8;
    CEntity* camEntity1;
    CEntity* camEntity2;
    CEntity* hitEntity; // the candidate entity (was stored through &local_10)
    float camTurnLen;
    CVector local_94;
    CEntity* local_88;
    CVector entMove;
    CVector entTurn;
    CVector entRight;
    int local_60;
    float local_5c;
    float local_58;
    CVector local_54;
    CVector savedSrc;
    short nFound; // the count FindObjectsByPositionInRange writes (was a view of float local_3c)
    float local_3c;
    CVector entPos;
    CVector entUp;
    CVector entAt;
    float local_14;
    float local_10;
    float local_c;
    float local_8;

    gCamera.m_bUseNearClipScript = 0;
    sVar8 = 0;
    if ((this->m_pCamTargetEntity == 0) || (this->m_pCamTargetEntity->m_type != 2)) {
        return 0;
    }
        this->GetCoreDataForDWCineyCamMode(&camEntity1, &camEntity2, &entPos, &savedSrc, &entAt, &entRight, &entUp, &entMove, &local_58, &entTurn, &camTurnLen, &local_a8);
    local_60 = gTimeMs;
    static CVector persistantLampPostPos; // 0xbfd3e0
    static int timeout = gTimeOutDefault; // 0xbfd3ec
    if ((gDWLastModeForCineyCam != 0x39) || (gLastFrameProcessedDWCineyCam < gFrameCounter - 1U)) {
        gDWLastModeForCineyCam = 0x39;
        gDWCineyCamEndTime = gDWCamManMaxDurationMs + gTimeMs;
        timeout = gTimeOutDefault;
        gbExitCam1 = '\0';
        gDWCineyCamStartTime = gTimeMs;
        gHandShaker[0].Reset();
        entAt.x = distToScanForLampPosts * entUp.x;
        entAt.y = entUp.y * distToScanForLampPosts;
        entAt.z = entUp.z * distToScanForLampPosts;
        hitEntity = 0;
        entRight.x = entAt.x + entPos.x;
        entRight.y = entPos.y + entAt.y;
        entRight.z = entPos.z + entAt.z;
        FindObjectsByPositionInRange(&entRight, distToScanForLampPosts, 1, &nFound, 0xf, (CEntity**)local_e8, 0, 0, 0, 1, 1);
        local_5c = 10000.0f;
        if (nFound < 1) {
            gbExitCam1 = 1;
            return 0;
        }
        do {
            candidateEntity = (CBike*)local_e8[sVar8];
            if (((candidateEntity->m_flags & 4) != 0) ||
                ((candidateEntity->m_flags & 0x40000) != 0)) {
                if (((intptr_t)candidateEntity->m_matrix) == 0) {
                    ((CPlaceable*)candidateEntity)->AllocateMatrix();
                    (&candidateEntity->m_placement)->UpdateMatrix((CMatrix*)((void*)((uintptr_t)candidateEntity->m_matrix)));
                }
                if ((float)0.8999999761581421 < candidateEntity->m_matrix->at.z) {
                    candidateEntity = (CBike*)local_e8[sVar8];
                    cVar4 = bIsLampPost((int)candidateEntity->m_modelIndex);
                    if (cVar4 != '\0') {
                        if (((intptr_t)candidateEntity->m_matrix) == 0) {
                            pfVar5 = &candidateEntity->m_placement.x;
                        } else {
                            pfVar5 = &candidateEntity->m_matrix->pos.x;
                        }
                        entTurn.x = *pfVar5 - entPos.x;
                        entTurn.y = pfVar5[1] - entPos.y;
                        local_14 = entTurn.x * entTurn.x + entTurn.y * entTurn.y;
                        fVar10 = sqrt(local_14);
                        local_14 = (float)fVar10;
                        if ((local_14 < local_5c) && (distToAcceptLampPosts < local_14)) {
                            pColModel = candidateEntity->GetColModel();
                            local_54.x = pColModel->m_vecMax.x;
                            local_54.y = pColModel->m_vecMax.y;
                            local_54.z = pColModel->m_vecMax.z;
                            uVar7 = ((CPlaceable*)((intptr_t)candidateEntity))->GetMatrix();
                            pfVar5 = (float*)(intptr_t)MultiplyMatrixWithVector(&local_94, (CMatrix*)uVar7, &local_54); // the third argument was attributed to 0x410120 (GetMatrix) by the draft
                            local_54.x = *pfVar5;
                            local_54.y = pfVar5[1];
                            local_54.z = pfVar5[2];
                            pColModel = candidateEntity->GetColModel();
                            local_54.z = local_54.z - pColModel->m_vecMax.z;
                            pColModel = candidateEntity->GetColModel();
                            local_54.z = pColModel->m_vecMin.z * (float)0.5 + local_54.z;
                            entUp.x = local_54.x - entPos.x;
                            entUp.y = local_54.y - entPos.y;
                            entUp.z = local_54.z - entPos.z;
                            entAt.x = entUp.x;
                            entAt.y = entUp.y;
                            entAt.z = entUp.z;
                            (&entAt)->Normalise();
                            entAt.x = entAt.x + entPos.x;
                            entAt.y = entAt.y + entPos.y;
                            entAt.z = entPos.z + entAt.z;
                            local_58 = ABS(entAt.z - entAt.z);
                            if ((ABS(entAt.z - entAt.z) < heightToleranceToAcceptLampPosts) &&
                                (cVar4 = (int)IsLineOfSightClear(&local_54, &entAt, 1, 0, 0, 0, 0, 1, 1), cVar4 != '\0')) {
                                local_5c = local_14;
                                hitEntity = local_e8[sVar8];
                                savedSrc.x = local_54.x;
                                savedSrc.y = local_54.y;
                                savedSrc.z = local_54.z;
                                persistantLampPostPos.x = local_54.x;
                                persistantLampPostPos.y = local_54.y;
                                persistantLampPostPos.z = local_54.z;
                            }
                        }
                    }
                }
            }
            sVar8 = sVar8 + 1;
        } while (sVar8 < nFound);
        if (hitEntity == 0) {
            gbExitCam1 = 1;
            return 0;
        }
    }
    local_10 = (float)(local_60 - (int)gDWCineyCamStartTime) / (float)(int)(gDWCineyCamEndTime - gDWCineyCamStartTime);
    if (gbExitCam1 == '\0') {
        entAt.x = entPos.x - persistantLampPostPos.x;
        savedSrc.z = persistantLampPostPos.z;
        savedSrc.x = persistantLampPostPos.x;
        entAt.y = entPos.y - persistantLampPostPos.y;
        savedSrc.y = persistantLampPostPos.y;
        entAt.z = entPos.z - persistantLampPostPos.z;
        (&entAt)->Normalise();
        savedSrc.x = gRadiusAroundLampost * entAt.x + savedSrc.x;
        savedSrc.y = entAt.y * gRadiusAroundLampost + savedSrc.y;
        savedSrc.z = gRadiusAroundLampost * entAt.z + savedSrc.z;
    }
    entUp.x = entPos.x - savedSrc.x;
    entUp.y = entPos.y - savedSrc.y;
    entUp.z = entPos.z - savedSrc.z;
    local_8 = entUp.z * entUp.z + entUp.x * entUp.x + entUp.y * entUp.y;
    fVar10 = sqrt(local_8);
    double ratio = (float)fVar10 / lenDiv;
    fVar2 = (0.0 > ratio) ? 0.0 : ((1.0 < ratio) ? 1.0 : ratio);
    local_8 = ((270.0 - fVar2 * 180.0) * 3.1415927410125732) / 180.0;
    fVar10 = sin(local_8);
    local_8 = (float)fVar10;
    local_14 = (local_8 + 1.0) * (float)0.5 * (farFOV - nearFOV) +
               nearFOV;
    if (local_10 < timeToZoomInAtStart) {
        double ratio2 = local_10 / timeToZoomInAtStart;
        fVar1 = (0.0 > ratio2) ? 0.0 : ((1.0 < ratio2) ? 1.0 : ratio2);
        local_8 = ((270.0 - fVar1 * 180.0) * 3.1415927410125732) / 180.0;
        fVar10 = sin(local_8);
        local_8 = (float)fVar10;
        local_14 = (local_8 + (float)1.0) * (float)0.5 * (local_14 - startFOV) + startFOV;
    }
    cVar4 = this->IsTimeToExitThisDWCineyCamMode(0x15, &savedSrc.x, &entPos.x, local_10, 0);
    if (cVar4 == '\0') {
        gIgnoredEntity = camEntity1;
        bool noHit = !ProcessLineOfSight(&entPos, &savedSrc, &local_114, &local_88, 1, 1, 0, 0, 0, 0, 0, 0);
        gIgnoredEntity = 0;
        if (!noHit) {
            if (timeout-- == 0) {
                gbExitCam1 = 1;
                return 0;
            }
        } else {
            if (timeout++ > (int)gTimeOutDefault) {
                timeout = gTimeOutDefault;
            }
        }
        local_c = entMove.z * entMove.z + entMove.x * entMove.x + entMove.y * entMove.y;
        fVar10 = sqrt(local_c);
        fVar1 = (float)fVar10 * tmMul;
        local_10 = fVar1;
        if (fVar1 <= minTmLen) {
            local_10 = minTmLen;
        }
        if (0.0 <= local_10) {
            local_10 = fVar1;
            if (fVar1 <= minTmLen) {
                local_10 = minTmLen;
            }
            local_3c = 1.0;
            if ((local_10 <= 1.0) &&
                (local_3c = minTmLen, local_10 = minTmLen, minTmLen < fVar1)) {
                local_3c = fVar1;
                local_10 = fVar1;
            }
        } else {
            local_3c = 0.0;
        }
        local_c = (float)10.0 - (local_14 / (float)70.0) * (float)9.699999809265137;
        ((CCam*)(intptr_t)(this))->Finalise_DW_CineyCams(&savedSrc.x, &entPos.x, 0.0f, local_14, local_c, local_3c);
        return 1;
    }
    gbExitCam1 = 1;
    return 0;
}

// 0x528f70
bool CCam::Process_DW_BirdyCam(int) {
    static float gBirdyLampPostOffset = 1.0f; // 0x93f4a4
    static float heightToleranceToAcceptLampPosts = 6.0f; // 0x93f4a8
    static float gBirdyRearScanScale = 1.0f; // 0x93f4ac
    static float gBirdyRearScanRadius = 50.0f; // 0x93f4b0
    static float gBirdyForwardScanScale = 2.0f; // 0x93f4b4
    static float gBirdyForwardScanRadius = 50.0f; // 0x93f4b8
    static unsigned int gTimeOutDefault = 30; // 0x93f4bc
    static unsigned int gBirdyLampPostPos0X; // 0xbfd3f4
    static unsigned int gBirdyLampPostPos0Y; // 0xbfd3f8
    static unsigned int gBirdyLampPostPos0Z; // 0xbfd3fc
    static unsigned int gBirdyLampPostPos1X; // 0xbfd400
    static unsigned int gBirdyLampPostPos1Y; // 0xbfd404
    static unsigned int gBirdyLampPostPos1Z; // 0xbfd408
    static unsigned int timeout; // 0xbfd40c
    static unsigned int gBirdyInitFlags; // 0xbfd410

    CCam* param_1 = this;
    char cVar1;
    CColModel* pColModel;
    CVector* pfVar3;
    short sVar4;
    float fVar5;
    int iVar6;
    CEntity* pEnt;
    CEntity* pEnt6;
    bool bVar7;
    double fVar8;
    CEntity* aiStack_8f8[128];
    CEntity* aiStack_6f8[128];
    CEntity* local_4f8[128];
    CEntity* local_2f8[128];
    CColPoint local_f8;
    CColSphere local_cc;
    CEntity* camEntity2;
    float camMoveLen;
    float camTurnLen;
    CVector local_b8;
    CEntity* local_ac;
    CVector entMove;
    CVector entTurn;
    CEntity* local_90;
    CCam* local_8c;
    CVector local_88;
    int local_7c;
    CVector savedSrc;
    int local_6c;
    CVector entPos;
    CVector local_5c;
    short local_50[2];
    float local_4c;
    short local_48[2];
    CVector entUp;
    float local_38;
    CVector entAt;
    CVector entRight;
    CVector local_1c;
    float local_10;
    float local_c;
    char local_5;

    gCamera.m_bUseNearClipScript = 0;
    if ((this->m_pCamTargetEntity == 0) || (this->m_pCamTargetEntity->m_type != 2)) {
        return 0;
    }
    local_8c = (CCam*)(intptr_t)param_1;
        this->GetCoreDataForDWCineyCamMode(&local_90, &camEntity2, &entPos, &savedSrc, &entAt, &entRight, &entUp, &entMove, &camMoveLen, &entTurn, &camTurnLen, &local_cc);
    local_c = gTimeMs;
    if ((gBirdyInitFlags & 1) == 0) {
        gBirdyInitFlags = gBirdyInitFlags | 1;
    }
    if ((gBirdyInitFlags & 2) == 0) {
        gBirdyInitFlags = gBirdyInitFlags | 2;
        timeout = gTimeOutDefault;
    }
    if ((gDWLastModeForCineyCam != 0x3a) || (gLastFrameProcessedDWCineyCam < gFrameCounter - 1U)) {
        gDWLastModeForCineyCam = 0x3a;
        gDWCineyCamEndTime = gDWBirdyMaxDurationMs + (int)gTimeMs;
        gbExitCam2 = '\0';
        gDWCineyCamStartTime = gTimeMs;
        timeout = gTimeOutDefault;
        gHandShaker[0].Reset();
        entAt.x = gBirdyForwardScanRadius * entUp.x;
        entAt.y = entUp.y * gBirdyForwardScanRadius;
        entAt.z = entUp.z * gBirdyForwardScanRadius;
        local_1c.x = gBirdyForwardScanScale * entAt.x;
        local_1c.y = entAt.y * gBirdyForwardScanScale;
        local_1c.z = gBirdyForwardScanScale * entAt.z;
        entMove.x = local_1c.x + entPos.x;
        entMove.y = entPos.y + local_1c.y;
        entMove.z = entPos.z + local_1c.z;
        FindObjectsByPositionInRange(&entMove, gBirdyForwardScanRadius, 1, (short*)local_50, 0x7f, local_4f8, 0, 0, 0, 1, 1);
        entRight.x = gBirdyRearScanRadius * entUp.x;
        entRight.y = entUp.y * gBirdyRearScanRadius;
        entRight.z = entUp.z * gBirdyRearScanRadius;
        entUp.x = gBirdyRearScanScale * entRight.x;
        entUp.y = entRight.y * gBirdyRearScanScale;
        entUp.z = gBirdyRearScanScale * entRight.z;
        entTurn.x = entPos.x - entUp.x;
        entTurn.y = entPos.y - entUp.y;
        entTurn.z = entPos.z - entUp.z;
        FindObjectsByPositionInRange(&entTurn, gBirdyRearScanRadius, 1, (short*)local_48, 0x7f, local_2f8, 0, 0, 0, 1, 1);
        sVar4 = 0;
        iVar6 = 0;
        if (0 < local_50[0]) {
            sVar4 = 0;
            do {
                pEnt = local_4f8[iVar6];
                if (((pEnt->m_flags & 4) != 0) || ((pEnt->m_flags & 0x40000) != 0)) {
                    if (pEnt->m_matrix == 0) {
                        pEnt->AllocateMatrix();
                        pEnt->m_placement.UpdateMatrix(pEnt->m_matrix);
                    }
                    if ((float)0.8999999761581421 < pEnt->m_matrix->at.z) {
                        pEnt = local_4f8[iVar6];
                        cVar1 = bIsLampPost((int)pEnt->m_modelIndex);
                        if (cVar1 != '\0') {
                            aiStack_6f8[sVar4] = pEnt;
                            sVar4 = sVar4 + 1;
                        }
                    }
                }
                iVar6 = iVar6 + 1;
            } while (iVar6 < local_50[0]);
        }
        iVar6 = 0;
        local_6c = 0;
        if (0 < local_48[0]) {
            do {
                pEnt = local_2f8[iVar6];
                if (((pEnt->m_flags & 4) != 0) || ((pEnt->m_flags & 0x40000) != 0)) {
                    if (pEnt->m_matrix == 0) {
                        pEnt->AllocateMatrix();
                        pEnt->m_placement.UpdateMatrix(pEnt->m_matrix);
                    }
                    if ((float)0.8999999761581421 < pEnt->m_matrix->at.z) {
                        pEnt = local_2f8[iVar6];
                        cVar1 = bIsLampPost((int)pEnt->m_modelIndex);
                        if (cVar1 != '\0') {
                            aiStack_8f8[(short)local_6c] = pEnt;
                            local_6c = local_6c + 1;
                        }
                    }
                }
                iVar6 = iVar6 + 1;
            } while (iVar6 < local_48[0]);
        }
        local_5 = '\0';
        local_38 = 0.0;
        local_7c = (int)sVar4;
        if (sVar4 < 1) {
            gbExitCam2 = 1;
            return 0;
        }
        do {
            if (local_5 != '\0') goto LAB_00529602;
            pEnt6 = aiStack_6f8[(int)local_38];
            if (((pEnt6->m_flags & 4) != 0) || ((pEnt6->m_flags & 0x40000) != 0)) {
                if (pEnt6->m_matrix == 0) {
                    pEnt6->AllocateMatrix();
                    pEnt6->m_placement.UpdateMatrix(pEnt6->m_matrix);
                }
                if (((float)0.8999999761581421 < pEnt6->m_matrix->at.z) &&
                    (cVar1 = bIsLampPost((int)pEnt6->m_modelIndex), cVar1 != '\0')) {
                    pColModel = pEnt6->GetColModel();
                    local_5c.x = pColModel->m_vecMax.x;
                    local_5c.y = pColModel->m_vecMax.y;
                    local_5c.z = pColModel->m_vecMax.z;
                    if (pEnt6->m_matrix == 0) {
                        pEnt6->AllocateMatrix();
                        pEnt6->m_placement.UpdateMatrix(pEnt6->m_matrix);
                    }
                    pfVar3 = MultiplyMatrixWithVector(&entUp, (CMatrix*)pEnt6->m_matrix, &local_5c);
                    local_5c.x = pfVar3->x;
                    local_5c.y = pfVar3->y;
                    local_5c.z = pfVar3->z;
                    pColModel = pEnt6->GetColModel();
                    local_10 = pColModel->m_vecMax.z - pColModel->m_vecMin.z * (float)0.5;
                    iVar6 = rand();
                    local_4c = (float)iVar6 / (float)32767.0;
                    local_10 = local_4c * (local_10 - 1.0) + 1.0;
                    local_5c.z = local_5c.z - local_10;
                    entAt.x = local_5c.x - entPos.x;
                    entAt.y = local_5c.y - entPos.y;
                    entAt.z = local_5c.z - entPos.z;
                    entRight.x = entAt.x;
                    entRight.y = entAt.y;
                    entRight.z = entAt.z;
                    (&entAt)->Normalise();
                    entAt.x = entAt.x + entPos.x;
                    entAt.y = entAt.y + entPos.y;
                    entAt.z = entPos.z + entAt.z;
                    local_10 = ABS(entAt.z - entAt.z);
                    if ((ABS(entAt.z - entAt.z) < heightToleranceToAcceptLampPosts) &&
                        (fVar5 = local_38, (int)local_38 < (int)(short)local_6c)) {
                        do {
                            if (local_5 != '\0') break;
                            pEnt6 = aiStack_8f8[(int)fVar5];
                            if (((pEnt6->m_flags & 4) != 0) || ((pEnt6->m_flags & 0x40000) != 0)) {
                                if (pEnt6->m_matrix == 0) {
                                    pEnt6->AllocateMatrix();
                                    pEnt6->m_placement.UpdateMatrix(pEnt6->m_matrix);
                                }
                                if (((float)0.8999999761581421 < pEnt6->m_matrix->at.z) &&
                                    (cVar1 = bIsLampPost((int)pEnt6->m_modelIndex), cVar1 != '\0')) {
                                    pColModel = pEnt6->GetColModel();
                                    local_1c.x = pColModel->m_vecMax.x;
                                    local_1c.y = pColModel->m_vecMax.y;
                                    local_1c.z = pColModel->m_vecMax.z;
                                    if (pEnt6->m_matrix == 0) {
                                        pEnt6->AllocateMatrix();
                                        pEnt6->m_placement.UpdateMatrix(pEnt6->m_matrix);
                                    }
                                    pfVar3 = MultiplyMatrixWithVector(&local_b8, (CMatrix*)pEnt6->m_matrix, &local_1c);
                                    local_1c.x = pfVar3->x;
                                    local_1c.y = pfVar3->y;
                                    local_1c.z = pfVar3->z;
                                    pColModel = pEnt6->GetColModel();
                                    local_4c = pColModel->m_vecMax.z - pColModel->m_vecMin.z * (float)0.5;
                                    iVar6 = rand();
                                    local_10 = ((float)iVar6 / (float)32767.0) * (local_4c - 1.0) + 1.0;
                                    local_1c.z = local_1c.z - local_10;
                                    cVar1 = (int)IsLineOfSightClear(&local_5c, &local_1c, 1, 0, 0, 0, 0, 1, 1);
                                    if ((cVar1 != '\0') &&
                                        (cVar1 = (int)IsLineOfSightClear(&local_1c, &entAt, 1, 0, 0, 0, 0, 1, 1), cVar1 != '\0')) {
                                        savedSrc.x = local_5c.x;
                                        savedSrc.y = local_5c.y;
                                        savedSrc.z = local_5c.z;
                                        gBirdyLampPostPos0X = local_5c.x;
                                        gBirdyLampPostPos0Y = local_5c.y;
                                        gBirdyLampPostPos0Z = local_5c.z;
                                        gBirdyLampPostPos1X = local_1c.x;
                                        gBirdyLampPostPos1Y = local_1c.y;
                                        gBirdyLampPostPos1Z = local_1c.z;
                                        local_5 = '\x01';
                                    }
                                }
                            }
                            fVar5 = (float)((int)fVar5 + 1);
                        } while ((int)fVar5 < (int)(short)local_6c);
                    }
                }
            }
            local_38 = (float)((int)local_38 + 1);
        } while ((int)local_38 < local_7c);
        if (local_5 == '\0') {
            gbExitCam2 = 1;
            return 0;
        }
    }
LAB_00529602:
    iVar6 = (int)local_c - (int)gDWCineyCamStartTime;
    local_c = (float)(gDWCineyCamEndTime - (int)gDWCineyCamStartTime);
    local_38 = (float)iVar6 / (float)(int)local_c;
    local_1c.y = gBirdyLampPostPos1Y;
    local_1c.x = gBirdyLampPostPos1X;
    local_1c.z = gBirdyLampPostPos1Z;
    entAt.y = gBirdyLampPostPos0Y;
    entAt.x = gBirdyLampPostPos0X;
    entAt.z = gBirdyLampPostPos0Z;
    local_88.x = gBirdyLampPostPos1X - gBirdyLampPostPos0X;
    local_88.y = gBirdyLampPostPos1Y - gBirdyLampPostPos0Y;
    local_88.z = gBirdyLampPostPos1Z - gBirdyLampPostPos0Z;
    local_88.Normalise();
    entRight.x = gBirdyLampPostOffset * local_88.x;
    entRight.y = local_88.y * gBirdyLampPostOffset;
    entRight.z = local_88.z * gBirdyLampPostOffset;
    local_1c.x = local_1c.x - entRight.x;
    local_1c.y = local_1c.y - entRight.y;
    local_1c.z = local_1c.z - entRight.z;
    entUp.z = (float)2.0;
    entUp.x = entRight.x * entUp.z;
    entUp.y = entRight.y * entUp.z;
    entUp.z = entUp.z * entRight.z;
    entAt.x = entUp.x + entAt.x;
    entAt.y = entUp.y + entAt.y;
    entAt.z = entUp.z + entAt.z;
    local_c = entRight.z;
    if (gbExitCam2 == '\0') {
        local_c = (((float)270.0 - local_38 * (float)180.0) * (float)3.1415927410125732) /
                  (float)180.0;
        fVar8 = sin(local_c);
        local_c = (float)fVar8;
        fVar5 = (local_c + (float)1.0) * (float)0.5;
        savedSrc.x = (entAt.x - local_1c.x) * fVar5 + local_1c.x;
        savedSrc.y = (entAt.y - local_1c.y) * fVar5 + local_1c.y;
        savedSrc.z = local_1c.z + (entAt.z - local_1c.z) * fVar5;
        entRight.x = savedSrc.x;
        entRight.y = savedSrc.y;
        entRight.z = savedSrc.z;
    }
    cVar1 = this->IsTimeToExitThisDWCineyCamMode(0x16, &savedSrc.x, &entPos.x, local_38, 0);
    if (cVar1 == '\0') {
        gIgnoredEntity = (CEntity*)(uintptr_t)((intptr_t)local_90);
        cVar1 = (int)ProcessLineOfSight(&entPos, &savedSrc, &local_f8, &local_ac, 1, 1, 0, 0, 0, 0, 0, 0);
        gIgnoredEntity = 0;
        if (cVar1 == '\0') {
            bVar7 = gTimeOutDefault < timeout;
            timeout = timeout + 1;
            if (bVar7) {
                timeout = gTimeOutDefault;
            }
        } else {
            iVar6 = timeout + -1;
            bVar7 = timeout == 0;
            timeout = iVar6;
            if (bVar7) {
                gbExitCam2 = 1;
                gIgnoredEntity = 0;
                return 0;
            }
        }
        ((CCam*)(intptr_t)local_8c)->Finalise_DW_CineyCams((&savedSrc.x), (&entPos.x), 0.0f, 70.0f, 0.3f, 0.0f);
        return 1;
    }
    gbExitCam2 = 1;
    return 0;
}

// 0x5298b0
bool CCam::Process_DW_PlaneSpotterCam(int) {
    static unsigned int gTimeOutDefaultPlaneSpotter = 100; // 0x93f4c0
    static float timeToZoomInAtStart = 0.1f; // 0x93f4c4
    static float nearFOVPlane = 70.0f; // 0x93f4c8
    static float farFOVPlane = 12.0f; // 0x93f4cc
    static float lenDivPlane = 100.0f; // 0x93f4d0
    static float gPlaneSpotterProbeOffsetMax = 100.0f; // 0x93f4d4
    static float gPlaneSpotterProbeDepth = 100.0f; // 0x93f4d8
    static unsigned int numAttemptsForPlaneSpotter = 8; // 0x93f4dc

    CCam* param_1 = this;
    float fVar1;
    float fVar2;
    float fVar3;
    float fVar4;
    char cVar5;
    int iVar6;
    int iVar7;
    int iVar8;
    double fVar9;
    CColPoint local_dc;
    CColSphere local_b0;
    CEntity* camEntity1;
    CEntity* camEntity2;
    CEntity* hitEntity;
    CVector entRight;
    CVector entMove;
    CVector entAt;
    CVector entUp;
    CColPoint local_6c;
    CVector entTurn;
    CVector entPos;
    CVector savedSrc;
    float local_14;
    float local_10;
    float local_c;
    float local_8;

    static bool gbFOVZoomPlaneSpotter; // 0xbfd41c
    gCamera.m_bUseNearClipScript = 0;
    if ((this->m_pCamTargetEntity == 0) || (this->m_pCamTargetEntity->m_type != 2)) {
        return 0;
    }
        this->GetCoreDataForDWCineyCamMode(&camEntity1, &camEntity2, &entPos, &savedSrc, &entAt, &entRight, &entUp, &entMove, &local_14, &entTurn, &local_c, &local_b0);
    iVar7 = gTimeMs;
    static CVector planeSpotterLocation; // 0xbfd420
    if ((gDWLastModeForCineyCam != 0x3b) || (gLastFrameProcessedDWCineyCam < gFrameCounter - 1U)) {
        gDWCineyCamEndTime = gDWPlaneSpotterMaxDurationMs + iVar7;
        iVar8 = 0;
        gbExitCam3 = 0;
        gDWLastModeForCineyCam = 0x3b;
        gDWCineyCamStartTime = iVar7;
        if (0 < (int)numAttemptsForPlaneSpotter) {
            do {
                savedSrc = entPos;
                savedSrc.z = entPos.z - gPlaneSpotterProbeDepth;
                savedSrc.x = CamRandomInRange(0.5 * gPlaneSpotterProbeOffsetMax, gPlaneSpotterProbeOffsetMax) + savedSrc.x;
                savedSrc.y = CamRandomInRange(0.5 * gPlaneSpotterProbeOffsetMax, gPlaneSpotterProbeOffsetMax) + savedSrc.y;
                gIgnoredEntity = camEntity1;
                bool noHit = !ProcessLineOfSight(&entPos, &savedSrc, &local_6c, &camEntity2, 1, 1, 0, 0, 0, 0, 0, 0);
                gIgnoredEntity = 0;
                if (!noHit) goto found;
                iVar8 = iVar8 + 1;
            } while (iVar8 < (int)numAttemptsForPlaneSpotter);
            gbExitCam3 = 1;
            return 0;
        found:
            planeSpotterLocation = local_6c.point;
            planeSpotterLocation.z = local_6c.point.z + 2.0;
        }
        iVar8 = rand();
        gbFOVZoomPlaneSpotter = iVar8 < 0x3fff;
    }
    local_10 = (float)(iVar7 - (int)gDWCineyCamStartTime) / (float)(int)(gDWCineyCamEndTime - gDWCineyCamStartTime);
    savedSrc = planeSpotterLocation;
    local_14 = 70.0f;
    entTurn.x = planeSpotterLocation.x - entPos.x;
    entTurn.y = planeSpotterLocation.y - entPos.y;
    local_8 = entTurn.x * entTurn.x + entTurn.y * entTurn.y;
    fVar9 = sqrt(local_8);
    local_8 = (float)fVar9;
    if (!(local_8 < 5.0f)) {
        if (gbFOVZoomPlaneSpotter) {
            entTurn.x = entPos.x - planeSpotterLocation.x;
            entTurn.y = entPos.y - planeSpotterLocation.y;
            entTurn.z = entPos.z - planeSpotterLocation.z;
            local_8 = entTurn.z * entTurn.z + entTurn.x * entTurn.x + entTurn.y * entTurn.y;
            fVar9 = sqrt(local_8);
            double ratio = (float)fVar9 / lenDivPlane;
            fVar2 = (0.0 > ratio) ? 0.0 : ((1.0 < ratio) ? 1.0 : ratio);
            local_8 = ((270.0 - fVar2 * 180.0) * 3.1415927410125732) / 180.0;
            fVar9 = sin(local_8);
            local_8 = (float)fVar9;
            local_14 = (local_8 + 1.0) * (float)0.5 * (farFOVPlane - nearFOVPlane) +
                       nearFOVPlane;
            if (local_10 < timeToZoomInAtStart) {
                static float startFOV = nearFOVPlane; // 0xbfd418
                double ratio2 = local_10 / timeToZoomInAtStart;
                fVar1 = (0.0 > ratio2) ? 0.0 : ((1.0 < ratio2) ? 1.0 : ratio2);
                local_8 = ((270.0 - fVar1 * 180.0) * 3.1415927410125732) / 180.0;
                fVar9 = sin(local_8);
                local_8 = (float)fVar9;
                local_14 = (local_8 + (float)1.0) * (float)0.5 *
                               (local_14 - startFOV) +
                           startFOV;
            }
        }
        gIgnoredEntity = camEntity1;
        bool noHit = !ProcessLineOfSight(&entPos, &savedSrc, &local_dc, &hitEntity, 1, 1, 0, 0, 0, 0, 0, 0);
        gIgnoredEntity = 0;
        static int timeoutPlaneSpotter = gTimeOutDefaultPlaneSpotter; // 0xbfd414
        if (!noHit) {
            if (timeoutPlaneSpotter-- == 0) {
                gbExitCam3 = 1;
                return 0;
            }
        } else {
            if (timeoutPlaneSpotter++ > (int)gTimeOutDefaultPlaneSpotter) {
                timeoutPlaneSpotter = gTimeOutDefaultPlaneSpotter;
            }
        }
        cVar5 = this->IsTimeToExitThisDWCineyCamMode(0x17, &savedSrc.x, &entPos.x, local_10, 0);
        if (cVar5 == '\0') {
            local_8 = (float)10.0 - (local_14 / (float)70.0) * (float)9.699999809265137;
            ((CCam*)(intptr_t)(this))->Finalise_DW_CineyCams(&savedSrc.x, &entPos.x, 0.0f, local_14, local_8, 1.0f);
            return 1;
        }
    }
    gbExitCam3 = 1;
    return 0;
}

// 0x529e00
bool CCam::Process_DW_PlaneCam1(int) {
    static unsigned int gTimeOutDefaultPlaneCam1 = 100; // 0x93f4e0
    static float planeAirWaveFloating = 0.5f; // 0x93f4e4
    static int planeAirWaveFloatingNumWaves = 4; // 0x93f4e8
    static float planePitchYFactor = -150.0f; // 0x93f4ec
    static float planeCamDistUp = 15.0f; // 0x93f4f0
    static float planeCamDistSide = 30.0f; // 0x93f4f4
    static float planeCamDistForward = 10.0f; // 0x93f4f8
    static float randSign = 1.0f; // 0x93f4fc
    static float gDistanceToGroundToDoThisCam = 80.0f; // 0x93f504
    static float dirMove; // 0xbfd438

    CCam* param_1 = this;
    CColPoint local_f4;
    CColPoint local_c8;
    CColSphere local_9c;
    CEntity* camEntity1;
    CEntity* camEntity2;
    CEntity* hitEntity;
    CVector entTurn;
    CVector entMove;
    CCam* local_68;
    CVector local_64;
    float local_58;
    CVector entPos;
    CVector entAt;
    CVector local_3c;
    float turnLen;
    int timeNow;
    CVector entRight;
    float local_20;
    CVector savedSrc;
    CVector entUp;
    float local_30;
    char cVar3;
    int iVar4;
    double fVar5;

    gCamera.m_bUseNearClipScript = 0;
    if ((this->m_pCamTargetEntity == 0) || (this->m_pCamTargetEntity->m_type != 2)) {
        return 0;
    }
    local_68 = (CCam*)(intptr_t)param_1;
        this->GetCoreDataForDWCineyCamMode(&camEntity1, &camEntity2, &entPos, &savedSrc, &entAt, &entRight, &entUp, &entMove, &local_58, &entTurn, &turnLen, &local_9c);
    timeNow = gTimeMs;
    if (entPos.z < gDistanceToGroundToDoThisCam) {
        gbExitCam6 = 1;
        return 0;
    }
    if ((gDWLastModeForCineyCam == 0x3e) && (gLastFrameProcessedDWCineyCam >= gFrameCounter - 1U)) {
        fVar5 = (double)gCamera.GetRoughDistanceToGround();
        if (fVar5 < (double)gPlaneCam1MinDistToGround) {
            gbExitCam6 = 1;
            return 0;
        }
    } else {
        gDWLastModeForCineyCam = 0x3e;
        gDWCineyCamEndTime = gDWPlaneCam1MaxDurationMs + (int)gTimeMs;
        gbExitCam6 = 0;
        gDWCineyCamStartTime = gTimeMs;
        gIgnoredEntity = camEntity1;
        cVar3 = (int)ProcessLineOfSight(&entPos, &savedSrc, &local_c8, &camEntity2, 1, 1, 0, 0, 0, 0, 0, 0);
        gIgnoredEntity = 0;
        if (cVar3 != '\0') {
            gbExitCam6 = 1;
            return 0;
        }
        dirMove = 1.0;
        iVar4 = rand();
        if (iVar4 < 0x3fff) {
            dirMove = dirMove * -1.0;
        }
        iVar4 = rand();
        if (iVar4 < 0x3fff) {
            randSign = -1.0f;
        }
    }
    local_20 = (float)(timeNow - (int)gDWCineyCamStartTime) / (float)(int)(gDWCineyCamEndTime - gDWCineyCamStartTime);
    local_64 = entUp;
    local_3c = entRight;
    local_64.Normalise();
    local_3c.Normalise();
    local_3c *= randSign;
    savedSrc = (entRight = local_64 * planeCamDistForward + entPos);
    savedSrc += local_3c * planeCamDistSide;
    savedSrc += entAt * planeCamDistUp;
    CVector t4ec = entAt * planePitchYFactor;
    local_58 = local_20 - 0.5;
    entRight = t4ec * local_58;
    savedSrc += entRight * dirMove;
    fVar5 = WaveFunc((float)timeNow, (float)(int)gDWCineyCamStartTime, (float)(int)gDWCineyCamEndTime, (float)planeAirWaveFloatingNumWaves);
    local_30 = (float)fVar5;
    entAt = entAt * planeAirWaveFloating * local_30;
    gIgnoredEntity = camEntity1;
    savedSrc += entAt;
    bool noHit = !ProcessLineOfSight(&entPos, &savedSrc, &local_f4, &hitEntity, 1, 1, 0, 0, 0, 0, 0, 0);
    gIgnoredEntity = (CEntity*)(uintptr_t)0.0;
    static int timeoutPlaneCam1 = gTimeOutDefaultPlaneCam1; // 0xbfd430
    if (!noHit) {
        if (timeoutPlaneCam1-- == 0) {
            gbExitCam6 = 1;
            return 0;
        }
    } else {
        if (timeoutPlaneCam1++ > (int)gTimeOutDefaultPlaneCam1) {
            timeoutPlaneCam1 = gTimeOutDefaultPlaneCam1;
        }
    }
    cVar3 = this->IsTimeToExitThisDWCineyCamMode(0x1a, &savedSrc.x, &entPos.x, local_20, 0);
    if (cVar3 != '\0') {
        gbExitCam6 = 1;
        return 0;
    }
    ((CCam*)(intptr_t)(this))->Finalise_DW_CineyCams(&savedSrc.x, &entPos.x, 0.0f, 70.0f, 5.0f, 1.0f);
    return 1;
}

// 0x52a2b0
bool CCam::Process_DW_PlaneCam2(int) {
    static unsigned int gTimeOutDefaultPlaneCam2 = 100; // 0x93f508
    static float planeAirWaveFloating2 = 0.5f; // 0x93f50c
    static int planeAirWaveFloatingNumWaves2 = 4; // 0x93f510
    static float planeCamDistUp2 = 5.0f; // 0x93f514
    static float planeCamDistSide2 = 30.0f; // 0x93f518
    static float planeCamDistForward2 = 30.0f; // 0x93f51c
    static float randSign2 = 1.0f; // 0x93f520
    static float gDistanceToGroundToDoThisCam = 80.0f; // 0x93f524
    static float dirMove3; // 0xbfd444
    static float dirMove2; // 0xbfd448

    CCam* param_1 = this;
    CColPoint local_f4;
    CColPoint local_c8;
    CColSphere local_9c;
    CEntity* camEntity1;
    CEntity* camEntity2;
    CEntity* hitEntity;
    CVector entMove;
    CVector entTurn;
    CCam* local_6c;
    CVector entPos;
    CVector entRight;
    CVector entAt;
    float turnLen;
    int timeNow;
    float local_3c;
    CVector local_38;
    CVector local_2c;
    CVector savedSrc;
    float local_14;
    CVector entUp;
    float local_40;
    float fVar1;
    char cVar3;
    int iVar4;
    double fVar5;

    gCamera.m_bUseNearClipScript = 0;
    if ((this->m_pCamTargetEntity == 0) || (this->m_pCamTargetEntity->m_type != 2)) {
        return 0;
    }
    local_6c = (CCam*)(intptr_t)param_1;
        this->GetCoreDataForDWCineyCamMode(&camEntity1, &camEntity2, &entPos, &savedSrc, &entAt, &entRight, &entUp, &entMove, &local_3c, &entTurn, &turnLen, &local_9c);
    timeNow = gTimeMs;
    if (entPos.z < gDistanceToGroundToDoThisCam) {
        gbExitCam7 = 1;
        return 0;
    }
    if ((gDWLastModeForCineyCam != 0x3f) || (gLastFrameProcessedDWCineyCam < gFrameCounter - 1U)) {
        gDWLastModeForCineyCam = 0x3f;
        gDWCineyCamEndTime = gDWPlaneCam2MaxDurationMs + (int)gTimeMs;
        gbExitCam7 = 0;
        gDWCineyCamStartTime = gTimeMs;
        gIgnoredEntity = camEntity1;
        cVar3 = (int)ProcessLineOfSight(&entPos, &savedSrc, &local_c8,&camEntity2, 1, 1, 0, 0, 0, 0, 0, 0);
        gIgnoredEntity = 0;
        if (cVar3 != '\0') {
            gbExitCam7 = 1;
            return 0;
        }
        dirMove2 = 1.0;
        iVar4 = rand();
        if (iVar4 < 0x3fff) {
            dirMove2 = dirMove2 * -1.0;
        }
        dirMove3 = 1.0;
        iVar4 = rand();
        if (iVar4 < 0x3fff) {
            dirMove3 = dirMove3 * -1.0;
        }
        iVar4 = rand();
        if (iVar4 < 0x3fff) {
            randSign2 = -1.0f;
        }
    }
    local_14 = (float)(timeNow - (int)gDWCineyCamStartTime) / (float)(int)(gDWCineyCamEndTime - gDWCineyCamStartTime);
    local_38 = entUp;
    local_2c = entRight;
    local_38.Normalise();
    local_2c.Normalise();
    fVar1 = 1.0 - local_14;
    local_2c *= fVar1;
    local_3c = 1.0 - (local_14 + local_14);
    local_38 *= local_3c;
    local_38 *= dirMove3;
    local_2c *= randSign2;
    savedSrc = (entRight = local_38 * planeCamDistForward2 + entPos);
    savedSrc += local_2c * planeCamDistSide2;
    savedSrc += entAt * planeCamDistUp2;
    fVar5 = WaveFunc((float)timeNow, (float)(int)gDWCineyCamStartTime, (float)(int)gDWCineyCamEndTime, (float)planeAirWaveFloatingNumWaves2);
    local_40 = (float)fVar5;
    entAt = entAt * planeAirWaveFloating2 * local_40;
    gIgnoredEntity = camEntity1;
    savedSrc += entAt;
    bool noHit = !ProcessLineOfSight(&entPos, &savedSrc, &local_f4, &hitEntity, 1, 1, 0, 0, 0, 0, 0, 0);
    gIgnoredEntity = (CEntity*)(uintptr_t)0.0;
    static int timeoutPlaneCam2 = gTimeOutDefaultPlaneCam2; // 0xbfd43c
    if (!noHit) {
        if (timeoutPlaneCam2-- == 0) {
            gbExitCam7 = 1;
            return 0;
        }
    } else {
        if (timeoutPlaneCam2++ > (int)gTimeOutDefaultPlaneCam2) {
            timeoutPlaneCam2 = gTimeOutDefaultPlaneCam2;
        }
    }
    cVar3 = this->IsTimeToExitThisDWCineyCamMode(0x1b, &savedSrc.x, &entPos.x, local_14, 0);
    if (cVar3 != '\0') {
        gbExitCam7 = 1;
        return 0;
    }
    ((CCam*)(intptr_t)(this))->Finalise_DW_CineyCams(&savedSrc.x, &entPos.x, 0.0f, 70.0f, 5.0f, 1.0f);
    return 1;
}

// 0x52a750
bool CCam::Process_DW_PlaneCam3(int) {
    static unsigned int gTimeOutDefaultPlaneCam3 = 100; // 0x93f528
    static float up1 = 5.0f; // 0x93f52c
    static float fwd1 = 15.0f; // 0x93f530
    static float gDistanceToGroundToDoThisCam = 80.0f; // 0x93f534

    CCam* param_1 = this;
    char cVar1;
    int iVar2;
    CColPoint local_dc;
    CColPoint local_b0;
    CColSphere local_84;
    CVector entMove;
    CVector entRight;
    float camMoveLen;
    CVector entAt;
    CCam* local_44;
    CEntity* camEntity2;
    float turnLen;
    float local_3c;
    CVector entPos;
    CVector entUp;
    CVector entTurn;
    CVector savedSrc;
    CEntity* camEntity1;
    CEntity* hitEntity;
    float local_8;

    gCamera.m_bUseNearClipScript = 0;
    if ((this->m_pCamTargetEntity == 0) || (this->m_pCamTargetEntity->m_type != 2)) {
        return 0;
    }
    local_44 = (CCam*)(intptr_t)param_1;
        this->GetCoreDataForDWCineyCamMode(&camEntity1, &camEntity2, &entPos, &savedSrc, &entAt, &entRight, &entUp, &entMove, &camMoveLen, &entTurn, &turnLen, &local_84);
    iVar2 = gTimeMs;
    if (entPos.z < gDistanceToGroundToDoThisCam) {
        gbExitCam8 = 1;
        return 0;
    }
    if ((gDWLastModeForCineyCam != 0x40) || (gLastFrameProcessedDWCineyCam < gFrameCounter - 1U)) {
        gDWLastModeForCineyCam = 0x40;
        gDWCineyCamEndTime = gDWPlaneCam3MaxDurationMs + iVar2;
        gbExitCam8 = 0;
        gDWCineyCamStartTime = iVar2;
        gIgnoredEntity = camEntity1;
        cVar1 = (int)ProcessLineOfSight(&entPos, &savedSrc, &local_b0,&camEntity2, 1, 1, 0, 0, 0, 0, 0, 0);
        gIgnoredEntity = 0;
        if (cVar1 != '\0') {
            gbExitCam8 = 1;
            return 0;
        }
    }
    local_3c = (float)(iVar2 - (int)gDWCineyCamStartTime) / (float)(int)(gDWCineyCamEndTime - gDWCineyCamStartTime);
    local_8 = gModelInfos[camEntity1->m_modelIndex]->m_pColModel->m_vecMax.y -
              gModelInfos[camEntity1->m_modelIndex]->m_pColModel->m_vecMin.y;
    gIgnoredEntity = camEntity1;
    local_8 = local_8 * 0.5;
    fwd1 = local_8 + local_8;
    savedSrc = (entUp = entUp * fwd1 + entPos);
    savedSrc += entAt * up1;
    bool noHit = !ProcessLineOfSight(&entPos, &savedSrc, &local_dc, &hitEntity, 1, 1, 0, 0, 0, 0, 0, 0);
    gIgnoredEntity = 0;
    static int timeoutPlaneCam3 = gTimeOutDefaultPlaneCam3; // 0xbfd44c
    if (!noHit) {
        if (timeoutPlaneCam3-- == 0) {
            gbExitCam8 = 1;
            return 0;
        }
    } else {
        if (timeoutPlaneCam3++ > (int)gTimeOutDefaultPlaneCam3) {
            timeoutPlaneCam3 = gTimeOutDefaultPlaneCam3;
        }
    }
    cVar1 = this->IsTimeToExitThisDWCineyCamMode(0x1c, &savedSrc.x, &entPos.x, local_3c, 0);
    if (cVar1 != '\0') {
        gbExitCam8 = 1;
        return 0;
    }
    ((CCam*)(intptr_t)(this))->Finalise_DW_CineyCams(&savedSrc.x, &entPos.x, 0.0f, 70.0f, 5.0f, 1.0f);
    return 1;
}

// 0x52aa20
void CIdleCam::Run() {
    float scale;
    float t = (float)gTimeMs;
    if (gTimeMs < 0)
        t = t + 4294967300.0f;
    ProcessTarget();
    scale = 1.0f;
    t = t - this->m_TimeIdleCamStarted;
    if (t < this->m_ShakeBuildUpTime)
        scale = t / this->m_ShakeBuildUpTime;
    float o2, o1;
    t = (float)ProcessSlerp(&o1, &o2);
    this->m_SlerpTime = t;
    ProcessFOVZoom(t);
    FinaliseIdleCamera(o1, o2, scale);
}

// mode 0xf: fixed at +0x160 looking at t, up from +0x16c; under water the screen colour is set
// 0x52aac0
void CCam::Process_Fixed(CVector* t, float, float, float) {
    if (this->m_nDirectionWasLooking != 3)
        this->m_nDirectionWasLooking = 3;
    CVector* pos = &m_vecSource;
    CVector src = this->m_vecCamFixedModeSource;
    *pos = src;
    CVector* front = &m_vecFront;
    CVector d;
    d.x = t->x - pos->x;
    d.y = t->y - pos->y;
    d.z = t->z - pos->z;
    *front = d;
    front->Normalise();
    this->m_vecTargetCoorsForFudgeInter = *t;
    GetVectorsReadyForRW();
    CVector* up = &m_vecUp;
    up->x = 0.0f;
    up->y = 0.0f;
    up->z = 1.0f;
    up->x += this->m_vecCamFixedModeUpOffSet.x;
    up->y = this->m_vecCamFixedModeUpOffSet.y + up->y;
    up->z = this->m_vecCamFixedModeUpOffSet.z + up->z;
    up->Normalise();
    CVector side, tmp;
    side = CrossProduct(*front, *up);
    side.Normalise();
    *up = (tmp = CrossProduct(side, *front));
    this->m_fFOV = 70.0f;
    if (gCamera.m_bUseSpecialFovTrain == 1)
        this->m_fFOV = gCamera.m_fFovForTrain;
    float level = 0.0f;
    if (GetWaterLevel(pos->x, pos->y, pos->z, &level, true, 0) && pos->z < level) {
        float* c = gCurColours.m_fWater;
        float len = sqrt(c[2] * c[2] + c[0] * c[0] + c[1] * c[1]);
        if (BOAT_UNDERWATER_CAM_COLORMAG_LIMIT < len) {
            float k = BOAT_UNDERWATER_CAM_COLORMAG_LIMIT / len;
            gCamera.m_nBlurRed = (int)(c[0] * k);
            gCamera.m_nBlurGreen = (int)(c[1] * k);
            gCamera.m_nBlurBlue = (int)(c[2] * k);
        } else {
            gCamera.m_nBlurRed = (int)c[0];
            gCamera.m_nBlurGreen = (int)c[1];
            gCamera.m_nBlurBlue = (int)c[2];
        }
        gCamera.m_nMotionBlur = BOAT_UNDERWATER_CAM_BLUR;
        gCamera.m_nBlurAlpha = 2;
    }
    if (gAllowScriptedFixedCameraCollision) {
        CVector target = *t, hit;
        float frac = 1.0f;
        CEntity* saved = gIgnoredEntity;
        gIgnoredEntity = ((CEntity*)FindPlayerVehicle(-1, false));
        if (gCamera.ConeCastCollisionResolve(pos, &target, &hit, 2.0f, 0.1f, &frac))
            *pos = hit;
        gIgnoredEntity = saved;
    }
}

// name: Android CCamera::IsItTimeForNewcam(MovieCamMode, TimeWhenStarted)
// 0x52adc0
bool CCamera::IsItTimeForNewcam(int param_2, int param_3) {
    static float aNewReasonableMaxTimeForSomeCams = 15000.0f; // 0x93f538
    static char gRightStickCinematicCameraSwitchReturnedToZero = 1; // 0x93f53c
    static float maxTimeForAnyCam = 20000.0f; // 0x93f540

    CCamera* param_1 = this;
    float fVar1;
    char cVar2;
    CPad* pPad;
    CVehicle* pVeh;
    CVector* pPos;
    CVector* pVec;
    float* pfVar5;
    float fDist; // the draft kept it in param_3 / param_2's slots
    float fNear;
    bool bVar6;
    unsigned short uVar7;
    double fVar8;
    CVector local_f8;
    CVector local_ec;
    CVector local_e0;
    CVector local_d4;
    CVector local_c8;
    CVector local_bc;
    CVector local_b0;
    CVector local_a4;
    CVector local_98;
    CVector local_8c;
    CVector local_80;
    CVector local_74;
    CVector local_68;
    CVector local_5c;
    CVector local_50;
    CVector local_44;
    CVector local_38;
    CVector local_2c;
    float local_20;
    CVector local_1c;
    CVector vDiff; // the player's offset from m_vecFixedModeSource, copied to local_1c with z cleared (the draft's local_10/local_c/local_8)

    if (param_2 < 0) {
        return true;
    }
    fVar1 = (float)gTimeMs - param_3;
    if (fVar1 > maxTimeForAnyCam) {
        return true;
    }
    float fStick = (float)(short)CPad::GetPad(0)->NewState.RightStickX;
    float fAbs = ABS(fStick);
    local_20 = fAbs;
    if (local_20 <= 32.0f) {
        gRightStickCinematicCameraSwitchReturnedToZero = '\x01';
    } else if ((96.0f < local_20) && (gRightStickCinematicCameraSwitchReturnedToZero != '\0')) {
        gCinematicModeSwitchDir = 1;
        if (fStick <= 0.0) {
            gCinematicModeSwitchDir = 0xff;
        }
        gRightStickCinematicCameraSwitchReturnedToZero = 0;
        return true;
    }
    switch (param_2) {
        case 0:
            pVeh = FindPlayerVehicle(0xffffffff, 0);
            if (pVeh != 0) {
                if ((pVeh->m_nVehicleType == 5) && (this->m_pFollowedEntity->m_modelIndex != 0x1cc)) {
                    return true;
                }
                if (pVeh->m_modelIndex == 0x1b0) {
                    return true;
                }
                pPos = this->m_pFollowedEntity->GetPosition();
                cVar2 = (int)IsLineOfSightClear(pPos, &param_1->m_cams[(unsigned int)this->m_nActiveCam].m_vecSource, 1, 0, 0, 0, 0, 0, 0);
                if (cVar2 == '\0') {
                    return true;
                }
            }
            if ((unsigned int)param_3 + 5000U < gTimeMs) {
                return true;
            }
            goto LAB_0052af2e;
        case 1:
            if (aNewReasonableMaxTimeForSomeCams < fVar1) {
                return true;
            }
            pVeh = FindPlayerVehicle(0xffffffff, 0);
            if (((pVeh != 0) && (pVeh = FindPlayerVehicle(0xffffffff, 0), pVeh->m_nVehicleType == 5)) &&
                (this->m_pFollowedEntity->m_modelIndex != 0x1cc)) {
                return true;
            }
            pVec = FindPlayerCoors(&local_8c, 0xffffffff);
            cVar2 = IsLineOfSightClear(pVec, &param_1->m_vecFixedModeSource, 1, 0, 0, 0, 0, 0, 0);
            if (cVar2 == '\0') {
                return true;
            }
            pfVar5 = &FindPlayerCoors(&local_44, 0xffffffff)->x;
            vDiff.x = *pfVar5 - param_1->m_vecFixedModeSource.x;
            vDiff.y = pfVar5[1] - param_1->m_vecFixedModeSource.y;
            vDiff.z = pfVar5[2] - param_1->m_vecFixedModeSource.z;
            local_1c = vDiff;
            local_1c.z = 0.0f;
            fVar8 = (double)local_1c.Magnitude();
            fDist = (float)fVar8;
            fVar1 = 4.5f;
            if (40.0f < fDist) {
                pVec = FindPlayerSpeed(0xffffffff);
                fVar8 = (double)DotProduct(*pVec, local_1c);
                fVar1 = 4.5f;
                if ((double)0.0f < fVar8) {
                    return true;
                }
            }
            goto LAB_0052b05f;
        case 2:
            if (aNewReasonableMaxTimeForSomeCams < fVar1) {
                return true;
            }
            pVeh = FindPlayerVehicle(0xffffffff, 0);
            if (((pVeh != 0) && (pVeh = FindPlayerVehicle(0xffffffff, 0), pVeh->m_nVehicleType == 5)) &&
                (this->m_pFollowedEntity->m_modelIndex != 0x1cc)) {
                return true;
            }
            pVec = FindPlayerCoors(&local_a4, 0xffffffff);
            cVar2 = IsLineOfSightClear(pVec, &param_1->m_vecFixedModeSource, 1, 0, 0, 0, 0, 0, 0);
            if (cVar2 == '\0') {
                return true;
            }
            pfVar5 = &FindPlayerCoors(&local_5c, 0xffffffff)->x;
            vDiff.x = *pfVar5 - param_1->m_vecFixedModeSource.x;
            vDiff.y = pfVar5[1] - param_1->m_vecFixedModeSource.y;
            vDiff.z = pfVar5[2] - param_1->m_vecFixedModeSource.z;
            local_1c = vDiff;
            local_1c.z = 0.0f;
            fVar8 = (double)local_1c.Magnitude();
            fVar1 = (float)fVar8;
            if (fVar1 < 2.0f) {
                fNear = (float)0.5 * fVar1;
                if (fNear < (float)0.05000000074505806) {
                    fNear = 0.05f;
                }
                this->m_bUseNearClipScript = 1;
                param_1->m_fNearClipScript = fNear;
            }
            if ((float)29.0 < fVar1) {
                pVec = FindPlayerSpeed(0xffffffff);
                fVar8 = (double)DotProduct(*pVec, local_1c);
                if ((double)0.0f < fVar8) {
                    return true;
                }
            }
            if (fVar1 < 2.0f) {
                return true;
            }
            RwCameraSetNearClipPlane(gRwCamera, 0.15f);
            return false;
        case 3:
            if (aNewReasonableMaxTimeForSomeCams < fVar1) {
                return true;
            }
            pVec = FindPlayerCoors(&local_d4, 0xffffffff);
            cVar2 = IsLineOfSightClear(pVec, &param_1->m_vecFixedModeSource, 1, 0, 0, 0, 0, 0, 0);
            if (cVar2 == '\0') {
                return true;
            }
            pfVar5 = &FindPlayerCoors(&local_74, 0xffffffff)->x;
            vDiff.x = *pfVar5 - param_1->m_vecFixedModeSource.x;
            vDiff.y = pfVar5[1] - param_1->m_vecFixedModeSource.y;
            vDiff.z = pfVar5[2] - param_1->m_vecFixedModeSource.z;
            local_1c = vDiff;
            local_1c.z = 0.0f;
            fVar8 = (double)local_1c.Magnitude();
            if ((double)48.0f < fVar8) {
                pVec = FindPlayerSpeed(0xffffffff);
                fVar8 = (double)DotProduct(*pVec, local_1c);
                if ((double)0.0f < fVar8) {
                    return true;
                }
            }
        LAB_0052af2e:
            RwCameraSetNearClipPlane(gRwCamera, 0.15f);
            return false;
        case 4:
        case 6:
            if (gTimeMs <= (unsigned int)param_3 + 3000U) {
                return false;
            }
            return true;
        case 5:
            if (aNewReasonableMaxTimeForSomeCams < fVar1) {
                return true;
            }
            pVeh = FindPlayerVehicle(0xffffffff, 0);
            if (((pVeh != 0) && (pVeh = FindPlayerVehicle(0xffffffff, 0), pVeh->m_nVehicleType == 5)) &&
                (this->m_pFollowedEntity->m_modelIndex != 0x1cc)) {
                return true;
            }
            pVec = FindPlayerCoors(&local_bc, 0xffffffff);
            cVar2 = IsLineOfSightClear(pVec, &param_1->m_vecFixedModeSource, 1, 0, 0, 0, 0, 0, 0);
            if (cVar2 == '\0') {
                return true;
            }
            pfVar5 = &FindPlayerCoors(&local_2c, 0xffffffff)->x;
            vDiff.x = *pfVar5 - param_1->m_vecFixedModeSource.x;
            vDiff.y = pfVar5[1] - param_1->m_vecFixedModeSource.y;
            vDiff.z = pfVar5[2] - param_1->m_vecFixedModeSource.z;
            local_1c = vDiff;
            local_1c.z = 0.0f;
            fVar8 = (double)local_1c.Magnitude();
            if (fVar8 <= (double)38.0f) {
                return false;
            }
            pVec = FindPlayerSpeed(0xffffffff);
            fVar8 = (double)DotProduct(*pVec, local_1c);
            if (fVar8 <= (double)0.0f) {
                return false;
            }
            return true;
        case 7:
            if (gTimeMs <= (unsigned int)param_3 + 2000U) {
                return false;
            }

            cVar2 = ((CEntity*)(intptr_t)((void*)FindPlayerVehicle(0xffffffff, 0)))->IsOnScreen();
            if (cVar2 != '\0') {
                return false;
            }
            return true;
        case 8:
            if (aNewReasonableMaxTimeForSomeCams < fVar1) {
                return true;
            }
            pVeh = FindPlayerVehicle(0xffffffff, 0);
            if (((pVeh != 0) && (pVeh = FindPlayerVehicle(0xffffffff, 0), pVeh->m_nVehicleType == 5)) &&
                (this->m_pFollowedEntity->m_modelIndex != 0x1cc)) {
                return true;
            }
            pPos = this->m_pFollowedEntity->GetPosition();
            cVar2 = (int)IsLineOfSightClear(pPos, &param_1->m_cams[(unsigned int)this->m_nActiveCam].m_vecSource, 1, 0, 0, 0, 0, 0, 0);
            if (cVar2 == '\0') {
                return true;
            }
            if ((unsigned int)param_3 + 1000U < gTimeMs) {
                return true;
            }
            this->m_fNearClipScript = 0.6f;
            this->m_bUseNearClipScript = 1;
            return false;
        default:
            goto switchD_0052ae58_caseD_9;
        case 15:
            if (aNewReasonableMaxTimeForSomeCams < fVar1) {
                return true;
            }
            pVeh = FindPlayerVehicle(0xffffffff, 0);
            if (pVeh == 0) {
                return false;
            }
            pVec = FindPlayerCoors(&local_ec, 0xffffffff);
            cVar2 = IsLineOfSightClear(pVec, &param_1->m_vecFixedModeSource, 1, 0, 0, 0, 0, 0, 0);
            if (cVar2 == '\0') {
                return true;
            }
            pfVar5 = &FindPlayerCoors(&local_38, 0xffffffff)->x;
            vDiff.x = *pfVar5 - param_1->m_vecFixedModeSource.x;
            vDiff.y = pfVar5[1] - param_1->m_vecFixedModeSource.y;
            vDiff.z = pfVar5[2] - param_1->m_vecFixedModeSource.z;
            local_1c = vDiff;
            local_1c.z = 0.0f;
            fVar8 = (double)local_1c.Magnitude();
            fDist = (float)fVar8;
            fVar1 = 3.0f;
            if (44.0f < fDist) {
                pVec = FindPlayerSpeed(0xffffffff);
                fVar8 = (double)DotProduct(*pVec, local_1c);
                fVar1 = 3.0f;
                if ((double)0.0f < fVar8) {
                    return true;
                }
            }
            goto LAB_0052b05f;
        case 16:
            if (aNewReasonableMaxTimeForSomeCams < fVar1) {
                return true;
            }
            pVeh = FindPlayerVehicle(0xffffffff, 0);
            if (pVeh == 0) {
                return false;
            }
            pVec = FindPlayerCoors(&local_50, 0xffffffff);
            cVar2 = IsLineOfSightClear(pVec, &param_1->m_vecFixedModeSource, 1, 0, 0, 0, 0, 0, 0);
            if (cVar2 == '\0') {
                return true;
            }
            pfVar5 = &FindPlayerCoors(&local_68, 0xffffffff)->x;
            vDiff.x = *pfVar5 - param_1->m_vecFixedModeSource.x;
            vDiff.y = pfVar5[1] - param_1->m_vecFixedModeSource.y;
            vDiff.z = pfVar5[2] - param_1->m_vecFixedModeSource.z;
            local_1c = vDiff;
            local_1c.z = 0.0f;
            fVar8 = (double)local_1c.Magnitude();
            if ((float)fVar8 <= (float)50.0) {
                if (3.0f <= (float)fVar8) {
                    return false;
                }
                return true;
            }
            return true;
        case 17:
            if (aNewReasonableMaxTimeForSomeCams < fVar1) {
                return true;
            }
            pVeh = FindPlayerVehicle(0xffffffff, 0);
            if (pVeh == 0) {
                return false;
            }
            pVec = FindPlayerCoors(&local_80, 0xffffffff);
            cVar2 = IsLineOfSightClear(pVec, &param_1->m_vecFixedModeSource, 1, 0, 0, 0, 0, 0, 0);
            if (cVar2 == '\0') {
                return true;
            }
            pfVar5 = &FindPlayerCoors(&local_98, 0xffffffff)->x;
            vDiff.x = *pfVar5 - param_1->m_vecFixedModeSource.x;
            vDiff.y = pfVar5[1] - param_1->m_vecFixedModeSource.y;
            vDiff.z = pfVar5[2] - param_1->m_vecFixedModeSource.z;
            local_1c = vDiff;
            local_1c.z = 0.0f;
            fVar8 = (double)local_1c.Magnitude();
            fDist = (float)fVar8;
            fVar1 = 2.0f;
            if ((float)50.0 < fDist) {
                pVec = FindPlayerSpeed(0xffffffff);
                fVar8 = (double)DotProduct(*pVec, local_1c);
                fVar1 = 2.0f;
                if ((double)0.0f < fVar8) {
                    return true;
                }
            }
        LAB_0052b05f:
            uVar7 = (unsigned short)(fVar1 < fDist) << 8 | (unsigned short)(fVar1 == fDist) << 0xe;
        LAB_0052b062:
            bVar6 = uVar7 == 0;
            break;
        case 18:
            if (aNewReasonableMaxTimeForSomeCams < fVar1) {
                return true;
            }
            pVec = FindPlayerCoors(&local_b0, 0xffffffff);
            cVar2 = IsLineOfSightClear(pVec, &param_1->m_vecFixedModeSource, 1, 0, 0, 0, 0, 0, 0);
            if (cVar2 == '\0') {
                return true;
            }
            pfVar5 = &FindPlayerCoors(&local_c8, 0xffffffff)->x;
            vDiff.x = *pfVar5 - param_1->m_vecFixedModeSource.x;
            vDiff.y = pfVar5[1] - param_1->m_vecFixedModeSource.y;
            vDiff.z = pfVar5[2] - param_1->m_vecFixedModeSource.z;
            local_1c = vDiff;
            fVar8 = (double)local_1c.Magnitude();
            fVar1 = (float)fVar8;
            if ((float)57.0 < fVar1) {
                return true;
            }
            uVar7 = (unsigned short)(1.0 < fVar1) << 8 | (unsigned short)(fVar1 == 1.0) << 0xe;
            goto LAB_0052b062;
        case 19:
            if (fVar1 <= aNewReasonableMaxTimeForSomeCams) {
                pVec = FindPlayerCoors(&local_e0, 0xffffffff);
                cVar2 = IsLineOfSightClear(pVec, &param_1->m_vecFixedModeSource, 1, 0, 0, 0, 0, 0, 0);
                if (cVar2 != '\0') {
                    pfVar5 = &FindPlayerCoors(&local_f8, 0xffffffff)->x;
                    vDiff.x = *pfVar5 - param_1->m_vecFixedModeSource.x;
                    vDiff.y = pfVar5[1] - param_1->m_vecFixedModeSource.y;
                    vDiff.z = pfVar5[2] - param_1->m_vecFixedModeSource.z;
                    local_1c = vDiff;
                    local_1c.z = 0.0f;
                    fVar8 = (double)local_1c.Magnitude();
                    if (36.0f < (float)fVar8) {
                        return true;
                    }
                    if (2.0f <= (float)fVar8) {
                        return false;
                    }
                    return true;
                }
            }
            return true;
        case 20:
            cVar2 = ((CCam*)(intptr_t)((intptr_t)this + (unsigned int)this->m_nActiveCam * 0x238 + 0x174))->Process_DW_HeliChaseCam(1);
            bVar6 = cVar2 == '\0';
            break;
        case 21:
            cVar2 = ((CCam*)(intptr_t)((intptr_t)this + (unsigned int)this->m_nActiveCam * 0x238 + 0x174))->Process_DW_CamManCam(1);
            bVar6 = cVar2 == '\0';
            break;
        case 22:
            cVar2 = ((CCam*)(intptr_t)((intptr_t)this + (unsigned int)this->m_nActiveCam * 0x238 + 0x174))->Process_DW_BirdyCam(1);
            bVar6 = cVar2 == '\0';
            break;
        case 23:
            cVar2 = ((CCam*)(intptr_t)((intptr_t)this + (unsigned int)this->m_nActiveCam * 0x238 + 0x174))->Process_DW_PlaneSpotterCam(1);
            bVar6 = cVar2 == '\0';
            break;
        case 24:
        case 25:
            gCamera.m_bUseNearClipScript = 0;
            return true;
        case 26:
            cVar2 = ((CCam*)(intptr_t)((intptr_t)this + (unsigned int)this->m_nActiveCam * 0x238 + 0x174))->Process_DW_PlaneCam1(1);
            bVar6 = cVar2 == '\0';
            break;
        case 27:
            cVar2 = ((CCam*)(intptr_t)((intptr_t)this + (unsigned int)this->m_nActiveCam * 0x238 + 0x174))->Process_DW_PlaneCam2(1);
            bVar6 = cVar2 == '\0';
            break;
        case 28:
            cVar2 = ((CCam*)(intptr_t)((intptr_t)this + (unsigned int)this->m_nActiveCam * 0x238 + 0x174))->Process_DW_PlaneCam3(1);
            bVar6 = cVar2 == '\0';
            break;
        case 29:
            if ((unsigned int)param_3 + 5000U < gTimeMs) {
                return true;
            }
            goto switchD_0052ae58_caseD_9;
    }
    if (bVar6) {
        return true;
    }
switchD_0052ae58_caseD_9:
    return false;
}

// name: Android CCamera::TryToStartNewCamMode(int MovieCamMode)
// 0x52bac0
bool CCamera::TryToStartNewCamMode(unsigned int param_2) {
    CCamera* param_1 = this; // the draft kept `this` in a float: its (int) reads below were 0
    char cVar1;
    CVehicle* iVar2;
    float* pfVar3;
    CVehicle* iVar4;
    CVehicle* iVar5;
    float* pfVar6;
    CVehicle* iVar7;
    int iWanted;     // GetWantedLevel() of the player (cases 7, 8)
    CVector* pPos;   // the position of iVar7 or iVar2 (matrix pos, else the placement)
    CVector* pCoors; // FindPlayerCoors result (the player's position)
    CPhysical* pEnt; // FindPlayerEntity result (the entity TakeControl gets)
    CVector* pSpeed; // FindPlayerSpeed result (the player's velocity)
    CMatrixLink* pMatA; // the matrix of the vehicle under test (cases 7, 8)
    CMatrixLink* pMatB; // the matrix of the player's vehicle (case 7)
    bool bGround;    // GroundZ's "found" output (was byte 3 of param_2)
    unsigned int uVar8;
    float fVar9;
    double fVar10;
    unsigned int uVar11;
    unsigned int uVar12;
    unsigned int uVar13;
    int nIdx; // pool slot counter of cases 7, 8 (the draft kept it in a float)
    CVector local_244;
    CVector local_238;
    CVector local_22c;
    CVector local_220;
    CVector local_214;
    CVector local_208;
    CVector local_1fc;
    CVector local_1f0;
    CVector local_1e4;
    CVector local_1d8;
    CVector local_1cc;
    CVector local_1c0;
    CVector local_1b4;
    CVector local_1a8;
    CVector local_19c;
    CVector local_190;
    CVector local_184;
    CVector local_178;
    CVector local_16c;
    CVector local_160;
    CVector local_154;
    CVector local_148;
    CVector local_13c;
    CVector local_130;
    CVector local_124;
    CVector local_118;
    CVector local_10c;
    CVector local_100;
    CVector local_f4;
    CVector local_e8;
    CVector local_dc;
    CVector local_d0;
    CVector local_c4;
    CVector local_b8;
    CVector local_ac;
    CVector local_a0;
    CVector local_94;
    CVector local_88;
    CVector local_7c;
    CVector local_70;
    float local_64;
    float local_60;
    float dy;
    float dx;
    float local_54;
    CVector local_50;
    unsigned char local_41;
    CVector v40;
    char local_31;
    CVector local_30;
    float local_24;
    CVector local_20;
    float local_14;
    CVector local_10;

    switch (param_2) {
        case 0:
            iVar7 = FindPlayerVehicle(0xffffffff, 0);
            if (((iVar7 != 0) &&
                 (iVar7->m_nVehicleType != 5 ||
                   (param_1->m_pFollowedEntity->m_modelIndex == 0x1cc))) &&
                (iVar7->m_modelIndex != 0x1b0)) {
                local_70.x = -1.4f;
                local_70.y = -2.3f;
                local_70.z = 0.3f;
                iVar2 = FindPlayerVehicle(0xffffffff, 0);
                pfVar6 = &Multiply3x3_MV(&local_118, iVar2->m_matrix, &local_70)->x;
                v40.x = *pfVar6;
                v40.y = pfVar6[1];
                v40.z = pfVar6[2];
                iVar2 = FindPlayerVehicle(0xffffffff, 0);
                if (iVar2->m_matrix == 0) {
                    pfVar6 = &iVar2->m_placement.x;
                } else {
                    pfVar6 = &iVar2->m_matrix->pos.x;
                }
                v40.x = *pfVar6 + v40.x;
                v40.z = pfVar6[2] + v40.z;
                v40.y = pfVar6[1] + v40.y;
                ((void*)FindPlayerVehicle(0xffffffff, 0));
                if (iVar7->m_matrix == 0) {
                    pPos = iVar7->m_placement.GetPos();
                } else {
                    pPos = &iVar7->m_matrix->pos;
                }
                cVar1 = (int)IsLineOfSightClear(pPos, &v40, 1, 0, 0, 0, 0, 0, 0);
                if (cVar1 != '\0') {
                    ((CCamera*)((intptr_t)this))->TakeControl((CPhysical*)iVar7, 0xe, 2, 2);
                    return true;
                }
            }
            break;
        case 1:
            pfVar6 = &FindPlayerCoors(&local_a0, 0xffffffff)->x;
            local_10.x = *pfVar6;
            local_10.y = pfVar6[1];
            local_10.z = pfVar6[2];
            pfVar6 = (float*)(intptr_t)FindPlayerSpeed(0xffffffff);
            local_30.x = *pfVar6;
            local_30.y = pfVar6[1];
            local_30.z = 0.0;
            local_30.Normalise();
            fVar9 = (float)20.0;
            local_20.z = local_30.z * fVar9;
            local_20.x = local_30.y * (float)3.0;
            local_20.y = -local_30.x * (float)3.0;
            local_10.x = local_20.x + local_30.x * fVar9 + local_10.x;
            local_10.y = local_20.y + local_30.y * fVar9 + local_10.y;
            local_10.z = local_20.z + local_10.z + (float)0.0;
            iVar7 = FindPlayerVehicle(0xffffffff, 0);
            if (((iVar7 != 0) && (iVar7 = FindPlayerVehicle(0xffffffff, 0), iVar7->m_nVehicleType == 5)) &&
                (param_1->m_pFollowedEntity->m_modelIndex != 0x1cc)) {
                return false;
            }
            local_24 = local_10.z + (float)5.0;
            fVar10 = (double)GroundZ(local_10.x, local_10.y, local_24, &bGround, (CEntity**)0);
            local_14 = (float)fVar10;
            if (!bGround) {
                local_24 = local_10.z - (float)5.0;
                fVar10 = (double)FindRoofZFor3DCoord(local_10.x, local_10.y, local_24, &bGround);
                local_14 = (float)fVar10;
                if (bGround) goto LAB_0052bd64;
            } else {
            LAB_0052bd64:
                local_10.z = local_14 + (float)1.5;
            }
            pCoors = FindPlayerCoors(&local_178, 0xffffffff);
            cVar1 = IsLineOfSightClear(pCoors, &local_10, 1, 0, 0, 0, 0, 0, 0);
            if (cVar1 != '\0') {
                pfVar6 = &FindPlayerCoors(&local_b8, 0xffffffff)->x;
                v40.x = *pfVar6 - local_10.x;
                local_20.y = pfVar6[1] - local_10.y;
                local_20.z = pfVar6[2] - local_10.z;
                v40.y = local_20.y;
                v40.z = 0.0f; // the asm stores a zero z
                local_20.x = v40.x;
                fVar10 = (double)v40.Magnitude();
                local_14 = (float)fVar10;
                if (40.0f < local_14) {
                    pSpeed = FindPlayerSpeed(0xffffffff);
                    fVar10 = (double)DotProduct(*pSpeed, v40);
                    if ((double)0 < fVar10) {
                        return false;
                    }
                }
                if (4.5f <= local_14) {
                    local_20.x = 0.0;
                    local_20.y = 0.0;
                    local_20.z = 0.0;
                    ((CCamera*)((intptr_t)this))->SetCamPositionForFixedMode(&local_10.x, &local_20.x);
                    uVar8 = 0xf;
                LAB_0052be62:
                    uVar13 = 2;
                    uVar12 = 2;
                    pEnt = FindPlayerEntity(0xffffffff);
                    ((CCamera*)((intptr_t)this))->TakeControl(pEnt, uVar8, 2, 2);
                    cVar1 = CameraObscuredByWaterLevel();
                    return cVar1 == '\0';
                }
            }
            break;
        case 2:
            iVar7 = FindPlayerVehicle(0xffffffff, 0);
            if (((iVar7 != 0) && (iVar7 = FindPlayerVehicle(0xffffffff, 0), iVar7->m_nVehicleType == 5)) &&
                (param_1->m_pFollowedEntity->m_modelIndex != 0x1cc)) {
                return false;
            }
            pfVar6 = &FindPlayerCoors(&local_238, 0xffffffff)->x;
            local_10.x = *pfVar6;
            local_10.y = pfVar6[1];
            local_10.z = pfVar6[2];
            pfVar6 = (float*)(intptr_t)FindPlayerSpeed(0xffffffff);
            local_30.x = *pfVar6;
            local_30.y = pfVar6[1];
            local_30.z = 0.0;
            local_30.Normalise();
            fVar9 = (float)16.0;
            local_20.z = local_30.z * fVar9;
            local_20.x = local_30.y * (float)2.5;
            local_20.y = -local_30.x * (float)2.5;
            local_10.x = local_20.x + local_30.x * fVar9 + local_10.x;
            local_10.y = local_20.y + local_30.y * fVar9 + local_10.y;
            local_10.z = local_20.z + local_10.z + (float)0.0;
            local_24 = local_10.z + (float)5.0;
            fVar10 = (double)GroundZ(local_10.x, local_10.y, local_24, &bGround, (CEntity**)0);
            local_14 = (float)fVar10;
            if (!bGround) {
                local_24 = local_10.z - (float)5.0;
                fVar10 = (double)FindRoofZFor3DCoord(local_10.x, local_10.y, local_24, &bGround);
                local_14 = (float)fVar10;
                if (bGround) goto LAB_0052bfef;
            } else {
            LAB_0052bfef:
                local_10.z = local_14 + (float)0.5;
            }
            pCoors = FindPlayerCoors(&local_d0, 0xffffffff);
            cVar1 = IsLineOfSightClear(pCoors, &local_10, 1, 0, 0, 0, 0, 0, 0);
            if (cVar1 != '\0') {
                pfVar6 = &FindPlayerCoors(&local_190, 0xffffffff)->x;
                v40.x = *pfVar6 - local_10.x;
                local_20.y = pfVar6[1] - local_10.y;
                local_20.z = pfVar6[2] - local_10.z;
                v40.y = local_20.y;
                v40.z = 0.0f; // the asm stores a zero z
                local_20.x = v40.x;
                fVar10 = (double)v40.Magnitude();
                local_14 = (float)fVar10;
                if ((float)29.0 < local_14) {
                    pSpeed = FindPlayerSpeed(0xffffffff);
                    fVar10 = (double)DotProduct(*pSpeed, v40);
                    if ((double)0 < fVar10) {
                        return false;
                    }
                }
                if (2.0f <= local_14) {
                    local_20.x = 0.0;
                    local_20.y = 0.0;
                    local_20.z = 0.0;
                    ((CCamera*)((intptr_t)this))->SetCamPositionForFixedMode(&local_10.x, &local_20.x);
                    uVar13 = 2;
                    uVar12 = 2;
                    uVar11 = 0xf;
                    pEnt = FindPlayerEntity(0xffffffff);
                    ((CCamera*)((intptr_t)this))->TakeControl(pEnt, 0xf, 2, 2);
                    RwCameraSetNearClipPlane(gRwCamera, 0.15f);
                    cVar1 = CameraObscuredByWaterLevel();
                    return cVar1 == '\0';
                }
            }
            break;
        case 3:
            pfVar6 = &FindPlayerCoors(&local_e8, 0xffffffff)->x;
            local_10.x = *pfVar6;
            local_10.y = pfVar6[1];
            local_10.z = pfVar6[2];
            pfVar6 = (float*)(intptr_t)FindPlayerSpeed(0xffffffff);
            local_30.x = *pfVar6;
            local_30.y = pfVar6[1];
            local_30.z = 0.0;
            local_30.Normalise();
            fVar9 = (float)30.0;
            local_20.z = local_30.z * fVar9;
            local_20.x = local_30.y * (float)8.0;
            local_20.y = local_30.x * (float)-8.0;
            local_10.x = local_20.x + local_30.x * fVar9 + local_10.x;
            local_10.y = local_20.y + local_30.y * fVar9 + local_10.y;
            local_24 = local_20.z + local_10.z + (float)0.0;
            local_10.z = local_24 + (float)16.0;
            pCoors = FindPlayerCoors(&local_1f0, 0xffffffff);
            cVar1 = IsLineOfSightClear(pCoors, &local_10, 1, 0, 0, 0, 0, 0, 0);
            if (cVar1 != '\0') {
                local_20.x = 0.0;
                local_20.y = 0.0;
                local_20.z = 0.0;
                ((CCamera*)((intptr_t)this))->SetCamPositionForFixedMode(&local_10.x, &local_20.x);
                uVar13 = 2;
                uVar12 = 2;
                uVar11 = 0xf;
                pEnt = FindPlayerEntity(0xffffffff);
                ((CCamera*)((intptr_t)this))->TakeControl(pEnt, 0xf, 2, 2);
                cVar1 = CameraObscuredByWaterLevel();
                if (cVar1 == '\0') {
                    RwCameraSetNearClipPlane(gRwCamera, 0.15f);
                    return true;
                }
            }
            break;
        case 5:
            pfVar6 = &FindPlayerCoors(&local_100, 0xffffffff)->x;
            local_10.x = *pfVar6;
            local_10.y = pfVar6[1];
            local_10.z = pfVar6[2];
            pfVar6 = (float*)(intptr_t)FindPlayerSpeed(0xffffffff);
            local_30.x = *pfVar6;
            local_30.y = pfVar6[1];
            local_30.z = 0.0;
            local_30.Normalise();
            fVar9 = (float)30.0;
            local_20.z = local_30.z * fVar9;
            local_20.x = local_30.y * (float)-6.0;
            local_20.y = local_30.x * (float)6.0;
            local_10.x = local_20.x + local_30.x * fVar9 + local_10.x;
            local_10.y = local_20.y + local_30.y * fVar9 + local_10.y;
            local_10.z = local_20.z + local_10.z + (float)0.0;
            local_24 = local_10.z + (float)5.0;
            fVar10 = (double)GroundZ(local_10.x, local_10.y, local_24, &bGround, (CEntity**)0);
            local_14 = (float)fVar10;
            if (!bGround) {
                local_24 = local_10.z - (float)5.0;
                fVar10 = (double)FindRoofZFor3DCoord(local_10.x, local_10.y, local_24, &bGround);
                local_14 = (float)fVar10;
                if (bGround) goto LAB_0052c3b3;
            } else {
            LAB_0052c3b3:
                local_10.z = local_14 + (float)3.5;
            }
            pCoors = FindPlayerCoors(&local_1a8, 0xffffffff);
            cVar1 = IsLineOfSightClear(pCoors, &local_10, 1, 0, 0, 0, 0, 0, 0);
            if (cVar1 != '\0') {
                local_20.x = 0.0;
                local_20.y = 0.0;
                local_20.z = 0.0;
                ((CCamera*)((intptr_t)this))->SetCamPositionForFixedMode(&local_10.x, &local_20.x);
                uVar13 = 2;
                uVar12 = 2;
                uVar11 = 0xf;
                pEnt = FindPlayerEntity(0xffffffff);
                ((CCamera*)((intptr_t)this))->TakeControl(pEnt, 0xf, 2, 2);
                cVar1 = CameraObscuredByWaterLevel();
                return cVar1 == '\0';
            }
            break;
        case 6:
            uVar13 = 2;
            uVar12 = 2;
            uVar11 = 0x10;
            pEnt = FindPlayerEntity(0xffffffff);
            ((CCamera*)((intptr_t)this))->TakeControl(pEnt, 0x10, 2, 2);
            return true;
        case 7:

            iWanted = ((CPed*)FindPlayerPed(0xffffffff))->GetWantedLevel();
            if (((0 < iWanted) && (FindPlayerVehicle(0xffffffff, 0) != 0)) &&
                (FindPlayerVehicle(0xffffffff, 0) == 0 ||
                  (FindPlayerVehicle(0xffffffff, 0)->m_nVehicleType != 5 ||
                   (param_1->m_pFollowedEntity->m_modelIndex == 0x1cc)))) {
                nIdx = gVehiclePool->GetSize();
                if (nIdx != 0) {
                    do {
                        nIdx = nIdx - 1;
                        iVar7 = (CVehicle*)gVehiclePool->GetAt(nIdx);
                        if ((((iVar7 != 0) && (iVar7->m_nVehicleType == 0)) &&
                             (iVar2 = FindPlayerVehicle(0xffffffff, 0), iVar7 != iVar2)) &&
                            ((iVar7->m_vehicleFlagBytes[0] & 1) != 0 && ((iVar7->m_typeStatus & 0xf8) == 0x18))) {
                            if (iVar7->m_matrix == 0) {
                                pfVar6 = &iVar7->m_placement.x;
                            } else {
                                pfVar6 = &iVar7->m_matrix->pos.x;
                            }
                            dx = *pfVar6;
                            pfVar6 = &FindPlayerCoors(&local_88, 0xffffffff)->x;
                            dx = dx - *pfVar6;
                            if (iVar7->m_matrix == 0) {
                                pPos = iVar7->m_placement.GetPos();
                            } else {
                                pPos = &iVar7->m_matrix->pos;
                            }
                            dy = pPos->y;
                            pCoors = FindPlayerCoors(&local_220, 0xffffffff);
                            pfVar6 = iVar7->m_matrix != 0 ? &iVar7->m_matrix->pos.x : 0;
                            dy = dy - pCoors->y;
                            if (iVar7->m_matrix == 0) {
                                pfVar6 = &iVar7->m_placement.x;
                            }
                            pfVar3 = &FindPlayerCoors(&local_130, 0xffffffff)->x;
                            local_20.x = *pfVar3 - *pfVar6;
                            local_20.y = pfVar3[1] - pfVar6[1];
                            local_20.z = pfVar3[2] - pfVar6[2];
                            fVar10 = (double)local_20.Magnitude();
                            if (fVar10 < 30.0) {
                                pMatA = FindPlayerVehicle(0xffffffff, 0)->m_matrix;
                                iVar4 = FindPlayerVehicle(0xffffffff, 0);
                                if (pMatA->up.x * dx +
                                        iVar4->m_matrix->up.y * dy <
                                    (float)0.0) {
                                    pMatA = iVar7->m_matrix;
                                    iVar4 = FindPlayerVehicle(0xffffffff, 0);
                                    pMatB = iVar4->m_matrix;
                                    iVar5 = FindPlayerVehicle(0xffffffff, 0);
                                    if ((float)0.800000011920929 <
                                        pMatB->up.x * pMatA->up.x +
                                            iVar5->m_matrix->up.y *
                                                pMatA->up.y) {
                                        ((CCamera*)(intptr_t)(this))->TakeControl((CPhysical*)iVar7, 0x12, 2, 2);
                                        cVar1 = CameraObscuredByWaterLevel();
                                        if (cVar1 == '\0') {
                                            return true;
                                        }
                                    }
                                }
                            }
                        }
                    } while (nIdx != 0);
                    return false;
                }
            }
            break;
        case 8:

            iWanted = ((CPed*)FindPlayerPed(0xffffffff))->GetWantedLevel();
            if ((0 < iWanted) && (iVar7 = FindPlayerVehicle(0xffffffff, 0), iVar7 != 0)) {
                nIdx = gVehiclePool->GetSize();
                if (((FindPlayerVehicle(0xffffffff, 0) == 0) ||
                     (FindPlayerVehicle(0xffffffff, 0)->m_nVehicleType != 5 ||
                      (param_1->m_pFollowedEntity->m_modelIndex == 0x1cc))) &&
                    (nIdx != 0)) {
                    do {
                        nIdx = nIdx - 1;
                        iVar7 = (CVehicle*)gVehiclePool->GetAt(nIdx);
                        if ((((iVar7 != 0) && (iVar7->m_nVehicleType == 0)) &&
                             (iVar2 = FindPlayerVehicle(0xffffffff, 0), iVar7 != iVar2)) &&
                            ((iVar7->m_vehicleFlagBytes[0] & 1) != 0)) {
                            if (iVar7->m_matrix == 0) {
                                pfVar6 = &iVar7->m_placement.x;
                            } else {
                                pfVar6 = &iVar7->m_matrix->pos.x;
                            }
                            dx = *pfVar6;
                            pfVar6 = &FindPlayerCoors(&local_1c0, 0xffffffff)->x;
                            dx = dx - *pfVar6;
                            if (iVar7->m_matrix == 0) {
                                pPos = iVar7->m_placement.GetPos();
                            } else {
                                pPos = &iVar7->m_matrix->pos;
                            }
                            dy = pPos->y;
                            pCoors = FindPlayerCoors(&local_148, 0xffffffff);
                            pfVar6 = iVar7->m_matrix != 0 ? &iVar7->m_matrix->pos.x : 0;
                            dy = dy - pCoors->y;
                            if (iVar7->m_matrix == 0) {
                                pfVar6 = &iVar7->m_placement.x;
                            }
                            pfVar3 = &FindPlayerCoors(&local_208, 0xffffffff)->x;
                            local_50.x = *pfVar3 - *pfVar6;
                            local_50.y = pfVar3[1] - pfVar6[1];
                            local_50.z = pfVar3[2] - pfVar6[2];
                            fVar10 = (double)local_50.Magnitude();
                            if (fVar10 < 30.0) {
                                iVar2 = FindPlayerVehicle(0xffffffff, 0);
                                pMatA = iVar2->m_matrix;
                                iVar4 = FindPlayerVehicle(0xffffffff, 0);
                                if (pMatA->up.x * dx +
                                        iVar4->m_matrix->up.y * dy <
                                    (float)0.0) {
                                    pMatA = iVar7->m_matrix;
                                    iVar4 = FindPlayerVehicle(0xffffffff, 0);
                                    pMatB = iVar4->m_matrix;
                                    iVar5 = FindPlayerVehicle(0xffffffff, 0);
                                    if ((float)0.800000011920929 <
                                        pMatB->up.x * pMatA->up.x +
                                            iVar5->m_matrix->up.y *
                                                pMatA->up.y) {
                                        local_7c.x = -1.4f;
                                        local_7c.y = -2.3f;
                                        local_7c.z = 0.3f;
                                        pfVar3 = &Multiply3x3_MV(&local_160, iVar7->m_matrix, &local_7c)->x;
                                        pMatA = iVar7->m_matrix;
                                        pfVar6 = pMatA != 0 ? &pMatA->pos.x : 0;
                                        if (pMatA == 0) {
                                            pfVar6 = &iVar7->m_placement.x;
                                        }
                                        local_20.x = *pfVar6 + *pfVar3;
                                        local_20.y = pfVar6[1] + pfVar3[1];
                                        local_20.z = pfVar6[2] + pfVar3[2];
                                        if (pMatA == 0) {
                                            pPos = iVar7->m_placement.GetPos();
                                        } else {
                                            pPos = &pMatA->pos;
                                        }
                                        cVar1 = (int)IsLineOfSightClear(pPos, &local_20, 1, 0, 0, 0, 0, 0, 0);
                                        if (cVar1 == '\0') {
                                            return false;
                                        }
                                        ((CCamera*)(intptr_t)(this))->TakeControl((CPhysical*)iVar7, 0xe, 2, 2);
                                        cVar1 = CameraObscuredByWaterLevel();
                                        if (cVar1 == '\0') {
                                            return true;
                                        }
                                    }
                                }
                            }
                        }
                        if (nIdx == 0) {
                            return false;
                        }
                    } while (true);
                }
            }
            break;
        case 0xf:
            iVar7 = FindPlayerVehicle(0xffffffff, 0);
            if (iVar7 != 0) {
                pfVar6 = &FindPlayerCoors(&local_1d8, 0xffffffff)->x;
                local_10.x = *pfVar6;
                local_10.y = pfVar6[1];
                local_10.z = pfVar6[2];
                pfVar6 = (float*)(intptr_t)FindPlayerSpeed(0xffffffff);
                local_30.x = *pfVar6;
                local_30.y = pfVar6[1];
                local_30.z = 0.0;
                local_30.Normalise();
                local_20.z = (float)34.0;
                local_20.x = local_30.x * local_20.z;
                local_20.y = local_30.y * local_20.z;
                local_20.z = local_20.z * local_30.z;
                local_10.x = local_20.x + local_10.x;
                local_10.y = local_20.y + local_10.y;
                local_10.z = local_20.z + local_10.z;
                pCoors = FindPlayerCoors(&local_94, 0xffffffff);
                local_10.z = pCoors->z + (float)0.5;
                iVar7 = FindPlayerVehicle(0xffffffff, 0);
                if (iVar7->m_nVehicleType == 5) {
                    local_10.z = local_10.z + (float)1.0;
                }
                pCoors = FindPlayerCoors(&local_ac, 0xffffffff);
                cVar1 = IsLineOfSightClear(pCoors, &local_10, 1, 0, 0, 0, 0, 0, 0);
                if (cVar1 != '\0') {
                    pfVar6 = &FindPlayerCoors(&local_c4, 0xffffffff)->x;
                    local_50.x = *pfVar6 - local_10.x;
                    local_50.y = pfVar6[1] - local_10.y;
                    local_50.z = pfVar6[2] - local_10.z;
                    pfVar6 = &FindPlayerCoors(&local_dc, 0xffffffff)->x;
                    v40.x = *pfVar6 - local_10.x;
                    local_20.y = pfVar6[1] - local_10.y;
                    local_20.z = pfVar6[2] - local_10.z;
                    v40.y = local_20.y;
                    v40.z = 0.0f; // the asm stores a zero z
                    local_20.x = v40.x;
                    fVar10 = (double)local_50.Magnitude();
                    local_24 = (float)fVar10;
                    if (44.0f < local_24) {
                        pSpeed = FindPlayerSpeed(0xffffffff);
                        fVar10 = (double)DotProduct(*pSpeed, v40);
                        if ((double)0 < fVar10) {
                            return false;
                        }
                    }
                    if (local_24 < 3.0f) {
                        return false;
                    }
                LAB_0052cd7e:
                    local_50.x = 0.0;
                    local_50.y = 0.0;
                    local_50.z = 0.0;
                    ((CCamera*)((intptr_t)this))->SetCamPositionForFixedMode(&local_10.x, &local_50.x);
                    uVar13 = 2;
                    uVar12 = 2;
                    uVar11 = 0xf;
                    pEnt = FindPlayerEntity(0xffffffff);
                    ((CCamera*)((intptr_t)this))->TakeControl(pEnt, 0xf, 2, 2);
                    cVar1 = CameraObscuredByWaterLevel();
                    return cVar1 == '\0';
                }
            }
            break;
        case 0x10:
            iVar7 = FindPlayerVehicle(0xffffffff, 0);
            if (iVar7 != 0) {
                pfVar6 = &FindPlayerCoors(&local_f4, 0xffffffff)->x;
                local_10.x = *pfVar6;
                local_10.y = pfVar6[1];
                local_10.z = pfVar6[2];
                pfVar6 = (float*)(intptr_t)FindPlayerSpeed(0xffffffff);
                local_30.x = *pfVar6;
                local_30.y = pfVar6[1];
                local_30.z = 0.0;
                local_30.Normalise();
                fVar10 = (double)GetATanOfXY(local_30.x, local_30.y);
                local_24 = (float)(fVar10 + 1.0471975803375244);
                fVar10 = cos(local_24);
                local_50.x = (float)fVar10;
                v40.z = local_50.x;
                fVar10 = sin(local_24);
                local_50.y = (float)fVar10;
                v40.z = local_50.y;
                local_30.x = local_50.x + local_30.x;
                local_30.y = local_50.y + local_30.y;
                local_30.z = local_30.z + (float)0.0;
                local_30.Normalise();
                local_20.z = (float)30.0;
                local_20.x = local_30.x * local_20.z;
                local_20.y = local_30.y * local_20.z;
                local_20.z = local_20.z * local_30.z;
                local_10.x = local_20.x + local_10.x;
                local_10.y = local_20.y + local_10.y;
                local_10.z = local_20.z + local_10.z;
                pCoors = FindPlayerCoors(&local_10c, 0xffffffff);
                local_10.z = pCoors->z - (float)5.5;
                local_31 = '\0';
                fVar10 = (double)FindRoofZFor3DCoord(local_10.x, local_10.y, local_10.z, (bool*)(&local_31));
                local_14 = (float)fVar10;
                if (local_31 == '\x01') {
                    local_10.z = local_14 + (float)0.5;
                } else {
                    cVar1 = (int)GetWaterLevelNoWaves(local_10.x, local_10.y, local_10.z, (&local_14), (float*)0, (float*)0);
                    if (cVar1 != '\0') {
                        local_24 = fHeliMinHeightAboveWater;
                        iVar7 = FindPlayerVehicle(0xffffffff, 0);
                        if ((iVar7 != 0) && (iVar7 = FindPlayerVehicle(0xffffffff, 0), iVar7->m_nVehicleType == 5)) {
                            local_24 = fSeaplaneMinHeightAboveWater;
                        }
                        if (local_10.z < local_24 + local_14) {
                            local_10.z = local_24 + local_14;
                        }
                    }
                }
                pCoors = FindPlayerCoors(&local_124, 0xffffffff);
                cVar1 = IsLineOfSightClear(pCoors, &local_10, 1, 0, 0, 0, 0, 0, 0);
                if (cVar1 != '\0') {
                    pfVar6 = &FindPlayerCoors(&local_13c, 0xffffffff)->x;
                    local_50.x = *pfVar6 - local_10.x;
                    local_50.y = pfVar6[1] - local_10.y;
                    local_50.z = pfVar6[2] - local_10.z;
                    fVar10 = (double)local_50.Magnitude();
                    fVar9 = (float)fVar10;
                    v40.z = fVar9;
                    if ((fVar9 <= (float)50.0) && (3.0f <= fVar9)) goto LAB_0052cd7e;
                }
            }
            break;
        case 0x11:
            iVar7 = FindPlayerVehicle(0xffffffff, 0);
            if (iVar7 == 0) {
                return false;
            }
            pfVar6 = &FindPlayerCoors(&local_154, 0xffffffff)->x;
            local_10.x = *pfVar6;
            local_10.y = pfVar6[1];
            local_10.z = pfVar6[2];
            pfVar6 = (float*)(intptr_t)FindPlayerSpeed(0xffffffff);
            local_30.x = *pfVar6;
            local_30.y = pfVar6[1];
            local_30.z = 0.0;
            local_30.Normalise();
            fVar10 = (double)GetATanOfXY(local_30.x, local_30.y);
            local_14 = (float)(fVar10 + 3.3161258697509766);
            fVar10 = cos(local_14);
            local_50.x = (float)fVar10;
            v40.z = local_50.x;
            fVar10 = sin(local_14);
            local_50.y = (float)fVar10;
            v40.z = local_50.y;
            local_30.x = local_50.x + local_30.x;
            local_30.y = local_50.y + local_30.y;
            local_30.z = local_30.z + (float)0.0;
            local_30.Normalise();
            local_20.z = (float)25.0;
            local_20.x = local_30.x * local_20.z;
            local_20.y = local_30.y * local_20.z;
            local_20.z = local_20.z * local_30.z;
            local_10.x = local_20.x + local_10.x;
            local_10.y = local_20.y + local_10.y;
            local_10.z = local_20.z + local_10.z;
            pCoors = FindPlayerCoors(&local_16c, 0xffffffff);
            local_10.z = pCoors->z - (float)1.0;
            local_31 = '\0';
            fVar10 = (double)FindRoofZFor3DCoord(local_10.x, local_10.y, local_10.z, (bool*)(&local_31));
            local_24 = (float)fVar10;
            if (local_31 == '\x01') {
                local_10.z = local_24 + (float)0.5;
            } else {
                cVar1 = (int)GetWaterLevelNoWaves(local_10.x, local_10.y, local_10.z, (&local_24), (float*)0, (float*)0);
                if (cVar1 != '\0') {
                    local_14 = fHeliMinHeightAboveWater;
                    iVar7 = FindPlayerVehicle(0xffffffff, 0);
                    if ((iVar7 != 0) && (iVar7 = FindPlayerVehicle(0xffffffff, 0), iVar7->m_nVehicleType == 5)) {
                        local_14 = fSeaplaneMinHeightAboveWater;
                    }
                    if (local_10.z < local_14 + local_24) {
                        local_10.z = local_14 + local_24;
                    }
                }
            }
            pCoors = FindPlayerCoors(&local_184, 0xffffffff);
            cVar1 = IsLineOfSightClear(pCoors, &local_10, 1, 0, 0, 0, 0, 0, 0);
            if (cVar1 == '\0') {
                return false;
            }
            pfVar6 = &FindPlayerCoors(&local_19c, 0xffffffff)->x;
            v40.x = *pfVar6 - local_10.x;
            local_20.y = pfVar6[1] - local_10.y;
            local_20.z = pfVar6[2] - local_10.z;
            v40.z = local_20.z;
            v40.y = local_20.y;
            local_20.x = v40.x;
            pfVar6 = &FindPlayerCoors(&local_1b4, 0xffffffff)->x;
            local_60 = *pfVar6 - local_10.x;
            v40.y = pfVar6[1] - local_10.y;
            v40.x = local_60;
            fVar10 = (double)local_20.Magnitude();
            local_14 = (float)fVar10;
            if ((float)50.0 < local_14) {
                pSpeed = FindPlayerSpeed(0xffffffff);
                fVar10 = (double)DotProduct(*pSpeed, v40);
                if ((double)0 < fVar10) {
                    return false;
                }
            }
            if (local_14 < 2.0f) {
                return false;
            }
            goto LAB_0052d318;
        case 0x12:
            pfVar6 = &FindPlayerCoors(&local_1cc, 0xffffffff)->x;
            local_10.x = *pfVar6;
            local_10.y = pfVar6[1];
            local_10.z = pfVar6[2];
            iVar7 = FindPlayerVehicle(0xffffffff, 0);
            if ((iVar7 == 0) || (iVar7 = FindPlayerVehicle(0xffffffff, 0), iVar7->m_nVehicleType != 5)) {
                local_10.z = local_10.z - (float)23.0;
            } else {
                local_10.z = local_10.z + (float)23.0;
            }
            pfVar6 = (float*)(intptr_t)FindPlayerSpeed(0xffffffff);
            local_30.x = *pfVar6;
            local_30.y = pfVar6[1];
            local_30.z = pfVar6[2];
            fVar10 = (double)GetATanOfXY(local_30.x, local_30.y);
            local_14 = (float)(fVar10 + 2.5307273864746094);
            fVar10 = cos(local_14);
            local_24 = (float)fVar10;
            fVar10 = sin(local_14);
            local_14 = (float)fVar10;
            local_30.x = local_24 + local_30.x;
            local_30.y = local_14 + local_30.y;
            local_30.z = 0.0;
            local_30.Normalise();
            local_20.z = (float)15.0;
            local_20.x = local_30.x * local_20.z;
            local_41 = 0;
            local_20.y = local_30.y * local_20.z;
            local_20.z = local_20.z * local_30.z;
            local_10.x = local_20.x + local_10.x;
            local_10.y = local_20.y + local_10.y;
            local_10.z = local_20.z + local_10.z;
            fVar10 = (double)GroundZ(local_10.x, local_10.y, local_10.z, (bool*)(&local_41), (CEntity**)0);
            local_54 = (float)fVar10;
            if (local_54 == 1.0) {
                if (local_54 <= local_10.z) {
                LAB_0052d287:
                    fVar9 = local_10.z;
                } else {
                    fVar9 = local_54 + (float)0.5;
                }
            } else {
                cVar1 = (int)GetWaterLevelNoWaves(local_10.x, local_10.y, local_10.z, (&local_54), (float*)0, (float*)0);
                fVar9 = local_10.z;
                if (cVar1 != '\0') {
                    local_24 = fHeliMinHeightAboveWater;
                    iVar7 = FindPlayerVehicle(0xffffffff, 0);
                    if ((iVar7 != 0) && (iVar7 = FindPlayerVehicle(0xffffffff, 0), iVar7->m_nVehicleType == 5)) {
                        local_24 = fSeaplaneMinHeightAboveWater;
                    }
                    fVar9 = local_24 + local_54;
                    if (local_24 + local_54 <= local_10.z) goto LAB_0052d287;
                }
            }
            local_10.z = fVar9;
            pCoors = FindPlayerCoors(&local_1e4, 0xffffffff);
            cVar1 = IsLineOfSightClear(pCoors, &local_10, 1, 0, 0, 0, 0, 0, 0);
            if (cVar1 != '\0') {
                pfVar6 = &FindPlayerCoors(&local_1fc, 0xffffffff)->x;
                local_50.x = *pfVar6 - local_10.x;
                local_50.y = pfVar6[1] - local_10.y;
                local_50.z = pfVar6[2] - local_10.z;
                fVar10 = (double)local_50.Magnitude();
                fVar9 = (float)fVar10;
                v40.z = fVar9;
                if ((fVar9 <= (float)57.0) && (1.0 <= fVar9)) {
                LAB_0052d318:
                    local_50.x = 0.0;
                    local_50.y = 0.0;
                    local_50.z = 0.0;
                    ((CCamera*)((intptr_t)this))->SetCamPositionForFixedMode(&local_10.x, &local_50.x);
                    uVar13 = 2;
                    uVar12 = 2;
                    uVar11 = 0xf;
                    pEnt = FindPlayerEntity(0xffffffff);
                    ((CCamera*)((intptr_t)this))->TakeControl(pEnt, 0xf, 2, 2);
                    cVar1 = CameraObscuredByWaterLevel();
                    return cVar1 == '\0';
                }
            }
            break;
        case 0x13:
            pfVar6 = &FindPlayerCoors(&local_214, 0xffffffff)->x;
            local_10.x = *pfVar6;
            local_10.y = pfVar6[1];
            local_10.z = pfVar6[2];
            iVar7 = FindPlayerVehicle(0xffffffff, 0);
            if ((iVar7 == 0) || (iVar7 = FindPlayerVehicle(0xffffffff, 0), iVar7->m_nVehicleType != 5)) {
                local_10.z = local_10.z - (float)1.0;
            } else {
                local_10.z = local_10.z + (float)4.0;
            }
            pfVar6 = (float*)(intptr_t)FindPlayerSpeed(0xffffffff);
            local_30.x = *pfVar6;
            local_30.y = pfVar6[1];
            local_30.z = pfVar6[2];
            fVar10 = (double)GetATanOfXY(local_30.x, local_30.y);
            local_14 = (float)(fVar10 + 0.4886922240257263);
            fVar10 = cos(local_14);
            local_24 = (float)fVar10;
            fVar10 = sin(local_14);
            local_14 = (float)fVar10;
            local_30.x = local_24 + local_30.x;
            local_30.y = local_14 + local_30.y;
            local_30.z = 0.0;
            local_30.Normalise();
            local_20.z = (float)12.5;
            local_20.x = local_30.x * local_20.z;
            local_41 = 0;
            local_20.y = local_30.y * local_20.z;
            local_20.z = local_20.z * local_30.z;
            local_10.x = local_20.x + local_10.x;
            local_10.y = local_20.y + local_10.y;
            local_10.z = local_20.z + local_10.z;
            fVar10 = (double)GroundZ(local_10.x, local_10.y, local_10.z, (bool*)(&local_41), (CEntity**)0);
            local_54 = (float)fVar10;
            if (local_54 == 1.0) {
                if (local_54 <= local_10.z) {
                LAB_0052d52f:
                    fVar9 = local_10.z;
                } else {
                    fVar9 = local_54 + (float)0.5;
                }
            } else {
                cVar1 = (int)GetWaterLevelNoWaves(local_10.x, local_10.y, local_10.z, (&local_54), (float*)0, (float*)0);
                fVar9 = local_10.z;
                if (cVar1 != '\0') {
                    local_24 = fHeliMinHeightAboveWater;
                    iVar7 = FindPlayerVehicle(0xffffffff, 0);
                    if ((iVar7 != 0) && (iVar7 = FindPlayerVehicle(0xffffffff, 0), iVar7->m_nVehicleType == 5)) {
                        local_24 = fSeaplaneMinHeightAboveWater;
                    }
                    fVar9 = local_24 + local_54;
                    if (local_24 + local_54 <= local_10.z) goto LAB_0052d52f;
                }
            }
            local_10.z = fVar9;
            pCoors = FindPlayerCoors(&local_22c, 0xffffffff);
            cVar1 = IsLineOfSightClear(pCoors, &local_10, 1, 0, 0, 0, 0, 0, 0);
            if (cVar1 == '\0') {
                return false;
            }
            pfVar6 = &FindPlayerCoors(&local_244, 0xffffffff)->x;
            v40.x = *pfVar6 - local_10.x;
            local_20.y = pfVar6[1] - local_10.y;
            local_20.z = pfVar6[2] - local_10.z;
            v40.z = local_20.z;
            v40.y = local_20.y;
            local_20.x = v40.x;
            fVar10 = (double)local_20.Magnitude();
            local_14 = (float)fVar10;
            if (36.0f < local_14) {
                return false;
            }
            if (local_14 < 2.0f) {
                return false;
            }
            goto LAB_0052d318;
        case 0x14:
            cVar1 = ((CCam*)(intptr_t)((intptr_t)this + (unsigned int)this->m_nActiveCam * 0x238 + 0x174))->Process_DW_HeliChaseCam(1);
            if (cVar1 == '\0') {
                return false;
            }
            uVar8 = 0x38;
            goto LAB_0052be62;
        case 0x15:
            cVar1 = ((CCam*)(intptr_t)((intptr_t)this + (unsigned int)this->m_nActiveCam * 0x238 + 0x174))->Process_DW_CamManCam(1);
            if (cVar1 != '\0') {
                uVar8 = 0x39;
                goto LAB_0052be62;
            }
            break;
        case 0x16:
            cVar1 = ((CCam*)(intptr_t)((intptr_t)this + (unsigned int)this->m_nActiveCam * 0x238 + 0x174))->Process_DW_BirdyCam(1);
            if (cVar1 != '\0') {
                uVar8 = 0x3a;
                goto LAB_0052be62;
            }
            break;
        case 0x17:
            cVar1 = ((CCam*)(intptr_t)((intptr_t)this + (unsigned int)this->m_nActiveCam * 0x238 + 0x174))->Process_DW_PlaneSpotterCam(1);
            if (cVar1 != '\0') {
                uVar8 = 0x3b;
                goto LAB_0052be62;
            }
            break;
        case 0x18:
        case 0x19:
            gCamera.m_bUseNearClipScript = 0;
            return false;
        case 0x1a:
            cVar1 = ((CCam*)(intptr_t)((intptr_t)this + (unsigned int)this->m_nActiveCam * 0x238 + 0x174))->Process_DW_PlaneCam1(1);
            if (cVar1 != '\0') {
                uVar8 = 0x3e;
                goto LAB_0052be62;
            }
            break;
        case 0x1b:
            cVar1 = ((CCam*)(intptr_t)((intptr_t)this + (unsigned int)this->m_nActiveCam * 0x238 + 0x174))->Process_DW_PlaneCam2(1);
            if (cVar1 != '\0') {
                uVar8 = 0x3f;
                goto LAB_0052be62;
            }
            break;
        case 0x1c:
            cVar1 = ((CCam*)(intptr_t)((intptr_t)this + (unsigned int)this->m_nActiveCam * 0x238 + 0x174))->Process_DW_PlaneCam3(1);
            if (cVar1 != '\0') {
                uVar8 = 0x40;
                goto LAB_0052be62;
            }
            break;
        case 0x1d:
            uVar13 = 2;
            uVar12 = 2;
            uVar11 = 0x12;
            pEnt = FindPlayerEntity(0xffffffff);
            ((CCamera*)((intptr_t)this))->TakeControl(pEnt, 0x12, 2, 2);
            return true;
    }
    return false;
}

// pulls the camera position a towards the target b when a sphere swept from b to a hits (0x527c60);
// the kept fraction 0x93f200 eases back towards 1 once a moves; radius from the record at 0xbfc444
// and (hour >= 10?) the vehicle 0xc100b0's size; true on a hit
// 0x52d7c0
bool CCamera::CameraColDetAndReact(CVector* a, CVector* b) {
    static int DIST_LOWEST_Z_STORED; // 0xbfd468 model the bottom below was computed for
    static float DIST_LOWEST_Z; // 0xbfd464 lowest (centre z - radius) of its col spheres
    static float gBikeNearClip = 0.05f; // 0x93f544
    static float gCollisionTriggerForNearerClipOnBikes = 0.5f; // 0x93f548
    static float gMaxAmountToZoomOutCurDistTForCamCollision = 0.05f; // 0x93f54c
    static float gSpeedToConsiderZoomOut = 0.01f; // 0x93f550
    static float gNearestDistToBikeAllowed = 0.05f; // 0x93f554
    static float minDistAllowedToPlayer2 = 0.18f; // 0x93f558
    static float minDistAllowedToPlayer = 0.3f; // 0x93f55c
    static float gThinnestCollisionRadiusAllowed = 0.65f; // 0x93f560

    CVector d = CVector(a->x - b->x, a->y - b->y, a->z - b->z);
    bool hit = false;
    float frac = d.x * d.x + d.y * d.y + d.z * d.z;
    frac = sqrt(frac);
    float r = frac * gRadiusScalarForLengthToVehicle * gpCamColVars->camRad;
    if (gCurCamColVars >= 10) {
        CEntity* v = gIgnoredEntity;
        if (v) {
            float s;
            if (((char)v->m_typeStatus & 7) == 2 && ((CVehicle*)v)->m_nVehicleSubType == 0) {
                if (v->m_modelIndex != DIST_LOWEST_Z_STORED) {
                    CColModel* col = v->GetColModel();
                    DIST_LOWEST_Z = 100.0f;
                    CColData* cd = col->m_pColData;
                    if (cd) {
                        int n = cd->m_nNumSpheres;
                        CColSphere* sp = cd->m_pSpheres; // 0x14-byte spheres: centre, radius
                        for (int i = 0; i < n; i++)
                            if (DIST_LOWEST_Z > sp[i].m_center.z - sp[i].m_radius)
                                DIST_LOWEST_Z = sp[i].m_center.z - sp[i].m_radius;
                    }
                    DIST_LOWEST_Z_STORED = v->m_modelIndex;
                }
                CPlaceable* p = (CPlaceable*)v;
                if (!p->m_matrix) {
                    p->AllocateMatrix();
                    p->m_placement.UpdateMatrix(p->m_matrix);
                }
                CMatrix* m = p->m_matrix;
                CVector* pos = m ? &m->pos : (CVector*)&p->m_placement;
                CVector e = CVector(b->x - pos->x, b->y - pos->y, b->z - pos->z);
                s = m->at.y * e.y + m->at.x * e.x + m->at.z * e.z;
                s = s - DIST_LOWEST_Z;
                if (s < 0.2f)
                    s = 0.2f;
            } else {
                CColModel* bb = gModelInfos[v->m_modelIndex]->m_pColModel; // col model: min, max
                float hx = (float)((bb->m_vecMax.x - bb->m_vecMin.x) * 0.5);
                float hy = (float)((bb->m_vecMax.y - bb->m_vecMin.y) * 0.5);
                float hz = (float)((bb->m_vecMax.z - bb->m_vecMin.z) * 0.5);
                s = hy > hx ? hx : hy;
                if (!(hz > s))
                    s = hz;
            }
            if (s > gpCamColVars->maxCamRad) {
                if (r > gpCamColVars->maxCamRad)
                    r = gpCamColVars->maxCamRad;
            } else if (r > s)
                r = s;
        }
    }
    if (gpCamColVars->maxCamRad < r)
        r = gpCamColVars->maxCamRad;
    if (gThinnestCollisionRadiusAllowed > r)
        r = gThinnestCollisionRadiusAllowed;
    float p = gpCamColVars->camMinDist;
    if (gCurCamColVars <= 9) {
        float k = minDistAllowedToPlayer;
        if (gCurCamColVars <= 3)
            k = minDistAllowedToPlayer2;
        CVector e = CVector(a->x - b->x, a->y - b->y, a->z - b->z);
        double kd = k;
        float mag = sqrt(e.x * e.x + e.y * e.y + e.z * e.z);
        p = (float)(kd / mag);
    }
    bool special = false; // the vehicle +0x590 == 9
    if (gCurCamColVars >= 10 && gIgnoredEntity && (gIgnoredEntity->m_typeStatus & 7) == 2 && ((CVehicle*)gIgnoredEntity)->m_nVehicleType == 9) {
        p = gNearestDistToBikeAllowed;
        special = true;
    }
    gLastRadiusUsedInCollisionPreventionOfCamera = r;
    CVector out;
    if (gCamera.ConeCastCollisionResolve(a, b, &out, r, p, &frac)) {
        hit = true;
        if (!(gpCamColVars->distToModClipping < frac))
            RwCameraSetNearClipPlane(gRwCamera, gpCamColVars->clippingDistance);
    }
    float keep;
    if (gCurDistForCam > frac) {
        gCurDistForCam = frac;
        keep = gCurDistForCam;
    } else {
        float cur = gCurDistForCam;
        static CVector gCamPosCached(0.0f, 0.0f, 0.0f); // 0xbfd454
        CVector e = CVector(a->x - gCamPosCached.x, a->y - gCamPosCached.y, a->z - gCamPosCached.z);
        float m2 = e.x * e.x + e.y * e.y + e.z * e.z;
        if (m2 > gSpeedToConsiderZoomOut * gSpeedToConsiderZoomOut) {
            float t = gpCamColVars->speedZoomOut * gTimeStep;
            float inc = t * (frac - cur);
            if (gMaxAmountToZoomOutCurDistTForCamCollision < inc)
                inc = gMaxAmountToZoomOutCurDistTForCamCollision;
            gCurDistForCam = cur + inc;
            keep = gCurDistForCam;
        } else
            keep = cur;
        gCamPosCached = *a;
    }
    if (1.0f < keep) {
        gCurDistForCam = 1.0f;
        keep = gCurDistForCam;
    }
    float nx = d.x * keep + b->x;
    float ny = d.y * keep + b->y;
    float nz = b->z + d.z * keep;
    a->x = nx;
    a->y = ny;
    a->z = nz;
    if (special && gCurDistForCam < gCollisionTriggerForNearerClipOnBikes)
        RwCameraSetNearClipPlane(gRwCamera, gBikeNearClip);
    return hit;
}

// name: Android CCam::LookBehind() (CCam::Process calls it for LOOKING_BEHIND)
// 0x52dde0
unsigned int CCam::LookBehind() {
    static float extraPedLookBackDist = 2.0f; // 0x93f594
    static float gPedLookBackZoomSettings[12] = {0.0f, 1.0f, 1.0f, -1.0f, -1.0f, -1.0f, 0.6f, 0.6f, 0.6f, 0.6f}; // 0x93f564 12 entries: 0x93f564..0x93f594 is the table (the next object of ours starts at 0x93f594, 48 bytes on); the swim code reads it at byte offsets 0 and +12 from 0x93f564, indexes up to gCamera.m_nPedZoom + 8 (gCamera.m_nPedZoom 1..3)

    CCam* param_1 = this;
    CVector* pfVar1;
    float fVar2;
    short sVar3;
    unsigned int uVar4;
    unsigned char bVar5;
    CVector* pfVar6;
    int iVar7;
    CPed* pPed; // the target as a ped (its m_surfaceNormal, Ped.h; its swim task)
    double fVar8;
    float fVar9;        // the swim-branch offset read from the table at 0x93f564
    CEntity* pTarget;   // the camera target (+0x21c), read again in the vehicle block
    CTask* pHoldTask;   // GetTaskHold(0) of the target ped
    CVector local_48;
    float local_3c;
    float local_38;
    float local_34;
    float local_30;
    float local_2c;
    float local_28;
    CVector local_24;
    float local_18;
    float local_14;
    float local_10;
    CEntity* local_c;
    char local_7;
    char local_6;
    char local_5;

    sVar3 = GetMode();
    if (((sVar3 == 0x12) || (sVar3 == 0x16)) || (sVar3 == 3)) {
        local_5 = '\x01';
        if (this->m_pCamTargetEntity->m_type == 2) goto LAB_0052de19;
    }
    local_5 = '\0';
LAB_0052de19:
    local_c = param_1->m_pCamTargetEntity;
    bVar5 = local_c->m_typeStatus & 7;
    local_7 = bVar5 == 3;
    if ((sVar3 != 0x10) || (local_6 = '\x01', bVar5 != 2)) {
        local_6 = '\0';
    }
    if (((local_5 == '\0') && (local_6 == '\0')) && (!(bool)local_7)) {
        return 0;
    }
    if (local_c->m_matrix == 0) {
        pfVar6 = local_c->m_placement.GetPos();
    } else {
        pfVar6 = &local_c->m_matrix->pos;
    }
    local_24.x = pfVar6->x;
    local_24.y = pfVar6->y;
    local_24.z = pfVar6->z;
    if (local_c->m_matrix == 0) {
        pfVar6 = local_c->m_placement.GetPos();
    } else {
        pfVar6 = &local_c->m_matrix->pos;
    }
    local_30 = pfVar6->x - param_1->m_vecSource.x;
    pfVar1 = &param_1->m_vecSource;
    local_2c = pfVar6->y - param_1->m_vecSource.y;
    local_28 = pfVar6->z - param_1->m_vecSource.z;
    param_1->m_vecFront.x = local_30;
    param_1->m_vecFront.y = local_2c;
    param_1->m_vecFront.z = local_28;
    if (local_5 != '\0') {
        local_24.x = gTargetCoordsForLookingBehind.x;
        local_24.y = gTargetCoordsForLookingBehind.y;
        local_24.z = gTargetCoordsForLookingBehind.z;
        m_bLookingBehind = 1;
        local_10 = 15.5f;
        if (sVar3 == 0x12) {
            local_10 = param_1->m_fCaMaxDistance;
        }
        if (local_c->m_matrix == 0) {
            local_c->AllocateMatrix();
            local_c->m_placement.UpdateMatrix(local_c->m_matrix);
        }
        pfVar1->x = local_c->m_matrix->up.x;
        this->m_vecSource.y = local_c->m_matrix->up.y;
        this->m_vecSource.z = local_c->m_matrix->up.z;
        param_1->m_vecSource.z = param_1->m_vecSource.z + (float)0.20000000298023224;
        local_30 = local_10 * pfVar1->x;
        local_2c = param_1->m_vecSource.y * local_10;
        local_28 = local_10 * param_1->m_vecSource.z;
        local_3c = local_24.x + local_30;
        pfVar1->x = local_3c;
        local_38 = local_24.y + local_2c;
        local_48.x = local_24.x;
        gIgnoredEntity = this->m_pCamTargetEntity;
        param_1->m_vecSource.y = local_38;
        local_34 = local_28 + local_24.z;
        local_48.y = local_24.y;
        param_1->m_vecSource.z = local_34;
        gCamera.m_nExtraEntitiesCount = 0;
        local_48.z = local_24.z;
        gCamera.CameraVehicleModeSpecialCases(this->m_pCamTargetEntity);
        gCamera.CameraColDetAndReact(pfVar1, &local_48);
        if (this->m_pCamTargetEntity->m_matrix == 0) {
            pfVar6 = this->m_pCamTargetEntity->m_placement.GetPos();
        } else {
            pfVar6 = &this->m_pCamTargetEntity->m_matrix->pos;
        }
        local_3c = pfVar6->x - pfVar1->x;
        local_38 = pfVar6->y - param_1->m_vecSource.y;
        local_34 = pfVar6->z - param_1->m_vecSource.z;
        param_1->m_vecFront.x = local_3c;
        param_1->m_vecFront.y = local_38;
        param_1->m_vecFront.z = local_34;
        param_1->GetVectorsReadyForRW();
        gCamera.ImproveNearClip(this->m_pCamTargetEntity, (CEntity*)((void*)0), pfVar1, &local_48);
        gIgnoredEntity = 0;
    }
    uVar4 = 0.05f;
    if (local_6 != '\0') {
        m_bLookingBehind = 1;
        RwCameraSetNearClipPlane(gRwCamera, uVar4);
        pTarget = param_1->m_pCamTargetEntity;
        if (pTarget->m_matrix == 0) {
            pTarget->AllocateMatrix();
            pTarget->m_placement.UpdateMatrix(pTarget->m_matrix);
        }
        this->m_vecFront = pTarget->m_matrix->up;
        (&param_1->m_vecFront)->Normalise();
        if (((CVehicle*)this->m_pCamTargetEntity)->m_nVehicleType == 5) {
            param_1->m_vecSource.z = param_1->m_vecSource.z - (float)0.5;
        }
        iVar7 = ((CVehicle*)this->m_pCamTargetEntity)->GetVehicleAppearance();
        if (iVar7 == 2) {
            fVar2 = (float)2.299999952316284;
            pfVar1->x = param_1->m_vecFront.x * fVar2 + pfVar1->x;
            param_1->m_vecSource.y =
                param_1->m_vecFront.y * fVar2 + param_1->m_vecSource.y;
            param_1->m_vecSource.z =
                fVar2 * param_1->m_vecFront.z + param_1->m_vecSource.z;
            local_3c = -param_1->m_vecFront.x;
            local_38 = -param_1->m_vecFront.y;
            param_1->m_vecFront.x = local_3c;
            local_34 = -param_1->m_vecFront.z;
            param_1->m_vecFront.y = local_38;
            param_1->m_vecFront.z = local_34;
            param_1->GetVectorsReadyForRW();
        } else {
            iVar7 = ((CVehicle*)this->m_pCamTargetEntity)->GetVehicleAppearance();
            if (iVar7 == 3) {
                pTarget = param_1->m_pCamTargetEntity;
                if (pTarget->m_matrix == 0) {
                    pTarget->AllocateMatrix();
                    pTarget->m_placement.UpdateMatrix(pTarget->m_matrix);
                }
                local_34 = (float)-1.0;
                local_3c = pTarget->m_matrix->at.x * local_34;
                local_38 = pTarget->m_matrix->at.y * local_34;
                local_34 = local_34 * pTarget->m_matrix->at.z;
                param_1->m_vecFront.x = local_3c;
                param_1->m_vecFront.y = local_38;
                param_1->m_vecFront.z = local_34;
                pTarget = param_1->m_pCamTargetEntity;
                if (pTarget->m_matrix == 0) {
                    pTarget->AllocateMatrix();
                    pTarget->m_placement.UpdateMatrix(pTarget->m_matrix);
                }
                this->m_vecUp = pTarget->m_matrix->up;
                local_34 = (float)0.25;
                local_3c = param_1->m_vecFront.x * local_34;
                local_38 = param_1->m_vecFront.y * local_34;
                local_34 = local_34 * param_1->m_vecFront.z;
                pfVar1->x = local_3c + pfVar1->x;
                param_1->m_vecSource.y = local_38 + param_1->m_vecSource.y;
                param_1->m_vecSource.z = local_34 + param_1->m_vecSource.z;
            } else {
                fVar2 = (float)0.25;
                pfVar1->x = param_1->m_vecFront.x * fVar2 + pfVar1->x;
                param_1->m_vecSource.y =
                    param_1->m_vecFront.y * fVar2 + param_1->m_vecSource.y;
                param_1->m_vecSource.z =
                    fVar2 * param_1->m_vecFront.z + param_1->m_vecSource.z;
                local_3c = -param_1->m_vecFront.x;
                local_38 = -param_1->m_vecFront.y;
                param_1->m_vecFront.x = local_3c;
                pTarget = param_1->m_pCamTargetEntity;
                local_34 = -param_1->m_vecFront.z;
                param_1->m_vecFront.y = local_38;
                param_1->m_vecFront.z = local_34;
                if (pTarget->m_matrix == 0) {
                    pTarget->AllocateMatrix();
                    pTarget->m_placement.UpdateMatrix(pTarget->m_matrix);
                }
                this->m_vecUp = pTarget->m_matrix->at;
            }
        }
    }
    if (local_7 != '\0') {
        fVar8 = cos(param_1->m_fHorizontalAngle);
        local_10 = (float)fVar8;
        local_3c = -local_10;
        fVar8 = sin(param_1->m_fHorizontalAngle);
        local_38 = -(float)fVar8;
        pfVar1->x = local_3c;
        pPed = (CPed*)this->m_pCamTargetEntity;
        local_34 = 0.0;
        param_1->m_vecSource.y = local_38;
        this->m_vecSource.z = 0.0f;
        local_10 = param_1->m_vecSource.z -
                   (pPed->m_surfaceNormal.z * param_1->m_vecSource.z +
                    pPed->m_surfaceNormal.x * pfVar1->x +
                    pPed->m_surfaceNormal.y * param_1->m_vecSource.y);
        param_1->m_vecSource.z = local_10 + (float)0.30000001192092896;
        pfVar1->Normalise();
        local_34 = extraPedLookBackDist + gCamera.m_fPedZoomSmoothed;
        if (local_34 < (float)0.6000000238418579) {
            local_34 = (float)0.6000000238418579;
        }
        local_3c = local_34 * pfVar1->x;
        local_38 = param_1->m_vecSource.y * local_34;
        local_34 = local_34 * param_1->m_vecSource.z;
        local_30 = local_3c + local_24.x;
        pfVar1->x = local_30;
        local_2c = local_38 + local_24.y;
        param_1->m_vecSource.y = local_2c;
        local_28 = local_34 + local_24.z;
        param_1->m_vecSource.z = local_28;
        iVar7 = gCamera.m_nPedZoom * 4;
        local_10 = (float)(iVar7 + -4);
        local_14 = gPedLookBackZoomSettings[gCamera.m_nPedZoom + 8]; // 0x93f584 + 4k, as an element of the float table
        local_18 = gPedLookBackZoomSettings[gCamera.m_nPedZoom + 5]; // 0x93f578 + 4k
        if (pPed->m_intelligence->GetTaskSwim() != 0) {
            fVar2 = gPedLookBackZoomSettings[(int)local_10 / 4 + 3];
            fVar9 = gPedLookBackZoomSettings[(int)local_10 / 4];
            local_30 = fVar2 * (local_24.x - pfVar1->x);
            local_2c = (local_24.y - param_1->m_vecSource.y) * fVar2;
            local_28 = fVar2 * (local_24.z - param_1->m_vecSource.z);
            local_3c = local_30 + local_24.x;
            pfVar1->x = local_3c;
            local_38 = local_24.y + local_2c;
            param_1->m_vecSource.y = local_38;
            local_34 = local_28 + local_24.z;
            param_1->m_vecSource.z = local_34;
            param_1->m_vecSource.z = param_1->m_vecSource.z + fVar9;
            local_10 = fVar2;
        }
        param_1->m_vecSource.z = param_1->m_vecSource.z + local_14;
        local_24.z = local_24.z + local_18;
        gCamera.HandleCameraMotionForDucking(this->m_pCamTargetEntity, pfVar1, &local_24, 0);
        gCamera.m_nExtraEntitiesCount = 0;
        if (((this->m_pCamTargetEntity != 0) && (pHoldTask = ((CPed*)this->m_pCamTargetEntity)->m_intelligence->GetTaskHold(0), pHoldTask != 0)) &&
            (((CTaskSimpleHoldEntity*)pHoldTask)->m_pEntityToHold != 0)) {
            gCamera.m_pExtraEntity[gCamera.m_nExtraEntitiesCount] = ((CTaskSimpleHoldEntity*)pHoldTask)->m_pEntityToHold;
            gCamera.m_nExtraEntitiesCount = gCamera.m_nExtraEntitiesCount + 1;
        }
        gCamCollideWithVehicles = 1;
        gCamCollideWithObjects = 1;
        gCamCollideWithPeds = 1;
        gCamera.CameraColDetAndReact(pfVar1, &local_24);
        local_3c = local_24.x - pfVar1->x;
        local_38 = local_24.y - param_1->m_vecSource.y;
        local_34 = local_24.z - param_1->m_vecSource.z;
        param_1->m_vecFront.x = local_3c;
        param_1->m_vecFront.y = local_38;
        param_1->m_vecFront.z = local_34;
        param_1->GetVectorsReadyForRW();
        gCamera.ImproveNearClip((CEntity*)((void*)0), this->m_pCamTargetEntity, pfVar1, &local_24);
        if (gCamera.m_nPedZoom == 1) {
            if ((float)0.05000000074505806 < gRwCamera->nearPlane) {
                RwCameraSetNearClipPlane(gRwCamera, 0.05f);
            }
        }
    }
    return 1;
}

// name: Android CCam::LookRight(bool bIsRight) (LookLeft = LookRight(false))
// 0x52e610
unsigned char CCam::LookRight(char param_2) {
    CCam* param_1 = this;
    float _param_2 = 0.0f;
    short sVar2;
    float fVar3;
    bool bVar4;
    unsigned char bVar5;
    char cVar6;
    float* pfVar7;
    int iVar8;
    CEntity* pEnt;
    CMatrix* pMat;
    float* pfVar9;
    double fVar10;
    CVector local_38;
    CVector local_2c;
    CVector local_20;
    float local_14;
    float local_10;
    float* local_c;
    float fCaDist; // the draft's float that held the max distance's bits in local_c
    char local_5;

    fVar3 = -1.0f;
    sVar2 = GetMode();
    if (((sVar2 == 0x12) || (sVar2 == 0x16)) || (sVar2 == 3)) {
        local_5 = '\x01';
        if (this->m_pCamTargetEntity->m_type == 2) goto LAB_0052e64a;
    }
    local_5 = '\0';
LAB_0052e64a:
    pEnt = this->m_pCamTargetEntity;
    bVar5 = pEnt->m_typeStatus & 7;
    if ((sVar2 == 0x10) && (bVar5 == 2)) {
        bVar4 = true;
    } else {
        bVar4 = false;
    }
    local_14 = 1.0;
    if (param_2 == '\0') {
        m_bLookingLeft = 1;
        local_14 = fVar3;
    } else {
        m_bLookingRight = 1;
    }
    if (local_5 == '\0') {
        if (bVar4) {
            if (param_2 == '\0') {
                m_bLookingLeft = 1;
            } else {
                m_bLookingRight = 1;
            }
            RwCameraSetNearClipPlane(gRwCamera, gLookSideNearClip);
            if (((CVehicle*)this->m_pCamTargetEntity)->m_nVehicleType == 5) {
                if (((CVehicle*)this->m_pCamTargetEntity)->m_driver == 0) {
                    param_1->m_vecSource.z = param_1->m_vecSource.z - (float)0.5;
                } else {
                    local_20.x = 0.0;
                    local_20.y = 0.0;
                    local_20.z = 0.0;
                    ((CVehicle*)this->m_pCamTargetEntity)->m_driver->SetPositionInVehicle();
                    ((CEntity*)((CVehicle*)this->m_pCamTargetEntity)->m_driver)->UpdateRW();
                    ((CEntity*)((CVehicle*)this->m_pCamTargetEntity)->m_driver)->UpdateRwFrame();
                    ((CEntity*)((CVehicle*)this->m_pCamTargetEntity)->m_driver)->UpdateRpHAnim();
                    ((CVehicle*)this->m_pCamTargetEntity)->m_driver->GetBonePosition(&local_20, 4, 1);
                    pMat = this->m_pCamTargetEntity->GetMatrix();
                    if (param_2 == '\0') {
                        local_2c.x = BOAT_1STPERSON_R_OFFSETX * pMat->right.x;
                        local_2c.z = BOAT_1STPERSON_R_OFFSETX;
                    } else {
                        local_2c.x = BOAT_1STPERSON_L_OFFSETX * pMat->right.x;
                        local_2c.z = BOAT_1STPERSON_L_OFFSETX;
                    }
                    local_2c.y = pMat->right.y * local_2c.z;
                    local_2c.z = local_2c.z * pMat->right.z;
                    local_20.x = local_2c.x + local_20.x;
                    local_20.y = local_2c.y + local_20.y;
                    local_20.z = local_2c.z + local_20.z;
                    pMat = this->m_pCamTargetEntity->GetMatrix();
                    local_2c.x = BOAT_1STPERSON_LR_OFFSETZ * pMat->at.x;
                    local_2c.y = pMat->at.y * BOAT_1STPERSON_LR_OFFSETZ;
                    local_2c.z = BOAT_1STPERSON_LR_OFFSETZ * pMat->at.z;
                    local_20.x = local_2c.x + local_20.x;
                    param_1->m_vecSource.x = local_20.x;
                    local_20.y = local_2c.y + local_20.y;
                    param_1->m_vecSource.y = local_20.y;
                    local_20.z = local_2c.z + local_20.z;
                    param_1->m_vecSource.z = local_20.z;
                }
            }
            pEnt = this->m_pCamTargetEntity;
            if (((CVehicle*)pEnt)->m_nVehicleType != 9) {
                if (pEnt->m_matrix == 0) {
                    pEnt->AllocateMatrix();
                    pEnt->m_placement.UpdateMatrix(pEnt->m_matrix);
                }
                pMat = pEnt->m_matrix;
                local_2c.z = (float)0.3499999940395355;
                local_2c.x = pMat->right.x * local_2c.z;
                local_2c.y = pMat->right.y * local_2c.z;
                local_2c.z = local_2c.z * pMat->right.z;
                param_1->m_vecSource.x = param_1->m_vecSource.x - local_2c.x;
                param_1->m_vecSource.y = param_1->m_vecSource.y - local_2c.y;
                param_1->m_vecSource.z = param_1->m_vecSource.z - local_2c.z;
            }
            pEnt = this->m_pCamTargetEntity;
            if (pEnt->m_matrix == 0) {
                pEnt->AllocateMatrix();
                pEnt->m_placement.UpdateMatrix(pEnt->m_matrix);
            }
            pMat = pEnt->m_matrix;
            this->m_vecUp.x = pMat->at.x;
            this->m_vecUp.y = pMat->at.y;
            this->m_vecUp.z = pMat->at.z;
            local_2c.Normalise();
            pEnt = this->m_pCamTargetEntity;
            if (pEnt->m_matrix == 0) {
                pEnt->AllocateMatrix();
                pEnt->m_placement.UpdateMatrix(pEnt->m_matrix);
            }
            pMat = pEnt->m_matrix;
            pfVar7 = &param_1->m_vecFront.x;
            *pfVar7 = pMat->up.x;
            this->m_vecFront.y = pMat->up.y;
            this->m_vecFront.z = pMat->up.z;
            (&param_1->m_vecUp)->Normalise();
            if (param_2 == '\0') {
                pfVar9 = (float*)(intptr_t)(&(local_38 = CrossProduct(*((const CVector*)(&param_1->m_vecUp)), *((const CVector*)pfVar7))));
                *pfVar7 = *pfVar9;
                param_1->m_vecFront.y = pfVar9[1];
                param_1->m_vecFront.z = pfVar9[2];
            } else {
                pfVar9 = (float*)(intptr_t)(&(local_38 = CrossProduct(*((const CVector*)pfVar7), *((const CVector*)(&param_1->m_vecUp)))));
                *pfVar7 = *pfVar9;
                param_1->m_vecFront.y = pfVar9[1];
                param_1->m_vecFront.z = pfVar9[2];
            }
            (&param_1->m_vecFront)->Normalise();
            iVar8 = ((CVehicle*)this->m_pCamTargetEntity)->GetVehicleAppearance();
            if (iVar8 == 2) {
                fVar3 = (float)1.4500000476837158;
                param_1->m_vecSource.x = param_1->m_vecSource.x - *pfVar7 * fVar3;
                param_1->m_vecSource.y =
                    param_1->m_vecSource.y - param_1->m_vecFront.y * fVar3;
                param_1->m_vecSource.z =
                    param_1->m_vecSource.z - fVar3 * param_1->m_vecFront.z;
            }
        } else if (bVar5 != 3) {
            return 0;
        }
        return 1;
    }
    if (pEnt->m_matrix == 0) {
        pfVar7 = &pEnt->m_placement.x;
    } else {
        pfVar7 = &pEnt->m_matrix->pos.x;
    }
    fVar3 = *pfVar7;
    local_20.y = pfVar7[1];
    local_20.z = pfVar7[2];
    local_20.x = fVar3;
    if (sVar2 == 0x12) {
        fCaDist = this->m_fCaMaxDistance;
    } else {
        fCaDist = 9.0f;
        if (sVar2 == 0x16) {
            local_10 = 0.0;
            cVar6 = (int)((CCam*)((intptr_t)this))->GetBoatLook_L_R_HeightOffset((&local_10));
            if ((cVar6 != '\0') && (cVar6 = Cam1stPersonForPlayer(), cVar6 == '\0')) {
                param_1->m_vecSource.z = local_20.z + local_10;
            }
        }
    }
    pEnt = this->m_pCamTargetEntity;
    if (pEnt->m_matrix == 0) {
        pEnt->AllocateMatrix();
        pEnt->m_placement.UpdateMatrix(pEnt->m_matrix);
    }
    pMat = pEnt->m_matrix;
    local_2c.x = pMat->up.x;
    local_2c.y = pMat->up.y;
    local_2c.z = pMat->up.z;
    {
        CVector v_ = CVector(local_2c.x, local_2c.y, local_2c.z);
        v_.Normalise();
        local_2c.x = v_.x;
        local_2c.y = v_.y;
        local_2c.z = v_.z;
    } // Normalise on the three floats (asm: the local vector at ebp-0x28)
    fVar10 = (double)GetATanOfXY(local_2c.x, local_2c.y);
    local_10 = (float)fVar10;
    pfVar7 = &param_1->m_vecSource.x;
    local_14 = local_10 + local_14 * (float)1.5707963705062866;
    fVar10 = cos(local_14);
    local_10 = (float)fVar10;
    *pfVar7 = local_10 * fCaDist + local_20.x;
    fVar10 = sin(local_14);
    local_14 = (float)fVar10;
    param_1->m_vecSource.y = local_14 * fCaDist + local_20.y;
    local_c = (float*)(intptr_t)this->m_pCamTargetEntity->GetColModel();
    local_14 = param_1->m_vecSource.z;
    gIgnoredEntity = this->m_pCamTargetEntity;
    local_38.y = local_20.y;
    gCamera.m_nExtraEntitiesCount = 0;
    local_38.z = local_20.z;
    local_38.x = fVar3;
    gCamera.CameraVehicleModeSpecialCases(this->m_pCamTargetEntity);
    gCamera.CameraColDetAndReact((CVector*)((void*)pfVar7), &local_38);
    gIgnoredEntity = 0;
    pEnt = this->m_pCamTargetEntity;
    if (pEnt->m_matrix == 0) {
        pfVar9 = &pEnt->m_placement.x;
    } else {
        pfVar9 = &pEnt->m_matrix->pos.x;
    }
    local_20.x = *pfVar9;
    local_20.y = pfVar9[1];
    local_20.z = pfVar9[2];
    if (param_2 == '\0') {
        if (pEnt->m_matrix == 0) {
            pEnt->AllocateMatrix();
            pEnt->m_placement.UpdateMatrix(pEnt->m_matrix);
        }
        fVar3 = pEnt->m_matrix->right.z * local_c[3];
    } else {
        if (pEnt->m_matrix == 0) {
            pEnt->AllocateMatrix();
            pEnt->m_placement.UpdateMatrix(pEnt->m_matrix);
        }
        fVar3 = pEnt->m_matrix->right.z * *local_c;
    }
    local_20.z = fVar3 + local_20.z;
    pEnt = this->m_pCamTargetEntity;
    if (pEnt->m_matrix == 0) {
        pEnt->AllocateMatrix();
        pEnt->m_placement.UpdateMatrix(pEnt->m_matrix);
    }
    local_20.z = pEnt->m_matrix->at.z * local_c[5] + local_20.z;
    _param_2 = local_20.z;
    if (local_20.z < param_1->m_vecTargetCoorsForFudgeInter.z) {
        _param_2 = param_1->m_vecTargetCoorsForFudgeInter.z;
    }
    fVar3 = local_14;
    if (_param_2 + (float)0.1f <= local_14) {
        if (local_20.z < param_1->m_vecTargetCoorsForFudgeInter.z) {
            local_20.z = param_1->m_vecTargetCoorsForFudgeInter.z;
        }
        fVar3 = (float)0.1f + local_20.z;
    }
    if (fVar3 <= param_1->m_vecSource.z) {
        fVar3 = param_1->m_vecSource.z;
    }
    param_1->m_vecSource.z = fVar3;
    pMat = this->m_pCamTargetEntity->m_matrix;
    if (pMat == 0) {
        pfVar9 = &this->m_pCamTargetEntity->m_placement.x;
    } else {
        pfVar9 = &pMat->pos.x;
    }
    local_20.x = *pfVar9 - *pfVar7;
    local_20.y = pfVar9[1] - param_1->m_vecSource.y;
    local_20.z = pfVar9[2] - param_1->m_vecSource.z;
    param_1->m_vecFront.x = local_20.x;
    param_1->m_vecFront.y = local_20.y;
    param_1->m_vecFront.z = local_20.z;
    fVar3 = param_1->m_vecFront.z + (float)1.100000023841858;
    param_1->m_vecFront.z = fVar3;
    if (GetMode() != 0x16) {
        param_1->GetVectorsReadyForRW();
        return 1;
    }
    param_1->m_vecFront.z = fVar3 + (float)1.2000000476837158;
    param_1->GetVectorsReadyForRW();
    return 1;
}

// 0x52ed00
void CCam::Process_AimWeapon(CVector* param_2_v, float, float, float) {
    static float AIMWEAPON_TARGET_SENS = 0.1f; // 0x93eb30
    static float TWEAK_MELEE_TARGETZ = 0.75f; // 0x93f5a8
    static char TEST_POSITION_AIM_CAM_USING_CAM = 1; // 0x93f5ac
    static float FIGHT_AIM_TOWARD_TARGET; // 0xbfd46c
    static float sAimWeaponMeleeLOSCounter; // 0xbfd470
    static float FIGHT_AIM_ANGLE_BETA; // 0xbfd474
    static float FIGHT_AIM_ANGLE_ALPHA; // 0xbfd478
    static float gWeaponTargetPosX; // 0xbfd47c
    static float gWeaponTargetPosY; // 0xbfd480
    static float gWeaponTargetPosZ; // 0xbfd484
    static unsigned int gAimWeaponInitFlags; // 0xbfd488

    float* param_2 = &param_2_v->x;
    float fAimVal; // the float the draft kept in param_2's bits after the vector reads (0x52ed00)
    CCam* param_1 = this;
    float fVar1;
    float fVar2;
    CPed* iVar3;
    CMatrixLink* iVar4;
    float fVar5;
    float fVar6;
    CWeaponInfo* piVar7;
    char cVar8;
    short sVar9;
    int iVar10;
    int iVar11;
    CVector* pPosVec; // the position the draft kept as a byte address in an int (0x52ed00)
    float* pfVar12;
    unsigned int uVar13;
    float* pfVar14;
    float fVar15;
    bool bVar16;
    double fVar17;
    CVector local_64;
    CVector local_58;
    CVector local_4c;
    CVector v40;
    CVector v34;
    float local_28;
    float local_24;
    float local_20;
    float local_1c;
    int local_18;
    float local_14;
    CCamAimRecord* aimRec; // the aim state's record (the draft kept its byte offset in local_14)
    float local_10;
    CWeaponInfo* local_c;
    float local_8;
    CVehicle* pVeh;
    CEntity* pLockOn;
    CPad* pPad;
    CTask* pTaskUseGun;
    CTask* pTaskJetPack;
    CTask* pTaskFighting;
    CMatrixLink* pVehMat;

    if ((gAimWeaponInitFlags & 1) == 0) {
        gAimWeaponInitFlags = gAimWeaponInitFlags | 1;
        gWeaponTargetPosX = 0.0;
        gWeaponTargetPosY = 0.0;
        gWeaponTargetPosZ = 0.0;
    }
    if (this->m_pCamTargetEntity->m_type != 3) {
        return;
    }
    cVar8 = (int)((CPed*)this->m_pCamTargetEntity)->IsPlayer();
    if (cVar8 == '\0') {
        return;
    }
    iVar3 = (CPed*)this->m_pCamTargetEntity;
    pTaskUseGun = ((CPed*)this->m_pCamTargetEntity)->m_intelligence->GetTaskUseGun();
    if (pTaskUseGun == 0) {
        local_c = GetWeaponInfo(iVar3->m_weapons[iVar3->m_currentWeaponSlot].type, 1);
    } else {
        pTaskUseGun = ((CPed*)this->m_pCamTargetEntity)->m_intelligence->GetTaskUseGun();
        local_c = ((CTaskSimpleUseGun*)pTaskUseGun)->weapon_info;
    }
    iVar10 = 0;
    local_18 = 0;
    if ((iVar3->m_nPedFlags & 0x100) == 0) {
        pTaskJetPack = ((CPed*)this->m_pCamTargetEntity)->m_intelligence->GetTaskJetPack();
        if (pTaskJetPack == 0) {
            cVar8 = ((CPed*)this->m_pCamTargetEntity)->m_weapons[((CPed*)this->m_pCamTargetEntity)->m_currentWeaponSlot].IsTypeMelee();
            if (cVar8 != '\0') {
                iVar10 = 3;
                local_18 = iVar10;
            }
        } else {
            iVar10 = 1;
            local_18 = iVar10;
        }
    } else {
        pVeh = iVar3->m_pVehicle;
        if ((pVeh == 0) || (pVeh->m_nVehicleType != 9 && pVeh->m_nVehicleSubType != 2)) {
            iVar10 = 2;
            local_18 = iVar10;
        } else {
            iVar10 = 1;
            local_18 = iVar10;
        }
    }
    local_14 = 70.0f;
    iVar11 = iVar3->m_weapons[iVar3->m_currentWeaponSlot].type;
    fVar1 = AIMWEAPON_RIFLE1_ZOOM;
    if (((iVar11 == 0x1e) || (fVar1 = AIMWEAPON_RIFLE1_ZOOM, iVar11 == 0x1f)) ||
        (fVar1 = AIMWEAPON_RIFLE2_ZOOM, iVar11 == 0x21)) {
        local_14 = fVar1;
    }
    if (gCamera.m_bTransitionState == '\0') {
        if ((m_bResetStatics == '\0') || (iVar11 == 0x21)) {
            local_28 = gTimeStep;
            fVar1 = gTimeStep + param_1->m_fFOV;
            if (local_14 <= fVar1) {
                fVar1 = param_1->m_fFOV - gTimeStep;
                if (fVar1 <= local_14) goto LAB_0052eeb9;
                param_1->m_fFOV = fVar1;
            } else {
                param_1->m_fFOV = fVar1;
            }
        } else {
        LAB_0052eeb9:
            param_1->m_fFOV = local_14;
        }
    }
    if (local_c->fireType == 0) {
        if ((gAimWeaponInitFlags & 2) == 0) {
            gAimWeaponInitFlags = gAimWeaponInitFlags | 2;
            FIGHT_AIM_ANGLE_ALPHA = 3.0f;
        }
        if ((gAimWeaponInitFlags & 4) == 0) {
            gAimWeaponInitFlags = gAimWeaponInitFlags | 4;
            FIGHT_AIM_ANGLE_BETA = 20.0f;
        }
        local_1c = 3.0f;
        local_14 = 20.0f;
        local_10 = 0.0;
        pTaskFighting = ((CPed*)this->m_pCamTargetEntity)->m_intelligence->GetTaskFighting();
        if (((pTaskFighting != 0) && (iVar3->m_nMoveState < 4)) &&
            (pLockOn = iVar3->m_pTargetedObject, pLockOn != 0)) {
            if (sAimWeaponMeleeLOSCounter <= gTimeStep) {
                if (sAimWeaponMeleeLOSCounter < -gTimeStep) {
                    sAimWeaponMeleeLOSCounter = gTimeStep + sAimWeaponMeleeLOSCounter;
                    goto LAB_0052ef54;
                }
                iVar4 = iVar3->m_matrix;
                pfVar12 = &iVar4->pos.x;
                if (iVar4 == 0) {
                    pfVar12 = &iVar3->m_placement.x;
                }
                local_58.y = pfVar12[1] + 0.0;
                local_58.z = pfVar12[2] + (float)0.75;
                local_58.x = *pfVar12 + 0.0;
                v34.x = 0.0f;
                v34.y = 0.0f;
                v34.z = 1.0f; // (the draft's double constant 0.0078125 is these two floats)
                if (iVar4 == 0) {
                    pfVar12 = &iVar3->m_placement.x;
                } else {
                    pfVar12 = &iVar4->pos.x;
                }
                if (pLockOn->m_matrix == 0) {
                    pfVar14 = &pLockOn->m_placement.x;
                } else {
                    pfVar14 = &pLockOn->m_matrix->pos.x;
                }
                local_64.y = pfVar14[1] - pfVar12[1];
                local_64.z = pfVar14[2] - pfVar12[2];
                local_64.x = *pfVar14 - *pfVar12;
                local_28 = local_64.y;
                local_24 = local_64.z;
                *((CVector*)(&v40.x)) = CrossProduct(local_64, *((const CVector*)(&v34.x)));
                fVar17 = (double)((CVector*)(&v40.x))->Magnitude();
                local_20 = (float)fVar17;
                if (local_20 < (float)0.699999988079071) {
                    local_20 = 0.7f;
                }
                local_28 = (float)2.0 / local_20;
                v40.x = local_28 * v40.x;
                local_64.y = v40.y * local_28;
                v40.z = local_28 * v40.z;
                v40.y = local_64.y;
                local_64.x = v40.x + local_58.x;
                local_64.y = local_64.y + local_58.y;
                local_64.z = v40.z + local_58.z;
                cVar8 = (int)IsLineOfSightClear(&local_58, &local_64, 1, 1, 0, 1, 0, 1, 1);
                if (cVar8 == '\0') {
                    sAimWeaponMeleeLOSCounter = -100.0f;
                    goto LAB_0052f0ea;
                }
                sAimWeaponMeleeLOSCounter = 100.0f;
            } else {
                sAimWeaponMeleeLOSCounter = sAimWeaponMeleeLOSCounter - gTimeStep;
            LAB_0052ef54:
                if (0.0 < sAimWeaponMeleeLOSCounter == (sAimWeaponMeleeLOSCounter == 0.0)) goto LAB_0052f0ea;
            }
            local_1c = 0.0;
            local_14 = 70.0f;
            local_10 = 1.0;
        }
    LAB_0052f0ea:
        if (m_bResetStatics == '\0') {
            if (gCamera.m_bTransitionState == '\0') {
                fVar17 = pow(0.96f, gTimeStep);
                local_28 = (float)fVar17;
                fVar1 = 1.0 - local_28;
                FIGHT_AIM_ANGLE_ALPHA = local_1c * fVar1 + FIGHT_AIM_ANGLE_ALPHA * local_28;
                FIGHT_AIM_ANGLE_BETA = local_14 * fVar1 + FIGHT_AIM_ANGLE_BETA * local_28;
                FIGHT_AIM_TOWARD_TARGET = fVar1 * local_10 + FIGHT_AIM_TOWARD_TARGET * local_28;
            }
        } else {
            FIGHT_AIM_ANGLE_ALPHA = local_1c;
            FIGHT_AIM_ANGLE_BETA = local_14;
            FIGHT_AIM_TOWARD_TARGET = 0.0;
        }
        local_8 = (FIGHT_AIM_ANGLE_BETA * (float)3.1415927410125732) / (float)180.0;
        local_1c = ((float)3.1415927410125732 * FIGHT_AIM_ANGLE_ALPHA) / (float)180.0;
    } else {
        local_28 = (param_1->m_fFOV * (float)0.5 * (float)3.1415927410125732) /
                   (float)180.0;
        fVar17 = (double)tan(local_28);
        local_20 = (float)fVar17;
        local_28 = ((CCamera::m_f3rdPersonCHairMultX - (float)0.5) + (CCamera::m_f3rdPersonCHairMultX - (float)0.5)) *
                   local_20;
        fVar17 = (double)atan(local_28);
        local_8 = (float)fVar17;
        local_28 = (1.0 / gAspectRatio) *
                   (((float)0.5 - CCamera::m_f3rdPersonCHairMultY) + ((float)0.5 - CCamera::m_f3rdPersonCHairMultY)) *
                   local_20;
        fVar17 = (double)atan(local_28);
        local_28 = (float)fVar17;
        FIGHT_AIM_TOWARD_TARGET = 0.0;
        local_1c = local_28;
    }
    if (m_bResetStatics != '\0') {
        gCamera.ResetDuckingSystem(iVar3);
        ACQUIRED_FREEAIM_PEDHEADING = -1001.0f;
        m_bRotating = 0;
        m_bCollisionChecksOn = 1;
        this->m_fAlphaSpeed = 0.0f;
        ACQUIRED_FREEAIM_DIRECTION = '\x01';
        this->m_fBetaSpeed = 0.0f;
        ACQUIRED_FREEAIM_INCAR_IDLE_COUNTER = 60000;
        gLastEnterTargetingTime = 0;
        if ((gUseMouse3rdPerson == '\0') || (iVar3->m_pTargetedObject != 0)) {
            this->m_fVerticalAngle = gCamAimRecords[iVar10].alphaDefault;
            if (((iVar3->m_nPedFlags & 0x100) == 0) || (iVar3->m_pVehicle == 0)) {
                if ((iVar3->m_pTargetedObject == 0) &&
                    (param_1->m_fHorizontalAngle =
                         (iVar3->m_fCurrentRotation - (float)1.5707963705062866) + local_8,
                     (iVar3->m_pedFlagBytes[0] & 1) != 0)) {
                    fVar17 = (double)DotProduct(iVar3->m_surfaceNormal, iVar3->m_matrix->up);
                    local_28 = (float)fVar17;
                    local_20 = local_28;
                    if (local_28 < (float)-1.0) {
                        local_20 = -1.0f;
                    }
                    if (local_20 <= (float)1.0) {
                        local_14 = local_28;
                        if (local_28 < (float)-1.0) {
                            local_14 = -1.0f;
                        }
                    } else {
                        local_14 = 1.0;
                    }
                    v34.y = param_1->m_fVerticalAngle;
                    fVar17 = asin(local_14);
                    local_28 = v34.y - (float)fVar17;
                    param_1->m_fVerticalAngle = local_28;
                    if (iVar3->m_weapons[iVar3->m_currentWeaponSlot].type == 0x2a) {
                        param_1->m_fVerticalAngle = local_28 + gExtinguisherAimAngle;
                    }
                }
            } else {
                param_1->m_fHorizontalAngle = (iVar3->m_fCurrentRotation - (float)1.5707963705062866) - local_8;
                pVehMat = iVar3->m_pVehicle->m_matrix;
                local_20 = 1.0;
                if (pVehMat->up.z <= 1.0) {
                    local_20 = pVehMat->up.z;
                }
                local_14 = -1.0f;
                if (((float)-1.0 <= local_20) && (local_14 = 1.0, pVehMat->up.z <= 1.0)) {
                    local_14 = pVehMat->up.z;
                }
                fVar17 = asin(local_14);
                local_28 = (float)fVar17;
                param_1->m_fVerticalAngle = local_28 + param_1->m_fVerticalAngle;
            }
        }
    }
    if (0.0 < gCameraHeadingStepWhenPlayerIsAttached) {
        local_14 = param_1->m_fHorizontalAngle - gCameraHeadingWhenPlayerIsAttached;
        if (local_14 < 0.0) {
            local_14 = local_14 + (float)6.2831854820251465;
        }
        local_28 = (float)6.2831854820251465 - local_14;
        if (local_14 < gCameraHeadingStepWhenPlayerIsAttached) {
            param_1->m_fHorizontalAngle = gCameraHeadingWhenPlayerIsAttached;
            gCameraHeadingStepWhenPlayerIsAttached = 0.0;
        } else if (local_28 < gCameraHeadingStepWhenPlayerIsAttached) {
            param_1->m_fHorizontalAngle = gCameraHeadingWhenPlayerIsAttached;
            gCameraHeadingStepWhenPlayerIsAttached = 0.0;
        } else if (local_14 <= local_28) {
            param_1->m_fHorizontalAngle = param_1->m_fHorizontalAngle - gCameraHeadingStepWhenPlayerIsAttached;
        } else {
            param_1->m_fHorizontalAngle = gCameraHeadingStepWhenPlayerIsAttached + param_1->m_fHorizontalAngle;
        }
    }
    local_4c.x = *param_2;
    local_4c.y = param_2[1];
    local_4c.z = param_2[2];
    local_10 = local_4c.z;
    this->m_pCamTargetEntity->UpdateRpHAnim();
    if ((intptr_t)iVar3->m_matrix == 0) {
        pPosVec = (CVector*)&iVar3->m_placement;
    } else {
        pPosVec = &iVar3->m_matrix->pos;
    }
    aimRec = &gCamAimRecords[iVar10];
    local_64.z = aimRec->height + pPosVec->z + (float)0.5;
    fVar1 = (float)70.0;
    if (param_1->m_fFOV < 70.0f) {
        fVar15 = (fVar1 - param_1->m_fFOV) / (fVar1 - AIMWEAPON_RIFLE1_ZOOM);
        if ((float)1.0 < fVar15) {
            fVar15 = 1.0;
        }
        local_64.z = fVar15 * (float)0.1f + local_64.z;
    }
    local_4c.z = local_64.z;
    local_10 = local_64.z - local_10;
    fAimVal = 0.2f;
    if ((local_c->flags >> 1 & 1) == 0) {
        cVar8 = iVar3->m_playerData->m_pPedClothesDesc->HasVisibleNewHairCut(1);
        if (cVar8 == '\0') {
            fVar1 = (float)70.0;
            goto LAB_0052f5f1;
        }
        fAimVal = 0.3f;
    } else {
    LAB_0052f5f1:
        if (param_1->m_fFOV < 70.0f) {
            fVar1 = (fVar1 - param_1->m_fFOV) / (fVar1 - AIMWEAPON_RIFLE2_ZOOM);
            if ((float)1.0 < fVar1) {
                fVar1 = 1.0;
            }
            fAimVal = fVar1 * (float)0.1f + (float)0.20000000298023224;
        }
    }
    if (TEST_POSITION_AIM_CAM_USING_CAM == '\0') {
        pfVar12 = &iVar3->m_matrix->right.x;
        local_58.x = fAimVal * *pfVar12;
        local_58.y = pfVar12[1] * fAimVal;
        fVar1 = fAimVal * pfVar12[2];
        local_4c.x = local_58.x + local_4c.x;
        local_4c.y = local_58.y + local_4c.y;
        local_58.z = fVar1;
    } else {
        local_58 = CrossProduct(param_1->m_vecFront, param_1->m_vecUp);
        pfVar12 = &iVar3->m_matrix->right.x;
        local_28 = pfVar12[2] * local_58.z + *pfVar12 * local_58.x + pfVar12[1] * local_58.y;
        local_20 = local_28;
        if ((float)1.0 < local_28) {
            local_20 = 1.0;
        }
        if (local_20 < (float)0.0) {
            local_20 = 0.0;
        }
        fVar17 = acos(local_20);
        local_28 = 1.0 - (float)fVar17 / (float)1.5707963705062866;
        fVar15 = local_28 * fAimVal;
        v40.x = fVar15 * local_58.x;
        fVar1 = fVar15 * local_58.z;
        v40.z = fVar1;
        v40.y = local_58.y * fVar15;
        local_4c.x = v40.x + local_4c.x;
        local_4c.y = local_4c.y + local_58.y * fVar15;
    }
    piVar7 = local_c;
    local_4c.z = fVar1 + local_4c.z;
    pLockOn = iVar3->m_pTargetedObject;
    if (pLockOn != 0) {
        v40.x = 0.0f;
        v40.y = 0.0f;
        v40.z = 0.0f;
        if (((pLockOn->m_typeStatus & 7) == 3) && (local_c->fireType != 0)) {
            ((CPed*)((CPed*)this->m_pCamTargetEntity)->m_pTargetedObject)->GetBonePosition((CVector*)(&v40.x), 3, 1);
        } else {
            if (pLockOn->m_matrix == 0) {
                pfVar12 = &pLockOn->m_placement.x;
            } else {
                pfVar12 = &pLockOn->m_matrix->pos.x;
            }
            v40.x = *pfVar12;
            
        }
        if (piVar7->fireType == 0) {
            v40.z = TWEAK_MELEE_TARGETZ * local_10 + v40.z;
        }
        if ((m_bResetStatics == '\0') && (pTaskFighting = ((CPed*)this->m_pCamTargetEntity)->m_intelligence->GetTaskFighting(), pTaskFighting != 0)) {
            fVar17 = pow(0.9f, gTimeStep);
            local_58.z = (float)fVar17;
            fVar1 = 1.0 - local_58.z;
            v34.x = fVar1 * v40.x;
            v34.z = fVar1 * v40.z;
            v34.y = v40.y * fVar1;
            local_58.x = gWeaponTargetPosX * local_58.z;
            local_58.y = gWeaponTargetPosY * local_58.z;
            local_58.z = local_58.z * gWeaponTargetPosZ;
            v40.x = local_58.x + v34.x;
            v40.z = local_58.z + fVar1 * v40.z;
            v40.y = local_58.y + v40.y * fVar1;
        }
        gWeaponTargetPosX = v40.x;
        gWeaponTargetPosY = v40.y;
        gWeaponTargetPosZ = v40.z;
    }
    if (iVar3->m_pTargetedObject == 0) {
        if (((gUseMouse3rdPerson == '\0') || (iVar10 = (pPad = CPad::GetPad(0))->DisablePlayerControls != 0)) ||
            ((intptr_t)CPad::GetPad(0), gMouseCur.x == 0.0 && ((intptr_t)CPad::GetPad(0), gMouseCur.y == 0.0))) {
            sVar9 = CPad::GetPad(0)->AimWeaponLeftRight(iVar3);
            local_28 = (float)-(int)sVar9;
            sVar9 = CPad::GetPad(0)->AimWeaponUpDown(iVar3);
            local_24 = (float)(int)sVar9;
            fVar1 = param_1->m_fFOV / (float)80.0;
            local_1c = gTimeStep *
                       fVar1 * (float)0.0714285746216774 *
                       ABS(local_28) * AIMWEAPON_STICK_SENS * AIMWEAPON_STICK_SENS * local_28;
            local_10 = gTimeStep *
                       fVar1 * (float)0.04285714402794838 *
                       ABS(local_24) * AIMWEAPON_STICK_SENS * AIMWEAPON_STICK_SENS * local_24;
            // the aim smoothing factor: 0.5 when the stick is nearly still, else 0.8 (globals 0x93f5a0 / 0x93f5a4)
            fVar17 = (double)(float)pow((double)((fabs(local_28) < 2.0f && fabs(local_24) < 2.0f) ? gAimSmoothingStill : gAimSmoothingMoving),
                                        (double)gTimeStep);
            fVar1 = (float)fVar17;
            local_1c = local_1c * (1.0 - fVar1) + param_1->m_fBetaSpeed * fVar1;
            param_1->m_fBetaSpeed = local_1c;
            local_10 = param_1->m_fAlphaSpeed * fVar1 + local_10 * (1.0 - fVar1);
            param_1->m_fAlphaSpeed = local_10;
            uVar13 = iVar3->m_nPedFlags >> 8 & 1;
            if (((uVar13 == 0) || (iVar3->m_pVehicle == 0)) ||
                (iVar3->m_pVehicle->m_driver == iVar3)) {
                if (((uVar13 == 0) || (iVar3->m_pVehicle == 0)) ||
                    (iVar3->m_pVehicle->m_driver != iVar3)) goto LAB_0052ffaf;
                if ((local_28 == 0.0) && (local_24 == 0.0)) {
                    iVar10 = CPad::GetPad(0)->GetWeapon(iVar3);
                    if (iVar10 == 0) {
                        iVar10 = (int)GetTimeElapsedInMilliseconds();
                        ACQUIRED_FREEAIM_INCAR_IDLE_COUNTER = ACQUIRED_FREEAIM_INCAR_IDLE_COUNTER + iVar10;
                    }
                } else {
                    ACQUIRED_FREEAIM_INCAR_IDLE_COUNTER = 0;
                }
                if (ACQUIRED_FREEAIM_INCAR_IDLE_COUNTER <= ACQUIRED_FREEAIM_STATIC_LIM_A) {
                    if (ACQUIRED_FREEAIM_INCAR_IDLE_COUNTER <= ACQUIRED_FREEAIM_STATIC_LIM_B) {
                        ACQUIRED_FREEAIM_DIRECTION = '\x01';
                        iVar10 = CPad::GetPad(0)->GetWeapon(iVar3);
                        if (iVar10 != 0) {
                            ACQUIRED_FREEAIM_INCAR_IDLE_COUNTER = 0;
                        }
                        goto LAB_0052ffaf;
                    }
                    fVar1 = (float)1.5707963705062866;
                    ACQUIRED_FREEAIM_PEDHEADING = iVar3->m_fCurrentRotation - fVar1;
                    fVar2 = (ACQUIRED_FREEAIM_PEDHEADING - local_8) - param_1->m_fHorizontalAngle;
                    fVar15 = (float)6.2831854820251465;
                    if (fVar2 <= fVar15) {
                        if (fVar2 < (float)-6.2831854820251465) {
                            fVar2 = fVar2 + fVar15;
                        }
                    } else {
                        fVar2 = fVar2 - fVar15;
                    }
                    if (fVar2 < 0.5235988f) {
                        ACQUIRED_FREEAIM_INCAR_IDLE_COUNTER = ACQUIRED_FREEAIM_STATIC_LIM_A + 1;
                        ACQUIRED_FREEAIM_PEDHEADING = local_8 + ACQUIRED_FREEAIM_PEDHEADING;
                        ACQUIRED_FREEAIM_DIRECTION = '\0';
                        goto LAB_0052ffca;
                    }
                    ACQUIRED_FREEAIM_DIRECTION = '\x01';
                    goto LAB_0052ff2a;
                }
                ACQUIRED_FREEAIM_DIRECTION = '\0';
                fVar1 = (float)1.5707963705062866;
                ACQUIRED_FREEAIM_PEDHEADING = local_8 + (iVar3->m_fCurrentRotation - fVar1);
                fVar15 = (float)6.2831854820251465;
            LAB_0052ffca:
                if (ACQUIRED_FREEAIM_PEDHEADING < (float)-1000.0) {
                    ACQUIRED_FREEAIM_PEDHEADING = iVar3->m_fCurrentRotation - fVar1;
                }
                fVar2 = ACQUIRED_FREEAIM_PEDHEADING;
                if (((piVar7->flags >> 1 & 1) == 0) && (piVar7->fireType != 0)) {
                    fVar1 = ACQUIRED_FREEAIM_PEDHEADING + fVar1;
                    v34.z = fVar1;
                    iVar3->m_fAimingRotation = fVar1;
                    iVar3->m_fCurrentRotation = fVar1;
                    ((CPlaceable*)this->m_pCamTargetEntity)->SetHeading(fVar1);
                    this->m_pCamTargetEntity->UpdateRW();
                    fVar15 = (float)6.2831854820251465;
                }
                fVar2 = fVar2 - local_8;
                local_1c = gTimeStep * AIMWEAPON_FREETARGET_SENS;
                local_20 = 0.0;
                if ((((iVar3->m_nPedFlags & 0x100) != 0) && (iVar3->m_pVehicle != 0)) &&
                    (iVar3->m_pVehicle->m_driver == iVar3)) {
                    local_1c = AIMWEAPON_DRIVE_SENS_MULT * local_1c;
                    local_20 = AIMWEAPON_DRIVE_CLOSE_ENOUGH;
                }
                fVar1 = fVar2 - param_1->m_fHorizontalAngle;
                if (fVar1 <= (float)3.1415927410125732) {
                    if (fVar1 < (float)-3.1415927410125732) {
                        fVar2 = fVar2 + fVar15;
                    }
                } else {
                    fVar2 = fVar2 - fVar15;
                }
                fAimVal = fVar2 - this->m_fHorizontalAngle;
                if (0.0 < local_20) {
                    if (fAimVal <= local_20) {
                        if (-local_20 <= fAimVal) {
                            fAimVal = 0.0f;
                        } else {
                            fAimVal = fAimVal + local_20;
                        }
                    } else {
                        fAimVal = fAimVal - local_20;
                    }
                }
                if (local_1c <= ABS(fAimVal)) {
                    bVar16 = 0.0 <= fAimVal;
                    fAimVal = local_1c;
                    if (bVar16) goto LAB_00530143;
                    fVar1 = param_1->m_fHorizontalAngle - local_1c;
                } else {
                    ACQUIRED_FREEAIM_DIRECTION = '\x01';
                LAB_00530143:
                    fVar1 = fAimVal + param_1->m_fHorizontalAngle;
                }
                param_1->m_fHorizontalAngle = fVar1;
                if ((((iVar3->m_nPedFlags & 0x100) != 0) && (iVar3->m_pVehicle != 0)) &&
                    (iVar3->m_pVehicle->m_driver == iVar3)) {
                    float m18 = iVar3->m_pVehicle->m_matrix->up.z;
                    float clampv = (m18 <= 1.0f) ? m18 : 1.0f;
                    clampv = ((float)-1.0 <= clampv) ? ((m18 <= 1.0f) ? m18 : 1.0f) : -1.0f;
                    fVar17 = asin(clampv);
                    fVar1 = (float)fVar17 + aimRec->alphaDefault;
                    fVar15 = fVar1 - param_1->m_fVerticalAngle;
                    if (fVar15 <= (float)3.1415927410125732) {
                        if (fVar15 < (float)-3.1415927410125732) {
                            fVar1 = fVar1 + (float)6.2831854820251465;
                        }
                    } else {
                        fVar1 = fVar1 - (float)6.2831854820251465;
                    }
                    fVar1 = fVar1 - param_1->m_fVerticalAngle;
                    if (fVar1 <= local_20) {
                        if (-local_20 <= fVar1) {
                            fVar1 = 0.0;
                        } else {
                            fVar1 = local_20 + fVar1;
                        }
                    } else {
                        fVar1 = fVar1 - local_20;
                    }
                    if ((ABS(fVar1) < local_1c) || (bVar16 = 0.0 <= fVar1, fVar1 = local_1c, bVar16)) {
                        param_1->m_fVerticalAngle = fVar1 + param_1->m_fVerticalAngle;
                    } else {
                        param_1->m_fVerticalAngle = param_1->m_fVerticalAngle - local_1c;
                    }
                    goto LAB_0052ff57;
                }
            } else {
                cVar8 = CPad::GetPad(0)->GetEnterTargeting();
                if (cVar8 != '\0') {
                    fVar1 = (gTimeMs - gLastEnterTargetingTime);
                    if (gTimeMs - gLastEnterTargetingTime < 0) {
                        fVar1 = fVar1 + 4294967300.0f;
                    }
                    if (gFreeAimTargetTapTime <= fVar1) {
                        gLastEnterTargetingTime = gTimeMs;
                    } else {
                        local_1c = 3.1415927f;
                        local_10 = 0.0;
                    }
                }
            LAB_0052ffaf:
                if (ACQUIRED_FREEAIM_DIRECTION == '\0') {
                    fVar15 = (float)6.2831854820251465;
                    fVar1 = (float)1.5707963705062866;
                    goto LAB_0052ffca;
                }
            LAB_0052ff2a:
                ACQUIRED_FREEAIM_PEDHEADING = -1001.0f;
                param_1->m_fHorizontalAngle = local_1c + param_1->m_fHorizontalAngle;
            }
            param_1->m_fVerticalAngle = local_10 + param_1->m_fVerticalAngle;
        } else {
            CPad::GetPad(0);
            fVar1 = param_1->m_fFOV / (float)80.0;
            v34.z = gMouseCur.y;
            v34.y = gMouseCur.x;
            local_10 = gMouseCur.y * (float)4.0 * CCamera::m_fMouseAccelVertical * fVar1;
            param_1->m_fHorizontalAngle =
                -gMouseCur.x * (float)2.5 * CCamera::m_fMouseAccelHorzntl * fVar1 + param_1->m_fHorizontalAngle;
            param_1->m_fVerticalAngle = local_10 + param_1->m_fVerticalAngle;
            this->m_fBetaSpeed = 0.0f;
            this->m_fAlphaSpeed = 0.0f;
        }
    } else {
        local_58.x = gWeaponTargetPosX - local_4c.x;
        local_58.y = gWeaponTargetPosY - local_4c.y;
        local_58.z = gWeaponTargetPosZ - local_4c.z;
        fVar17 = atan2(-local_58.x, local_58.y);
        local_10 = (float)fVar17 - (float)1.5707963705062866;
        v40.y = local_58.y * local_58.y + local_58.x * local_58.x;
        double xySumSq = (double)local_58.y * local_58.y + (double)local_58.x * local_58.x; // the asm keeps the sum as a double too (0x52f8ba)
        v34.y = local_58.z;
        fVar17 = atan2(local_58.z, sqrt(v40.y));
        fAimVal = (float)fVar17;
        if (piVar7->fireType == 0) {
            fVar17 = cos(local_8);
            fAimVal = (float)fVar17 * fAimVal;
        } else {
            v34.x = local_4c.x - param_1->m_vecSource.x;
            local_24 = local_4c.y - param_1->m_vecSource.y;
            local_28 = local_4c.z - param_1->m_vecSource.z;
            v34.z = local_28 * local_28 + v34.x * v34.x + local_24 * local_24;
            v34.y = local_24;
            local_20 = v34.x;
            fVar17 = sqrt(v34.z);
            v34.z = (float)fVar17;
            if (aimRec->dist <= (float)fVar17) {
                fVar17 = (double)aimRec->dist;
            } else {
                local_64.x = local_20;
                local_64.y = local_24;
                local_64.z = local_28;
                fVar17 = (double)local_64.Magnitude();
            }
            local_28 = (float)fVar17;
            v34.z = (float)((double)local_58.z * local_58.z + xySumSq);
            fVar17 = (double)sqrt(v34.z);
            local_28 = (float)fVar17 + local_28;
            v34.z = local_28;
            local_28 = local_28 / (float)fVar17;
            local_1c = local_1c * local_28;
            local_8 = local_28 * local_8;
        }
        local_10 = local_10 + local_8;
        fVar1 = fAimVal - local_1c;
        fVar2 = (float)-3.1415927410125732;
        if (fVar2 <= fVar1) {
            if ((float)3.1415927410125732 < fVar1) {
                fVar1 = fVar1 - (float)6.2831854820251465;
            }
        } else {
            fVar1 = fVar1 + (float)6.2831854820251465;
        }
        fVar5 = (float)6.2831854820251465;
        local_28 = gTimeStep * AIMWEAPON_TARGET_SENS;
        if (m_bResetStatics != '\0') {
            local_28 = 1000.0f;
        }
        fVar6 = fVar1 - param_1->m_fVerticalAngle;
        if (local_28 <= ABS(fVar6)) {
            if (0.0 <= fVar6) {
                fVar1 = local_28 + param_1->m_fVerticalAngle;
            } else {
                fVar1 = param_1->m_fVerticalAngle - local_28;
            }
            param_1->m_fVerticalAngle = fVar1;
        } else {
            param_1->m_fVerticalAngle = fVar1;
        }
        fVar1 = local_10 - param_1->m_fHorizontalAngle;
        if (fVar1 <= (float)3.1415927410125732) {
            if (fVar1 < fVar2) {
                local_10 = local_10 + fVar5;
            }
        } else {
            local_10 = local_10 - fVar5;
        }
        fVar1 = local_10 - param_1->m_fHorizontalAngle;
        fVar2 = local_10;
        if (local_28 <= ABS(fVar1)) {
            if (0.0 <= fVar1) {
                fVar2 = param_1->m_fHorizontalAngle + local_28;
            } else {
                fVar2 = param_1->m_fHorizontalAngle - local_28;
            }
        }
        param_1->m_fHorizontalAngle = fVar2;
        this->m_fAlphaSpeed = 0.0f;
        this->m_fBetaSpeed = 0.0f;
    }
LAB_0052ff57:
    ((CCam*)(intptr_t)(this))->ClipBeta();
    if (param_1->m_fVerticalAngle <= aimRec->alphaMax) {
        if (param_1->m_fVerticalAngle < -aimRec->alphaMin) {
            param_1->m_fVerticalAngle = -aimRec->alphaMin;
        }
    } else {
        this->m_fVerticalAngle = aimRec->alphaMax;
    }
    fVar1 = aimRec->dist;
    if (param_1->m_fVerticalAngle <= 0.0) {
        fVar17 = cos(param_1->m_fVerticalAngle);
        fVar2 = (float)fVar17;
        v34.z = fVar2;
    } else {
        fVar2 = aimRec->alphaDistMult * param_1->m_fVerticalAngle;
        if ((float)1.5707963705062866 < fVar2) {
            fVar2 = (float)1.5707963705062866;
        }
        v34.z = fVar2;
        fVar17 = cos(fVar2);
        fVar2 = (float)fVar17;
        v34.z = fVar2;
    }
    fVar1 = fVar2 * aimRec->distAlpha + fVar1;
    fVar17 = cos(param_1->m_fVerticalAngle);
    local_28 = (float)fVar17;
    fVar17 = cos(param_1->m_fHorizontalAngle);
    v34.z = (float)fVar17;
    local_58.x = -(float)fVar17 * local_28;
    fVar17 = sin(param_1->m_fHorizontalAngle);
    v34.z = (float)fVar17;
    local_58.y = -(float)fVar17 * local_28;
    fVar17 = sin(param_1->m_fVerticalAngle);
    v34.z = (float)fVar17;
    param_1->m_vecFront.x = local_58.x;
    param_1->m_vecFront.y = local_58.y;
    param_1->m_vecFront.z = (float)fVar17;
    local_58.x = fVar1 * param_1->m_vecFront.x;
    local_58.y = param_1->m_vecFront.y * fVar1;
    local_58.z = fVar1 * param_1->m_vecFront.z;
    v40.x = local_4c.x - local_58.x;
    param_1->m_vecSource.x = v40.x;
    param_1->m_vecSource.y = local_4c.y - local_58.y;
    v40.z = local_4c.z - local_58.z;
    v40.y = local_4c.y - local_58.y;
    param_1->m_vecSource.z = local_4c.z - local_58.z;
    gCamera.HandleCameraMotionForDuckingDuringAim(iVar3, (CVector*)(&param_1->m_vecSource.x), &local_4c, 0);
    param_1->m_vecTargetCoorsForFudgeInter.x = local_4c.x;
    param_1->m_vecTargetCoorsForFudgeInter.y = local_4c.y;
    param_1->m_vecTargetCoorsForFudgeInter.z = local_4c.z;
    SetColVarsAimWeapon(local_18);
    if (DirectionIsLooking == 3) {
        gCamera.CameraGenericModeSpecialCases(iVar3);
        gCamera.CameraPedAimModeSpecialCases(iVar3);
        gCamera.CameraColDetAndReact((&param_1->m_vecSource), &local_4c);
        gCamera.ImproveNearClip((CEntity*)((void*)0), iVar3, (&param_1->m_vecSource), &local_4c);
    }
    gCamera.m_bCamDirectlyBehind = 0; // the original stores one word over both flags
    gCamera.m_bCamDirectlyInFront = 0;
    if ((0.0 < FIGHT_AIM_TOWARD_TARGET) && (iVar3->m_pTargetedObject != 0)) {
        fVar1 = FIGHT_AIM_TOWARD_TARGET * (float)0.5;
        v40.x = fVar1 * gWeaponTargetPosX;
        v40.z = fVar1 * gWeaponTargetPosZ;
        v40.y = gWeaponTargetPosY * fVar1;
        fVar15 = 1.0 - fVar1;
        v34.x = fVar15 * local_4c.x + v40.x;
        local_58.y = local_4c.y * fVar15 + gWeaponTargetPosY * fVar1;
        local_58.z = fVar15 * local_4c.z + fVar1 * gWeaponTargetPosZ;
        v34.z = local_58.z;
        v34.y = local_58.y;
        local_58.x = v34.x - param_1->m_vecSource.x;
        local_58.y = local_58.y - param_1->m_vecSource.y;
        local_58.z = local_58.z - param_1->m_vecSource.z;
        param_1->m_vecFront.x = local_58.x;
        param_1->m_vecFront.y = local_58.y;
        param_1->m_vecFront.z = local_58.z;
        (&param_1->m_vecFront)->Normalise();
    }
    param_1->GetVectorsReadyForRW();
    if (((((local_c->flags >> 1 & 1) != 0) && ((iVar3->m_nPedFlags & 0x4000000) == 0)) ||
         (local_c->fireType == 0)) ||
        ((iVar3->m_nPedFlags & 0x100) != 0)) goto LAB_005306ba;
    fAimVal = -101.0f;
    if (iVar3->m_weapons[iVar3->m_currentWeaponSlot].type == 0x29) {
        fVar17 = atan2(-this->m_vecFront.x, this->m_vecFront.y);
    LAB_0053065b:
        fAimVal = (float)fVar17 - local_8;
    } else {
        pLockOn = iVar3->m_pTargetedObject;
        if (pLockOn == 0) {
            if (ACQUIRED_FREEAIM_DIRECTION != '\0') {
                fVar17 = atan2(-this->m_vecFront.x, this->m_vecFront.y);
                goto LAB_0053065b;
            }
        } else {
            pfVar12 = &iVar3->m_matrix->pos.x;
            if ((intptr_t)iVar3->m_matrix == 0) {
                pfVar12 = &iVar3->m_placement.x;
            }
            if (pLockOn->m_matrix == 0) {
                pfVar14 = &pLockOn->m_placement.x;
            } else {
                pfVar14 = &pLockOn->m_matrix->pos.x;
            }
            local_64.x = *pfVar14 - *pfVar12;
            local_64.y = pfVar14[1] - pfVar12[1];
            fVar17 = atan2(-local_64.x, local_64.y);
            fAimVal = (float)fVar17;
        }
    }
    if ((float)-100.0 < fAimVal) {
        fVar1 = (float)0.05000000074505806;
        iVar3->m_fCurrentRotation = fAimVal - fVar1;
        iVar3->m_fAimingRotation = fAimVal - fVar1;
        ((CPlaceable*)this->m_pCamTargetEntity)->SetHeading(fAimVal);
        this->m_pCamTargetEntity->UpdateRW();
    }
    fVar17 = gCamera.Find3rdPersonQuickAimPitch();
    ((CPed*)gCamera.m_pFollowedEntity)->m_playerData->m_fLookPitch = (float)fVar17;
LAB_005306ba:
    m_bResetStatics = 0;
    return;
}

// while +0x28 < +0x94: points +0x98 at the active sub-camera; unless it ran last frame (+0x30),
// resets (0x516700), stamps +0x2c with the time and restarts with the player (0x516850);
// true if it ran
// 0x5306d0
bool CIdleCam::Process() {
    UpdateIdleTicker();
    if ((float)m_IdleTickerFrames > m_TimeControlsIdleForIdleToKickIn) {
        float now = (float)gTimeMs;
        m_Cam = &gCamera.m_cams[gCamera.m_nActiveCam];
        if (m_LastFrameProcessed < gFrameCounter - 1) {
            gInterestingEvents.m_scanFlags |= 1;
            Reset(false);
            m_TimeIdleCamStarted = now;
            SetTarget((CEntity*)FindPlayerPed(-1));
            m_bForceAZoomOut = 1;
        }
        m_LastFrameProcessed = gFrameCounter;
        Run();
        gbCineyCamProcessedOnFrame = m_LastFrameProcessed;
        return true;
    }
    return false;
}

// Sub-camera mode (the string "FollowPedSA" is passed to 0x636750): follows the player ped
// (+0x21c) around target. Heading +0xbc / pitch +0xac with speeds +0xc0 / +0xb0 driven by the
// pad, the ped's tasks and the relative heading; front +0x190, source +0x19c, the two
// look-from points +0x1d8 / +0x1e4; then the collision pull-in (0x52d7c0) and near clip (0x523a30)
// 0x530790
void CCam::Process_FollowPed_SA(CVector* target, float a2, float a3, float a4, bool a5) {
    static float gBetaTol = 0.0001f; // 0x93f5b0
    static float gOldBeta = -9999.0f; // 0x93f5b4 the heading of the last call
    static float gAlphaTol = 0.0001f; // 0x93f5b8
    static float gOldAlpha = -9999.0f; // 0x93f5bc the pitch of the last call
    static float FORCE_CAM_ALPHA_CAP_MULT = 4.0f; // 0x93f5c8
    static float FORCE_CAM_ALPHA_SPEED_MULT = 1.0f; // 0x93f5cc
    static float HEADING_TOWARD_PLAYER_ALPHA_RATE = 0.9f; // 0x93f5d0
    static float HEADING_TOWARD_PLAYER_ALPHA_MAX = 0.34906587f; // 0x93f5d4
    static float HEADING_TOWARD_PLAYER_FOR_ALPHA = 1.5707964f; // 0x93f5d8
    static float FORCE_CAM_CAP_MULT = 2.0f; // 0x93f5dc
    static float FORCE_CAM_SPEED_MULT = 0.5f; // 0x93f5e0
    static float HEADING_TOWARD_PLAYER_BETA_LIMIT = 2.9670596f; // 0x93f5e4
    static float AMOUNT_OF_SPEED_TO_ADD = 0.01f; // 0x93f5e8

    CPed* ped = (CPed*)this->m_pCamTargetEntity;
    if (((char)ped->m_typeStatus & 7) != 3)
        return;
    if (!ped->IsPlayer())
        return;
    CPad* pad = CPad::GetPad(0);
    if (ped->m_pedType == 1)
        pad = CPad::GetPad(1);
    CPedIntelligence* intel = ped->m_intelligence;
    CVector tgt = *target;
    int inside = gCurrArea != 0 ? 1 : 0;
    float* tbl = PEDCAM_SET + inside * 15;
    float base = tbl[1];
    if (!(ped->m_pedFlagBytes[0] & 1) && gCamera.m_nPedZoom == 3 && intel->GetUsingParachute())
        base = base + base;
    float dist = gCamera.m_fPedZoomSmoothed + base;
    float minDist = tbl[3];
    float lookDist = tbl[4];
    float pitchMax = tbl[13];
    float pitchMin = tbl[14];
    if (gLastCamDist < dist)
        minDist = dist;
    gLastCamDist = dist;
    float pitchOfs = tbl[2];
    if (gCamera.m_nPedZoom == 1)
        pitchOfs += m_fTargetZoomOneZExtra;
    else if (gCamera.m_nPedZoom == 2)
        pitchOfs += inside == 1 ? m_fTargetZoomTwoInteriorZExtra : m_fTargetZoomTwoZExtra;
    else if (gCamera.m_nPedZoom == 3)
        pitchOfs += m_fTargetZoomThreeZExtra;
    float pitchScale = 0.0f; // set by the tasks below
    float headScale = 0.0f;
    if (intel->GetTaskSwim()) {
        headScale = 1.0f;
        if (((CTaskSimpleSwim*)intel->GetTaskSwim())->m_nSwimState != 4)
            pitchScale = 0.5f;
    } else if (intel->GetTaskJetPack()) {
        headScale = 0.5f;
        if (!(ped->m_pedFlagBytes[0] & 1))
            pitchScale = 3.0f;
    }
    if (!gCamera.m_bTransitionState) { // fov +0xb4 back to 70
        if (m_bResetStatics)
            m_fFOV = 70.0f;
        else {
            float ts = gTimeStep;
            float v = ts + m_fFOV;
            if (70.0 > v)
                m_fFOV = v;
            else if (70.0 < m_fFOV - ts)
                m_fFOV = m_fFOV - ts;
            else
                m_fFOV = 70.0f;
        }
    }
    tgt.z += tbl[0];
    if (lookDist < dist)
        lookDist = dist;
    bool reset = false;
    if (m_bResetStatics || gCamera.m_bCamDirectlyBehind || gCamera.m_bCamDirectlyInFront) {
        reset = true;
    } else if (!a5) {
        CPhysical* e = (CPhysical*)ped->m_standingOnEntity; // a physical (m_moveSpeed read); a vehicle when its type test passes
        CEntity* e2;
        if (e && (((e->m_typeStatus & 7) == 2 && ((CVehicle*)e)->m_nVehicleSubType == 6) || ((e2 = e->m_attachedTo) != 0 && (e2->m_typeStatus & 7) == 2 && ((CVehicle*)e2)->m_nVehicleSubType == 6))) {
            CVector* sp = (CVector*)(&e->m_vecMoveSpeed.x);
            float v = sp->Magnitude();
            float f = v - AMOUNT_OF_SPEED_TO_ADD;
            if (f < 0.0)
                f = 0.0f;
            double fd = f;
            float k = (float)(fd / Max(AMOUNT_OF_SPEED_TO_ADD, v));
            CVector d = CVector(k * sp->x, sp->y * k, sp->z * k);
            float ts = gTimeStep;
            m_avecTargetHistoryPos[0].x += ts * d.x;
            m_avecTargetHistoryPos[0].y += ts * d.y;
            m_avecTargetHistoryPos[0].z += ts * d.z;
            CPhysical* e3 = (CPhysical*)ped->m_standingOnEntity;
            CVector d2 = CVector(e3->m_vecMoveSpeed.x * k, e3->m_vecMoveSpeed.y * k, k * e3->m_vecMoveSpeed.z);
            m_avecTargetHistoryPos[1].x += ts * d2.x;
            m_avecTargetHistoryPos[1].y += ts * d2.y;
            m_avecTargetHistoryPos[1].z += ts * d2.z;
        }
    }
    if (a5) {
        CPlaceable* pp = (CPlaceable*)ped;
        CVector* pos = pp->m_matrix ? &pp->m_matrix->pos : (CVector*)&pp->m_placement;
        vecPedPosEst = *pos;
        vecPedPosTrend.x = 0.0f;
        vecPedPosTrend.y = 0.0f;
        vecPedPosTrend.z = 0.0f;
        pos = pp->m_matrix ? &pp->m_matrix->pos : (CVector*)&pp->m_placement;
        tgt = *pos;
        tgt.z += tbl[0];
        reset = true;
    }
    if (reset) {
        gCamera.ResetDuckingSystem((CEntity*)ped);
        m_bRotating = 0;
        gForceCamBehindPlayer = 0;
        m_bCollisionChecksOn = 1;
        if (!gCamera.m_bJustCameOutOfGarage && !a5) {
            float h = (((CPlaceable*)ped)->GetHeading() - HALF_PI);
            m_fHorizontalAngle = h;
            if (gCamera.m_bCamDirectlyInFront)
                m_fHorizontalAngle = (h + PI);
        }
        m_fBetaSpeed = 0.0f;
        m_fAlphaSpeed = 0.0f;
        m_fDistance = 1000.0f;
        if (gCamera.m_fPedZoomBase == dist) {
            gCamera.m_fPedZoomSmoothed = gCamera.m_fPedZoomTotal;
            dist = gCamera.m_fPedZoomTotal;
        }
        if (!gCamera.m_bJustCameOutOfGarage && !a5) {
            m_fVerticalAngle = 0.0f;
            if (ped->m_pedFlagBytes[0] & 1)
                m_fVerticalAngle = PedSlopePitch(ped);
        }
        float cp = cos(m_fVerticalAngle);
        CVector fr = CVector(-cos(m_fHorizontalAngle) * cp, -sin(m_fHorizontalAngle) * cp, sin(m_fVerticalAngle));
        m_vecFront = fr;
        m_avecTargetHistoryPos[0].x = tgt.x - lookDist * m_vecFront.x;
        m_avecTargetHistoryPos[0].y = tgt.y - lookDist * m_vecFront.y;
        m_avecTargetHistoryPos[0].z = tgt.z - lookDist * m_vecFront.z;
        m_anTargetHistoryTime[0] = (int)gTimeMs;
        m_avecTargetHistoryPos[1].x = tgt.x - dist * m_vecFront.x;
        m_avecTargetHistoryPos[1].y = tgt.y - dist * m_vecFront.y;
        m_avecTargetHistoryPos[1].z = tgt.z - dist * m_vecFront.z;
        m_nCurrentHistoryPoints = 0;
        if (!gCamera.m_bJustCameOutOfGarage && !a5)
            m_fVerticalAngle = -pitchOfs;
        if (intel->GetTaskSwim() && ((CTaskSimpleSwim*)intel->GetTaskSwim())->m_nSwimState != 4)
            m_fVerticalAngle = (m_fVerticalAngle - (PI / 12.0f));
        else if (intel->GetTaskJetPack())
            m_fVerticalAngle = (m_fVerticalAngle - (PI / 9.0f));
        CPad::GetPad(0);
        ClearMouseStates();
    }
    CVector& front = m_vecFront;
    front.x = tgt.x - m_avecTargetHistoryPos[0].x;
    front.y = tgt.y - m_avecTargetHistoryPos[0].y;
    front.z = tgt.z - m_avecTargetHistoryPos[0].z;
    front.Normalise();
    {
        CVector d = CVector(tgt.x - m_avecTargetHistoryPos[1].x, tgt.y - m_avecTargetHistoryPos[1].y, tgt.z - m_avecTargetHistoryPos[1].z);
        float mag = sqrt(d.x * d.x + d.y * d.y + d.z * d.z);
        if (dist > mag && tbl[3] < dist)
            dist = minDist > mag ? minDist : mag;
    }
    float dPitch = 0.0f;
    float dHead = 0.0f;
    float rotSpeed = 0.0f;
    float h = (atan2(-front.x, front.y) - HALF_PI);
    if (h < -PI)
        h = (h + TWO_PI);
    CPlaceable* pp = (CPlaceable*)ped;
    float ph = pp->m_matrix ? atan2(-pp->m_matrix->up.x, pp->m_matrix->up.y) : pp->m_placement.heading;
    ph = (ph - HALF_PI);
    if (PI < ph - h)
        ph = (ph - TWO_PI);
    else if (ph - h < -PI)
        ph = (ph + TWO_PI);
    CVector* pspeed = (CVector*)(&ped->m_vecMoveSpeed.x);
    if (pad->GetForceCameraBehindPlayer())
        gForceCamBehindPlayer = 1;
    else if (gForceCamBehindPlayer) {
        if (pspeed->y * pspeed->y + pspeed->x * pspeed->x + pspeed->z * pspeed->z > 0.001f || fabs(ph - h) < 0.01f || pad->AimWeaponLeftRight(ped) || pad->AimWeaponUpDown(ped))
            gForceCamBehindPlayer = 0;
    }
    double diff = ph - h;
    float m;
    float s;
    if (fabs((float)diff) < HEADING_TOWARD_PLAYER_BETA_LIMIT || gForceCamBehindPlayer || headScale != 0.0f) {
        float ts = gTimeStep;
        s = tbl[10] * ts;
        m = tbl[11] * ts;
        if (!gForceCamBehindPlayer && headScale == 0.0f) {
            CPhysical* e = (CPhysical*)ped->m_standingOnEntity;
            float v;
            if (e) {
                CVector rel = CVector(pspeed->x - e->m_vecMoveSpeed.x, pspeed->y - e->m_vecMoveSpeed.y, pspeed->z - e->m_vecMoveSpeed.z);
                v = rel.Magnitude() * s;
            } else
                v = pspeed->Magnitude() * s;
            s = 1.0f < v ? 1.0f : v;
        } else {
            s = s * FORCE_CAM_SPEED_MULT;
            if (1.0f < s)
                s = 1.0f;
            m = m * FORCE_CAM_CAP_MULT;
            if (headScale != 0.0f) {
                s = s * headScale;
                m = headScale * m;
            }
        }
        dHead = (float)(s * diff);
        if (m < dHead)
            dHead = m;
        else if (-m > dHead)
            dHead = -m;
    } else
        s = 0.0f, m = 0.0f;
    h = h + dHead;
    if (m_fHorizontalAngle + PI < h)
        h = (h - TWO_PI);
    else if (m_fHorizontalAngle - PI > h)
        h = (h + TWO_PI);
    float denom = gTimeStep;
    if (1.0f > denom)
        denom = 1.0f;
    float headRate = (h - m_fHorizontalAngle) / denom;
    float z = front.z;
    if (z > 1.0f)
        z = 1.0f;
    if (z < -1.0)
        z = -1.0f;
    float pitch = asin(z);
    float off = fabs(ph - h);
    if (HEADING_TOWARD_PLAYER_FOR_ALPHA < off) {
        float sp2 = pspeed->y * pspeed->y + pspeed->x * pspeed->x + pspeed->z * pspeed->z;
        if (sp2 > 0.002f) {
            float f = (float)((off - HEADING_TOWARD_PLAYER_FOR_ALPHA) * 1.2000000476837158 / (PI - HEADING_TOWARD_PLAYER_FOR_ALPHA));
            if (f > 1.0)
                f = 1.0f;
            float lim = (HALF_PI - f * (HALF_PI - HEADING_TOWARD_PLAYER_ALPHA_MAX));
            float k = pow(HEADING_TOWARD_PLAYER_ALPHA_RATE, gTimeStep);
            if (lim < pitch)
                pitch = (1.0f - k) * lim + k * pitch;
            else if (-lim > pitch)
                pitch = k * pitch - (1.0f - k) * lim;
        }
    }
    if (pitchScale != 0.0f || (gForceCamBehindPlayer && (ped->m_pedFlagBytes[0] & 1))) {
        float want = 0.0f;
        if (intel->GetTaskJetPack())
            want = (float)(0.0 - (PI / 9.0f));
        else if (intel->GetTaskSwim())
            want = (float)(0.0 - (PI / 12.0f));
        else if (ped->m_pedFlagBytes[0] & 1)
            want = PedSlopePitch(ped);
        s = FORCE_CAM_ALPHA_SPEED_MULT * s;
        if (1.0f < s)
            s = 1.0f;
        m = FORCE_CAM_ALPHA_CAP_MULT * m;
        if (pitchScale != 0.0f) {
            s = s * pitchScale;
            m = m * pitchScale;
        }
        dPitch = s * (want - pitch);
        if (m < dPitch)
            dPitch = m;
        else if (-m > dPitch)
            dPitch = -m;
    }
    float want = pitch + dPitch - pitchOfs;
    if (pitchMax < want)
        want = pitchMax;
    else if (-pitchMin > want)
        want = -pitchMin;
    {
        float ts = gTimeStep;
        m = tbl[6] * ts;
        float k = pow(tbl[5], ts);
        dPitch = (1.0f - k) * (want - m_fVerticalAngle);
        if (m < dPitch)
            dPitch = m;
        else if (-m > dPitch)
            dPitch = -m;
    }
    float lr = (float)-pad->AimWeaponLeftRight(ped);
    float ud = (float)pad->AimWeaponUpDown(ped);
    if (intel->GetTaskUseGun()) {
        CTaskSimpleUseGun* gun = (CTaskSimpleUseGun*)intel->GetTaskUseGun(); // the getter tests task type 0x3f9
        char c = gun->m_nLastCommand;
        if ((c == 2 || c == 3) && gun->weapon_info && !((gun->weapon_info->flags >> 1) & 1)) {
            float a = fabs((float)pad->GetPedWalkLeftRight());
            if (fabs(lr) < a)
                lr = (float)-pad->GetPedWalkLeftRight();
        }
    }
    if ((ud != 0.0f || lr != 0.0f) && !pad->GetPedWalkLeftRight() && !pad->GetPedWalkUpDown()) {
        CPed* pl = (CPed*)FindPlayerPed(0);
        CMatrix* pm = pl->m_matrix;
        CVector up = pm->up;
        CVector dir;
        gCamera.GetForward(&dir);
        float dot = dir.y * up.y + dir.x * up.x + dir.z * up.z;
        if (dot > 0.3f) {
            CVector* p = pm ? &pm->pos : (CVector*)&pl->m_placement;
            CVector at = CVector(p->x + (float)(dir.x * 5.0), p->y + (float)(dir.y * 5.0), p->z + (float)(dir.z * 5.0));
            gIkMgr.LookAt("FollowPedSA", pl, 0, 1500, -1, &at, false, 0.25f, 500, 3, 0);
        }
    }
    {
        float s2 = AIMWEAPON_STICK_SENS * AIMWEAPON_STICK_SENS;
        float f = (float)(m_fFOV / 80.0);
        float al = fabs(lr);
        lr = (float)(f * 0.0714285746216774) * (lr * (al * s2));
        float au = fabs(ud);
        ud = (float)(f * 0.04285714402794838) * (ud * (au * s2));
    }
    if (intel->GetTaskClimb())
        ((CTaskSimpleClimb*)intel->GetTaskClimb())->GetCameraStickModifier(ped, &m_fVerticalAngle, &m_fHorizontalAngle, &ud, &lr);
    else {
        CTaskManager* tm = &intel->m_TaskMgr;
        if (tm->GetActiveTask()->GetTaskType() == 0x2bd)
            ((CTaskComplexEnterCar*)tm->GetActiveTask())->GetCameraStickModifier(ped, dist, &m_fVerticalAngle, &m_fHorizontalAngle, &ud, &lr);
    }
    float k = pow(tbl[8], gTimeStep);
    float lim = tbl[9];
    headRate = lr + headRate;
    if (lim < headRate)
        headRate = lim;
    else if (-lim > headRate)
        headRate = -lim;
    double k1 = 1.0f - k;
    float hv = (float)(k1 * headRate + k * m_fBetaSpeed);
    m_fBetaSpeed = hv;
    if (gFollowPedBetaSpeedMin > fabs(hv))
        m_fBetaSpeed = 0.0f;
    if (gUseMouse3rdPerson && pad->DisablePlayerControls == 0) {
        float t = (float)(-gMouseCur.x * 2.5);
        lr = (float)(m_fFOV / 80.0) * (t * CCamera::m_fMouseAccelHorzntl);
        m_fHorizontalAngle = lr + m_fHorizontalAngle;
        m_fBetaSpeed = 0.0f;
    } else
        m_fHorizontalAngle = gTimeStep * m_fBetaSpeed + m_fHorizontalAngle;
    ClipBeta();
    float pv = (float)(ud * k + m_fAlphaSpeed * k1);
    m_fAlphaSpeed = pv;
    if (lim < pv)
        m_fAlphaSpeed = lim;
    else if (-lim > pv)
        m_fAlphaSpeed = -lim;
    if (gFollowPedAlphaSpeedMin > fabs(m_fAlphaSpeed))
        m_fAlphaSpeed = 0.0f;
    want = gTimeStep * m_fAlphaSpeed + want;
    if (gUseMouse3rdPerson && pad->DisablePlayerControls == 0) {
        float t = (float)(gMouseCur.y * 2.5);
        float d = (float)(m_fFOV / 80.0) * (t * CCamera::m_fMouseAccelHorzntl);
        unsigned char fade = gFadeValue;
        if ((gCamera.m_bFading && gCamera.GetFadingDirection() == 1 && fade > 0x2d) || fade > 200) {
            float t2 = -pitchOfs;
            if (m_fVerticalAngle < t2 - 0.05000000074505806)
                d = 0.05f;
            else if (m_fVerticalAngle < t2)
                d = t2 - m_fVerticalAngle;
            else if (m_fVerticalAngle > t2 + 0.05000000074505806)
                d = -0.05f;
            else if (m_fVerticalAngle > t2)
                d = t2 - m_fVerticalAngle;
            else
                d = 0.0f;
        }
        m_fVerticalAngle = m_fVerticalAngle + d;
        m_fAlphaSpeed = 0.0f;
    } else
        m_fVerticalAngle = m_fVerticalAngle + dPitch;
    if (pitchMax < m_fVerticalAngle) {
        m_fVerticalAngle = pitchMax;
        m_fAlphaSpeed = 0.0f;
    } else if (-pitchMin > m_fVerticalAngle) {
        m_fVerticalAngle = -pitchMin;
        m_fAlphaSpeed = 0.0f;
    }
    if (gAlphaTol > fabs(gOldAlpha - m_fVerticalAngle))
        m_fVerticalAngle = gOldAlpha;
    gOldAlpha = m_fVerticalAngle;
    if (gBetaTol > fabs(gOldBeta - m_fHorizontalAngle))
        m_fHorizontalAngle = gOldBeta;
    gOldBeta = m_fHorizontalAngle;
    {
        float cp = cos(m_fVerticalAngle);
        CVector fr = CVector(-cos(m_fHorizontalAngle) * cp, -sin(m_fHorizontalAngle) * cp, sin(m_fVerticalAngle));
        front = fr;
    }
    GetVectorsReadyForRW();
    gCamera.m_bCamDirectlyBehind = 0; // the original clears both flags with one word store
    gCamera.m_bCamDirectlyInFront = 0;
    CVector* src = &m_vecSource;
    src->x = tgt.x - dist * front.x;
    src->y = tgt.y - dist * front.y;
    src->z = tgt.z - dist * front.z;
    src->x = FTrunc(src->x, 4);
    src->y = FTrunc(src->y, 4);
    src->z = FTrunc(src->z, 4);
    {
        float q = want + pitchOfs;
        float cq = cos(q);
        CVector f2 = CVector(-cos(m_fHorizontalAngle) * cq, -sin(m_fHorizontalAngle) * cq, sin(q));
        m_avecTargetHistoryPos[0].x = tgt.x - lookDist * f2.x;
        m_avecTargetHistoryPos[0].y = tgt.y - lookDist * f2.y;
        m_avecTargetHistoryPos[0].z = tgt.z - lookDist * f2.z;
        m_avecTargetHistoryPos[1].x = tgt.x - dist * f2.x;
        m_avecTargetHistoryPos[1].y = tgt.y - dist * f2.y;
        m_avecTargetHistoryPos[1].z = tgt.z - dist * f2.z;
    }
    if (pad->GetForceCameraBehindPlayer() && pad->AimWeaponLeftRight(0)) {
        float d = (m_fHorizontalAngle - (ped->m_fCurrentRotation - HALF_PI));
        if (d > PI)
            d = (d - TWO_PI);
        else if (d < -PI)
            d = (d + TWO_PI);
        if (fabs(d) < gTimeStep * 0.1f)
            ped->m_fAimingRotation = (HALF_PI + m_fHorizontalAngle);
    }
    gCamera.HandleCameraMotionForDucking((CEntity*)ped, src, &tgt, false);
    m_vecTargetCoorsForFudgeInter = tgt;
    src->x = FTrunc(src->x, 4);
    src->y = FTrunc(src->y, 4);
    src->z = FTrunc(src->z, 4);
    SetColVarsPed(inside, gCamera.m_nPedZoom);
    if (DirectionIsLooking == 3) {
        gCamera.CameraGenericModeSpecialCases((CEntity*)ped);
        gCamCollideWithVehicles = 1;
        gCamCollideWithObjects = 1;
        gCamCollideWithPeds = 1;
        gCamera.CameraColDetAndReact(src, &tgt);
        gCamera.ImproveNearClip(0, (CEntity*)ped, src, &tgt);
        VecTrunc(src, 4);
    }
    gCamera.m_bCamDirectlyBehind = 0; // the original clears both flags with one word store
    gCamera.m_bCamDirectlyInFront = 0;
    src->x = FTrunc(src->x, 4);
    src->y = FTrunc(src->y, 4);
    src->z = FTrunc(src->z, 4);
    GetVectorsReadyForRW();
    if (!inside && gCamera.m_nWhoIsInControlOfTheCamera != 1 && (ped->m_pedFlagBytes[0] & 1) && !CGameLogic::IsCoopGameGoingOn() && !gCamera.m_bFOVLerpProcessed && !gCamera.m_bVecMoveLinearProcessed && !gCamera.m_bVecTrackLinearProcessed && pspeed->MagnitudeSqr() <= 9.999999747378752e-05) {
        gIdleCam.Process();
        m_bResetStatics = 0;
        return;
    }
    gIdleCam.m_IdleTickerFrames = 0;
    m_bResetStatics = 0;
}

#define CAR_CAM_SETTING(i) (CARCAM_SET[kind][i])

// Sub-camera mode 3/0x12/0x16: follows the vehicle (+0x21c) around target. Tuning row by vehicle
// kind (0x93ec88); heading +0xbc / pitch +0xac with speeds +0xc0 / +0xb0 from the vehicle's
// movement, the pad and the mouse; fov +0xb4 from the forward speed; front +0x190, source +0x19c,
// the look-from points +0x1d8 / +0x1e4; then the collision pull-in (0x52d7c0) and near clip (0x523a30)
// 0x5321c0
void CCam::Process_FollowCar_SA(CVector* t, float h, float a, float s, bool f) {
    static float sBlendExtraPos; // 0xbfd494 0..1 blend for a trailer / passenger
    static float BLEND_EXTRA_POS_RATE = 0.02f; // 0x93f630
    static float TRAILER_CAMDIST_MULT = 0.5f; // 0x93f62c
    static float BIKE_WITH_PASSENGER_HEIGHT_ADD = 0.4f; // 0x93f628
    static float TEST_CAM_ALPHA_RAISE_MULT = 0.3f; // 0x93f624
    static float STICK_DOWN_LENGTH_ADD = 1.5f; // 0x93f61c
    static float STICK_DOWN_WIDTH_ADD = 1.2f; // 0x93f620
    static float STICK_DOWN_DIST_LIMIT_MULT = 1.2f; // 0x93f618
    static float PROSTITUTE_CAM_ALPHA_ANGLE = 0.1f; // 0x93f610
    static float PROSTITUTE_CAM_ALPHA_RATE = 0.0035f; // 0x93f60c
    static float gStickAlphaFix = 0.05f; // 0x93f608
    static char gAcquiredAlpha; // 0xbfd48c
    static float CREST_HILL_STICK_MULT = 0.075f; // 0x93f600
    static float gOldAlpha = -9999.0f; // 0x93f5f8 the pitch of the last call
    static float gAlphaTol = 0.0001f; // 0x93f5f4
    static float gOldBeta = -9999.0f; // 0x93f5f0 the heading of the last call
    static float gBetaTol = 0.0001f; // 0x93f5ec

    CVehicle* veh = (CVehicle*)this->m_pCamTargetEntity; // the function reads other fields by offset (kind C, left)
    if (((char)veh->m_typeStatus & 7) != 2)
        return;
    CVector target = *t;
    CPad* pad = CPad::GetPad(0);
    CPed* driver = veh->m_driver;
    if (driver && driver->m_pedType == 1)
        pad = CPad::GetPad(1);
    int kind = 0;
    gCamera.ApplyVehicleCameraTweaks(veh);
    short model = veh->m_modelIndex;
    int cls = veh->m_nVehicleSubType;
    if (model == 0x1b9 || model == 0x1d0 || model == 0x234 || model == 0x252)
        kind = 5;
    else if (model == 0x1d1 || model == 0x1f5)
        kind = 6;
    else if (veh->m_nVehicleType == 9 || cls == 2)
        kind = 1;
    else if (cls == 3)
        kind = 2;
    else if (cls == 4) {
        if (model == 0x208 && ((CAutomobile*)veh)->m_wMiscComponentAngle >= gHydraNozzleAngleLimit)
            kind = 2;
        else
            kind = model == 0x21b ? 0 : 3;
    } else if (cls == 5)
        kind = 4;
    float dist = CAR_CAM_SETTING(1) + gCamera.m_fCarZoomSmoothed;
    int typeIdx = 0;
    gCamera.GetArrPosForVehicleType(veh->GetVehicleAppearance(), &typeIdx);
    float alphaOffset = 0.0f;
    if (((char)veh->m_typeStatus & 0xf8) == 0x40)
        alphaOffset = 0.0f + ZmTwoAlphaOffset[typeIdx];
    else if (gCamera.m_nCarZoom == 1)
        alphaOffset = 0.0f + ZmOneAlphaOffset[typeIdx];
    else if (gCamera.m_nCarZoom == 2)
        alphaOffset = 0.0f + ZmTwoAlphaOffset[typeIdx];
    else if (gCamera.m_nCarZoom == 3)
        alphaOffset = 0.0f + ZmThreeAlphaOffset[typeIdx];
    float height = veh->GetColModel()->m_vecMax.z;
    float tmp = fabs(veh->GetColModel()->m_vecMin.y);
    float length = tmp + tmp;
    CVehicle* trailer = veh->m_pVehicleBeingTowed;
    if (trailer) {
        if (sBlendExtraPos < 1.0f) {
            float n = gTimeStep * BLEND_EXTRA_POS_RATE + sBlendExtraPos;
            sBlendExtraPos = n > 1.0f ? 1.0f : n;
        }
        CColModel* mn = ((CEntity*)trailer)->GetColModel();
        CColModel* mx = ((CEntity*)trailer)->GetColModel();
        CVector d;
        d.x = mx->m_vecMax.x - mn->m_vecMin.x;
        d.y = mx->m_vecMax.y - mn->m_vecMin.y;
        d.z = mx->m_vecMax.z - mn->m_vecMin.z;
        float len = sqrt(d.x * d.x + d.y * d.y + d.z * d.z);
        length = TRAILER_CAMDIST_MULT * sBlendExtraPos * len + length;
        float tz = ((CEntity*)trailer)->GetColModel()->m_vecMax.z;
        float h0 = height;
        if (!(tz < height))
            height = tz;
        height = (height - h0) * sBlendExtraPos + h0;
        CVector* tp = EntityPosition((CEntity*)trailer);
        float k = (float)(sBlendExtraPos * 0.5);
        float km = 1.0f - k;
        target.x = km * target.x + k * tp->x;
        target.y = km * target.y + k * tp->y;
        target.z = km * target.z + k * tp->z;
    } else if (cls == 9 || cls == 2) {
        if (veh->m_passengers[0]) {
            if (sBlendExtraPos < 1.0f) {
                float n = gTimeStep * BLEND_EXTRA_POS_RATE + sBlendExtraPos;
                sBlendExtraPos = n > 1.0f ? 1.0f : n;
            }
        } else if (sBlendExtraPos > 0.0f) {
            float n = sBlendExtraPos - gTimeStep * BLEND_EXTRA_POS_RATE;
            sBlendExtraPos = n < 0.0 ? 0.0f : n;
        }
        height = BIKE_WITH_PASSENGER_HEIGHT_ADD * sBlendExtraPos + height;
    } else
        sBlendExtraPos = 0.0f;
    length = gCamera.m_VehicleTweakLenMod * length;
    dist = length + dist;
    float nearDist = length * CAR_CAM_SETTING(3);
    if (veh->GetVehicleAppearance() == 3 && ((char)veh->m_typeStatus & 0xf8) != 0x40) {
        CMatrix* m = (CMatrix *)veh->m_matrix;
        target.x = m->at.x * fTestShiftHeliCamTarget * height + target.x;
        target.y = m->at.y * fTestShiftHeliCamTarget * height + target.y;
        target.z = m->at.z * fTestShiftHeliCamTarget * height + target.z;
    } else {
        float e = CAR_CAM_SETTING(0) * height - CAR_CAM_SETTING(2);
        if (e > 0.0f) {
            target.z = target.z + e;
            dist = e + dist;
            alphaOffset = e * TEST_CAM_ALPHA_RAISE_MULT / dist + alphaOffset;
        }
    }
    target.z = gCamera.m_VehicleTweakTargetZMod * target.z;
    alphaOffset = gCamera.m_VehicleTweakPitchMod + alphaOffset;
    float minDist = CAR_CAM_SETTING(4);
    if (gCamera.m_nCarZoom == 1 && (kind == 0 || kind == 1))
        minDist = (float)(minDist * 0.6499999761581421);
    float lookDist = minDist < dist ? dist : minDist;
    bool reset = m_bResetStatics != 0;
    this->m_fCaMaxDistance = dist;
    this->m_fCaMinDistance = 3.5f;
    if (reset)
        this->m_fFOV = 70.0f;
    else {
        if (cls == 0 || cls == 9) {
            CMatrix* m = (CMatrix *)veh->m_matrix;
            float fwd = m->up.y * veh->m_vecMoveSpeed.y + m->up.x * veh->m_vecMoveSpeed.x + m->up.z * veh->m_vecMoveSpeed.z;
            if (CAR_FOV_START_SPEED < fwd)
                this->m_fFOV = (fwd - CAR_FOV_START_SPEED) * gTimeStep + this->m_fFOV;
        }
        if (this->m_fFOV > 70.0f) {
            float p = pow(CAR_FOV_FADE_MULT, gTimeStep);
            this->m_fFOV = (float)((this->m_fFOV - 70.0) * p + 70.0);
        }
        if (this->m_fFOV > 100.0)
            this->m_fFOV = 100.0f;
        else if (this->m_fFOV < 70.0f)
            this->m_fFOV = 70.0f;
    }
    CVector* front = &m_vecFront;
    if (reset || gCamera.m_bCamDirectlyBehind || gCamera.m_bCamDirectlyInFront) {
        m_bResetStatics = 0;
        m_bRotating = 0;
        m_bCollisionChecksOn = 1;
        gCamera.m_bResetOldMatrix = 1;
        if (!gCamera.m_bJustCameOutOfGarage && !f) {
            this->m_fVerticalAngle = 0.0f;
            CMatrix* m = (CMatrix *)veh->m_matrix;
            float hd = m ? atan2(-m->up.x, m->up.y) : veh->m_placement.heading;
            hd = (hd - HALF_PI);
            this->m_fHorizontalAngle = hd;
            if (gCamera.m_bCamDirectlyInFront)
                this->m_fHorizontalAngle = (hd + PI);
        }
        this->m_fBetaSpeed = 0.0f;
        this->m_fAlphaSpeed = 0.0f;
        this->m_fDistance = 1000.0f;
        float ca = cos(this->m_fVerticalAngle);
        front->x = -cos(this->m_fHorizontalAngle) * ca;
        front->y = -sin(this->m_fHorizontalAngle) * ca;
        front->z = sin(this->m_fVerticalAngle);
        this->m_avecTargetHistoryPos[0].x = target.x - lookDist * front->x;
        this->m_avecTargetHistoryPos[0].y = target.y - lookDist * front->y;
        this->m_avecTargetHistoryPos[0].z = target.z - lookDist * front->z;
        this->m_anTargetHistoryTime[0] = gTimeMs;
        this->m_avecTargetHistoryPos[1].x = target.x - dist * front->x;
        this->m_avecTargetHistoryPos[1].y = target.y - dist * front->y;
        this->m_avecTargetHistoryPos[1].z = target.z - dist * front->z;
        this->m_nCurrentHistoryPoints = 0;
        if (!gCamera.m_bJustCameOutOfGarage && !f)
            this->m_fVerticalAngle = -alphaOffset;
    }
    front->x = target.x - this->m_avecTargetHistoryPos[0].x;
    front->y = target.y - this->m_avecTargetHistoryPos[0].y;
    front->z = target.z - this->m_avecTargetHistoryPos[0].z;
    front->Normalise();
    CVector d;
    d.x = target.x - this->m_avecTargetHistoryPos[1].x;
    d.y = target.y - this->m_avecTargetHistoryPos[1].y;
    d.z = target.z - this->m_avecTargetHistoryPos[1].z;
    float curDist = sqrt(d.x * d.x + d.y * d.y + d.z * d.z);
    // the heading of the camera now and of the vehicle's movement (its own heading when slow)
    float curBeta = (atan2(-front->x, front->y) - HALF_PI);
    if (curBeta < -PI)
        curBeta = (curBeta + TWO_PI);
    CVector& mv = veh->m_vecMoveSpeed;
    double mvx2 = mv.x * mv.x;
    float velBeta;
    if ((float)sqrt(mvx2 + mv.y * mv.y) > 0.02f)
        velBeta = (atan2(-mv.x, mv.y) - HALF_PI);
    else
        velBeta = curBeta;
    if (velBeta > curBeta + PI)
        velBeta = (velBeta - TWO_PI);
    else if (velBeta < curBeta - PI)
        velBeta = (velBeta + TWO_PI);
    // turn towards it, faster the more the vehicle slides sideways
    float sideK = gTimeStep * CAR_CAM_SETTING(10);
    float lim = gTimeStep * CAR_CAM_SETTING(11);
    float dp = mv.y * front->y + mv.x * front->x + mv.z * front->z;
    CVector side;
    side.x = mv.x - dp * front->x;
    side.y = mv.y - dp * front->y;
    side.z = mv.z - dp * front->z;
    float sideSpeed = sqrt(side.x * side.x + side.y * side.y + side.z * side.z);
    float k = sideSpeed * sideK;
    if (!(k < 1.0f))
        k = 1.0f;
    float step = (velBeta - curBeta) * k;
    if (step > lim)
        step = lim;
    else if (step < -lim)
        step = -lim;
    float nb = curBeta + step;
    if (nb > this->m_fHorizontalAngle + PI)
        nb = (nb - TWO_PI);
    else if (nb < this->m_fHorizontalAngle - PI)
        nb = (nb + TWO_PI);
    float dt = gTimeStep < 1.0f ? 1.0f : gTimeStep;
    float betaSpeed = (nb - this->m_fHorizontalAngle) / dt;
    float fz = front->z > 1.0f ? 1.0f : front->z;
    if (fz < -1.0)
        fz = -1.0f;
    else if (!(front->z > 1.0f))
        fz = front->z;
    float targetAlpha = asin(fz);
    if (dist > curDist && nearDist < dist)
        dist = nearDist > curDist ? nearDist : curDist;
    // the highest pitch: tilted with the vehicle on a slope (and its roll for a car on wheels)
    float maxAlpha = CAR_CAM_SETTING(13);
    float sp2 = (float)(mv.y * mv.y + mvx2 + mv.z * mv.z);
    if (sp2 < 0.04f && (veh->m_nVehicleType != 9 || ((CBike*)veh)->m_nNoOfContactWheels >= 4) && cls != 3 && (cls != 4 || ((CAutomobile*)veh)->m_nNumContactWheels)) {
        CMatrix* m = (CMatrix *)veh->m_matrix;
        CVector up = CVector(0.0f, 0.0f, 1.0f);
        CVector r, fw;
        r = CrossProduct(m->up, up);
        r.Normalise();
        fw = CrossProduct(r, m->up);
        fw.Normalise();
        if (fw.x * front->x + fw.y * front->y + fw.z * front->z > 0.0f) {
            CColModel* box = veh->GetColModel();
            float above = veh->GetHeightAboveRoad(); // vtable slot 0xd4 / 4 (CVehicle, 0x6f21c0)
            above = target.z - EntityPosition(veh)->z + above;
            double bc = this->m_fHorizontalAngle;
            float rel = (float)(bc - (veh->GetHeading() - HALF_PI));
            float sideA = asin(fabs(sin(rel)));
            float cornerA = atan2(box->m_vecMax.x, -box->m_vecMin.y);
            float reach;
            if (cornerA < (double)sideA) {
                float x = (HALF_PI - sideA);
                if (x < 0.0)
                    x = 0.0f;
                reach = (float)((STICK_DOWN_WIDTH_ADD + box->m_vecMax.x) / (double)cos(x));
            } else
                reach = (float)((STICK_DOWN_LENGTH_ADD - box->m_vecMin.y) / (double)cos(sideA));
            m = ((CMatrix *)veh->m_matrix);
            float cosRel = cos((float)(bc - (veh->GetHeading() - HALF_PI)));
            double pitch = atan2(m->up.z, m->up.Magnitude2D()) * cosRel;
            maxAlpha = (float)(atan2(above, STICK_DOWN_DIST_LIMIT_MULT * reach) + pitch);
            if (veh->m_nVehicleType == 0 && ((CAutomobile*)veh)->m_nNumContactWheels > 1 && fabs(DotProduct(veh->m_vecTurnSpeed, m->up)) < 0.05000000074505806) {
                double b2 = this->m_fHorizontalAngle;
                float c2 = cos((float)(b2 - (veh->GetHeading() - HALF_PI) + HALF_PI));
                maxAlpha = atan2(m->right.z, m->right.Magnitude2D()) * c2 + maxAlpha;
            }
        }
    }
    targetAlpha = targetAlpha - alphaOffset;
    if (targetAlpha > maxAlpha)
        targetAlpha = maxAlpha;
    else if (targetAlpha < -CAR_CAM_SETTING(14))
        targetAlpha = -CAR_CAM_SETTING(14);
    float alim = gTimeStep * CAR_CAM_SETTING(6);
    float p = pow(CAR_CAM_SETTING(5), gTimeStep);
    float alphaStep = (targetAlpha - this->m_fVerticalAngle) * (1.0f - p);
    if (alphaStep > alim)
        alphaStep = alim;
    else if (alphaStep < -alim)
        alphaStep = -alim;
    // pad input: right stick (scaled by the fov), or the lean stick for kind 0
    float dBeta = (float)-(int)pad->AimWeaponLeftRight(0);
    float dAlpha = (float)(int)pad->AimWeaponUpDown(0);
    if (gUseMouse3rdPerson)
        dAlpha = 0.0f;
    float c = AIMWEAPON_STICK_SENS * AIMWEAPON_STICK_SENS;
    bool autoAlpha = true;
    float fov = (float)(this->m_fFOV / 80.0);
    dBeta = (float)(dBeta * (fabs(dBeta) * c) * (fov * 0.0714285746216774));
    dAlpha = (float)(dAlpha * (fabs(dAlpha) * c) * (fov * 0.04285714402794838));
    if (model == 0x1bb || model == 0x1e6 || model == 0x196 || model == 0x20c || model == 0x250 || model == 0x208 || model == 0x20d || model == 0x212 || model == 0x213)
        dAlpha = 0.0f;
    else if (model == 0x234 || (veh->m_nVehicleType == 0 && (veh->m_nHandlingFlags & 0x20000))) {
        dAlpha = 0.0f;
        dBeta = 0.0f;
    } else
        autoAlpha = false;
    if (DirectionIsLooking != 3) {
        dAlpha = 0.0f;
        dBeta = 0.0f;
    }
    if (kind == 0 && fabs((float)pad->GetSteeringUpDown()) > 120.0 && driver && FirstPrimaryTask(driver) && FirstPrimaryTask(driver)->GetTaskType() != 0x2c0) {
        float v = (float)pad->GetSteeringUpDown();
        dAlpha = (float)(fabs(v) * (AIMWEAPON_STICK_SENS * 0.5 * AIMWEAPON_STICK_SENS) * v * (this->m_fFOV / 80.0 * 0.04285714402794838)) + dAlpha;
    }
    if (dAlpha > 0.0f)
        dAlpha = (float)(dAlpha * 0.5);
    // the mouse: moves heading and pitch directly
    bool mouse = false;
    if (gUseMouse3rdPerson && !pad->DisablePlayerControls) {
        float my = (float)(gMouseCur.y * 2.0);
        float mx = (float)(-gMouseCur.x * 2.0);
        char lock = cls == 4 || cls == 3 ? gEnableMouseFlying : gEnableMouseSteering;
        if ((mx == 0.0f && my == 0.0f) || (!pad->NewState.m_bVehicleMouseLook && lock)) {
            if (gVehicleMouseLookTimeLeft > 0.0f) {
                dAlpha = 0.0f;
                dBeta = 0.0f;
                this->m_fBetaSpeed = 0.0f;
                this->m_fAlphaSpeed = 0.0f;
                targetAlpha = this->m_fVerticalAngle;
                float n = gVehicleMouseLookTimeLeft - gTimeStep;
                mouse = true;
                gVehicleMouseLookTimeLeft = n < 0.0 ? 0.0f : n;
            }
        } else {
            mouse = true;
            float fv = (float)(this->m_fFOV / 80.0);
            dAlpha = my * CCamera::m_fMouseAccelHorzntl * fv;
            dBeta = mx * CCamera::m_fMouseAccelHorzntl * fv;
            this->m_fBetaSpeed = 0.0f;
            this->m_fAlphaSpeed = 0.0f;
            targetAlpha = this->m_fVerticalAngle;
            gVehicleMouseLookTimeLeft = (float)(gFollowCarMouseHoldSeconds * 50.0);
        }
    }
    CPed* pass = veh->m_passengers[0];
    if (pass && FirstPrimaryTask(pass) && FirstPrimaryTask(pass)->GetTaskType() == 0x51d && (((CTaskComplexProstituteSolicit*)FirstPrimaryTask(pass))->m_solicitFlags & 0x100))
        dAlpha = maxAlpha - PROSTITUTE_CAM_ALPHA_ANGLE > this->m_fVerticalAngle ? gTimeStep * PROSTITUTE_CAM_ALPHA_RATE : 0.0f;
    if (autoAlpha) {
        bool level = true;
        if (gLastCamMode != 0x12)
            gAcquiredAlpha = 0;
        else if (gAcquiredAlpha)
            level = false;
        if (level && fabs(alphaOffset + this->m_fVerticalAngle) > 0.05000000074505806)
            dAlpha = (-alphaOffset - this->m_fVerticalAngle) * gStickAlphaFix;
        else
            gAcquiredAlpha = 1;
    }
    dAlpha = CAR_CAM_SETTING(12) * dAlpha;
    dBeta = CAR_CAM_SETTING(12) * dBeta;
    // heading: speed +0xc0 eased towards the turn (+ pad), clamped
    float ease = pow(CAR_CAM_SETTING(8), gTimeStep);
    float slim = CAR_CAM_SETTING(9);
    betaSpeed = dBeta + betaSpeed;
    if (betaSpeed > slim)
        betaSpeed = slim;
    else if (betaSpeed < -slim)
        betaSpeed = -slim;
    double easeM = 1.0f - ease;
    this->m_fBetaSpeed = (float)(this->m_fBetaSpeed * ease + betaSpeed * easeM);
    if (gFollowCarBetaSpeedMin > fabs(this->m_fBetaSpeed))
        this->m_fBetaSpeed = 0.0f;
    if (mouse)
        this->m_fHorizontalAngle = this->m_fHorizontalAngle + dBeta;
    else
        this->m_fHorizontalAngle = gTimeStep * this->m_fBetaSpeed + this->m_fHorizontalAngle;
    if (gCamera.m_bJustCameOutOfGarage)
        this->m_fHorizontalAngle = (GetATanOfXY(front->x, front->y) + PI);
    if (this->m_fHorizontalAngle > PI)
        this->m_fHorizontalAngle = (this->m_fHorizontalAngle - TWO_PI);
    else if (this->m_fHorizontalAngle < -PI)
        this->m_fHorizontalAngle = (this->m_fHorizontalAngle + TWO_PI);
    // pitch: pulled down when too close and too high, speed +0xb0 eased, clamped
    if (kind <= 1 && this->m_fVerticalAngle > targetAlpha && dist <= curDist) {
        int wheels = -1;
        if (veh->m_nVehicleType == 0)
            wheels = ((CAutomobile*)veh)->m_nNumContactWheels;
        else if (veh->m_nVehicleType == 9)
            wheels = ((CBike*)veh)->m_nNoOfContactWheels;
        if (wheels > 1)
            dAlpha = (targetAlpha - this->m_fVerticalAngle) * CREST_HILL_STICK_MULT + dAlpha;
    }
    this->m_fAlphaSpeed = (float)(this->m_fAlphaSpeed * ease + dAlpha * easeM);
    if (dAlpha > 0.0f)
        slim = (float)(slim * 0.5);
    if (this->m_fAlphaSpeed > slim)
        this->m_fAlphaSpeed = slim;
    else if (this->m_fAlphaSpeed < -slim)
        this->m_fAlphaSpeed = -slim;
    if (gFollowCarAlphaSpeedMin > fabs(this->m_fAlphaSpeed))
        this->m_fAlphaSpeed = 0.0f;
    if (mouse) {
        targetAlpha = targetAlpha + dAlpha;
        this->m_fVerticalAngle = dAlpha + this->m_fVerticalAngle;
    } else {
        targetAlpha = gTimeStep * this->m_fAlphaSpeed + targetAlpha;
        this->m_fVerticalAngle = this->m_fVerticalAngle + alphaStep;
    }
    if (this->m_fVerticalAngle > maxAlpha) {
        this->m_fVerticalAngle = maxAlpha;
        this->m_fAlphaSpeed = 0.0f;
    } else if (this->m_fVerticalAngle < -CAR_CAM_SETTING(14)) {
        this->m_fVerticalAngle = -CAR_CAM_SETTING(14);
        this->m_fAlphaSpeed = 0.0f;
    }
    if (gAlphaTol > fabs(gOldAlpha - this->m_fVerticalAngle))
        this->m_fVerticalAngle = gOldAlpha;
    gOldAlpha = this->m_fVerticalAngle;
    if (gBetaTol > fabs(gOldBeta - this->m_fHorizontalAngle))
        this->m_fHorizontalAngle = gOldBeta;
    gOldBeta = this->m_fHorizontalAngle;
    float ca = cos(this->m_fVerticalAngle);
    front->x = -cos(this->m_fHorizontalAngle) * ca;
    front->y = -sin(this->m_fHorizontalAngle) * ca;
    front->z = sin(this->m_fVerticalAngle);
    CVector* src = &m_vecSource;
    src->x = FTrunc(src->x, 4);
    src->y = FTrunc(src->y, 4);
    src->z = FTrunc(src->z, 4);
    GetVectorsReadyForRW();
    gCamera.m_bCamDirectlyBehind = 0; // the original clears both flags with one word store
    gCamera.m_bCamDirectlyInFront = 0;
    src->x = target.x - dist * front->x;
    src->y = target.y - dist * front->y;
    src->z = target.z - dist * front->z;
    targetAlpha = targetAlpha + alphaOffset;
    this->m_vecTargetCoorsForFudgeInter = target;
    this->m_avecTargetHistoryPos[2].x = this->m_avecTargetHistoryPos[0].x;
    this->m_avecTargetHistoryPos[2].y = this->m_avecTargetHistoryPos[0].y;
    this->m_avecTargetHistoryPos[2].z = this->m_avecTargetHistoryPos[0].z;
    float ta = cos(targetAlpha);
    CVector f2;
    f2.x = -cos(this->m_fHorizontalAngle) * ta;
    f2.y = -sin(this->m_fHorizontalAngle) * ta;
    f2.z = sin(targetAlpha);
    this->m_avecTargetHistoryPos[0].x = target.x - f2.x * lookDist;
    this->m_avecTargetHistoryPos[0].y = target.y - f2.y * lookDist;
    this->m_avecTargetHistoryPos[0].z = target.z - lookDist * f2.z;
    this->m_avecTargetHistoryPos[1].x = target.x - dist * f2.x;
    this->m_avecTargetHistoryPos[1].y = target.y - f2.y * dist;
    this->m_avecTargetHistoryPos[1].z = target.z - dist * f2.z;
    SetColVarsVehicle(kind, gCamera.m_nCarZoom);
    if (DirectionIsLooking == 3) {
        gIgnoredEntity = veh;
        gCamera.m_nExtraEntitiesCount = 0;
        gCamera.CameraVehicleModeSpecialCases(veh);
        if (veh->m_vehicleFlagBytes[1] & 4)
            gTopSphereCastTest = 1;
        gCamera.CameraColDetAndReact(src, &target);
        gCamera.ImproveNearClip(veh, 0, src, &target);
        gIgnoredEntity = 0;
        src->x = FTrunc(src->x, 4);
        src->y = FTrunc(src->y, 4);
        src->z = FTrunc(src->z, 4);
    }
    gCamera.m_bCamDirectlyBehind = 0;
    gCamera.m_bCamDirectlyInFront = 0;
    src->x = FTrunc(src->x, 4);
    src->y = FTrunc(src->y, 4);
    src->z = FTrunc(src->z, 4);
    GetVectorsReadyForRW();
    gTargetCoordsForLookingBehind = target;
}

// 0x533d20
void CCam::Process_Cam_TwoPlayer() {
    CCam* param_1 = this;
    CVector* puVar1;
    char cVar4;
    short sVar5;
    unsigned int uVar6;
    CVector* puVar8;
    CPlayerPed* iVar9;
    unsigned int uVar10;
    double fVar11;
    unsigned int uVar12;
    unsigned int uVar13;
    unsigned int uVar14;
    CColPoint colPoint; // ProcessLineOfSight's collision point (0x2c bytes)
    CVector local_48;
    CVector local_3c;
    CVector local_30; // written by Process_Cam_TwoPlayer_CalcSource as three floats, passed to Process_Cam_TwoPlayer_TestLOSs by value
    float local_18;
    float local_14;
    float local_10;
    float local_c;
    float local_8;

    cVar4 = CPad::GetPad(0)->CycleCameraModeUpJustDown();
    if (cVar4 != '\0') {
        g2PlayerPedInFocus = (-(unsigned int)(g2PlayerPedInFocus != 0) & 0xfffffffe) + 2;
    } else if (CPad::GetPad(1)->CycleCameraModeUpJustDown() != '\0') {
        g2PlayerPedInFocus = -(unsigned int)(g2PlayerPedInFocus != 1) + 2;
    }
    if (g2PlayerPedInFocus == 0) {
        CVector* pos;
        if (((gPlayerInfos[0].m_ped->m_nPedFlags & 0x100) != 0) &&
            (iVar9 = (CPlayerPed*)gPlayerInfos[0].m_ped->m_pVehicle, iVar9 != 0)) {
            this->m_pCamTargetEntity = (CEntity*)(intptr_t)iVar9;
            if (((intptr_t)iVar9->m_matrix) == 0) {
                pos = iVar9->m_placement.GetPos();
            } else {
                pos = &iVar9->m_matrix->pos;
            }
            ((CCam*)((intptr_t)this))->Process_FollowCar_SA(pos, 0.0f, 0.0f, 0.0f, 0);
            this->m_pCamTargetEntity = gPlayerInfos[0].m_ped;
            m_bResetStatics = 0;
            return;
        }
        if (gPlayerInfos[0].m_ped->m_matrix == 0) {
            pos = gPlayerInfos[0].m_ped->m_placement.GetPos();
        } else {
            pos = &gPlayerInfos[0].m_ped->m_matrix->pos;
        }
        Process_FollowPed_SA(pos, 0.0f, 0.0f, 0.0f, 0);
        m_bResetStatics = 0;
        return;
    }
    if (g2PlayerPedInFocus == 1) {
        if (((gPlayerInfos[1].m_ped->m_nPedFlags & 0x100) != 0) &&
            (iVar9 = (CPlayerPed*)gPlayerInfos[1].m_ped->m_pVehicle, iVar9 != 0)) {
            this->m_pCamTargetEntity = (CEntity*)(intptr_t)iVar9;
            CVector* pos;
            if (((intptr_t)iVar9->m_matrix) == 0) {
                pos = iVar9->m_placement.GetPos();
            } else {
                pos = &iVar9->m_matrix->pos;
            }
            ((CCam*)((intptr_t)this))->Process_FollowCar_SA(pos, 0.0f, 0.0f, 0.0f, 0);
            this->m_pCamTargetEntity = gPlayerInfos[0].m_ped;
            m_bResetStatics = 0;
            return;
        }
        this->m_pCamTargetEntity = gPlayerInfos[1].m_ped;
        CVector* pos2;
        if (gPlayerInfos[1].m_ped->m_matrix == 0) {
            pos2 = gPlayerInfos[1].m_ped->m_placement.GetPos();
        } else {
            pos2 = &gPlayerInfos[1].m_ped->m_matrix->pos;
        }
        Process_FollowPed_SA(pos2, 0.0f, 0.0f, 0.0f, 0);
        this->m_pCamTargetEntity = gPlayerInfos[0].m_ped;
        m_bResetStatics = 0;
        return;
    }
    this->m_fVerticalAngle = -0.5235988f;
    this->m_fAlphaSpeed = 0.0f;
    uVar6 = 0;
    do {
        uVar10 = uVar6 + 1;
        int iHalf = (int)uVar10 / 2;
        if ((uVar6 & 1) == 0) {
            local_c = param_1->m_fHorizontalAngle - (float)iHalf * (float)0.15000000596046448;
        } else {
            local_c = (float)0.15000000596046448 * (float)iHalf + param_1->m_fHorizontalAngle;
        }
        this->Process_Cam_TwoPlayer_CalcSource(local_c, &local_30.x, &local_3c.x, &param_1->m_vecTargetCoorsForFudgeInter.x);
        cVar4 = this->Process_Cam_TwoPlayer_TestLOSs(local_30);
        if (cVar4 != '\0') {
            gLastTime2PlayerCameraWasOK = gTimeMs;
            uVar10 = uVar6;
            break;
        }
        uVar6 = uVar10;
    } while ((int)uVar10 < 0x15);
    if (uVar10 == 0x15) {
        local_c = param_1->m_fHorizontalAngle;
    LAB_00533e39:
        gLastTime2PlayerCameraCollided = gTimeMs;
    } else if (0 < (int)uVar10) goto LAB_00533e39;
    if (m_bResetStatics != '\0') {
        param_1->m_fHorizontalAngle = local_c;
    }
    local_8 = local_c;
    if (local_c <= param_1->m_fHorizontalAngle + (float)3.1415927410125732) {
        if (local_c < param_1->m_fHorizontalAngle - (float)3.1415927410125732) {
            local_8 = (float)6.2831854820251465 + local_c;
        }
    } else {
        local_8 = local_c - (float)6.2831854820251465;
    }
    local_8 = (local_8 - param_1->m_fHorizontalAngle) * (float)0.20000000298023224;
    {
        float fVar2 = 0.1f;
        if (((float)0.1f < local_8) || (fVar2 = -0.1f, local_8 < (float)-0.1f)) {
            local_8 = fVar2;
        }
    }
    local_8 = local_8 + param_1->m_fHorizontalAngle;
    local_10 = 0.0;
    if ((uVar10 != 0) || (gTimeMs < gLastTime2PlayerCameraCollided + 1000)) goto LAB_0053412f;
    {
    CVector local_24;
    local_24.x = gPlayerInfos[0].m_ped->m_vecMoveSpeed.x + gPlayerInfos[1].m_ped->m_vecMoveSpeed.x;
    local_24.y = gPlayerInfos[0].m_ped->m_vecMoveSpeed.y + gPlayerInfos[1].m_ped->m_vecMoveSpeed.y;
    local_24.z = gPlayerInfos[0].m_ped->m_vecMoveSpeed.z + gPlayerInfos[1].m_ped->m_vecMoveSpeed.z;
    if (local_24.z * local_24.z + local_24.y * local_24.y + local_24.x * local_24.x <= 0.01f) {
    LAB_00534073:
        local_c = local_c - (float)0.15000000596046448;
    } else {
        local_18 = gTwoPlayerDiffBetaSwing * gTimeStep;
        local_14 = gTwoPlayerDiffBetaSwingCap * gTimeStep;
        fVar11 = (double)(float)atan2((double)-local_24.x, (double)local_24.y); // the heading of the two players' summed speed
        local_10 = (float)fVar11 - (float)1.5707963705062866;
        if (local_10 - local_8 <= (float)3.1415927410125732) {
            if (local_10 - local_8 < (float)-3.1415927410125732) {
                local_10 = local_10 + (float)6.2831854820251465;
            }
        } else {
            local_10 = local_10 - (float)6.2831854820251465;
        }
        fVar11 = (double)local_24.Magnitude();
        fVar11 = fVar11 * (double)local_18;
        if ((double)1 < fVar11) {
            fVar11 = (double)1;
        }
        local_10 = (local_10 - local_8) * (float)fVar11;
        if (local_10 <= local_14) {
            local_14 = -local_14;
            if (local_10 < local_14) {
                local_10 = local_14;
            }
        } else {
            local_10 = local_14;
        }
        if (local_10 <= 0.01f) {
            if (local_10 < 0.01f) goto LAB_00534073;
        } else {
            local_c = local_c + (float)0.15000000596046448;
        }
    }
    local_18 = ABS(local_10);
    if (0.01f < local_18) {
        this->Process_Cam_TwoPlayer_CalcSource(local_c, &local_30.x, &local_3c.x, &param_1->m_vecTargetCoorsForFudgeInter.x);
        cVar4 = this->Process_Cam_TwoPlayer_TestLOSs(local_30);
        if (cVar4 == '\0') {
            if (((0.0 < local_10) && (0.0 < param_1->m_fBetaSpeed)) ||
                (local_10 < 0.0 && (param_1->m_fBetaSpeed < 0.0))) {
                this->m_fBetaSpeed = 0.0f;
            }
            local_10 = 0.0;
            gLastTime2PlayerCameraCollided = gTimeMs;
        }
    }
    }
LAB_0053412f:
    local_8 = local_10 + local_8;
    if (local_8 <= param_1->m_fHorizontalAngle + (float)3.1415927410125732) {
        if (local_8 < param_1->m_fHorizontalAngle - (float)3.1415927410125732) {
            local_8 = local_8 + (float)6.2831854820251465;
        }
    } else {
        local_8 = local_8 - (float)6.2831854820251465;
    }
    if ((float)1.0 <= gTimeStep) {
        local_18 = gTimeStep;
    } else {
        local_18 = 1.0;
    }
    local_10 = (local_8 - param_1->m_fHorizontalAngle) / local_18;
    fVar11 = pow(0.8f, local_18);
    local_18 = (float)fVar11;
    local_14 = gTwoPlayerDiffBetaCap;
    if ((uVar10 == 0) && (gLastTime2PlayerCameraCollided + 1000 <= gTimeMs)) {
        iVar9 = gPlayerInfos[0].m_ped;
        sVar5 = CPad::GetPad(0)->AimWeaponLeftRight((CPed*)iVar9);
        local_8 = (float)-(int)sVar5;
        iVar9 = gPlayerInfos[1].m_ped;
        sVar5 = CPad::GetPad(1)->AimWeaponLeftRight((CPed*)iVar9);
        float fVar2 = local_8 - (float)(int)sVar5;
        float fVar3 = 128.0f;
        if ((fVar2 <= 128.0f) && (fVar3 = fVar2, fVar2 < -128.0f)) {
            fVar3 = -128.0f;
        }
        local_8 = (param_1->m_fFOV / (float)80.0) * (float)0.0714285746216774 *
                  AIMWEAPON_STICK_SENS * AIMWEAPON_STICK_SENS * ABS(fVar3) * fVar3;
        if (local_8 <= 0.01f) {
            if (local_8 < 0.01f) {
                local_c = local_c - (float)0.15000000596046448;
            }
        } else {
            local_c = local_c + (float)0.15000000596046448;
        }
        if (0.01f < ABS(local_8)) {
            this->Process_Cam_TwoPlayer_CalcSource(local_c, &local_30.x, &local_3c.x, &param_1->m_vecTargetCoorsForFudgeInter.x);
            cVar4 = this->Process_Cam_TwoPlayer_TestLOSs(local_30);
            if (cVar4 == '\0') {
                if (((0.0 < local_8) && (0.0 < param_1->m_fBetaSpeed)) ||
                    (local_8 < 0.0 && (param_1->m_fBetaSpeed < 0.0))) {
                    this->m_fBetaSpeed = 0.0f;
                }
                local_8 = 0.0;
                gLastTime2PlayerCameraCollided = gTimeMs;
            }
        }
        local_10 = local_8 + local_10;
    }
    if (local_10 <= local_14) {
        local_14 = -local_14;
        if (local_10 < local_14) {
            local_10 = local_14;
        }
    } else {
        local_10 = local_14;
    }
    puVar1 = &param_1->m_vecSource;
    {
    float fVar2 = (1.0 - local_18) * local_10 + param_1->m_fBetaSpeed * local_18;
    param_1->m_fBetaSpeed = fVar2;
    fVar2 = fVar2 * gTimeStep + param_1->m_fHorizontalAngle;
    param_1->m_fHorizontalAngle = fVar2;
    this->Process_Cam_TwoPlayer_CalcSource(fVar2, &puVar1->x, &param_1->m_vecFront.x, &param_1->m_vecTargetCoorsForFudgeInter.x);
    } // (the draft's `(float*)param_1 + 400` is the byte offset 0x190)
    if ((uVar10 == 0x15) && (500 < gTimeMs - gLastTime2PlayerCameraWasOK)) {
        CEntity* local_entity = 0;
        gCurCamColVars = 5;
        cVar4 = (int)ProcessLineOfSight(&param_1->m_vecTargetCoorsForFudgeInter, puVar1, &colPoint, &local_entity, 1, 0, 0, 0, 0, 1, 1, 0);
        if (cVar4 != '\0') {
            puVar1->x = colPoint.point.x;
            this->m_vecSource.y = colPoint.point.y;
            this->m_vecSource.z = colPoint.point.z;
        }
        if ((gPrintFocusHelpTimer < gTimeMs) && (gPrintFocusHelpCounter < 6)) {
            uVar14 = 0;
            uVar13 = 0;
            uVar12 = 0;
            SetHelpMessage(gText.Get("WRN2_2P"), uVar12, uVar13, uVar14);
            gPrintFocusHelpTimer = gTimeMs + 60000;
            gPrintFocusHelpCounter = gPrintFocusHelpCounter + 1;
        }
    }
    puVar1 = &param_1->m_vecUp;
    local_30.x = 0.0f;
    local_30.y = 0.0f;
    puVar1->x = 0.0f;
    local_30.z = 1.0f;
    this->m_vecUp.y = 0.0f;
    this->m_vecUp.z = 1.0f;
    (&param_1->m_vecUp)->Normalise();
    local_48 = CrossProduct(*puVar1, param_1->m_vecFront);
    local_48.Normalise();
    local_3c = CrossProduct(param_1->m_vecFront, local_48);
    puVar8 = &local_3c;
    puVar1->x = puVar8->x;
    this->m_vecUp.y = puVar8->y;
    this->m_vecUp.z = puVar8->z;
    (&param_1->m_vecUp)->Normalise();
    this->m_fFOV = 70.0f;
    m_bResetStatics = 0;
    return;
}

// 0x534690
void CCamera::ProcessObbeCinemaCameraCar() {
    static int OldMode = -1; // 0x93f634
    static unsigned int TimeForNext; // 0xbfd498

    char cVar1;
    int iVar3 = 0;
    int& f634 = OldMode;
    signed char& ea11 = gbCineyCamMessageDisplayed;
    signed char& ea13 = gCinematicModeSwitchDir;
    if (gDidWeProcessAnyCinemaCam == '\0') {
        f634 = -1;
        if ((0 < ea11) && (this->m_bCinemaCamera == '\0')) {
            ea11 = ea11 - 1;
            char* uVar2 = gText.Get("CINCAM");
            SetHelpMessage(uVar2, 1, 0, 0);
        }
        gCinemaCamStartedThisFrame = 1;
        if (gDidWeProcessAnyCinemaCam == '\0') goto LAB_00534710;
    }
    cVar1 = ((CCamera*)(intptr_t)(this))->IsItTimeForNewcam((&SequenceOfCarCams)[f634], TimeForNext);
    if (cVar1 == '\0') {
        this->m_nModeObbeCamIsInForCar = f634;
        gDidWeProcessAnyCinemaCam = 1;
        return;
    }
LAB_00534710:
    f634 = (ea13 + f634) % 0xb;
    if (f634 < 0) {
        f634 = 10;
    } else if (10 < f634) {
        f634 = 0;
    }
    cVar1 = (int)TryToStartNewCamMode((&SequenceOfCarCams)[f634]);
    for (; (cVar1 == '\0' && (iVar3 < 0xc)); iVar3 = iVar3 + 1) {
        f634 = (ea13 + f634) % 0xb;
        if (f634 < 0) {
            f634 = 10;
        } else if (10 < f634) {
            f634 = 0;
        }
        cVar1 = (int)TryToStartNewCamMode((&SequenceOfCarCams)[f634]);
    }
    TimeForNext = gTimeMs;
    if (10 < iVar3) {
        f634 = 0xb;
        TryToStartNewCamMode(gCarCamFallback);
        this->m_nModeObbeCamIsInForCar = f634;
        gDidWeProcessAnyCinemaCam = 1;
        return;
    }
    this->m_nModeObbeCamIsInForCar = f634;
    gDidWeProcessAnyCinemaCam = 1;
}

// 0x534810
void CCamera::ProcessObbeCinemaCameraTrain() {
    static int OldMode = -1; // 0x93f638
    static unsigned int TimeForNext; // 0xbfd49c

    int iVar3 = 0;
    int& f638 = OldMode;
    signed char& ea11 = gbCineyCamMessageDisplayed;
    signed char& ea13 = gCinematicModeSwitchDir;
    if (gDidWeProcessAnyCinemaCam == '\0') {
        f638 = -1;
        if ((0 < ea11) && (this->m_bCinemaCamera == '\0')) {
            ea11 = ea11 - 1;
            char* uVar2 = gText.Get("CINCAM");
            SetHelpMessage(uVar2, 1, 0, 0);
        }
        gCinemaCamStartedThisFrame = 1;
        if (gDidWeProcessAnyCinemaCam == '\0') goto LAB_00534890;
    }
    char cVar1 = ((CCamera*)(intptr_t)(this))->IsItTimeForNewcam((&SequenceOfTrainCams)[f638], TimeForNext);
    if (cVar1 == '\0') {
        this->m_nModeObbeCamIsInForCar = f638;
        gDidWeProcessAnyCinemaCam = 1;
        return;
    }
LAB_00534890:
    f638 = (ea13 + f638) % 6;
    if (f638 < 0) {
        f638 = 5;
    } else if (5 < f638) {
        f638 = 0;
    }
    cVar1 = (int)TryToStartNewCamMode((&SequenceOfTrainCams)[f638]);
    for (; (cVar1 == '\0' && (iVar3 < 7)); iVar3 = iVar3 + 1) {
        f638 = (ea13 + f638) % 6;
        if (f638 < 0) {
            f638 = 5;
        } else if (5 < f638) {
            f638 = 0;
        }
        cVar1 = (int)TryToStartNewCamMode((&SequenceOfTrainCams)[f638]);
    }
    TimeForNext = gTimeMs;
    if (5 < iVar3) {
        f638 = 6;
        TryToStartNewCamMode(gTrainCamFallback);
        this->m_nModeObbeCamIsInForCar = f638;
        gDidWeProcessAnyCinemaCam = 1;
        return;
    }
    this->m_nModeObbeCamIsInForCar = f638;
    gDidWeProcessAnyCinemaCam = 1;
}

// 0x534990
void CCamera::ProcessObbeCinemaCameraHeli() {
    static int OldMode = 14; // 0x93f63c
    static unsigned int TimeForNext; // 0xbfd4a0

    CCamera* param_1 = this;
    int iVar3 = 0;
    int one = 1;
    if (gDidWeProcessAnyCinemaCam == '\0') {
        OldMode = -1;
        if ((gbCineyCamMessageDisplayed > 0) && (this->m_bCinemaCamera == '\0')) {
            gbCineyCamMessageDisplayed -= 1;
            SetHelpMessage((const char*)((intptr_t)gText.Get("CINCAM")), one, iVar3, iVar3);
        }
        gCinemaCamStartedThisFrame = (unsigned char)one;
        if (gDidWeProcessAnyCinemaCam == '\0') goto LAB_534a19;
    }
    if (!CameraObscuredByWaterLevel()) {
        if ((char)this->IsItTimeForNewcam((&SequenceOfHeliCams)[OldMode], TimeForNext) == 0)
            goto LAB_534aea;
    }
LAB_534a19:
    OldMode = ((int)gCinematicModeSwitchDir + OldMode) % 7;
    if (OldMode < 0) {
        OldMode = 6;
    } else if (OldMode > 6) {
        OldMode = 0;
    }
    if (TryToStartNewCamMode((&SequenceOfHeliCams)[OldMode]))
        goto LAB_534b0b;
    for (;;) {
        if (iVar3 > 7) break;
        OldMode = ((int)gCinematicModeSwitchDir + OldMode) % 7;
        if (OldMode < 0) {
            OldMode = 6;
        } else if (OldMode > 6) {
            OldMode = 0;
        }
        iVar3 = iVar3 + one;
        if (TryToStartNewCamMode((&SequenceOfHeliCams)[OldMode])) {
            if (iVar3 < 7) goto LAB_534b0b;
            break;
        }
    }
    OldMode = 7;
    if ((short)param_1->m_cams[(unsigned int)this->m_nActiveCam].m_nMode != 0x12) {
        TryToStartNewCamMode(0x1d);
        TimeForNext = gTimeMs;
    }
LAB_534aea:
LAB_534b0b:
    this->m_nModeObbeCamIsInForCar = OldMode;
    gDidWeProcessAnyCinemaCam = 1;
}

// 0x534b20
void CCamera::ProcessObbeCinemaCameraPlane() {
    static int OldMode = -1; // 0x93f640
    static unsigned int TimeForNext; // 0xbfd4a4

    CCamera* param_1 = this;
    int iVar3 = 0;
    int one = 1;
    if (gDidWeProcessAnyCinemaCam == '\0') {
        OldMode = -1;
        gCinemaCamStartedThisFrame = (unsigned char)one;
        if ((gbCineyCamMessageDisplayed > 0) && (this->m_bCinemaCamera == '\0')) {
            gbCineyCamMessageDisplayed -= 1;
            SetHelpMessage((const char*)((intptr_t)gText.Get("CINCAM")), one, iVar3, iVar3);
        }
        if (gDidWeProcessAnyCinemaCam == '\0') goto LAB_534ba9;
    }
    if (!CameraObscuredByWaterLevel()) {
        if ((char)this->IsItTimeForNewcam((&SequenceOfPlaneCams)[OldMode], TimeForNext) == 0)
            goto LAB_534c7a;
    }
LAB_534ba9:
    OldMode = ((int)gCinematicModeSwitchDir + OldMode) % 6;
    if (OldMode < 0) {
        OldMode = 5;
    } else if (OldMode > 5) {
        OldMode = 0;
    }
    if (TryToStartNewCamMode((&SequenceOfPlaneCams)[OldMode]))
        goto LAB_534c8a;
LAB_534bf1:
    if (iVar3 > 6) goto LAB_534c41;
    OldMode = ((int)gCinematicModeSwitchDir + OldMode) % 6;
    if (OldMode < 0) {
        OldMode = 5;
    } else if (OldMode > 5) {
        OldMode = 0;
    }
    iVar3 = iVar3 + one;
    if (!TryToStartNewCamMode((&SequenceOfPlaneCams)[OldMode])) goto LAB_534bf1;
    if (iVar3 < 6) goto LAB_534c8a;
LAB_534c41:
    OldMode = 6;
    if ((short)param_1->m_cams[(unsigned int)this->m_nActiveCam].m_nMode != 0x12) {
        TryToStartNewCamMode(0x1d);
        TimeForNext = gTimeMs;
    }
LAB_534c7a:
LAB_534c8a:
    this->m_nModeObbeCamIsInForCar = OldMode;
    gDidWeProcessAnyCinemaCam = 1;
}

// 0x534cb0
void CCamera::ProcessObbeCinemaCameraBoat() {
    static int OldMode = 14; // 0x93f644
    static unsigned int TimeForNext; // 0xbfd4a8

    CCamera* param_1 = this;
    int iVar3 = 0;
    int one = 1;
    if (gDidWeProcessAnyCinemaCam == '\0') {
        OldMode = -1;
        if ((gbCineyCamMessageDisplayed > 0) && (this->m_bCinemaCamera == '\0')) {
            gbCineyCamMessageDisplayed -= 1;
            SetHelpMessage((const char*)((intptr_t)gText.Get("CINCAM")), one, iVar3, iVar3);
        }
        gCinemaCamStartedThisFrame = (unsigned char)one;
        if (gDidWeProcessAnyCinemaCam == '\0') goto LAB_534d30;
    }
    if (this->IsItTimeForNewcam((&SequenceOfBoatCams)[OldMode], TimeForNext) == 0)
        goto LAB_534e01;
LAB_534d30:
    OldMode = ((int)gCinematicModeSwitchDir + OldMode) % 3;
    if (OldMode < 0) {
        OldMode = 2;
    } else if (OldMode > 2) {
        OldMode = 0;
    }
    if (TryToStartNewCamMode((&SequenceOfBoatCams)[OldMode]))
        goto LAB_534e01;
    while (iVar3 <= 3) {
        OldMode = ((int)gCinematicModeSwitchDir + OldMode) % 3;
        if (OldMode < 0) {
            OldMode = 2;
        } else if (OldMode > 2) {
            OldMode = 0;
        }
        iVar3 = iVar3 + one;
        if (TryToStartNewCamMode((&SequenceOfBoatCams)[OldMode])) {
            if (iVar3 < 3) goto LAB_534e01;
            break;
        }
    }
    OldMode = 3;
    if ((short)param_1->m_cams[(unsigned int)this->m_nActiveCam].m_nMode != 0x12) {
        TryToStartNewCamMode(0x1d);
        TimeForNext = gTimeMs;
    }
LAB_534e01:
    this->m_nModeObbeCamIsInForCar = OldMode;
    gDidWeProcessAnyCinemaCam = 1;
}

#undef CAR_CAM_SETTING

// The sub-camera's per-frame update: works out the target position, heading and speed of the
// target entity (+0x21c), then runs the function of the mode (+0xc).
// 0x534e40
void CCam::Process() {
    static char USE_FOLLOWPED_SA_WITH_MOUSE = 1; // 0x93f648

    if (!((float)gIdleCam.m_IdleTickerFrames > gIdleCam.m_TimeControlsIdleForIdleToKickIn))
        gInterestingEvents.m_scanFlags &= 0xfe;
    if (gCamera.m_cams[gCamera.m_nActiveCam].GetMode() != 4) {
        gInterestingEvents.m_scanFlags &= 0xfe;
        gIdleCam.m_IdleTickerFrames = 0;
    }
    float speed = 0.0f;
    CEntity** tgt = &m_pCamTargetEntity;
    float heading = 0.0f;
    if (!*tgt) {
        *tgt = gCamera.m_pFollowedEntity;
        (*tgt)->RegisterReference(tgt);
    }
    if (gCrossHair[0].m_IsFlightCrossHair == 1) {
        CPed* p = (CPed*)FindPlayerPed(-1);
        if (!p || !p->m_pVehicle || p->m_pVehicle->m_modelIndex != 0x208)
            ClearCrossHairImmediately(0);
    }
    m_nFrameNumWereAt += 1;
    if (m_nFrameNumWereAt > m_nDoCollisionCheckEveryNumOfFrames)
        m_nFrameNumWereAt = 1;
    m_bCollisionChecksOn = m_nFrameNumWereAt == (unsigned char)this->m_nDoCollisionChecksOnFrameNum /* the original compares the dword at +0x14 (bytes +0x15..+0x17 are always 0: the ctor clears them, 0x515ed0 stores only the byte) */;
    CVector target;
    if (m_bCamLookingAtVector) {
        target = this->m_vecCamFixedModeVector;
    } else {
        CEntity* e = *tgt;
        if (e->m_type == 2) {
            // a vehicle: speed along its heading (forwards up to 1 at 0.9, backwards to -0.5 at 0.9)
            target = *EntityPosition(e);
            heading = EntityHeading(e);
            CVector dir;
            dir.x = 0.0f;
            dir.y = 0.0f;
            dir.z = 0.0f;
            dir.x = EnsureEntityMatrix(*tgt)->up.x;
            dir.y = EnsureEntityMatrix(*tgt)->up.y;
            dir.Normalise();
            float len = sqrt(dir.y * dir.y + dir.x * dir.x);
            if (len != 0.0f) {
                dir.x /= len;
                dir.y /= len;
            }
            e = *tgt;
            float a = ((CPhysical*)e)->m_vecMoveSpeed.x * dir.x;
            float b2 = ((CPhysical*)e)->m_vecMoveSpeed.y * dir.y;
            float m2 = a * a + b2 * b2;
            if (a + b2 > 0.0f) {
                speed = sqrt(m2) / 0.9f;
                if (speed > 1.0f)
                    speed = 1.0f;
            } else {
                speed = sqrt(m2) / 1.8f;
                if (speed > 0.5f)
                    speed = 0.5f;
                speed = -speed;
            }
            this->m_fSpeedVar = this->m_fSpeedVar * 0.895f + speed * 0.105f;
            if (this->m_nDirectionWasLooking != 3) {
                if (!CPad::GetPad(0)->GetLookBehindForCar() || CPad::GetPad(0)->GetLookLeft() || CPad::GetPad(0)->GetLookRight())
                    gCamera.m_bCamDirectlyBehind = 1;
            }
        } else {
            if (e == FindPlayerPed(-1)) {
                CVector pos = *EntityPosition(FindPlayerPed(-1));
                if (FindPlayerPed(-1)->m_intelligence->GetTaskClimb()) {
                    CPedIntelligence* in = FindPlayerPed(-1)->m_intelligence;
                    ((CTaskSimpleClimb*)in->GetTaskClimb())->GetCameraTargetPos(FindPlayerPed(-1), &pos);
                }
                CVector* sm = &vecPedPosEst;
                CVector* vel = &vecPedPosTrend;
                CVector d;
                d.x = sm->x - pos.x;
                d.y = sm->y - pos.y;
                d.z = sm->z - pos.z;
                float d2 = d.x * d.x + d.y * d.y + d.z * d.z;
                if (d2 > 9.0f || gTimeStep < 0.2f || Using3rdPersonMouseCam() || gCamera.m_bCamDirectlyBehind || gCamera.m_bCamDirectlyInFront) {
                    target = pos;
                    vel->x = 0.0f;
                    vel->y = 0.0f;
                    vel->z = 0.0f;
                } else if (FindPlayerPed(-1)->m_intelligence->GetTaskFighting() && GetMode() == 0x35) {
                    float k = pow(PLAYERFIGHT_LEVEL_SMOOTHING_CONST, gTimeStep);
                    float km = 1.0f - k;
                    target.x = sm->x * k + pos.x * km;
                    target.y = sm->y * k + pos.y * km;
                    target.z = sm->z * k + pos.z * km;
                    vel->x = 0.0f;
                    vel->y = 0.0f;
                    vel->z = 0.0f;
                } else {
                    // a spring towards the ped: position blend a (+ predicted), velocity blend b
                    float a = 1.0f - pow(PLAYERPED_LEVEL_SMOOTHING_CONST_INV, gTimeStep);
                    float b = 1.0f - pow(PLAYERPED_TREND_SMOOTHING_CONST_INV, gTimeStep);
                    CVector pred;
                    pred.x = vel->x * gTimeStep + sm->x;
                    pred.y = sm->y + vel->y * gTimeStep;
                    pred.z = sm->z + gTimeStep * vel->z;
                    target.x = pos.x * a + pred.x * (1.0f - a);
                    target.y = pos.y * a + pred.y * (1.0f - a);
                    target.z = pos.z;
                    float dt = gTimeStep;
                    if (!(dt > 1.0f))
                        dt = 1.0f;
                    CVector dv, out;
                    dv.x = (target.x - sm->x) * b;
                    dv.y = (target.y - sm->y) * b;
                    dv.z = (target.z - sm->z) * b;
                    CVector* q = (&(out = (dv / dt)));
                    float vx = (1.0f - b) * vel->x + q->x;
                    float vy = (1.0f - b) * vel->y + q->y;
                    vel->x = vx;
                    vel->y = vy;
                    vel->z = 0.0f;
                }
                sm->x = target.x;
                sm->y = target.y;
                sm->z = target.z;
            } else
                target = *EntityPosition(e);
            heading = EntityHeading(*tgt);
            speed = 0.0f;
            this->m_fSpeedVar = 0.0f;
        }
    }
    this->m_nDirectionWasLooking = DirectionIsLooking;
    DirectionIsLooking = 3;
    if (&gCamera.m_cams[gCamera.m_nActiveCam] == this) {
        bool notBlending = gCamera.m_bTransitionState == 0;
        short mode = GetMode();
        if ((mode == 0x12 || mode == 0x10 || mode == 0x16 || mode == 3) && (*tgt)->m_type == 2) {
            notBlending = *tgt && (((CVehicle*)*tgt)->GetVehicleAppearance() == 3 || ((CVehicle*)*tgt)->GetVehicleAppearance() == 5);
            if (CPad::GetPad(0)->GetLookBehindForCar()) {
                gCamera.m_bTransitionState = 0;
                gCamera.m_bDoingSpecialInterp = 0;
                gCamera.m_bWaitForInterpolToFinish = 0;
                if (this->m_nDirectionWasLooking != 0)
                    gCamera.m_bJust_Switched = 1;
                DirectionIsLooking = 0;
            } else if (CPad::GetPad(0)->GetLookLeft() && !notBlending) {
                gCamera.m_bTransitionState = 0;
                gCamera.m_bDoingSpecialInterp = 0;
                gCamera.m_bWaitForInterpolToFinish = 0;
                if (this->m_nDirectionWasLooking != 1)
                    gCamera.m_bJust_Switched = 1;
                DirectionIsLooking = 1;
            } else if (CPad::GetPad(0)->GetLookRight() && !notBlending) {
                gCamera.m_bTransitionState = 0;
                gCamera.m_bDoingSpecialInterp = 0;
                gCamera.m_bWaitForInterpolToFinish = 0;
                if (this->m_nDirectionWasLooking != 2)
                    gCamera.m_bJust_Switched = 1;
                DirectionIsLooking = 2;
            } else {
                if (this->m_nDirectionWasLooking != 3)
                    gCamera.m_bJust_Switched = 1;
                DirectionIsLooking = 3;
            }
        } else if (mode == 4 && (*tgt)->m_type == 3) {
            if (CPad::GetPad(0)->GetLookBehindForPed()) {
                if (this->m_nDirectionWasLooking != 0 && notBlending)
                    gCamera.m_bJust_Switched = 1;
                DirectionIsLooking = 0;
            } else {
                if (this->m_nDirectionWasLooking != 3)
                    gCurDistForCam = 1.0f;
                DirectionIsLooking = 3;
            }
        } else if (mode == 0x35) {
            if (this->m_nDirectionWasLooking != 3)
                gCurDistForCam = 1.0f;
            DirectionIsLooking = 3;
        }
    }
    if (gCamera.m_bJust_Switched) {
        gCurDistForCam = 1.0f;
        gCamera.m_bResetOldMatrix = 1;
    }
    short mode = GetMode();
    if (mode != 3 && mode != 0x12 && mode != 0x16 && mode != 0x10 && mode != 0x31)
        gSpeedFXUserFlagCurrentFrame = 0;
    gbFirstPersonRunThisFrame = 0;
    switch (GetMode()) {
        case 3:
        case 0x12:
        case 0x16: Process_FollowCar_SA(&target, heading, this->m_fSpeedVar, speed, false); break;
        case 4:
            if (gUseMouse3rdPerson && !USE_FOLLOWPED_SA_WITH_MOUSE)
                Process_FollowPedWithMouse(&target, heading, this->m_fSpeedVar, speed);
            else
                Process_FollowPed_SA(&target, heading, this->m_fSpeedVar, speed, false);
            break;
        case 7:
        case 0x22:
        case 0x2d:
        case 0x2e: Process_M16_1stPerson(&target, heading, this->m_fSpeedVar, speed); break;
        case 8: Process_Rocket(&target, heading, this->m_fSpeedVar, speed, false); break;
        case 0x33: Process_Rocket(&target, heading, this->m_fSpeedVar, speed, true); break;
        case 0x35:
        case 0x37:
        case 0x41: Process_AimWeapon(&target, heading, this->m_fSpeedVar, speed); break;
        case 0xe: Process_WheelCam(&target, heading, this->m_fSpeedVar, speed); break;
        case 0xf: Process_Fixed(&target, heading, this->m_fSpeedVar, speed); break;
        case 0x23: Process_SpecialFixedForSyphon(&target, heading, this->m_fSpeedVar, speed); break;
        case 0x10: Process_1stPerson(&target, heading, this->m_fSpeedVar, speed); break;
        case 0x11: Process_FlyBy(&target, heading, this->m_fSpeedVar, speed); break;
        case 0x1d:
            ProcessPedsDeadBaby();
            gCamera.m_bPlayerIsInGarage = 0;
            gCamera.m_bJustCameOutOfGarage = 0;
            break;
        case 0x30: Process_Cam_TwoPlayer(); break;
        case 0x31: Process_Cam_TwoPlayer_InCarAndShooting(); break;
        case 0x32: Process_Cam_TwoPlayer_Separate_Cars(); break;
        case 0x36: Process_Cam_TwoPlayer_Separate_Cars_TopDown(); break;
        case 0x2c: Process_Editor(&target, heading, this->m_fSpeedVar, speed); break;
        case 0x27:
        case 0x28:
        case 0x29:
        case 0x2a:
        case 0x2b:
        case 0x34: Process_1rstPersonPedOnPC(&target, heading, this->m_fSpeedVar, speed); break;
        case 0x20: ProcessArrestCamOne(); break;
        case 0x2f: Process_AttachedCam(); break;
        case 0x38: Process_DW_HeliChaseCam(0); break;
        case 0x39: Process_DW_CamManCam(0); break;
        case 0x3a: Process_DW_BirdyCam(0); break;
        case 0x3b: Process_DW_PlaneSpotterCam(0); break;
        case 0x3c:
        case 0x3d: gCamera.m_bUseNearClipScript = 0; break;
        case 0x21: break;
        case 0x3e: Process_DW_PlaneCam1(0); break;
        case 0x3f: Process_DW_PlaneCam2(0); break;
        case 0x40: Process_DW_PlaneCam3(0); break;
        default:
            this->m_vecSource.x = 0.0f;
            this->m_vecSource.y = 0.0f;
            this->m_vecSource.z = 0.0f;
            this->m_vecFront.x = 0.0f;
            this->m_vecFront.y = 1.0f;
            this->m_vecFront.z = 0.0f;
            this->m_vecUp.x = 0.0f;
            this->m_vecUp.y = 0.0f;
            this->m_vecUp.z = 1.0f;
            break;
    }
    if (GetMode() < 0x38 || GetMode() > 0x40)
        gDWLastModeForCineyCam = -1;
    gLastCamMode = GetMode();
    CVector* src = &m_vecSource;
    CVector* at = &m_vecTargetCoorsForFudgeInter;
    CVector d;
    d.x = src->x - at->x;
    d.y = src->y - at->y;
    d.z = src->z - at->z;
    this->m_fTrueBeta = GetATanOfXY(d.x, d.y);
    this->m_fTrueAlpha = GetATanOfXY(sqrt(d.x * d.x + d.y * d.y), d.z);
    if (!gCamera.m_bTransitionState)
        KeepTrackOfTheSpeed(src, at, &m_vecUp, &m_fTrueAlpha, &m_fTrueBeta, &m_fFOV);
    this->m_vecSourceBeforeLookBehind = *src;
    m_bLookingLeft = 0;
    m_bLookingRight = 0;
    m_bLookingBehind = 0;
    if (&gCamera.m_cams[gCamera.m_nActiveCam] == this) {
        if (DirectionIsLooking == 0)
            LookBehind();
        else if (DirectionIsLooking == 1)
            LookRight(0);
        else if (DirectionIsLooking == 2)
            LookRight(1);
        this->m_nDirectionWasLooking = DirectionIsLooking;
    }
    if (gCamera.m_bFOVLerpProcessed) {
        this->m_fFOV = gCamera.m_MyFOV;
        gCamera.m_bFOVLerpProcessed = 0;
    }
    if (gCamera.m_bVecMoveLinearProcessed) {
        src->x = gCamera.m_VectorMoveScript.x;
        src->y = gCamera.m_VectorMoveScript.y;
        src->z = gCamera.m_VectorMoveScript.z;
        gCamera.m_bVecMoveLinearProcessed = 0;
    }
    if (gCamera.m_bVecTrackLinearProcessed) {
        CVector* f = &m_vecFront;
        f->x = gCamera.m_vecTrackLinear.x - src->x;
        f->y = gCamera.m_vecTrackLinear.y - src->y;
        f->z = gCamera.m_vecTrackLinear.z - src->z;
        f->Normalise();
        GetVectorsReadyForRW();
        gCamera.m_bVecTrackLinearProcessed = 0;
    }
}

#define ZONE_ABS(f) (zone->f < 0 ? -zone->f : zone->f) /* the zone's edge vectors, re-read at each use */

// Keep the matrix and position in the same register at 0x538edf.
static inline CVector* CameraTargetPosition(CEntity* e) {
    union { CMatrixLink* matrix; CVector* pos; } p;
    p.matrix = e->m_matrix;
    p.pos = p.matrix ? &p.matrix->pos : e->m_placement.GetPos();
    return p.pos;
}

// Per-frame camera mode selection. Android CCamera::CamControl confirms the shared garage
// vectors and the three jump-cut paths. The PC version also tracks the previous mode for audio.
// 0x536010
void CCamera::CamControl() {
    static short ReqMode; // 0xbfd4b8
    static float PedZoomedInVal = 0.5f; // 0x93f65c
    static float gCarCamOffsetFromDoor = -10.0f; // 0x93f664 -10
    static float gCarCamHeightFromDoor = 2.0f; // 0x93f660 2
    static float gPedCamOffsetFromDoor = -10.0f; // 0x93f658 -10
    static float gPedCamHeightFromDoor = 2.0f; // 0x93f654 2
    static bool PlaceForFixedWhenSniperFound; // 0xbfd4b5
    static bool bPreviouslyArrested; // 0xbfd4b4
    static int LastPedState; // 0xbfd4b0
    static int ThePickedArrestMode; // 0xbfd4ac

    char modeChange = 0; // ebp-0x1
    char cullZone = 0;   // ebp-0x15 (0x760500 gave a zone)
    unsigned char previous = m_nActiveCam;
    int prevMode = (short)m_cams[previous].m_nMode;
    m_bObbeCinematicPedCamOn = 0;
    m_bObbeCinematicCarCamOn = 0;
    m_bUseSpecialFovTrain = 0;
    m_bUseTransitionBeta = 0;
    m_bJustCameOutOfGarage = 0;
    m_bTargetJustCameOffTrain = 0;
    m_bInATunnelAndABigVehicle = 0;
    m_bFirstPersonExitedForTargeting = 0;
    CVector doorOne, doorTwo, doorFront, garageCenter, playerPosition, cameraPos;
    int doorIndex;
    float garageDistance = 13.0f;
    unsigned char activeCam; // shared so both scaled camera bases spill to ebp-0x44
    char allowSpecial;   // ebp-0x2d
    // The common clear follows the camera target comparison at 0x53604b.
    if (!m_cams[previous].m_pCamTargetEntity) {
        gCinemaCamStartedThisFrame = 0;
        if (!m_pFollowedEntity) {
            m_pFollowedEntity = (CEntity*)gPlayerInfos[gPlayerIndex].m_ped;
            m_pFollowedEntity->RegisterReference(&m_pFollowedEntity);
        }
    } else
        gCinemaCamStartedThisFrame = 0;
    m_iZoneCullFrameNumWereAt++;
    if (m_iZoneCullFrameNumWereAt > m_iCheckCullZoneThisNumFrames)
        m_iZoneCullFrameNumWereAt = 1;
    if (m_iZoneCullFrameNumWereAt == m_iCheckCullZoneThisNumFrames)
        m_bCullZoneChecksOn = 1;
    else
        m_bCullZoneChecksOn = 0;
    if (m_bCullZoneChecksOn == 1)
        m_bFailedCullZoneTestPreviously = CamCloseInForPlayer() != 0;
    if (m_bLookingAtPlayer == 1) {
        CPad::GetPad(0)->DisablePlayerControls &= 0xfffe;
        FindPlayerPed(-1)->m_flagBits.bit7 = true;
    }
    if (!gUserPause && !gCodePause && !m_bIdleOn) {
        float vehTarget = 0.0f; // ebp-0x8
        float pedTarget = 0.0f; // ebp-0x2c
        if (m_bTargetJustBeenOnTrain == 1 && (m_pFollowedEntity->m_type != 2 || ((CVehicle*)m_pFollowedEntity)->m_nVehicleType != 6)) {
            Restore();
            m_bTargetJustBeenOnTrain = 0;
            m_bTargetJustCameOffTrain = 1;
            SetWideScreenOff();
        }
        CEntity* tgt = m_pFollowedEntity;
        if (tgt->m_type == 2) {
            // ---- target is a vehicle ----
            if (gPendingVehicleCamMode > 0) {
                ReqMode = (short)gPendingVehicleCamMode;
                gPendingVehicleCamMode = -1;
            }
            if (((CVehicle*)tgt)->m_nVehicleType == 6) {
                ReqMode = 3;
                goto after_select;
            }
            // Both zoom paths test only AL after the co-op check.
            if (CPad::GetPad(0)->CycleCameraModeUpJustDown() || CPad::GetPad(0)->CycleCameraModeDownJustDown()) {
                if (gReplayMode != 1 && !m_WideScreenOn) {
                    if (m_bFailedCullZoneTestPreviously)
                        goto zoom_check;
                    if ((m_bLookingAtPlayer == 1 || m_nWhoIsInControlOfTheCamera == 2) && !(unsigned char)CGameLogic::IsCoopGameGoingOn()) {
                        // cycle the vehicle zoom (+0xb4) 0..5
                        if (CPad::GetPad(0)->CycleCameraModeUpJustDown())
                            m_nCarZoom--;
                        else
                            m_nCarZoom++;
                        if (m_nCarZoom > 5)
                            m_nCarZoom = 0;
                        else if (m_nCarZoom < 0)
                            m_nCarZoom = 5;
                        if (m_nCarZoom == 4)
                            m_nCarZoom = CPad::GetPad(0)->CycleCameraModeUpJustDown() ? 3 : 5;
                        else if (m_nCarZoom == 0 && m_bDisableFirstPersonInCar)
                            m_nCarZoom = CPad::GetPad(0)->CycleCameraModeUpJustDown() ? 5 : 1;
                    }
                }
            }
            if (m_bFailedCullZoneTestPreviously) {
            zoom_check:
                if (m_nCarZoom != 4 && m_nCarZoom != 0)
                    ReqMode = 0x12;
            }
            {
                int cls = ((CVehicle*)m_pFollowedEntity)->m_nVehicleType;
                if (cls == 5 && m_pFollowedEntity->m_modelIndex == 0x1cc)
                    cls = 0;
                // A switch makes MSVC test class 5 again after the model exception.
                if (cls == 0 || cls == 9) {
                    CCullZone* zone = 0; // ebp-0x4c
                    if (cls == 9 && CamStairsForPlayer() && (zone = FindZoneWithStairsAttributeForPlayer()) != 0)
                        cullZone = 1;
                    if (!IsPointInAGarageCameraZone(*PLACEABLE_POS(m_pFollowedEntity)) && !cullZone) {
                        if (m_bPlayerIsInGarage) {
                            m_bJustCameOutOfGarage = 1;
                            m_bPlayerIsInGarage = 0;
                        }
                        m_bGarageFixedCamPositionSet = 0;
                        ReqMode = 0x12;
                    } else {
                        if (((!m_bGarageFixedCamPositionSet && m_bLookingAtPlayer == 1) || m_nWhoIsInControlOfTheCamera == 2) && (m_pToGarageWeAreIn || zone)) {
                            // camera outside the garage door (or at the cull zone) looking at the vehicle
                            CGarage* garage = m_pToGarageWeAreIn;
                            CObject* d1; // sic: both door pointers are unset on the zone-only path
                            CObject* d2;
                            CVector doorPos1, doorPos2, doorDir;
                            const CVector* targetPos = PLACEABLE_POS(m_pFollowedEntity);
                            if (garage) {
                                garage->FindDoorsWithGarage(&d1, &d2);
                                if (d1) {
                                    doorIndex = 1;
                                    doorOne.x = EntityPositionComponents(d1)[0];
                                    doorOne.y = EntityPositionComponents(d1)[1];
                                    doorOne.z = 0.0f;
                                } else if (d2)
                                    doorIndex = 2;
                                else {
                                    doorIndex = 1;
                                    doorOne.x = EntityPositionComponents(m_pFollowedEntity)[0];
                                    doorOne.y = EntityPositionComponents(m_pFollowedEntity)[1];
                                    doorTwo.z = 0.0f; // sic: clears the other door's Z
                                }
                            } else {
                                doorOne = m_cams[m_nActiveCam].m_vecSource;
                                doorIndex = 1;
                                garageCenter = *targetPos;
                                if ((garageCenter - doorOne).Magnitude2D() > 15.0) {
                                    CVector exitDir = *PLACEABLE_POS(m_pFollowedEntity) - garageCenter;
                                    exitDir.z = 0.0f;
                                    exitDir.Normalise();
                                    float maxZoneDim = ZONE_ABS(ax) + ZONE_ABS(bx) > ZONE_ABS(ay) + ZONE_ABS(by)
                                        ? ZONE_ABS(ax) + ZONE_ABS(bx) : ZONE_ABS(ay) + ZONE_ABS(by);
                                    // Read Y before computing the scale to match both x87 multiplies.
                                    float dy = exitDir.y;
                                    float exitDistance = maxZoneDim + maxZoneDim;
                                    CVector delta(exitDistance * exitDir.x, exitDistance * dy, exitDistance * exitDir.z);
                                    CVector exitPos = *CameraTargetPosition(m_pFollowedEntity) + delta;
                                    bool clear = IsLineOfSightClear(PLACEABLE_POS(m_pFollowedEntity), &exitPos, 1, 0, 0, 0, 0, 0, 1);
                                    if (!clear) {
                                        delta = exitDistance * exitDir;
                                        exitPos = *PLACEABLE_POS(m_pFollowedEntity) - delta;
                                        clear = IsLineOfSightClear(PLACEABLE_POS(m_pFollowedEntity), &exitPos, 1, 0, 0, 0, 0, 0, 1);
                                    }
                                    if (clear)
                                        doorOne = exitPos;
                                }
                            }
                            CGarage* garage2 = m_pToGarageWeAreIn;
                            if (garage2) {
                                garageCenter = CVector((garage2->m_fRightCoord + garage2->m_fLeftCoord) * 0.5,
                                                       (garage2->m_fBackCoord + garage2->m_fFrontCoord) * 0.5, 0.0f);
                            } else {
                                doorOne.z = 0.0f;
                                if (!zone) {
                                    garageCenter = CVector(EntityPositionComponents(m_pFollowedEntity)[0], EntityPositionComponents(m_pFollowedEntity)[1], 0.0f);
                                }
                            }
                            if (doorIndex == 1)
                                doorFront = doorOne - garageCenter;
                            else
                                doorFront = doorTwo - garageCenter; // sic: the second door centre was never set
                            playerPosition = *PLACEABLE_POS(m_pFollowedEntity);
                            bool found;
                            GroundZ(playerPosition.x, playerPosition.y, playerPosition.z, &found, 0); // sic: result unused
                            doorFront.z = 0.0f;
                            doorFront.Normalise();
                            doorPos1.Set(0.0f, 0.0f, 0.0f);
                            doorPos2.Set(0.0f, 0.0f, 0.0f);
                            if (d1) {
                                doorPos1 = *PLACEABLE_POS(d1->m_pDummyObject);
                                doorDir = d1->m_pDummyObject->GetMatrix()->right;
                            }
                            if (d2) {
                                doorPos2 = *PLACEABLE_POS(d2->m_pDummyObject);
                                doorDir = d2->m_pDummyObject->GetMatrix()->right;
                            }
                            if (d1) {
                                if (d2) {
                                    cameraPos = doorPos1 + (doorPos2 - doorPos1) * 0.5f;
                                } else
                                    cameraPos = doorPos1;
                            } else if (d2)
                                cameraPos = doorPos2;
                            else {
                                cameraPos = playerPosition;
                                doorDir = playerPosition - garageCenter;
                                doorDir.z = 0.0f;
                                doorDir.Normalise();
                            }
                            cameraPos = cameraPos + doorDir * gCarCamOffsetFromDoor;
                            // Read X and Y explicitly to keep the x87 operand order.
                            float height = cameraPos.z + gCarCamHeightFromDoor;
                            cameraPos.Set(cameraPos.x, cameraPos.y, height);
                            CVector zero(0.0f, 0.0f, 0.0f);
                            SetCamPositionForFixedMode(&cameraPos, &zero);
                            m_bGarageFixedCamPositionSet = 1;
                        }
                        if ((!CameraShouldBeOutside() && !cullZone) || m_bGarageFixedCamPositionSet != 1 || (m_bLookingAtPlayer != 1 && m_nWhoIsInControlOfTheCamera != 2)) {
                            if (m_bPlayerIsInGarage) {
                                m_bJustCameOutOfGarage = 1;
                                m_bPlayerIsInGarage = 0;
                            }
                            ReqMode = 0x12;
                        } else if (m_pToGarageWeAreIn || zone) {
                            ReqMode = 0xf;
                            m_bPlayerIsInGarage = 1;
                        }
                    }
                } else if (cls == 5)
                    ReqMode = 0x16;
            }
            {
                int idx = 0;
                GetArrPosForVehicleType(((CVehicle*)m_pFollowedEntity)->GetVehicleAppearance(), &idx);
                int zoom = m_nCarZoom;
                if (m_nCarZoom == 0 && !m_bPlayerIsInGarage) {
                    m_fCarZoomBase = 0.0f;
                    ReqMode = 0x10;
                } else if (zoom == 1)
                    m_fCarZoomBase = ZOOM_ONE_DISTANCE[idx];
                else if (zoom == 2)
                    m_fCarZoomBase = ZOOM_TWO_DISTANCE[idx];
                else if (zoom == 3)
                    m_fCarZoomBase = ZOOM_THREE_DISTANCE[idx];
                if (m_nCarZoom == 4 && !m_bPlayerIsInGarage)
                    m_fCarZoomBase = 1.0f;
                if (m_fCarZoomTotal == 0.0f)
                    m_fCarZoomTotal = m_fCarZoomBase;
                if (m_bUseScriptZoomValueCar == 1)
                    ApproachZoom(&m_fCarZoomSmoothed, m_fCarZoomValueScript);
                else if (m_bFailedCullZoneTestPreviously) {
                    vehTarget = 0.65f;
                    ApproachZoom(&m_fCarZoomSmoothed, -0.65f);
                } else {
                    ApproachZoom(&m_fCarZoomSmoothed, m_fCarZoomBase);
                    if (zoom == 3 && m_fCarZoomBase == 0.0f)
                        m_fCarZoomSmoothed = m_fCarZoomBase;
                }
                WellBufferMe(vehTarget, &m_cams[m_nActiveCam].m_fCloseInCarHeightOffset, &m_cams[m_nActiveCam].m_fCloseInCarHeightOffsetSpeed, 0.1f, 0.25f, false);
            }
        } else if (tgt->m_type == 3) {
            // ---- target is a ped ----
            if (CPad::GetPad(0)->CycleCameraModeUpJustDown() || CPad::GetPad(0)->CycleCameraModeDownJustDown()) {
                if (gReplayMode != 1 && !m_WideScreenOn && !m_bFailedCullZoneTestPreviously && !m_bFirstPersonOnFoot && (m_bLookingAtPlayer == 1 || m_nWhoIsInControlOfTheCamera == 2) && !(unsigned char)CGameLogic::IsCoopGameGoingOn()) {
                    // cycle the ped zoom (+0xc8) 1..3
                    if (CPad::GetPad(0)->CycleCameraModeUpJustDown())
                        m_nPedZoom--;
                    else
                        m_nPedZoom++;
                    if (m_nPedZoom > 3)
                        m_nPedZoom = 1;
                    else if (m_nPedZoom < 1)
                        m_nPedZoom = 3;
                }
            }
            ReqMode = 4;
            if ((m_bLookingAtPlayer == 1 || m_bEnable1rstPersonCamCntrlsScript) && m_pFollowedEntity->m_type == 3 && (!m_WideScreenOn || m_bEnable1rstPersonCamCntrlsScript) && !(&m_cams[0])->Using3rdPersonMouseCam()) {
                CPed* ped = (CPed*)FindPlayerPed(-1);
                if (!ped->GetIntelligence()->m_TaskMgr.GetTaskSecondary(0) && !CPad::GetPad(0)->LookAroundLeftRight())
                    CPad::GetPad(0)->LookAroundUpDown();
                if (!m_bFirstPersonOnFoot)
                    goto firstPersonInputDone;
                // Negate the timeout to get Steam's x87 branch at 0x536f6c.
                if (!CPad::GetPad(0)->GetPedWalkLeftRight() && !CPad::GetPad(0)->GetPedWalkUpDown() &&
                    !CPad::GetPad(0)->NewState.ButtonSquare && !CPad::GetPad(0)->NewState.ButtonTriangle &&
                    !CPad::GetPad(0)->NewState.ButtonCross && !CPad::GetPad(0)->NewState.ButtonCircle &&
                    !CPad::GetPad(0)->NewState.Select && !((float)(gTimeMs - m_uiFirstPersonCamLastInputTime) > 2850.0f)) {
                    if (CPad::GetPad(0)->GetEnterTargeting()) {
                        m_bFirstPersonOnFoot = 0;
                        m_bFirstPersonExitedForTargeting = 1;
                    }
                    goto firstPersonInputDone;
                }
            }
            m_bFirstPersonOnFoot = 0;
        firstPersonInputDone:
            if (!((CPed*)FindPlayerPed(-1))->IsPedInControl() || FindPlayerPed(-1)->m_playerData->m_fMoveBlendRatio > 0.0f)
                m_bFirstPersonOnFoot = 0;
            if (m_bFirstPersonOnFoot) {
                ReqMode = 0x10;
                CPad::GetPad(0)->DisablePlayerControls |= 1;
            }
            {
                unsigned short active = m_nActiveCam; // one movzx before the zoom switch at 0x536fe6
                int zoom = m_nPedZoom;
                switch (zoom) {
                    case 1:
                        m_fPedZoomBase = m_cams[active].m_fTargetZoomGroundOne;
                        break;
                    case 3:
                        m_fPedZoomBase = m_cams[active].m_fTargetZoomGroundThree;
                        break;
                    default:
                        m_fPedZoomBase = m_cams[active].m_fTargetZoomGroundTwo;
                }
                if (m_bUseScriptZoomValuePed == 1)
                    ApproachZoom(&m_fPedZoomSmoothed, m_fPedZoomValueScript);
                else if (m_bFailedCullZoneTestPreviously) {
                    pedTarget = 0.7f;
                    ApproachZoom(&m_fPedZoomSmoothed, PedZoomedInVal);
                } else {
                    ApproachZoom(&m_fPedZoomSmoothed, m_fPedZoomBase);
                    if (zoom == 3 && m_fPedZoomBase == 0.0f)
                        m_fPedZoomSmoothed = m_fPedZoomBase;
                }
                WellBufferMe(pedTarget, &m_cams[active].m_fCloseInPedHeightOffset, &m_cams[active].m_fCloseInPedHeightOffsetSpeed, 0.1f, 0.025f, false);
            }
            {
                CCullZone* zone = 0;
                if (CamStairsForPlayer() && (zone = FindZoneWithStairsAttributeForPlayer()) != 0)
                    cullZone = 1;
                if (!IsPointInAGarageCameraZone(*PLACEABLE_POS(m_pFollowedEntity)) && !cullZone) {
                    if (m_bPlayerIsInGarage) {
                        m_bJustCameOutOfGarage = 1;
                        m_bPlayerIsInGarage = 0;
                    }
                    m_bGarageFixedCamPositionSet = 0;
                } else {
                    CVector doorDir;
                    if (!m_bGarageFixedCamPositionSet && m_bLookingAtPlayer == 1) {
                        if (m_pToGarageWeAreIn || cullZone) {
                            // camera outside the garage door (or at the cull zone) looking at the ped
                            CGarage* garage = m_pToGarageWeAreIn;
                            if (garage) {
                                CObject* d1;
                                CObject* d2;
                                // The guard guarantees &d2. Repeating the field test keeps
                                // MSVC's EAX/EDX order for the two addresses at 0x537287.
                                garage->FindDoorsWithGarage(&d1, m_pToGarageWeAreIn ? &d2 : &d1);
                                if (d1) {
                                    doorIndex = 1;
                                    doorOne.x = EntityPositionComponents(d1)[0];
                                    doorOne.y = EntityPositionComponents(d1)[1];
                                    doorOne.z = 0.0f;
                                } else if (d2)
                                    doorIndex = 2;
                                else {
                                    doorIndex = 1;
                                    doorOne.x = EntityPositionComponents(m_pFollowedEntity)[0];
                                    doorOne.y = EntityPositionComponents(m_pFollowedEntity)[1];
                                    doorTwo.z = 0.0f; // sic: clears the other door's Z
                                }
                            } else {
                                int slot = m_nActiveCam; // keep the scaled index for the source loads
                                doorIndex = 1;
                                doorOne = m_cams[slot].m_vecSource;
                                if (zone) {
                                    // Separate lifetimes let the center result and exitPos share ebp-0x14.
                                    {
                                        CVector tmp;
                                        garageCenter = *zone->FindCenter(&tmp);
                                    }
                                    {
                                        CVector exitDir = *PLACEABLE_POS(m_pFollowedEntity) - garageCenter;
                                        exitDir.z = 0.0f;
                                        exitDir.Normalise();
                                        float maxZoneDim = ZONE_ABS(ax) + ZONE_ABS(bx) > ZONE_ABS(ay) + ZONE_ABS(by)
                                            ? ZONE_ABS(ax) + ZONE_ABS(bx) : ZONE_ABS(ay) + ZONE_ABS(by);
                                        CVector delta = (2.0f * maxZoneDim) * exitDir;
                                        CVector exitPos = *PLACEABLE_POS(m_pFollowedEntity) + delta;
                                        bool clear = IsLineOfSightClear(PLACEABLE_POS(m_pFollowedEntity), &exitPos, 1, 0, 0, 0, 0, 0, 1);
                                        if (!clear) {
                                            delta = (2.0f * maxZoneDim) * exitDir;
                                            exitPos = *PLACEABLE_POS(m_pFollowedEntity) - delta;
                                            clear = IsLineOfSightClear(PLACEABLE_POS(m_pFollowedEntity), &exitPos, 1, 0, 0, 0, 0, 0, 1);
                                        }
                                        if (clear)
                                            doorOne = exitPos;
                                    }
                                }
                            }
                            CGarage* garage2 = m_pToGarageWeAreIn;
                            if (garage2) {
                                garageCenter = CVector((garage2->m_fRightCoord + garage2->m_fLeftCoord) * 0.5,
                                                       (garage2->m_fBackCoord + garage2->m_fFrontCoord) * 0.5, 0.0f);
                            } else {
                                doorOne.z = 0.0f;
                                if (!zone) {
                                    garageCenter = CVector(EntityPositionComponents(m_pFollowedEntity)[0], EntityPositionComponents(m_pFollowedEntity)[1], 0.0f);
                                }
                            }
                            if (doorIndex == 1)
                                doorFront = doorOne - garageCenter;
                            else
                                doorFront = doorTwo - garageCenter; // sic: the second door centre was never set
                            playerPosition = *PLACEABLE_POS(m_pFollowedEntity);
                            bool found;
                            float gz = GroundZ(playerPosition.x, playerPosition.y, playerPosition.z, &found, 0);
                            if (!found)
                                gz = (float)(playerPosition.z - (double)0.2f);
                            doorFront.z = 0.0f;
                            if (doorIndex == 1) {
                                if (!m_pToGarageWeAreIn && cullZone) {
                                    doorFront.Normalise();
                                    if (zone) {
                                        int w;
                                        if (ZONE_ABS(ax) + ZONE_ABS(bx) > ZONE_ABS(ay) + ZONE_ABS(by))
                                            w = ZONE_ABS(ax) + ZONE_ABS(bx);
                                        else
                                            w = ZONE_ABS(ay) + ZONE_ABS(by);
                                        garageDistance = (float)(w * (double)0.7f + 3.75);
                                        // Keep the component sums here and at doorTwo for the x87 operand order.
                                        const CVector& offset = garageDistance * doorFront;
                                        cameraPos = CVector(offset.x + garageCenter.x, offset.y + garageCenter.y,
                                                            offset.z + garageCenter.z);
                                    } else
                                        cameraPos = doorOne + 3.75f * doorFront;
                                } else {
                                    doorFront.Normalise();
                                    cameraPos = doorOne + garageDistance * doorFront;
                                }
                            } else {
                                doorFront.Normalise();
                                const CVector& offset = garageDistance * doorFront;
                                cameraPos = CVector(doorTwo.x + offset.x, doorTwo.y + offset.y, doorTwo.z + offset.z);
                            }
                            if (m_nPedZoom == 4 && !cullZone) {
                                cameraPos = garageCenter;
                                float* pz = EntityPositionComponents(FindPlayerPed(-1));
                                cameraPos.z = (float)(pz[2] + (double)2.1f + garageCenter.z);
                                if (m_pToGarageWeAreIn && cameraPos.z > m_pToGarageWeAreIn->m_fRightCoord)
                                    cameraPos.z = m_pToGarageWeAreIn->m_fRightCoord;
                            } else
                                cameraPos.z = (float)(gz + (double)3.1f);
                            CVector zero(0.0f, 0.0f, 0.0f);
                            SetCamPositionForFixedMode(&cameraPos, &zero);
                            m_bGarageFixedCamPositionSet = 1;
                        }
                        CVector doorPos1(0.0f, 0.0f, 0.0f);
                        CVector doorPos2(0.0f, 0.0f, 0.0f);
                        if (m_pToGarageWeAreIn) {
                            // the camera between the two garage doors, looking along their axis
                            CGarage* garage = m_pToGarageWeAreIn;
                            CVector cameraBase;
                            CObject* e1;
                            CObject* e2;
                            garage->FindDoorsWithGarage(&e1, &e2);
                            if (e1) {
                                doorPos1 = *PLACEABLE_POS(e1->m_pDummyObject);
                                doorDir = e1->m_pDummyObject->GetMatrix()->right;
                            }
                            if (e2) {
                                doorPos2 = *PLACEABLE_POS(e2->m_pDummyObject);
                                doorDir = e2->m_pDummyObject->GetMatrix()->right;
                            }
                            if (e1) {
                                if (e2)
                                    cameraBase = doorPos1 + (doorPos2 - doorPos1) * 0.5f;
                                else
                                    cameraBase = doorPos1;
                            } else if (e2)
                                cameraBase = doorPos2;
                            else {
                                cameraBase = playerPosition;
                                doorDir = playerPosition - garageCenter;
                                doorDir.z = 0.0f;
                                doorDir.Normalise();
                            }
                            // Keep X separate and read Y through the reference for the x87 loads at 0x537af4 and 0x537b02.
                            float dx = doorDir.x * gPedCamOffsetFromDoor;
                            const CVector& dir = doorDir;
                            CVector delta(dx, dir.y * gPedCamOffsetFromDoor, dir.z * gPedCamOffsetFromDoor);
                            cameraPos = CVector(delta.x + cameraBase.x, cameraBase.y + delta.y, cameraBase.z + delta.z);
                            cameraPos.z = cameraPos.z + gPedCamHeightFromDoor;
                            CVector zero(0.0f, 0.0f, 0.0f);
                            SetCamPositionForFixedMode(&cameraPos, &zero);
                            m_bGarageFixedCamPositionSet = 1;
                        }
                    }
                    if ((!CameraShouldBeOutside() && !cullZone) || m_bLookingAtPlayer != 1 || m_bGarageFixedCamPositionSet != 1) {
                        if (m_bPlayerIsInGarage) {
                            m_bJustCameOutOfGarage = 1;
                            m_bPlayerIsInGarage = 0;
                        }
                        ReqMode = 4;
                    } else if (m_pToGarageWeAreIn || cullZone) {
                        ReqMode = 0xf;
                        m_bPlayerIsInGarage = 1;
                    }
                }
            }
            if (!CPad::GetPad(0)->GetTarget() && PlayerWeaponMode.Mode && PlayerWeaponMode.Mode != 0x2d &&
                PlayerWeaponMode.Mode != 0x37 && PlayerWeaponMode.Mode != 0x41 &&
                (PlayerWeaponMode.Mode != 0x2e || !FindPlayerPed(-1)->m_attachedTo))
                ClearPlayerWeaponMode();
            if (m_PlayerMode.Mode)
                ReqMode = m_PlayerMode.Mode;
            {
                short req = PlayerWeaponMode.Mode;
                if (req && !cullZone) {
                    // Cache the active slot at the call: Steam reuses it for the source position.
                    if (req != 7 && req != 8 && req != 0x33 && req != 0x22 && req != 0x2d && req != 0x2e &&
                        !m_cams[activeCam = m_nActiveCam].GetWeaponFirstPersonOn()) {
                        if (ReqMode == 0x25)
                            goto after_select;
                        // a scripted mode (+0x830) near the point +0x854
                        bool targetDyingOrDead = false;
                        CVector playerPos = *PLACEABLE_POS(m_pFollowedEntity);
                        CVector aim = m_cvecAimingTargetCoors - playerPos;
                        CVector cam = m_cams[activeCam].m_vecSource - playerPos;
                        float limit = 0.0f; // ebp-0x44
                        if (!FindPlayerPed(-1)->m_pTargetedObject && !(FindPlayerPed(-1)->m_playerData->m_nPlayerFlags & 8))
                            goto after_select;
                        if (FindPlayerPed(-1)->m_pTargetedObject && FindPlayerPed(-1)->m_pTargetedObject->m_type == 3 && (((CPed*)FindPlayerPed(-1)->m_pTargetedObject)->m_pedState == 0x37 || ((CPed*)FindPlayerPed(-1)->m_pTargetedObject)->m_pedState == 0x36)) { // the target is a ped (type test 3)
                            targetDyingOrDead = true;
                            limit = gDeadTargetSyphonEnterDist;
                        }
                        float dist = sqrtf(aim.x * aim.x + aim.y * aim.y);
                        float heading = GetATanOfXY(cam.x, cam.y);
                        GetATanOfXY(aim.x, aim.y); // sic: result unused
                        float offset = 0.0f; // ebp-0x90
                        ReqMode = PlayerWeaponMode.Mode;
                        if (ReqMode == 0x35 && targetDyingOrDead) {
                            if (FindPlayerPed(-1)->m_pTargetedObject && (!m_bTransitionState || (short)m_cams[m_nActiveCam].m_nMode == 0x23)) {
                                if ((short)m_cams[m_nActiveCam].m_nMode == 0x23 && FindPlayerPed(-1)->m_pTargetedObject->m_type == 3)
                                    limit = gDeadTargetSyphonExitDist;
                                if (dist < limit) {
                                    offset = 5.6f;
                                    ReqMode = 0x23;
                                }
                            }
                        }
                        if (ReqMode == 0x23) {
                            if (!PlaceForFixedWhenSniperFound) {
                                CEntity* t = m_pFollowedEntity;
                                CEntity* hit = 0;
                                CColPoint colPoint;
                                CVector v = *PLACEABLE_POS(t);
                                v.x = cosf(heading) * offset + v.x;
                                v.y = sinf(heading) * offset + v.y;
                                v.z = (v.z + 1.15f);
                                if (ProcessLineOfSight(PLACEABLE_POS(t), &v, &colPoint, &hit, true, false, false, true, false, true,
                                                       true, false)) {
                                    CVector zero(0.0f, 0.0f, 0.0f);
                                    SetCamPositionForFixedMode(&colPoint.point, &zero);
                                } else {
                                    CVector zero(0.0f, 0.0f, 0.0f);
                                    SetCamPositionForFixedMode(&v, &zero);
                                }
                                PlaceForFixedWhenSniperFound = true;
                            }
                        } else
                            PlaceForFixedWhenSniperFound = false;
                        goto after_select;
                    }
                    if (gPlayerInfos[gPlayerIndex].m_ped->m_pedState == 0x18 && ReqMode != 0x25 && !m_cams[m_nActiveCam].GetWeaponFirstPersonOn())
                        ReqMode = 4;
                    else
                        ReqMode = req;
                }
            }
        }
    }
after_select:
    // two-player: the shared vehicle or the first player
    if (m_bCooperativeCamMode && gPlayerInfos[0].m_ped && gPlayerInfos[1].m_ped) {
        CPlayerPed* p0 = gPlayerInfos[0].m_ped;
        CPlayerPed* p1 = gPlayerInfos[1].m_ped;
        CVehicle* car0;
        CVehicle* car1;
        if (!(p0->m_nPedFlags & 0x100) || !(p1->m_nPedFlags & 0x100) || !(car0 = p0->m_pVehicle) || !(car1 = p1->m_pVehicle))
            ReqMode = m_nModeForTwoPlayersNotBothInCar;
        else {
            m_pFollowedEntity = car0;
            if (car0 == car1)
                ReqMode = m_bAllowShootingWith2PlayersInCar ? m_nModeForTwoPlayersSameCarShootingAllowed : m_nModeForTwoPlayersSameCarShootingNotAllowed;
            else
                ReqMode = m_nModeForTwoPlayersSeparateCars;
        }
    }
    char justArrested = 0; // byte compared to 1 at 0x538107
    bool justLeftArrestState = false;
    {
        int state = gPlayerInfos[gPlayerIndex].m_ped->m_pedState;
        if (state == 0x3f)
            bPreviouslyArrested = true;
        else if (bPreviouslyArrested) {
            justLeftArrestState = true;
            bPreviouslyArrested = false;
        }
        if (LastPedState != 0x3f && state == 0x3f) {
            if (m_nCarZoom || m_pFollowedEntity->m_type != 2)
                justArrested = 1;
        } else
            justArrested = 0; // redundant reset for the separate false path at 0x538100
        LastPedState = state;
        if (justArrested == 1) {
            ReqMode = 0x20;
            ThePickedArrestMode = 0x20;
            m_cams[m_nActiveCam].m_bResetStatics = 1;
        } else if (state == 0x3f)
            ReqMode = (short)ThePickedArrestMode;
    }
    if (gPlayerInfos[gPlayerIndex].m_ped->m_pedState == 0x37) {
        m_bObbeCinematicCarCamOn = 0;
        short cm = (short)m_cams[m_nActiveCam].m_nMode;
        if (cm != 0x1d) {
            if (cm == 0x20) {
                ReqMode = 0x20;
                goto after_37;
            }
            CEntity* t = m_pFollowedEntity;
            if (t->m_type == 3) {
                CEntity** list = ((CPed*)t)->m_intelligence->m_pedScanner.m_apEntities;
                for (int i = 0; i < 16; i++) {
                    CEntity* other = list[i];
                    if (!other)
                        continue;
                    CTaskSimpleArrestPed* arrest = (CTaskSimpleArrestPed*)
                        ((CPed*)other)->m_intelligence->m_TaskMgr.FindActiveTaskByType(0x44c);
                    if (!arrest)
                        continue;
                    CPed* arrestedPed = arrest->m_Ped;
                    if (arrestedPed == FindPlayerPed(-1)) {
                        CVector d = *PLACEABLE_POS(other) - *t->GetPosition();
                        if (d.Magnitude() < 4.0f) {
                            ReqMode = 0x20;
                            m_cams[m_nActiveCam].m_bResetStatics = 1;
                            goto after_37;
                        }
                    }
                }
            }
            m_cams[m_nActiveCam].m_bResetStatics = 1;
        }
        ReqMode = 0x1d;
    }
after_37:
    if (m_bRestoreByJumpCut == 1) {
        short m = ReqMode;
        if (m != 4 && m != 0x22 && m != 7 && m != 8 && m != 0x33 && m != 0x2e && m != 0xb && m != 0x1c && m != 0x23 && m != 0x12 && m != 3 && !gUseMouse3rdPerson)
            SetCameraDirectlyBehindForFollowPed();
        ReqMode = m_nModeToGoTo;
        m_cams[m_nActiveCam].m_nMode = ReqMode;
        m_bJust_Switched = 1;
        m_cams[m_nActiveCam].m_bResetStatics = 1;
        m_cams[m_nActiveCam].m_vecCamFixedModeVector = m_vecFixedModeVector;
        if (m_cams[m_nActiveCam].m_pCamTargetEntity)
            m_cams[m_nActiveCam].m_pCamTargetEntity->CleanUpOldReference(&m_cams[m_nActiveCam].m_pCamTargetEntity);
        m_cams[m_nActiveCam].m_pCamTargetEntity = m_pFollowedEntity;
        m_cams[m_nActiveCam].m_pCamTargetEntity->RegisterReference(&m_cams[m_nActiveCam].m_pCamTargetEntity);
        m_cams[m_nActiveCam].m_vecCamFixedModeSource = m_vecFixedModeSource;
        m_cams[m_nActiveCam].m_vecCamFixedModeUpOffSet = m_vecFixedModeUpOffSet;
        m_cams[m_nActiveCam].m_bCamLookingAtVector = 0;
        m_cams[m_nActiveCam].m_vecLastAboveWaterCamPosition = m_cams[(m_nActiveCam + 1) % 2].m_vecLastAboveWaterCamPosition;
        m_bRestoreByJumpCut = 0;
        m_cams[m_nActiveCam].m_bResetStatics = 1;
        m_bTransitionState = 0;
        m_bDoingSpecialInterp = 0;
        m_fCarZoomSmoothed = m_fCarZoomBase;
        m_fPedZoomSmoothed = m_fPedZoomBase;
    }
    if (gbModelViewer)
        ReqMode = 9;
    allowSpecial = 1;
    if (m_pFollowedEntity) {
        if (m_pFollowedEntity->m_type != 2) {
            if (m_nPedZoom == 5)
                m_bObbeCinematicPedCamOn = 1;
        } else if (m_nCarZoom == 5 && FindPlayerVehicle(-1, false))
            m_bObbeCinematicCarCamOn = 1;
    }
    if (FindPlayerVehicle(-1, false) && FindPlayerVehicle(-1, false)->m_nVehicleType == 6)
        m_bObbeCinematicCarCamOn = 1;
    if (m_pFollowedEntity && m_pFollowedEntity->m_type == 2) {
        CPed* ped = (CPed*)FindPlayerPed(-1);
        if (ped && (ped->m_pedState == 0x3f || ped->m_pedState == 0x37)) {
            m_bObbeCinematicPedCamOn = 0;
            allowSpecial = 0;
            if (ped->m_pedState == 0x3f)
                ReqMode = 0x20;
            else if (ped->m_pedState == 0x37)
                ReqMode = 0x1d;
        }
    }
    {
        short m = ReqMode;
        if (m_bTargetJustBeenOnTrain == 1 || m == 0x1d || m == 0x17 || m == 0x1c || m == 0xb || m == 7 || m == 0x23 || m == 8 || m == 0x33 || m == 0x20 || m == 0x21 || m == 0x22 || m == 0x24 || m == 0x27 || m == 0x28 || m == 0x34 || m == 0x2a || m == 0x2b || m == 0x29 || m == 0x2d || m == 0x2e || m_nWhoIsInControlOfTheCamera == 1 || m_bJustCameOutOfGarage || m_bPlayerIsInGarage || (short)m_cams[m_nActiveCam].m_nMode == 0x1d)
            allowSpecial = 0;
    }
    if (m_bCinemaCamera) {
        m_bObbeCinematicCarCamOn = 1;
        allowSpecial = 1;
    }
    if (m_bObbeCinematicPedCamOn && allowSpecial == 1) {
        // nothing (ped special camera handled elsewhere)
    } else if (m_bObbeCinematicCarCamOn && allowSpecial == 1) {
        gSpeedFXUserFlagCurrentFrame = 0;
        CEntity* t = m_pFollowedEntity;
        if (t->m_type == 2) {
            int cls = ((CVehicle*)t)->m_nVehicleSubType;
            if (cls == 4)
                ProcessObbeCinemaCameraPlane();
            else if (((CVehicle*)t)->GetVehicleAppearance() == 3)
                ProcessObbeCinemaCameraHeli();
            else if (cls == 5)
                ProcessObbeCinemaCameraBoat();
            else if (cls == 6)
                ProcessObbeCinemaCameraTrain();
            else
                ProcessObbeCinemaCameraCar();
        }
    } else {
        if (m_bPlayerIsInGarage && m_bObbeCinematicCarCamOn)
            modeChange = 1;
        allowSpecial = 0;
        gDidWeProcessAnyCinemaCam = 0;
    }
    if (m_bLookingAtPlayer == 1) {
        {
            // ---- following the player: decide whether the mode change is a cut (modeChange) ----
            if (ReqMode == 1 || ReqMode == 0x10 || ReqMode == 0x25)
                modeChange = 1;
            else if (ReqMode == 0x12 || ReqMode == 0x16) {
                switch ((short)m_cams[m_nActiveCam].m_nMode) {
                case 1:
                case 0x25:
                case 0x10:
                    modeChange = 1;
                    break;
                }
            } else if (ReqMode == 0xf) {
                if ((short)m_cams[m_nActiveCam].m_nMode == 1)
                    modeChange = 1;
            }
            if ((ReqMode == 0x35 || ReqMode == 0x37 || ReqMode == 0x41) && m_pFollowedEntity && m_pFollowedEntity->m_type == 3) {
                bool usingJetPack = false;
                if (((CPed*)m_pFollowedEntity)->m_intelligence->GetTaskJetPack())
                    usingJetPack = true;
                // Keep the active slot across GetHeading, but load it only on the aiming path.
                if (ReqMode == 0x35 && (short)m_cams[activeCam = m_nActiveCam].m_nMode == 4 && !usingJetPack) {
                    CEntity* t = m_pFollowedEntity;
                    CEntity* o = ((CPed*)t)->m_pTargetedObject;
                    float a;
                    if (o) {
                        CVector dir = *PLACEABLE_POS(o) - *PLACEABLE_POS(t);
                        a = (float)atan2(-dir.x, dir.y) - HALF_PI;
                    } else
                        a = t->GetHeading() - HALF_PI;
                    // Both heading tests compare against the unrounded x87 sum and difference.
                    const float& cur = m_cams[activeCam].m_fHorizontalAngle;
                    if (a > cur + (double)PI)
                        a = (a - TWO_PI);
                    else if (a < cur - (double)PI)
                        a = (a + TWO_PI);
                    float diff = fabsf(a - cur);
                    if (diff > MAX_ANGLE_BEFORE_AIMWEAPON_JUMPCUT * PI / 180.0)
                        modeChange = 1;
                    else {
                        CVector d = *PLACEABLE_POS(t) - m_cameraMatrix.pos;
                        if (d.Magnitude() > (gCamera.m_fPedZoomSmoothed + 2.0) * 1.5)
                            modeChange = 1;
                    }
                    if (gUseMouse3rdPerson)
                        modeChange = 0;
                } else
                    modeChange = 1;
            }
            // Read the mode at each test as in Android. Caching it here adds a jump at 0x5389af.
            if ((ReqMode == 0x30 && m_cams[m_nActiveCam].GetMode() != 0x31) ||
                (ReqMode == 0x31 && m_cams[m_nActiveCam].GetMode() != 0x30) ||
                (m_cams[m_nActiveCam].GetMode() == 0x30 && ReqMode != 0x31) ||
                (m_cams[m_nActiveCam].GetMode() == 0x31 && ReqMode != 0x30)) {
                modeChange = 1;
            }
            if (ReqMode == 1) {
                if (m_cams[m_nActiveCam].GetMode() == 0x25 || m_cams[m_nActiveCam].GetMode() == 0x1d)
                    modeChange = 0;
            } else if (ReqMode == 0x25) {
                if (m_cams[m_nActiveCam].GetMode() == 1 || m_cams[m_nActiveCam].GetMode() == 0x1d)
                    modeChange = 0;
            }
            {
                bool special = (ReqMode == 0x10 || ReqMode == 7 || ReqMode == 0x22 || ReqMode == 8 || ReqMode == 0x33 || ReqMode == 0x27 || ReqMode == 0x28 || ReqMode == 0x34 || ReqMode == 0x2a || ReqMode == 0x2b || ReqMode == 0x29 || ReqMode == 0x2d || ReqMode == 0x20 || ReqMode == 0x21 || ReqMode == 0x2e);
                if (special && m_pFollowedEntity->m_type == 3)
                    modeChange = 1;
                else if (ReqMode == 0xf && m_bPlayerIsInGarage == 1) {
                    if ((m_cams[m_nActiveCam].GetMode() == 7 || m_cams[m_nActiveCam].GetMode() == 0x2d ||
                         m_cams[m_nActiveCam].GetMode() == 8 || m_cams[m_nActiveCam].GetMode() == 0x33 ||
                         m_cams[m_nActiveCam].GetMode() == 0x22 || m_cams[m_nActiveCam].GetMode() == 0x25 ||
                         cullZone || m_cams[m_nActiveCam].GetMode() == 0x10 ||
                         m_cams[m_nActiveCam].GetMode() == 0x27 || m_cams[m_nActiveCam].GetMode() == 0x28 ||
                         m_cams[m_nActiveCam].GetMode() == 0x34 || m_cams[m_nActiveCam].GetMode() == 0x2a ||
                         m_cams[m_nActiveCam].GetMode() == 0x2b || m_cams[m_nActiveCam].GetMode() == 0x29 ||
                         m_cams[m_nActiveCam].GetMode() == 0x2e) &&
                        m_pFollowedEntity && m_pFollowedEntity->m_type == 2)
                        modeChange = 1;
                } else if (ReqMode == 4) {
                    bool turned = false;
                    if (m_cams[m_nActiveCam].GetMode() == 0x35 && ((CPed*)m_pFollowedEntity)->CanWeRunAndFireWithWeapon() && !(((CPed*)m_pFollowedEntity)->m_nPedFlags & 0x4000000)) {
                        CEntity* t = m_pFollowedEntity;
                        float a = (t->GetHeading() - HALF_PI);
                        const float& cur = m_cams[m_nActiveCam].m_fHorizontalAngle;
                        if (a > cur + (double)PI)
                            a = (a - TWO_PI);
                        else if (a < cur - (double)PI)
                            a = (a + TWO_PI);
                        float diff = fabsf(a - cur);
                        if (diff > MAX_ANGLE_BEFORE_AIMWEAPON_JUMPCUT * PI / 180.0 || !(((CPed*)t)->m_nPedFlags & 1))
                            turned = true;
                        if (gUseMouse3rdPerson) {
                            turned = false;
                            m_bJustCameOutOfGarage = 1;
                        }
                    }
                    short cm = m_cams[m_nActiveCam].GetMode();
                    if ((cm == 0x10 || cm == 7 || cm == 0x22 || cm == 8 || cm == 0x33 || cm == 0x1d || cm == 0x20 || cm == 0x21 || cm == 0x1e || cm == 0x27 || cm == 0x28 || cm == 0x34 || cm == 0x2a || cm == 0x2b || cm == 0x29 || cm == 0x2d || cm == 1 || cm == 0x25 || cm == 0x2e || turned || justLeftArrestState) && !m_bJustCameOutOfGarage) {
                        if (cm == 7 || cm == 8 || cm == 0x33 || cm == 0x22 || cm == 0x10 || cm == 0x27 || cm == 0x28 || cm == 0x34 || cm == 0x2a || cm == 0x2b || cm == 0x29 || cm == 0x2d || cm == 0x2e) {
                            float h = (GetATanOfXY(m_cams[m_nActiveCam].m_vecFront.x, m_cams[m_nActiveCam].m_vecFront.y) - HALF_PI);
                            ((CPed*)m_pFollowedEntity)->m_fCurrentRotation = h;
                            ((CPed*)m_pFollowedEntity)->m_fAimingRotation = h;
                        }
                        m_bUseTransitionBeta = 1;
                        modeChange = 1;
                        if (m_cams[m_nActiveCam].GetMode() == 0x25) {
                            CPed* player = FindPlayerPed(-1);
                            CVector d = m_cams[m_nActiveCam].m_vecSource - *PLACEABLE_POS(player);
                            d.z = 0.0f;
                            d.Normalise();
                            // sic: both components are overwritten, so the heading is constant.
                            d.x = 0.001f;
                            d.y = 1.0f;
                            m_cams[m_nActiveCam].m_fTransitionBeta = GetATanOfXY(d.x, d.y);
                        } else {
                            m_cams[m_nActiveCam].m_fTransitionBeta = (GetATanOfXY(m_cams[m_nActiveCam].m_vecFront.x, m_cams[m_nActiveCam].m_vecFront.y) + PI);
                        }
                    }
                } else if (ReqMode == 0x26 || ReqMode == 0x20 || ReqMode == 0x21 || ReqMode == 0x1d)
                    modeChange = 1;
                else if (m_cams[m_nActiveCam].GetMode() == 0x1d)
                    modeChange = 1;
            }
        }
        {
            if (ReqMode != (short)m_cams[m_nActiveCam].m_nMode && !m_cams[m_nActiveCam].m_pCamTargetEntity)
                modeChange = 1;
            char inGarage = m_bPlayerIsInGarage;
            if (inGarage) {
                CGarage* g = m_pToGarageWeAreIn;
                if (g && ((char)g->m_nType == 2 || (char)g->m_nType == 3 || (char)g->m_nType == 4) && m_pFollowedEntity->m_type == 2 && m_pFollowedEntity->m_modelIndex == 0x1a7 && ReqMode != (short)m_cams[m_nActiveCam].m_nMode)
                    modeChange = 1;
                if (m_cams[m_nActiveCam].m_pCamTargetEntity) {
                    CVector v1 = *CameraTargetPosition(m_cams[m_nActiveCam].m_pCamTargetEntity) - m_vecFixedModeSource;
                    CVector v2 = *CameraTargetPosition(m_cams[m_nActiveCam].m_pCamTargetEntity) - m_cams[m_nActiveCam].m_vecSource;
                    if (DotProduct(v1, v2) < 0.0f)
                        modeChange = 1;
                }
            }
            if (ReqMode != (short)m_cams[m_nActiveCam].m_nMode && (!m_bTransitionState || modeChange == 1)) {
                if (modeChange == 1) {
                    // cut to the new mode
                    if ((!inGarage || m_bJustCameOutOfGarage) && ReqMode != 4 && ReqMode != 0x22 && ReqMode != 7 && ReqMode != 8 && ReqMode != 0x33 && ReqMode != 0x2e && ReqMode != 0xb && ReqMode != 0x10 && ReqMode != 0x1c && ReqMode != 0x23 && !gUseMouse3rdPerson)
                        SetCameraDirectlyBehindForFollowPed();
                    m_cams[m_nActiveCam].m_nMode = ReqMode;
                    m_bJust_Switched = 1;
                    m_cams[m_nActiveCam].m_vecCamFixedModeVector = m_vecFixedModeVector;
                    if (m_cams[m_nActiveCam].m_pCamTargetEntity)
                        m_cams[m_nActiveCam].m_pCamTargetEntity->CleanUpOldReference(&m_cams[m_nActiveCam].m_pCamTargetEntity);
                    m_cams[m_nActiveCam].m_pCamTargetEntity = m_pFollowedEntity;
                    m_cams[m_nActiveCam].m_pCamTargetEntity->RegisterReference(&m_cams[m_nActiveCam].m_pCamTargetEntity);
                    m_cams[m_nActiveCam].m_vecCamFixedModeSource = m_vecFixedModeSource;
                    m_cams[m_nActiveCam].m_vecCamFixedModeUpOffSet = m_vecFixedModeUpOffSet;
                    m_cams[m_nActiveCam].m_bCamLookingAtVector = m_bLookingAtVector;
                    m_cams[m_nActiveCam].m_vecLastAboveWaterCamPosition = m_cams[(m_nActiveCam + 1) % 2].m_vecLastAboveWaterCamPosition;
                    m_fCarZoomSmoothed = m_fCarZoomBase;
                    m_fPedZoomSmoothed = m_fPedZoomBase;
                    m_bTransitionState = 0;
                    m_bDoingSpecialInterp = 0;
                    m_bStartInterScript = 0;
                    m_cams[m_nActiveCam].m_bResetStatics = 1;
                } else if (!m_bWaitForInterpolToFinish)
                    StartTransition((unsigned short)ReqMode);
            } else if (m_bTransitionState && ReqMode != (short)m_cams[m_nActiveCam].m_nMode) {
                if (!m_bWaitForInterpolToFinish && m_bLookingAtPlayer) {
                    CVector* pp = ((CEntity*)FindPlayerPed(-1))->GetPosition();
                    CVector d;
                    d.x = pp->x - m_cameraMatrix.pos.x;
                    d.y = ((CEntity*)FindPlayerPed(-1))->GetPosition()->y - m_cameraMatrix.pos.y;
                    d.z = ((CEntity*)FindPlayerPed(-1))->GetPosition()->z - m_cameraMatrix.pos.z;
                    if (m_pFollowedEntity && m_pFollowedEntity->m_type == 3 && d.Magnitude() > 17.5f && (ReqMode == 0xb || ReqMode == 0x1c))
                        m_bWaitForInterpolToFinish = 1;
                }
                if (m_bWaitForInterpolToFinish != 1)
                    StartTransitionWhenNotFinishedInter((unsigned short)ReqMode);
            } else if (ReqMode == 0xf && m_pFollowedEntity != m_cams[m_nActiveCam].m_pCamTargetEntity && inGarage) {
                if (!m_bTransitionState)
                    StartTransition((unsigned short)ReqMode);
                else
                    StartTransitionWhenNotFinishedInter((unsigned short)ReqMode);
            }
        }
    } else {
        // ---- not following the player: scripted target ----
        bool force = false;
        char useReq = 0;
        if (m_bEnable1rstPersonCamCntrlsScript == 1 || m_bAllow1rstPersonWeaponsCamera == 1) {
            if (ReqMode == 0x10) {
                if ((short)m_cams[m_nActiveCam].m_nMode != 0x10)
                    force = true;
            } else {
                short req = PlayerWeaponMode.Mode;
                if ((req == 7 || req == 0x10 || req == 8 || req == 0x33) && CPad::GetPad(0)->GetTarget() && m_bAllow1rstPersonWeaponsCamera) {
                    force = true;
                    useReq = 1;
                } else if ((short)m_cams[m_nActiveCam].m_nMode != m_nModeToGoTo) {
                    m_bStartInterScript = 1;
                    m_nTypeOfSwitch = 2;
                    CPad* pad = CPad::GetPad(0);
                    pad->DisablePlayerControls &= 0xfffe;
                }
            }
        }
        if (!m_bTransitionState && m_bStartInterScript == 1 && m_nTypeOfSwitch == 1) {
            ReqMode = m_nModeToGoTo;
            StartTransition((unsigned short)ReqMode);
        } else if (m_bTransitionState && m_bStartInterScript == 1 && m_nTypeOfSwitch == 1) {
            ReqMode = m_nModeToGoTo;
            StartTransitionWhenNotFinishedInter((unsigned short)ReqMode);
        } else if ((m_bStartInterScript == 1 && m_nTypeOfSwitch == 2) || force) {
            m_bTransitionState = 0;
            m_bDoingSpecialInterp = 0;
            if (m_bEnable1rstPersonCamCntrlsScript == 1 && ReqMode == 0x10)
                m_cams[m_nActiveCam].m_nMode = ReqMode;
            else if (useReq)
                m_cams[m_nActiveCam].m_nMode = PlayerWeaponMode.Mode;
            else
                m_cams[m_nActiveCam].m_nMode = m_nModeToGoTo;
            m_bJust_Switched = 1;
            m_cams[m_nActiveCam].m_bResetStatics = 1;
            m_cams[m_nActiveCam].m_vecCamFixedModeVector = m_vecFixedModeVector;
            if (m_cams[m_nActiveCam].m_pCamTargetEntity)
                m_cams[m_nActiveCam].m_pCamTargetEntity->CleanUpOldReference(&m_cams[m_nActiveCam].m_pCamTargetEntity);
            m_cams[m_nActiveCam].m_pCamTargetEntity = m_pFollowedEntity;
            m_cams[m_nActiveCam].m_pCamTargetEntity->RegisterReference(&m_cams[m_nActiveCam].m_pCamTargetEntity);
            m_cams[m_nActiveCam].m_vecCamFixedModeSource = m_vecFixedModeSource;
            m_cams[m_nActiveCam].m_vecCamFixedModeUpOffSet = m_vecFixedModeUpOffSet;
            m_cams[m_nActiveCam].m_bCamLookingAtVector = m_bLookingAtVector;
            m_cams[m_nActiveCam].m_vecLastAboveWaterCamPosition = m_cams[(m_nActiveCam + 1) % 2].m_vecLastAboveWaterCamPosition;
            m_bJust_Switched = 1;
            m_fCarZoomSmoothed = m_fCarZoomBase;
            m_fPedZoomSmoothed = m_fPedZoomBase;
        }
    }
    {
        m_bStartInterScript = 0;
        if (!m_cams[m_nActiveCam].m_pCamTargetEntity) {
            m_cams[m_nActiveCam].m_pCamTargetEntity = m_pFollowedEntity;
            m_cams[m_nActiveCam].m_pCamTargetEntity->RegisterReference(&m_cams[m_nActiveCam].m_pCamTargetEntity);
        }
    }
    {
        short cm = (short)m_cams[m_nActiveCam].m_nMode;
        if (cm == 0x11 || (m_pFollowedEntity->m_type == 3 && (cm == 0x10 || cm == 7 || cm == 0x22 || cm == 0x2e || cm == 0x2d || cm == 8 || cm == 0x33))) {
            // first person: hide the player (+0x1c bit 7) and what he holds
            if (FindPlayerPed(-1)->m_flagBits.bit7) {
                FindPlayerPed(-1)->m_flagBits.bit7 = false;
                CPed* player = FindPlayerPed(-1);
                CTaskSimpleHoldEntity* task = (CTaskSimpleHoldEntity*)player->m_intelligence->GetTaskHold(0);
                if (task) {
                    CEntity* held = task->m_pEntityToHold;
                    if (held)
                        held->m_flagBits.bit7 = false;
                }
            }
        } else
            FindPlayerPed(-1)->m_flagBits.bit7 = true;
    }
    if ((short)m_cams[m_nActiveCam].m_nMode == 0xf) {
        FindPlayerPed(-1)->m_flagBits.bit7 = gPlayerPedVisible;
    }
    {
        bool restarted = false;
        if (!allowSpecial) {
            if (m_nWhoIsInControlOfTheCamera == 2) {
                RestoreWithJumpCut();
                restarted = true;
                // Redundant check for codegen: MSVC otherwise inlines only this call.
                if (restarted)
                    SetCameraDirectlyBehindForFollowPed();
            }
        }
        short cm = (short)m_cams[m_nActiveCam].m_nMode;
        if (prevMode != cm || restarted || cm == 4 || cm == 0x12) {
            if (CPad::GetPad(0)->CycleCameraModeJustDown() && gReplayMode != 1 && (m_bLookingAtPlayer == 1 || m_nWhoIsInControlOfTheCamera == 2) && !m_WideScreenOn && (m_nWhoIsInControlOfTheCamera != 2 || (gCinemaCamStartedThisFrame == 1 && !CPad::GetPad(0)->DisablePlayerControls)))
                AudioEngine.ReportFrontendAudioEvent(0x20, 0.0f, 1.0f);
        }
    }
}

// The camera's per-frame update: runs the active sub-camera, blends between sub-cameras while
// +0x58 is set, then writes the matrix (+0x974), the clip planes and the underwater state.
// name: Android CCamera::Process (same opening)
// 0x5397c0
void CCamera::Process() {
    static float MinDistCamAwayFromPlayWhenInter = 1.3f; // 0x93f668 radius kept around the target while blending
    static char bBlurSet; // 0xbfd4ba name: Android CCamera::Process static bBlurSet
    static char WasPreviouslyInterSyhonFollowPed; // 0xbfd4bb name: Android CCamera::Process static WasPreviouslyInterSyhonFollowPed (the other bool static, next to bBlurSet)

    ClearTempEntities();
    float fov = 0.0f;
    bool b = false;
    this->m_bJust_Switched = 0;
    CMatrix* m = this->m_matrix;
    CVector* p = m ? &m->pos : (CVector*)&m_placement;
    this->m_RealPreviousCameraPosition = *p;
    if (this->m_bLookingAtPlayer == 1 || this->m_bTargetJustBeenOnTrain == 1 || this->m_nWhoIsInControlOfTheCamera == 2)
        UpdateTargetEntity();
    CEntity** ped = &m_pFollowedEntity;
    if (!*ped) {
        *ped = FindPlayerPed(-1);
        (*ped)->RegisterReference(ped);
    }
    CEntity** tgt = &m_cams[this->m_nActiveCam].m_pCamTargetEntity;
    if (!*tgt) {
        *tgt = *ped;
        (*tgt)->RegisterReference(tgt);
    }
    tgt = &m_cams[(this->m_nActiveCam + 1) % 2].m_pCamTargetEntity;
    if (!*tgt) {
        *tgt = *ped;
        (*tgt)->RegisterReference(tgt);
    }
    CamControl();
    gCamera.ProcessVectorMoveLinearScript();
    gCamera.ProcessVectorTrackLinearScript();
    gCamera.ProcessFOVLerpScript();
    if (m_bFading)
        ProcessFade();
    if (this->m_bMusicFading)
        ProcessMusicFade();
    if (this->m_WideScreenOn)
        ProcessWideScreenOn();
    RwCameraSetNearClipPlane(gRwCamera, 0.3f);
    CCam* c = &m_cams[this->m_nActiveCam];
    float h0 = 0.0f;
    if (c->m_vecFront.x != 0.0f || c->m_vecFront.y != 0.0f)
        h0 = GetATanOfXY(c->m_vecFront.x, c->m_vecFront.y);
    c->Process();
    c = &m_cams[this->m_nActiveCam];
    float h1 = 0.0f;
    if (c->m_vecFront.x != 0.0f || c->m_vecFront.y != 0.0f)
        h1 = GetATanOfXY(c->m_vecFront.x, c->m_vecFront.y);
    if (this->m_bTransitionState && gTimeMs > (unsigned)(this->m_nTransitionDuration + this->m_nTimeTransitionStart)) {
        this->m_bTransitionState = 0;
        m_bDoingSpecialInterp = 0;
        this->m_bWaitForInterpolToFinish = 0;
    }
    if (m_bUseNearClipScript)
        RwCameraSetNearClipPlane(gRwCamera, m_fNearClipScript);
    float dh = h1 - h0;
    while (dh >= PI)
        dh -= TWO_PI;
    while (dh < -PI)
        dh += TWO_PI;
    if (fabs(dh) > 0.3f)
        this->m_bJust_Switched = 1; // the heading jumped: a cut
    c = &m_cams[this->m_nActiveCam];
    if (c->m_nDirectionWasLooking != 3 && ((*ped)->m_typeStatus & 7) == 2)
        b = true;
    ProcessShake();
    CVector pos, front, up, target, tmp;
    if (!this->m_bTransitionState || b) {
        c = &m_cams[this->m_nActiveCam];
        pos = c->m_vecSource;
        up = c->m_vecUp;
        if (this->m_bMoveCamToAvoidGeom) {
            pos.x += this->m_vecClearGeometryVec.x;
            pos.y += this->m_vecClearGeometryVec.y;
            pos.z += this->m_vecClearGeometryVec.z;
            CVector* t = &c->m_vecTargetCoorsForFudgeInter;
            front.x = t->x - pos.x;
            front.y = t->y - pos.y;
            front.z = t->z - pos.z;
            front.Normalise();
            CVector side = (tmp = CrossProduct(front, up));
            side.Normalise();
            up = (tmp = CrossProduct(side, front));
            up.Normalise();
        } else {
            front = c->m_vecFront;
            up = c->m_vecUp;
        }
        WasPreviouslyInterSyhonFollowPed = 0;
        fov = m_cams[this->m_nActiveCam].m_fFOV;
    } else {
        // blending from the previous sub-camera: +0x78 start, +0x7c duration, +0x80 the target's duration
        unsigned el = gTimeMs - this->m_nTimeTransitionStart;
        unsigned dur = this->m_nTransitionDuration;
        if (el >= dur)
            el = dur;
        float elapsed = UnsignedToFloat(el);
        float ratio = elapsed / UnsignedToFloat(dur);
        float t = elapsed / UnsignedToFloat(this->m_nTransitionDurationTargetCoors);
        if (t < 0.0f)
            t = 0.0f;
        else if (t > 1.0f)
            t = 1.0f;
        float frac, s;
        if (this->m_fFractionInterToStopMovingTarget < t) {
            frac = 1.0f;
            if (this->m_fFractionInterToStopCatchUpTarget != 0.0f)
                frac = (t - this->m_fFractionInterToStopMovingTarget) / this->m_fFractionInterToStopCatchUpTarget;
            s = 0.5f - cos(frac * PI) * 0.5f;
            if (this->m_fFractionInterToStopMovingTarget == 0.0f)
                this->m_vecTargetWhenInterPol = this->m_cvecStartingTargetForInterPol;
            c = &m_cams[this->m_nActiveCam];
            target.x = this->m_vecTargetWhenInterPol.x + s * (c->m_vecTargetCoorsForFudgeInter.x - this->m_vecTargetWhenInterPol.x);
            target.y = (c->m_vecTargetCoorsForFudgeInter.y - this->m_vecTargetWhenInterPol.y) * s + this->m_vecTargetWhenInterPol.y;
            target.z = s * (c->m_vecTargetCoorsForFudgeInter.z - this->m_vecTargetWhenInterPol.z) + this->m_vecTargetWhenInterPol.z;
        } else {
            frac = 0.0f;
            if (this->m_fFractionInterToStopMovingTarget != 0.0f)
                frac = (this->m_fFractionInterToStopMovingTarget - t) / this->m_fFractionInterToStopMovingTarget;
            s = 0.5f - cos(frac * PI) * 0.5f;
            target.x = this->m_cvecStartingTargetForInterPol.x + s * this->m_cvecTargetSpeedAtStartInter.x;
            target.y = this->m_cvecStartingTargetForInterPol.y + this->m_cvecTargetSpeedAtStartInter.y * s;
            target.z = this->m_cvecStartingTargetForInterPol.z + s * this->m_cvecTargetSpeedAtStartInter.z;
            this->m_vecTargetWhenInterPol = target;
        }
        if (this->m_fFractionInterToStopMoving >= ratio) {
            frac = 0.0f;
            if (this->m_fFractionInterToStopMoving != 0.0f)
                frac = (this->m_fFractionInterToStopMoving - ratio) / this->m_fFractionInterToStopMoving;
            s = 0.5f - cos(frac * PI) * 0.5f;
            this->m_vecSourceWhenInterPol.x = this->m_cvecStartingSourceForInterPol.x + s * this->m_cvecSourceSpeedAtStartInter.x;
            this->m_vecSourceWhenInterPol.y = this->m_cvecStartingSourceForInterPol.y + this->m_cvecSourceSpeedAtStartInter.y * s;
            this->m_vecSourceWhenInterPol.z = this->m_cvecStartingSourceForInterPol.z + this->m_cvecSourceSpeedAtStartInter.z * s;
            if (this->m_bLookingAtPlayer) {
                float dx = this->m_vecSourceWhenInterPol.x - target.x, dy = this->m_vecSourceWhenInterPol.y - target.y;
                if (sqrt(dy * dy + dx * dx) < MinDistCamAwayFromPlayWhenInter) {
                    float h = GetATanOfXY(dx, dy);
                    this->m_vecSourceWhenInterPol.x = cos(h) * MinDistCamAwayFromPlayWhenInter + target.x;
                    this->m_vecSourceWhenInterPol.y = sin(h) * MinDistCamAwayFromPlayWhenInter + target.y;
                }
            }
            this->m_vecUpWhenInterPol.x = this->m_cvecStartingUpForInterPol.x + this->m_cvecUpSpeedAtStartInter.x * s;
            this->m_vecUpWhenInterPol.y = this->m_cvecStartingUpForInterPol.y + this->m_cvecUpSpeedAtStartInter.y * s;
            this->m_vecUpWhenInterPol.z = this->m_cvecStartingUpForInterPol.z + this->m_cvecUpSpeedAtStartInter.z * s;
            pos = this->m_vecSourceWhenInterPol;
            this->m_fFOVWhenInterPol = s * this->m_fFOVSpeedAtStartInter + this->m_fStartingFOVForInterPol;
            front.x = target.x - pos.x;
            front.y = target.y - pos.y;
            front.z = target.z - pos.z;
            StoreValuesDuringInterPol(&pos, &m_vecTargetWhenInterPol, &m_vecUpWhenInterPol, &m_fFOVWhenInterPol);
            front.Normalise();
            if (this->m_bLookingAtPlayer == 1) {
                up.x = 0.0f;
                up.y = 0.0f;
                up.z = 1.0f;
            } else
                up = this->m_vecUpWhenInterPol;
            up.Normalise();
            OrthonormaliseCameraUp(front, up, ((short)m_cams[this->m_nActiveCam].m_nMode));
            fov = this->m_fFOVWhenInterPol;
        } else if (this->m_fFractionInterToStopMoving < ratio && ratio <= 1.0f) {
            frac = 1.0f;
            if (this->m_fFractionInterToStopCatchUp != 0.0f)
                frac = (ratio - this->m_fFractionInterToStopMoving) / this->m_fFractionInterToStopCatchUp;
            s = 0.5f - cos(frac * PI) * 0.5f;
            c = &m_cams[this->m_nActiveCam];
            pos.x = this->m_vecSourceWhenInterPol.x + (c->m_vecSource.x - this->m_vecSourceWhenInterPol.x) * s;
            pos.y = this->m_vecSourceWhenInterPol.y + (c->m_vecSource.y - this->m_vecSourceWhenInterPol.y) * s;
            pos.z = this->m_vecSourceWhenInterPol.z + (c->m_vecSource.z - this->m_vecSourceWhenInterPol.z) * s;
            if (this->m_bLookingAtPlayer) {
                CVector d;
                d.x = pos.x - target.x;
                d.y = pos.y - target.y;
                d.z = pos.z - target.z;
                if (d.Magnitude2D() < MinDistCamAwayFromPlayWhenInter) {
                    float h = GetATanOfXY(d.x, d.y);
                    pos.x = cos(h) * MinDistCamAwayFromPlayWhenInter + target.x;
                    pos.y = sin(h) * MinDistCamAwayFromPlayWhenInter + target.y;
                }
            }
            c = &m_cams[this->m_nActiveCam];
            fov = (c->m_fFOV - this->m_fFOVWhenInterPol) * s + this->m_fFOVWhenInterPol;
            up.x = (c->m_vecUp.x - this->m_vecUpWhenInterPol.x) * s + this->m_vecUpWhenInterPol.x;
            up.y = (c->m_vecUp.y - this->m_vecUpWhenInterPol.y) * s + this->m_vecUpWhenInterPol.y;
            up.z = s * (c->m_vecUp.z - this->m_vecUpWhenInterPol.z) + this->m_vecUpWhenInterPol.z;
            front.x = target.x - pos.x;
            front.y = target.y - pos.y;
            front.z = target.z - pos.z;
            StoreValuesDuringInterPol(&pos, &target, &up, &fov);
            front.Normalise();
            if (this->m_bLookingAtPlayer == 1) {
                up.x = 0.0f;
                up.y = 0.0f;
                up.z = 1.0f;
            }
            OrthonormaliseCameraUp(front, up, ((short)m_cams[this->m_nActiveCam].m_nMode));
            fov = this->m_fFOVWhenInterPol; // sic: the blended fov is overwritten
        }
        // sic: ratio > 1 can't happen (el <= dur); the original leaves pos/front/up unset there too
        CVector d;
        d.x = pos.x - target.x;
        d.y = pos.y - target.y;
        d.z = pos.z - target.z;
        float elev = GetATanOfXY(sqrt(d.x * d.x + d.y * d.y), d.z);
        float heading = GetATanOfXY(d.x, d.y);
        (&m_cams[this->m_nActiveCam])->KeepTrackOfTheSpeed(&pos, &target, &up, &elev, &heading, &fov);
    }
    if (this->m_bTransitionState && !this->m_bLookingAtVector && this->m_bLookingAtPlayer == 1 && !CamStairsForPlayer() && !this->m_bPlayerIsInGarage) {
        CEntity* hit = 0;
        CMatrix* pm = (*ped)->m_matrix;
        CVector* from = pm ? &pm->pos : (*ped)->m_placement.GetPos();
        CColPoint colPoint;
        if (ProcessLineOfSight(from, &pos, &colPoint, &hit, true, false, false, true, false, true, true, false)) {
            pos = colPoint.point;
            RwCameraSetNearClipPlane(gRwCamera, 0.05f);
        }
    }
    if (gShakeStrength > 0.0f) {
        float dist = gShakeStrength * -0.02f;
        float a = DrunkRotation * PI / 180.0f;
        float ca = cos(a);
        pos.x += ca * dist;
        float sa = sin(a);
        pos.z += sa * dist;
        up.Normalise();
        dist = gShakeStrength * 0.05f;
        up.x += ca * dist;
        up.y += dist * sa;
        up.Normalise();
        front.Normalise();
        dist = gShakeStrength * -0.1f;
        front.x += ca * dist;
        front.y += dist * sa;
        front.Normalise();
        CVector side = (tmp = CrossProduct(front, up));
        side.Normalise();
        up = (tmp = CrossProduct(side, front));
        up.Normalise();
        DrunkRotation += 5.0f;
    }
    CVector right = (tmp = CrossProduct(up, front));
    this->m_cameraMatrix.right = right;
    this->m_cameraMatrix.up = front;
    this->m_cameraMatrix.at = up;
    this->m_cameraMatrix.pos = pos;
    // shake (+0x12c, decaying from +0x5c): random offset of the position
    float sh = this->m_fCamShakeForce - UnsignedToFloat(gTimeMs - this->m_nCamShakeStart) * 0.00028f;
    if (sh >= 2.0f)
        sh = 2.0f;
    else if (sh <= 0.0f)
        sh = 0.0f;
    float sh0 = sh;
    unsigned r = (unsigned short)rand();
    sh *= 0.1f;
    this->m_cameraMatrix.pos.x += (float)(int)((r & 0xf) - 7) * sh;
    this->m_cameraMatrix.pos.y += (float)(int)((r >> 4 & 0xf) - 7) * sh;
    this->m_cameraMatrix.pos.z += (float)(int)((r >> 8 & 0xf) - 7) * sh;
    if (sh > 0.0f && m_nBlurAlpha != 1) {
        int v = 0x19 - (int)(sh0 * -255.0f);
        if (v > 0x96)
            v = 0x96;
        m_nMotionBlurAddAlpha = v;
    }
    CVehicle* veh;
    if ((short)m_cams[this->m_nActiveCam].m_nMode == 0x10 && FindPlayerVehicle(-1, false) && (veh = FindPlayerVehicle(-1, false), ((CMatrix *)veh->m_matrix)->at.z < 0.2f)) {
        m_nBlurRed = 0xff;
        m_nBlurGreen = 0xff;
        m_nBlurBlue = 0xff;
        m_nBlurAlpha = 1;
        m_nMotionBlur = 0xf0;
        bBlurSet = 1;
    } else if (bBlurSet)
        bBlurSet = 0;
    SetFOV(fov);
    CalculateDerivedValues(0, 1);
    CopyCameraMatrixToRWCam(0);
    this->m_vecGameCamPos.x = this->m_cameraMatrix.pos.x;
    this->m_vecGameCamPos.y = this->m_cameraMatrix.pos.y;
    this->m_vecGameCamPos.z = this->m_cameraMatrix.pos.z;
    CameraPedModeSpecialCases();
    this->LODDistMultiplier = gCutsceneRunning && !gCutsceneUseLodMultiplier ? 1.0f : 70.0f / gFov;
    this->GenerationDistMultiplier = this->LODDistMultiplier;
    this->LODDistMultiplier *= gLodDistScale;
    RwCamera* rw = gRwCamera;
    float far100 = rw->farPlane * 100.0f;
    RwCameraSetFarClipPlane(rw, (float)((int)far100 / 100.0)); // far clip rounded to 2 decimals
    gNearClip = this->m_pRwCamera->nearPlane;
    gFarClip = this->m_pRwCamera->farPlane;
    if (this->m_bJustInitalised == 1 || this->m_bJust_Switched == 1) {
        this->m_bJustInitalised = 0;
        this->m_PreviousCameraPosition = this->m_cameraMatrix.pos;
    }
    // average distance moved per frame over +0x94 frames (+0x124)
    float mx = this->m_cameraMatrix.pos.x - this->m_PreviousCameraPosition.x, my = this->m_cameraMatrix.pos.y - this->m_PreviousCameraPosition.y, mz = this->m_cameraMatrix.pos.z - this->m_PreviousCameraPosition.z;
    float sum = sqrt(my * my + mx * mx + mz * mz) + this->m_fCameraSpeedSoFar;
    this->m_nNumFramesSoFar++;
    this->m_fCameraSpeedSoFar = sum;
    if (this->m_nNumFramesSoFar == this->m_nWorkOutSpeedThisNumFrames) {
        this->m_nNumFramesSoFar = 0;
        this->m_fCameraAverageSpeed = sum / this->m_nWorkOutSpeedThisNumFrames;
        this->m_fCameraSpeedSoFar = 0.0f;
    }
    this->m_PreviousCameraPosition = this->m_cameraMatrix.pos;
    float h = this->Orientation + PI;
    c = &m_cams[this->m_nActiveCam];
    if (c->m_nDirectionWasLooking != 3 && c->GetMode() != 0x25) {
        c->m_vecSource = c->m_vecSourceBeforeLookBehind;
        this->Orientation = h;
    }
    if (this->m_bTransitionState) {
        int i = this->m_nActiveCam;
        CCam* o = &m_cams[(i + 1) % 2];
        CEntity* e = o->m_pCamTargetEntity;
        if (e && *ped && ((*ped)->m_typeStatus & 7) == 3 && (e->m_typeStatus & 7) != 2 && (short)m_cams[i].m_nMode != 0x25 && o->m_nDirectionWasLooking != 3) {
            o->m_vecSource = m_cams[i % 2].m_vecSourceBeforeLookBehind;
            this->Orientation = h;
        }
    }
    m = this->m_matrix;
    this->m_bCameraJustRestored = 0;
    this->m_bMoveCamToAvoidGeom = 0;
    CVector fwd;
    if (m)
        fwd = m->up;
    else {
        fwd.x = -sin(this->m_placement.heading);
        fwd.y = cos(this->m_placement.heading);
        fwd.z = 0.0f;
    }
    CVector* cp = m ? &m->pos : (CVector*)&m_placement;
    CVector q;
    q.x = fwd.x * 0.4f + cp->x;
    q.y = cp->y + fwd.y * 0.4f;
    q.z = cp->z + fwd.z * 0.4f;
    float level;
    if (GetWaterLevel(q.x, q.y, q.z, &level, true, 0) && q.z - 0.6f <= level) {
        gCamWaterDepth = level - q.z;
        if (gCamWaterDepth < 0.0f)
            gCamWaterDepth = 0.0f;
        if (level <= q.z + 0.6f) {
            gUnderWaterness = 1.0f - (q.z - (level - 0.6f)) / 1.2f;
            return;
        }
        gUnderWaterness = 1.0f;
        return;
    }
    gUnderWaterness = 0.0f;
}

// 0x89a900 target: ??__EgIdleCam@@YAXXZ
// 0x89d630 target: ??__FgIdleCam@@YAXXZ
CIdleCam gIdleCam = { // 0x93f2d0 (.data holds the constants: Init 0x51b090's defaults, Reset's -1s)
    0,                                  // m_Target
    IdleCamVector(0.0f, 0.0f, 0.0f),    // m_PositionToSlerpFrom
    -1.0f,                              // m_TimeSlerpStarted
    2000.0f,                            // m_SlerpDuration
    IdleCamVector(0.0f, 0.0f, 0.0f),    // m_LastIdlePos
    1.0f,                               // m_SlerpTime
    90000.0f,                           // m_TimeControlsIdleForIdleToKickIn
    -1.0f,                              // m_TimeIdleCamStarted
    0,                                  // m_LastFrameProcessed
    -1.0f,                              // m_TimeLastTargetSelected
    5000.0f,                            // m_TimeMinimumToLookAtSomething
    -1.0f,                              // m_TimeTargetEntityWasLastVisible
    3000.0f,                            // m_TimeToConsiderNonVisibleEntityAsOccluded
    4.0f,                               // m_DistTooClose
    15.0f,                              // m_DistStartFOVZoom
    80.0f,                              // m_DistTooFar
    14,                                 // m_TargetLOSFramesToReject
    0,                                  // m_TargetLOSCounter
    3,                                  // m_ZoomState
    -1.0f,                              // m_ZoomFrom
    -1.0f,                              // m_ZoomTo
    -1.0f,                              // m_TimeZoomStarted
    15.0f,                              // m_ZoomNearest
    70.0f,                              // m_ZoomFarthest
    70.0f,                              // m_CurFOV
    1000.0f,                            // m_DurationFOVZoom
    0,                                  // m_bForceAZoomOut
    false,                              // m_bHasZoomedIn
    {0, 0},                             // pad_7a
    12000.0f,                           // m_TimeBeforeNewZoomIn
    -1.0f,                              // m_TimeLastZoomIn
    2.0f,                               // m_IncreaseMinimumTimeFactorForZoomedIn
    1.0f,                               // m_DegreeShakeIdleCam
    3000.0f,                            // m_ShakeBuildUpTime
    0,                                  // m_LastTimePadTouched
    0,                                  // m_IdleTickerFrames
    0,                                  // m_Cam
};
