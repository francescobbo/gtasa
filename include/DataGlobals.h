#pragma once
// Scalar globals of .data/.bss shared by several units: one type and one declaration per address.
// Type = what the original does with it (movzx/movsx width, signedness of the compares), else the units' majority.
extern int gMemoryAvailable; // 0x914074
extern unsigned char gCamCollideWithVehicles; // 0x914117
extern unsigned char gCamCollideWithObjects; // 0x91411c
extern unsigned char gCamCollideWithPeds; // 0x91411e
extern int g2PlayerPedInFocus; // 0x9146a8
extern unsigned int gForbiddenNode; // 0x914840
extern char g_916448; // 0x916448
extern char g_916449; // 0x916449
extern unsigned char gPlayerPedVisible; // 0x93ea10
extern signed char gbCineyCamMessageDisplayed; // 0x93ea11 (a signed count: the camera's help message counter, compared with 0 as signed)
extern int DirectionIsLooking; // 0x93ea14
extern unsigned int gDWLastModeForCineyCam; // 0x93eb14
extern unsigned int BOAT_UNDERWATER_CAM_BLUR; // 0x93ec84
extern unsigned short g_93fd7c; // 0x93fd7c
extern unsigned short g_93fd80; // 0x93fd80
extern unsigned short g_93fd84; // 0x93fd84
extern unsigned short g_93fd88; // 0x93fd88
extern unsigned short g_93fd8c; // 0x93fd8c
extern unsigned short g_93fd90; // 0x93fd90
extern unsigned short g_93fd94; // 0x93fd94
extern unsigned short g_93fd98; // 0x93fd98
extern unsigned short g_93fd9c; // 0x93fd9c
extern unsigned short g_93fda0; // 0x93fda0
extern unsigned short g_93fda4; // 0x93fda4
extern unsigned short g_93fda8; // 0x93fda8
extern unsigned short g_93fdac; // 0x93fdac
extern unsigned short g_93fdb0; // 0x93fdb0
extern unsigned short g_93fdb4; // 0x93fdb4
extern unsigned short g_93fdb8; // 0x93fdb8
extern unsigned short gModelId_93fdbc; // 0x93fdbc
extern unsigned short gModelId_93fdc0; // 0x93fdc0
extern unsigned short gModelId_93fdc4; // 0x93fdc4
extern unsigned short gModelId_93fdc8; // 0x93fdc8
extern unsigned short g_93fdcc; // 0x93fdcc
extern unsigned short gModel_93fdd0; // 0x93fdd0
extern unsigned short gModel_93fdd4; // 0x93fdd4
extern unsigned short gModelId_93fdd8; // 0x93fdd8
extern unsigned short gModelId_93fddc; // 0x93fddc
extern unsigned short g_93fde0; // 0x93fde0
extern unsigned short g_93fde4; // 0x93fde4
extern unsigned short g_93fde8; // 0x93fde8
extern unsigned short g_93fdec; // 0x93fdec
extern unsigned short gModelId_93fdf0; // 0x93fdf0
extern unsigned short g_93fdf4; // 0x93fdf4
extern unsigned short g_93fdf8; // 0x93fdf8
extern unsigned short g_93fdfc; // 0x93fdfc
extern unsigned short g_93fe00; // 0x93fe00
extern unsigned short g_93fe04; // 0x93fe04
extern unsigned short g_93fe08; // 0x93fe08
extern unsigned short g_93fe0c; // 0x93fe0c
extern unsigned short gModelId_93fe10; // 0x93fe10
extern unsigned short g_93fe14; // 0x93fe14
extern unsigned short g_93fe18; // 0x93fe18
extern unsigned short g_93fe1c; // 0x93fe1c
extern unsigned short g_93fe20; // 0x93fe20
extern unsigned short g_93fe24; // 0x93fe24
extern unsigned short g_93fe28; // 0x93fe28
extern unsigned short g_93fe2c; // 0x93fe2c
extern unsigned short g_93fe30; // 0x93fe30
extern unsigned short g_93fe34; // 0x93fe34
extern unsigned short gModelId_93fe38; // 0x93fe38
extern unsigned short gModelId_93fe3c; // 0x93fe3c
extern unsigned short gModel_93fe44; // 0x93fe44
extern unsigned short gModel_93fe48; // 0x93fe48
extern unsigned short g_93fe4c; // 0x93fe4c
extern unsigned short gModel_93fe50; // 0x93fe50
extern unsigned short gModel_93fe54; // 0x93fe54
extern unsigned short gModelId_93fe58; // 0x93fe58
extern unsigned short gModel_93fe5c; // 0x93fe5c
extern unsigned short gModelId_93fe60; // 0x93fe60
extern unsigned short gModelId_93fe64; // 0x93fe64
extern unsigned short gPickupModel_93fe68; // 0x93fe68
extern unsigned short g_93fe6c; // 0x93fe6c
extern unsigned short gModelId_93fe70; // 0x93fe70
extern unsigned short gPickupModel; // 0x93fe74
extern unsigned short gModel_93fe78; // 0x93fe78
extern unsigned short gModel_93fe7c; // 0x93fe7c
extern unsigned short g_93fe80; // 0x93fe80
extern unsigned short g_93fe84; // 0x93fe84
extern unsigned short gModelId_93fe88; // 0x93fe88
extern unsigned short gModelId_93fe8c; // 0x93fe8c
extern unsigned short g_93fe90; // 0x93fe90
extern unsigned short gModelId_93fe94; // 0x93fe94
extern unsigned short g_93fe98; // 0x93fe98
extern unsigned short g_93fe9c; // 0x93fe9c
extern unsigned short gModelId_93fea0; // 0x93fea0
extern unsigned short gModelId_93fea4; // 0x93fea4
extern unsigned short g_93fea8; // 0x93fea8
extern unsigned short g_93feac; // 0x93feac
extern unsigned short gModelId_93feb0; // 0x93feb0
extern unsigned short gModelId_93feb4; // 0x93feb4
extern unsigned short g_93feb8; // 0x93feb8
extern unsigned short g_93febc; // 0x93febc
extern unsigned short g_93fec0; // 0x93fec0
extern unsigned short gModelId_93fec4; // 0x93fec4
extern unsigned short gModelId_93fec8; // 0x93fec8
extern unsigned short gModelJellyfish; // 0x93fecc
extern unsigned short gModelJellyfish01; // 0x93fed0
extern unsigned short gModelFish1Single; // 0x93fed4
extern unsigned short g_93fed8; // 0x93fed8
extern unsigned short gModelFish2Single; // 0x93fedc
extern unsigned short g_93fee0; // 0x93fee0
extern unsigned short gModelFish3Single; // 0x93fee4
extern unsigned short gModelId_93fee8; // 0x93fee8
extern unsigned short gModelTurtle; // 0x93feec
extern unsigned short gModelDolphin; // 0x93fef0
extern unsigned short g_93fef4; // 0x93fef4
extern unsigned short g_93fef8; // 0x93fef8
extern unsigned short gModelId_93fefc; // 0x93fefc
extern unsigned short gModelId_93ff00; // 0x93ff00
extern unsigned short gModelId_93ff04; // 0x93ff04
extern unsigned short gModelId_93ff08; // 0x93ff08
extern unsigned short gModelId_93ff0c; // 0x93ff0c
extern unsigned short gModelId_93ff10; // 0x93ff10
extern unsigned short g_93ff14; // 0x93ff14
extern unsigned short gModelId_93ff18; // 0x93ff18
extern unsigned short g_93ff1c; // 0x93ff1c
extern unsigned short g_93ff20; // 0x93ff20
extern unsigned short g_93ff24; // 0x93ff24
extern unsigned short gModelId_93ff28; // 0x93ff28
extern unsigned short g_93ff2c; // 0x93ff2c
extern unsigned short gModelId_93ff30; // 0x93ff30
extern unsigned short g_93ff34; // 0x93ff34
extern unsigned short g_93ff38; // 0x93ff38
extern unsigned short gModelId_93ff3c; // 0x93ff3c
extern unsigned short g_93ff40; // 0x93ff40
extern unsigned short gModel_93ff50; // 0x93ff50
extern unsigned short gModel_93ff54; // 0x93ff54
extern unsigned short gModel_93ff58; // 0x93ff58
extern unsigned short gModel_93ff5c; // 0x93ff5c
extern unsigned short gModel_93ff60; // 0x93ff60
extern unsigned short gModel_93ff64; // 0x93ff64
extern unsigned short g_93ff68; // 0x93ff68
extern unsigned short gModelId_93ff70; // 0x93ff70
extern unsigned short gModelId_93ff74; // 0x93ff74
extern unsigned short gModelId_93ff78; // 0x93ff78
extern unsigned short gModelC; // 0x93ff7c
extern unsigned short gModelId_93ff80; // 0x93ff80
extern unsigned short g_93ff84; // 0x93ff84
extern unsigned short g_93ff88; // 0x93ff88
extern unsigned short gModel_93ff8c; // 0x93ff8c
extern unsigned short gModel_93ff90; // 0x93ff90
extern unsigned short gModel_93ff94; // 0x93ff94
extern unsigned short gModelId_93ff98; // 0x93ff98
extern unsigned short gModel_93ff9c; // 0x93ff9c
extern unsigned short g_93ffa0; // 0x93ffa0
extern unsigned short g_93ffa4; // 0x93ffa4
extern unsigned short gModel_93ffac; // 0x93ffac
extern unsigned short gModelId_93ffb0; // 0x93ffb0
extern unsigned short gModelId; // 0x93ffb4
extern unsigned short g_93ffc8; // 0x93ffc8
extern unsigned short g_93ffd0; // 0x93ffd0
extern unsigned short gModelId_93ffd4; // 0x93ffd4
extern unsigned short gModel_93ffdc; // 0x93ffdc
extern unsigned short g_93ffe0; // 0x93ffe0
extern unsigned short gModelId_93ffe4; // 0x93ffe4
extern unsigned short g_93ffe8; // 0x93ffe8
extern unsigned short gModel_93ffec; // 0x93ffec
extern unsigned short gModel_93fff0; // 0x93fff0
extern unsigned short gModel_93fff4; // 0x93fff4
extern unsigned short gModel; // 0x93fff8
extern unsigned short gModel_93fffc; // 0x93fffc
extern unsigned short gModelA; // 0x940000
extern unsigned short g_940004; // 0x940004
extern unsigned short gModelB; // 0x940008
extern unsigned short gModelD; // 0x94000c
extern int gMaximumWantedLevel; // 0x940880
extern unsigned char g_9435be; // 0x9435be
extern int gEnvMapPluginOffset; // 0x943ff8
extern int gPlugin_943ffc; // 0x943ffc
extern int gMemoryUsed; // 0x95c898
extern int gTimeBeforeChangeVehicles; // 0x9dd09c
extern char gCheckCollisionPosn; // 0x9e0554
extern int gLastTimeLawEnforcerCreated; // 0x9e0bf8
extern char gCheatActive[0x5c]; // 0x9e0c58 one flag per cheat (cleared at 0x43a850)
extern int gEntryExitStackPosn; // 0x9e22a0
extern unsigned int gNumVisibleEntryExitEntities; // 0x9e22b4
extern unsigned char gGameLogicGameState; // 0x9e2307
extern int gTimeOfLastEvent; // 0x9e2360
extern unsigned int gPrintFocusHelpTimer; // 0x9e2368
extern unsigned int gPrintFocusHelpCounter; // 0x9e236c
extern unsigned char gGangWarsActive; // 0x9e2630
extern char g_9e2632; // 0x9e2632
extern char gCanTriggerGangWarWhenOnAMission; // 0x9e2633
extern int gGangWarsNumSpecificZones; // 0x9e2634
extern int gGarageLastTimeHelpMessage; // 0x9e3a70
extern unsigned int gNumGarages; // 0x9e3ab4
extern char gUseMouse3rdPerson; // 0xbfc063
extern char g_9ef5ed; // 0x9ef5ed
extern class CPhoneBooth* g_9ef5f0; // 0x9ef5f0
extern int g_9e6518; // 0x9e6518
extern unsigned int gD44a_9e651c; // 0x9e651c
extern unsigned int gD44a_9e69e0; // 0x9e69e0
extern unsigned char gD44a_9e6a88; // 0x9e6a88
class CPlayerPed;
extern CPlayerPed* gD44a_9ef5e8; // 0x9ef5e8
extern unsigned char gD44a_9ef5ec; // 0x9ef5ec
extern unsigned short ms_CollectedPickUpIndex; // 0x9f003c
extern unsigned short ms_NumMessages; // 0x9f0090
extern unsigned short gNumPoliceRestarts; // 0xabac10
extern unsigned short g_abb8e8; // 0xabb8e8
extern short g_abb8f4; // 0xabb8f4
extern short gNumberOfScriptCheckpoints; // 0xabb9f8
extern short gMessageWidth; // 0xabc4d0
extern short gMessageCentre; // 0xabc4d4
extern int g_b12014_4a2; // 0xb12014
extern unsigned int gNumPriceModifiers; // 0xb12018
extern unsigned int gPreRenderCount; // 0xb12588
extern int gNumTagged; // 0xb1258c
extern char gStuntJumpHitReward; // 0xb120c1
extern int gStuntJumpTimer; // 0xb120c4
extern int gStuntJumpState; // 0xb120c8
extern int gUSJCount; // 0xb120cc
extern unsigned int gNumStuntJumpsCompleted; // 0xb120d0
extern int gbCineyCamProcessedOnFrame; // 0xbfc07c
// .data / .bss of the vehicle code (Vehicle.cpp)
extern unsigned short g_94a3f4; // 0x94a3f4
extern short g_94b3f0; // 0x94b3f0
extern float g_94ba14; // 0x94ba14
extern float g_94ba18; // 0x94ba18
extern float g_94ba20; // 0x94ba20
extern float g_94ba24; // 0x94ba24
extern float g_94ba28; // 0x94ba28
extern float g_94ba2c; // 0x94ba2c
extern unsigned int g_94ba30; // 0x94ba30
extern unsigned int g_94ba34; // 0x94ba34
extern float g_94bbd0; // 0x94bbd0
extern float g_94bbd4; // 0x94bbd4
extern float g_94bbd8; // 0x94bbd8
extern float gSunDirs[16][3]; // 0xc0fc58 sun direction per time-cycle index (TimeCycle.cpp's table; was g_c0fc58/5c/60)
extern float gTimeStep; // 0xc0fd50
extern unsigned char gPlayerIndex; // 0xc100bc
extern unsigned short gScanCode; // 0xc100c0
class CPtrListDouble;
extern unsigned int g_cb9048; // 0xcb9048
extern struct RpClump* g_cb9228; // 0xcb9228
class CEntity;
extern CEntity* gSpecialColVehicles_cb92d8[4]; // 0xcb92d8 (vehicles with their own col model copy)
extern char g_cb92e9; // 0xcb92e9
extern unsigned int g_cb92ec; // 0xcb92ec
extern float gSunGlare; // 0xd0d030
