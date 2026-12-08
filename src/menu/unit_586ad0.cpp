#include "Common.h"
#include "Maths.h"
#include "Vector.h"
#include "Darkel.h"
#include "DataGlobals.h"
#include "RdataConsts.h"
#include "PedIntelligence.h"
#include "GroupMembers.h"
#include "Membership.h"
#include "PedGroup.h"
#include "FxQuality.h"
#include "AudioEngine.h"
#include "Text.h"
#include "AEAudioPlatform.h"
#include "AudioEngine.h"
#include "Camera.h"
#include "AEUserTracks.h"
#include "Weapon.h"
#include "Pad.h"
#include "MenuPageEntry.h"
#include <windows.h>
#include "Ped.h"
#include "Pool.h"
#include <stdio.h>
#include <new>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "PS2Keyboard.h"
#include "PlaceName.h"
#include "StaticObjects.h"
#include "RGBAEmptyDtor.h"
#include "RwGlobals.h"
#include "RwCamera.h"
#include "PcSave.h"
#include "BaseModelInfo.h"
#include "Vector2D.h"
#include <time.h>
#include "PedIntelligence.h"
#include "HudColours.h"
#include "FxManager.h"
#include "Timer.h"
#include "Zone.h"
#include "TxdPool.h"
#include "MenuMgr.h"
#include "ZoneInfo.h"
#include "DataGlobalsC.h"
#include "AEAudioGameState.h"
#include "Sprite2d.h"
#include "MouseState.h"
#include "TheScriptsData.h"
#include "RGBA.h"
#include "PsGlobal.h"
#include "PlayerInfo.h"
#include "ControllerConfig.h"
#include "RGBA.h"
#include "Rect.h"
#include "GammaControl.h"
#include "KeyboardState.h"
#include "OnscreenTimer.h"
#include "PlayerPed.h"
#include "tasks/TaskSimpleClasses.h"
#include "Vehicle.h"
#include "Wanted.h"
#include "MenuPanel.h"
#include "unit_753ae0.h"
#include "rw_api.h"
#include "unit_568ca0.h"
#include "unit_734240.h"
int gSaveSlotState[8]; // 0xca3c54
char gGxtBuf[552]; // 0xca7c48
CMouseControllerState gMouseCur; // 0xc007b8
CMouseControllerState gMouseOld; // 0xc007cc
CHudColours gHudColours; // 0xc3633c
CGammaControl gGammaControl; // 0xd1dc80
int gScreenW; // 0xca3db0
unsigned gTime2; // 0xc0fd78
char g_c354bb; // 0xc354bb
unsigned short gTimerFlash_c354bc[4]; // 0xc354bc
char g_c354d2_9b9; // 0xc354d2
char g_c354d3; // 0xc354d3
float gArr_c3550c[7]; // 0xc3550c
char g_c35528; // 0xc35528
unsigned char gB_c35529; // 0xc35529
char gField_c3552b; // 0xc3552b
const char* gField_c35574; // 0xc35574
const char* g_c35588; // 0xc35588
short gW_c35594; // 0xc35594
char gField_c35596; // 0xc35596
short gW_c35598; // 0xc35598
char gArr_c355a8[0x190]; // 0xc355a8
char gArr_c35738[0x190]; // 0xc35738
char gArr_c358c8[0x190]; // 0xc358c8
char g_c35de8[7][0x80]; // 0xc35de8 (7 text slots of 0x80; slot 5 is also copied to 0xc35a68 + 5 * 0x80)
char gArr_c36168[0x190]; // 0xc36168
const char* gHudZoneNameNext; // 0xc362fc
unsigned char g_cb92d3; // 0xcb92d3
extern char gMsg[8]; // 0x9e3aa4

// Unit 0x586ad0-0x59f8b0 (split from unit_56061a.cpp; start: low objmap boundary, behaviour agrees): frontend menu
// (the object at 0xc33938), then HUD colours and loading screens (0x59c7a0-; maybe another object).
extern short g_c004d8;            // 0xc004d8
extern short g_c00748;            // 0xc00748
int gHelpState; // 0xc3559c
// The pointer at 0xc0fd20 is called like QueryPerformanceCounter's 64-bit result (edx:eax).
extern __int64 (*g_pfnReadCounter)(); // 0xc0fd20
extern bool g_counterSuspendEnabled;  // 0xc0fd38

// ---- merged from the exe bring-up (build/exe/pending) ----
extern CAudioEngine AudioEngine;          // 0x93c998
MenuPage gMenuPages[44] = { // 0x940a28: pages of 0xe2 bytes (title, previous screen and item, 12 rows of 0x12); 44 entries: the highest screen the code uses is 0x2b, and the gap to the next global is 44 * 0xe2 + 12
    {"FEP_STA", 42, 3, { // 0
        {21, "FES_PLA", 12, 0, 0, 57, 120, 1, 0},
        {21, "FES_MON", 12, 0, 0, 0, 0, 1, 0},
        {21, "FES_WEA", 12, 0, 0, 0, 0, 1, 0},
        {21, "FES_CRI", 12, 0, 0, 0, 0, 1, 0},
        {21, "FES_GAN", 12, 0, 0, 0, 0, 1, 0},
        {21, "FES_ACH", 12, 0, 0, 0, 0, 1, 0},
        {21, "FES_MIS", 12, 0, 0, 0, 0, 1, 0},
        {21, "FES_MSC", 12, 0, 0, 0, 0, 1, 0},
        {2, "FEDS_TB", 11, 42, 0, 320, 380, 3, 0},
    }},
    {"FEH_LOA", 42, 1, { // 1
        {10, "FES_NGA", 11, 6, 0, 80, 150, 1, 0},
        {5, "FES_LOA", 11, 9, 0, 0, 0, 1, 0},
        {5, "FES_DEL", 11, 10, 0, 0, 0, 1, 0},
        {2, "FEDS_TB", 11, 0, 0, 490, 380, 1, 0},
    }},
    {"FEH_BRI", 42, 4, { // 2
        {2, "FEDS_TB", 11, 42, 0, 57, 410, 1, 0},
    }},
    {"FEH_AUD", 33, 1, { // 3
        {28, "FEA_MUS", 12, 3, 0, 57, 100, 1, 0},
        {29, "FEA_SFX", 12, 3, 0, 0, 0, 1, 0},
        {30, "FEA_BAS", 12, 3, 0, 0, 0, 1, 0},
        {31, "FEA_ART", 12, 3, 0, 0, 0, 1, 0},
        {5, "FEA_TIT", 11, 26, 0, 320, 225, 3, 0},
        {32, "FEA_RSS", 12, 3, 0, 57, 260, 1, 0},
        {5, "FET_DEF", 11, 24, 0, 320, 367, 3, 0},
        {2, "FEDS_TB", 11, 42, 0, 0, 0, 3, 0},
    }},
    {"FEH_DIS", 33, 2, { // 4
        {27, "FED_BRI", 12, 4, 0, 57, 127, 1, 0},
        {33, "MAP_LEG", 12, 4, 0, 0, 0, 1, 0},
        {34, "FED_RDR", 12, 4, 0, 0, 0, 1, 0},
        {35, "FED_HUD", 12, 4, 0, 0, 0, 1, 0},
        {25, "FED_SUB", 12, 4, 0, 0, 0, 1, 0},
        {65, "FED_GLS", 12, 4, 0, 0, 0, 1, 0},
        {5, "FED_ADV", 11, 27, 0, 320, 320, 3, 0},
        {5, "FET_DEF", 11, 23, 0, 320, 365, 3, 0},
        {2, "FEDS_TB", 11, 33, 0, 0, 0, 3, 0},
    }},
    {"FEH_MAP", 42, 2, { // 5
        {2, "FEDS_TB", 11, 42, 0, 57, 410, 1, 0},
    }},
    {"FES_NGA", 1, 0, { // 6
        {1, "FESZ_QR", 0, 0, 0, 0, 0, 0, 0},
        {4, "FEM_NO", 11, 1, 0, 320, 215, 3, 0},
        {14, "FEM_YES", 11, 6, 0, 320, 240, 3, 0},
    }},
    {"FES_NGA", 1, 0, { // 7
        {1, "FEN_NGS", 0, 0, 0, 0, 0, 1, 0},
        {5, "FEN_NGX", 11, 6, 0, 320, 150, 3, 0},
        {11, "FEN_MPX", 9, 0, 0, 0, 0, 3, 0},
        {11, "FEN_MPX", 9, 0, 0, 0, 0, 3, 0},
        {11, "FEN_MPX", 9, 0, 0, 0, 0, 3, 0},
        {11, "FEN_MPX", 9, 0, 0, 0, 0, 3, 0},
        {11, "FEN_MPX", 9, 0, 0, 0, 0, 3, 0},
        {11, "FEN_MPX", 9, 0, 0, 0, 0, 3, 0},
        {11, "FEN_MPX", 9, 0, 0, 0, 0, 3, 0},
        {11, "FEN_MPX", 9, 0, 0, 0, 0, 3, 0},
        {11, "FEN_MPX", 9, 0, 0, 0, 0, 3, 0},
        {11, "FEN_MPX", 9, 0, 0, 0, 0, 3, 0},
    }},
    {"FES_LMI", 1, 0, { // 8
        {1, "FESZ_QM", 0, 0, 0, 0, 0, 0, 0},
        {4, "FEM_NO", 11, 1, 0, 320, 215, 3, 0},
        {12, "FEM_YES", 11, 0, 0, 320, 240, 3, 0},
    }},
    {"FET_LG", 1, 1, { // 9
        {1, "FES_SEL", 0, 0, 0, 0, 0, 1, 0},
        {13, "FEM_SL1", 1, 0, 0, 80, 150, 1, 0},
        {13, "FEM_SL2", 2, 0, 0, 80, 170, 1, 0},
        {13, "FEM_SL3", 3, 0, 0, 80, 190, 1, 0},
        {13, "FEM_SL4", 4, 0, 0, 80, 210, 1, 0},
        {13, "FEM_SL5", 5, 0, 0, 80, 230, 1, 0},
        {13, "FEM_SL6", 6, 0, 0, 80, 250, 1, 0},
        {13, "FEM_SL7", 7, 0, 0, 80, 270, 1, 0},
        {13, "FEM_SL8", 8, 0, 0, 80, 290, 1, 0},
        {2, "FEDS_TB", 11, 0, 0, 490, 380, 3, 0},
    }},
    {"FES_DEL", 1, 2, { // 10
        {1, "FES_SED", 0, 0, 0, 0, 0, 1, 0},
        {13, "FEM_SL1", 1, 0, 0, 80, 150, 1, 0},
        {13, "FEM_SL2", 2, 0, 0, 80, 170, 1, 0},
        {13, "FEM_SL3", 3, 0, 0, 80, 190, 1, 0},
        {13, "FEM_SL4", 4, 0, 0, 80, 210, 1, 0},
        {13, "FEM_SL5", 5, 0, 0, 80, 230, 1, 0},
        {13, "FEM_SL6", 6, 0, 0, 80, 250, 1, 0},
        {13, "FEM_SL7", 7, 0, 0, 80, 270, 1, 0},
        {13, "FEM_SL8", 8, 0, 0, 80, 290, 1, 0},
        {2, "FEDS_TB", 11, 0, 0, 490, 380, 3, 0},
    }},
    {"FET_LG", 9, 0, { // 11
        {1, "FESZ_QL", 0, 0, 0, 0, 0, 0, 0},
        {4, "FEM_NO", 11, 9, 0, 320, 215, 3, 0},
        {3, "FEM_YES", 11, 13, 0, 320, 240, 3, 0},
    }},
    {"FES_DEL", 10, 0, { // 12
        {1, "FESZ_QD", 0, 0, 0, 0, 0, 0, 0},
        {4, "FEM_NO", 11, 10, 0, 320, 215, 3, 0},
        {3, "FEM_YES", 11, 14, 0, 320, 240, 3, 0},
    }},
    {"FET_LG", 9, 0, { // 13
    }},
    {"FES_DEL", 10, 0, { // 14
    }},
    {"FES_DEL", 1, 0, { // 15
        {1, "FES_DSC", 0, 0, 0, 0, 0, 0, 0},
        {5, "FEM_OK", 11, 1, 0, 320, 240, 3, 0},
    }},
    {"FET_SG", 255, 0, { // 16
        {1, "FES_SES", 0, 0, 0, 0, 0, 1, 0},
        {18, "FEM_SL1", 1, 17, 0, 80, 150, 1, 0},
        {18, "FEM_SL2", 2, 17, 0, 80, 170, 1, 0},
        {18, "FEM_SL3", 3, 17, 0, 80, 190, 1, 0},
        {18, "FEM_SL4", 4, 17, 0, 80, 210, 1, 0},
        {18, "FEM_SL5", 5, 17, 0, 80, 230, 1, 0},
        {18, "FEM_SL6", 6, 17, 0, 80, 250, 1, 0},
        {18, "FEM_SL7", 7, 17, 0, 80, 270, 1, 0},
        {18, "FEM_SL8", 8, 17, 0, 80, 290, 1, 0},
        {15, "FESZ_CA", 11, 0, 0, 470, 380, 3, 0},
    }},
    {"FET_SG", 16, 0, { // 17
        {1, "FESZ_QZ", 0, 0, 0, 0, 0, 0, 0},
        {4, "FEM_NO", 11, 16, 0, 320, 215, 3, 0},
        {3, "FEM_YES", 11, 18, 0, 320, 240, 3, 0},
    }},
    {"FET_SG", 16, 0, { // 18
    }},
    {"FET_SG", 16, 0, { // 19
        {1, "FES_SSC", 0, 0, 0, 0, 0, 0, 0},
        {54, "FEM_OK", 11, 0, 0, 320, 240, 3, 0},
    }},
    {"FET_SG", 42, 0, { // 20
        {1, "", 0, 0, 0, 0, 0, 0, 0},
        {5, "FEM_OK", 11, 0, 0, 320, 270, 3, 0},
    }},
    {"FET_LG", 42, 0, { // 21
        {1, "", 0, 0, 0, 0, 0, 0, 0},
        {5, "FEM_OK", 11, 0, 0, 320, 270, 3, 0},
    }},
    {"FET_SG", 1, 0, { // 22
        {1, "FES_CHE", 0, 0, 0, 0, 0, 0, 0},
        {5, "FEM_OK", 11, 16, 0, 320, 240, 3, 0},
    }},
    {"FEH_DIS", 4, 7, { // 23
        {1, "FED_RDP", 0, 0, 0, 0, 0, 0, 0},
        {5, "FEM_NO", 11, 4, 0, 320, 215, 3, 0},
        {57, "FEM_YES", 11, 4, 0, 320, 240, 3, 0},
    }},
    {"FEH_AUD", 3, 6, { // 24
        {1, "FED_RDP", 0, 0, 0, 0, 0, 0, 0},
        {5, "FEM_NO", 11, 3, 0, 320, 215, 3, 0},
        {57, "FEM_YES", 11, 3, 0, 320, 240, 3, 0},
    }},
    {"FET_CTL", 36, 3, { // 25
        {1, "FED_RDP", 0, 0, 0, 0, 0, 0, 0},
        {5, "FEM_NO", 11, 36, 0, 320, 215, 3, 0},
        {57, "FEM_YES", 11, 36, 0, 320, 240, 3, 0},
    }},
    {"FEA_TIT", 3, 4, { // 26
        {1, "FEA_SUB", 0, 0, 0, 0, 0, 0, 0},
        {63, "FEA_MPM", 12, 26, 0, 57, 190, 1, 0},
        {64, "FEA_AMS", 12, 26, 0, 0, 0, 1, 0},
        {6, "FEA_SCN", 11, 26, 0, 0, 0, 1, 0},
        {2, "FEDS_TB", 11, 3, 0, 320, 360, 3, 0},
    }},
    {"FEH_DIS", 4, 3, { // 27
        {61, "FEM_LOD", 12, 27, 0, 57, 127, 1, 0},
        {24, "FEM_FRM", 12, 27, 0, 0, 0, 1, 0},
        {26, "FED_WIS", 12, 27, 0, 0, 0, 1, 0},
        {42, "FED_FXQ", 12, 27, 0, 0, 0, 1, 0},
        {43, "FED_MIP", 12, 27, 0, 0, 0, 1, 0},
        {44, "FED_AAS", 12, 27, 0, 0, 0, 1, 0},
        {56, "FED_RES", 12, 27, 0, 0, 0, 1, 0},
        {2, "FEDS_TB", 11, 4, 0, 320, 360, 3, 0},
    }},
    {"FEH_LAN", 33, 3, { // 28
        {37, "FEL_ENG", 11, 28, 0, 320, 132, 3, 0},
        {38, "FEL_FRE", 11, 28, 0, 0, 0, 3, 0},
        {39, "FEL_GER", 11, 28, 0, 0, 0, 3, 0},
        {40, "FEL_ITA", 11, 28, 0, 0, 0, 3, 0},
        {41, "FEL_SPA", 11, 28, 0, 0, 0, 3, 0},
        {2, "FEDS_TB", 11, 4, 0, 490, 380, 1, 0},
    }},
    {"FET_SG", 1, 0, { // 29
        {1, "FED_LWR", 0, 0, 0, 0, 0, 0, 0},
        {5, "FEC_OKK", 11, 16, 0, 0, 0, 0, 0},
    }},
    {"FET_SG", 16, 0, { // 30
        {1, "FEC_SVU", 0, 0, 0, 0, 0, 0, 0},
        {5, "FEC_OKK", 11, 16, 0, 0, 0, 0, 0},
    }},
    {"FET_LG", 16, 0, { // 31
        {1, "FEC_SVU", 0, 0, 0, 0, 0, 0, 0},
        {0, "", 11, 0, 0, 0, 0, 0, 0},
    }},
    {"FET_LG", 1, 0, { // 32
        {1, "FEC_LUN", 0, 0, 0, 0, 0, 0, 0},
        {2, "FEDS_TB", 11, 1, 0, 0, 0, 0, 0},
    }},
    {"FET_OPT", 42, 5, { // 33
        {5, "FEO_CON", 11, 36, 0, 210, 152, 3, 0},
        {5, "FEO_AUD", 11, 3, 0, 0, 0, 3, 0},
        {5, "FEO_DIS", 11, 4, 0, 0, 0, 3, 0},
        {5, "FEH_LAN", 11, 28, 0, 0, 0, 3, 0},
        {2, "FEDS_TB", 11, 0, 0, 490, 380, 1, 0},
    }},
    {"FEM_MM", 255, 0, { // 34
        {5, "FEP_STG", 11, 1, 0, 320, 170, 3, 0},
        {5, "FEP_OPT", 11, 33, 0, 0, 0, 3, 0},
        {5, "FEP_QUI", 11, 35, 0, 0, 0, 3, 0},
    }},
    {"FET_QG", 42, 6, { // 35
        {1, "FEQ_SRE", 0, 0, 0, 0, 0, 0, 0},
        {55, "FEM_NO", 11, 42, 0, 320, 215, 3, 0},
        {53, "FEM_YES", 11, 42, 0, 320, 240, 3, 0},
    }},
    {"FET_CTL", 33, 0, { // 36
        {58, "FEC_CFG", 12, 36, 0, 57, 150, 1, 0},
        {5, "FEC_RED", 11, 37, 0, 320, 195, 3, 0},
        {7, "FEC_CFG", 10, 36, 0, 0, 0, 3, 0},
        {5, "FET_DEF", 11, 25, 0, 320, 275, 3, 0},
        {2, "FEDS_TB", 11, 0, 0, 0, 0, 3, 0},
    }},
    {"FET_CTL", 36, 1, { // 37
        {8, "FET_CFT", 11, 38, 0, 320, 190, 3, 0},
        {9, "FET_CCR", 11, 38, 0, 0, 0, 3, 0},
        {2, "FEDS_TB", 11, 36, 0, 320, 270, 3, 0},
    }},
    {"FET_CTL", 37, 0, { // 38
    }},
    {"FEC_MOU", 36, 2, { // 39
        {62, "FEC_MSH", 12, 39, 0, 40, 130, 1, 0},
        {46, "FEC_IVV", 12, 39, 0, 0, 0, 1, 0},
        {59, "FET_MST", 12, 39, 0, 0, 0, 1, 0},
        {60, "FET_MFL", 12, 39, 0, 0, 0, 1, 0},
        {2, "FEDS_TB", 11, 0, 0, 320, 290, 3, 0},
    }},
    {"FEJ_TIT", 36, 2, { // 40
        {47, "FEJ_INX", 12, 40, 0, 40, 130, 1, 0},
        {48, "FEJ_INY", 12, 40, 0, 0, 0, 1, 0},
        {51, "FEJ_INA", 12, 40, 0, 0, 0, 1, 0},
        {49, "FEJ_RNX", 12, 40, 0, 40, 245, 1, 0},
        {50, "FEJ_RNY", 12, 40, 0, 0, 0, 1, 0},
        {52, "FEJ_RNA", 12, 40, 0, 0, 0, 1, 0},
        {2, "FEDS_TB", 11, 0, 0, 320, 370, 3, 0},
    }},
    {"FET_PAU", 255, 0, { // 41
        {54, "FEP_RES", 11, 0, 0, 320, 140, 3, 0},
        {5, "FEH_SGA", 11, 1, 0, 0, 0, 3, 0},
        {5, "FEH_MAP", 11, 5, 0, 0, 0, 3, 0},
        {5, "FEP_STA", 11, 0, 0, 0, 0, 3, 0},
        {5, "FEH_BRI", 11, 2, 0, 0, 0, 3, 0},
        {5, "FEP_OPT", 11, 33, 0, 0, 0, 3, 0},
        {5, "FEP_QUI", 11, 35, 0, 0, 0, 3, 0},
    }},
    {"", 0, 0, { // 42
        {0, "", 11, 0, 0, 0, 0, 0, 0},
    }},
    {"", 0, 0, { // 43
        {0, "", 11, 0, 0, 0, 0, 0, 0},
    }},
};
unsigned char g_bffbe0; // 0xbffbe0
extern CText gText;                 // 0x949960
float g_bfc05c; // 0xbfc05c
char gField_c33931; // 0xc33931
char g_cb92d2; // 0xcb92d2
float g_940130 = 1.2f; // 0x940130
float Func_737a70(const char* s, bool a, bool b); // 0x737a70: string width
extern CText gText;      // 0x949960
#define gTime2 gTime2
extern CAudioEngine AudioEngine;           // 0x93c998
unsigned char gPlayerIndex; // 0xc100bc current player index
extern float gTimeScale;                         // 0xc0fd58
extern float gTimeStep;                          // 0xc0fd50
extern float gTimeStepMin;                       // 0xc0fd48
extern float gF_c0fd44;                          // 0xc0fd44
unsigned char gUserPause; // 0xc0fd3a
extern unsigned char gCodePause;                 // 0xc0fd39
extern unsigned gPrevTimeInMs_c0fd60;            // 0xc0fd60
extern int g_c0fd64;                             // 0xc0fd64
extern int g_c0fd68;                             // 0xc0fd68
extern int g_c0fd5c;                             // 0xc0fd5c
extern int g_c0fd70;                             // 0xc0fd70
extern __int64 (*g_pfnReadCounter)();            // 0xc0fd20
extern __int64 gCounterStart;                    // 0xc0fd30
int FileRead(FILE* f, void* buf, int size);      // 0x5488f0
bool FileSeek(FILE* f, int offset, int origin); // 0x548930
void SetWorkDir(const char* dir);                // 0x548760
void SetUserFilesWorkDir();                      // 0x548800

extern unsigned char gPlayerIndex; // 0xc100bc
unsigned char gB_c354ba; // 0xc354ba
unsigned char gCounterOn_c354c4[4]; // 0xc354c4
unsigned gBreathBarDueTime; // 0xc3552c (last time the breath bar was due)
int gD_c35530; // 0xc35530
int g_c35534; // 0xc35534
int g_c35538; // 0xc35538
int g_c3553c; // 0xc3553c
int g_c35540; // 0xc35540
int gD_c35544; // 0xc35544
int gD_c35548; // 0xc35548
int gD_c3554c; // 0xc3554c
int gD_c35550; // 0xc35550
int g_c35554; // 0xc35554
int g_c35558; // 0xc35558
int g_c3555c; // 0xc3555c
int g_c35560; // 0xc35560
int g_c35564; // 0xc35564
int g_c35568; // 0xc35568
int g_c3556c; // 0xc3556c
int g_c35570; // 0xc35570
int gVehNameState; // 0xc35578
int gVehNameFade; // 0xc3557c
int gVehNameTime; // 0xc35580
const char* gVehNameLast_c35584; // 0xc35584
extern int gHelpState;             // 0xc3559c
int gHelpFade; // 0xc355a0
int gHelpTime; // 0xc355a4
int g_c35a58; // 0xc35a58
int g_c35a60; // 0xc35a60
const char* g_c362f8_596; // 0xc362f8 last one
float g_9409e8 = 200.0f; // 0x9409e8
float gHelpYOff = 150.0f; // 0x9409ec
float g_c354c8; // 0xc354c8
float gF_c354cc; // 0xc354cc
float gHelpLines; // 0xc3558c
float g_c35590; // 0xc35590
short gW_c354b8; // 0xc354b8
short gW_c354d0; // 0xc354d0
short gFlashItem; // 0xc36300
short g_c36304; // 0xc36304

extern int g_c35a60;              // 0xc35a60
extern int g_c35a58;              // 0xc35a58
extern float g_c35590;            // 0xc35590
extern float gHelpLines;          // 0xc3558c
extern int gHelpTime;             // 0xc355a4
extern int gHelpFade;             // 0xc355a0
extern int gHelpState;            // 0xc3559c
extern int gVehNameTime;          // 0xc35580
extern int gVehNameFade;          // 0xc3557c
extern int gVehNameState;         // 0xc35578

void Sprite2dInitPerFrame();                           // 0x756aa0
extern CSprite2d gLoadingSprites[7];                   // 0xc36454
extern CSprite2d gFistSprite[6];                       // 0xc3630c
int gScreenH; // 0xca3db4
int gLoadingScreenIndex = -1; // 0x940a04
bool gLoadingFading; // 0xc3642c
bool gField_c3642e; // 0xc3642e
bool gField_c3642f; // 0xc3642f
bool gField_c36432; // 0xc36432
unsigned char gLoadingAlpha; // 0xc36430
void SetWorkDir(const char* dir);                      // 0x548760
int AddTxdSlot(const char* name);                      // 0x7662c0
bool LoadTxd(int slot, const char* path);              // 0x7666f0
void AddTxdRef(int slot);                              // 0x766060
void PushCurrentTxd();                                 // 0x765cd0
void SetCurrentTxd(int slot);                          // 0x766020
void PopCurrentTxd();                                  // 0x765ce0
DWORD Func_637260();                                   // 0x637260: time in ms
bool gLoadingInited; // 0xc36428
float gLoadingLastTime; // 0xc3644c seconds

void SetDefaultRenderStates();                      // 0x7615a0: default render states
__declspec(noinline) void DrawLoadingScreen(); // 0x59c870: draws the loading screen
void DrawLoadingBar();                      // 0x59cc50: loading bar
void ShowFrame(RwCamera* cam);             // 0x637290: show the frame
extern int gLoadingScreenIndex;          // 0x940a04
extern bool gLoadingFading;              // 0xc3642c
extern bool gField_c3642e;               // 0xc3642e
extern unsigned char gLoadingAlpha;      // 0xc36430

static void RenderLoadingFrame() {
    if (!RwCameraBeginUpdate(gRwCamera))
        return;
    SetDefaultRenderStates();
    RwRenderStateSet(0xc, 1);
    DrawLoadingScreen();
    if (gLoadingScreenIndex > 0 && (!gLoadingFading || gLoadingScreenIndex != 1))
        DrawLoadingBar();
    RwCameraEndUpdate(gRwCamera);
    ShowFrame(gRwCamera);
}
extern float gTimeStep_c0fd4c;    // 0xc0fd4c: frame time / 20 ms
extern char g_ce94eb;             // 0xce94eb
void Func_57a6a0(float ticks);    // (Timer.cpp)
void StreamingEnableTimer();      // (Timer.cpp)

extern int gScreenH;                      // 0xca3db4: screen height
void StreamingDisableTimer();             // 0x57a8b0
void MakeSpaceFor(unsigned size);         // 0x40f2e0: make streaming space
void Func_407e80();                       // 0x407e80
void Func_407e90();                       // 0x407e90
void Func_54c2f0(int a, bool flush);      // 0x54c2f0
void PushCurrentTxd();                    // 0x765cd0
void PopCurrentTxd();                     // 0x765ce0
int FindTxdSlot(const char* name);        // 0x765ea0
int AddTxdSlot(const char* name);         // 0x7662c0
bool LoadTxd(int slot, const char* file); // 0x7666f0
void AddTxdRef(int slot);                 // 0x766060
void SetCurrentTxd(int slot);             // 0x766020
// 0x9408e0: texture name, mask name ("" = no mask) (FRONTEN1.TXD)
tSpriteNameMask gFrontendSprites1_9408e0[13] = {
    {"arrow", "arrowA"},
    {"radio_playback", ""},
    {"radio_krose", ""},
    {"radio_KDST", ""},
    {"radio_bounce", ""},
    {"radio_SFUR", ""},
    {"radio_RLS", ""},
    {"radio_RADIOX", ""},
    {"radio_csr", ""},
    {"radio_kjah", ""},
    {"radio_mastersounds", ""},
    {"radio_WCTR", ""},
    {"radio_TPLAYER", ""},
};
// 0x940998 (FRONTEN_pc.TXD)
tSpriteNameMask gFrontendSpritesPc_940998[2] = {
    {"mouse", "mousea"},
    {"crosshair", "crosshaira"},
};
// 0x940948 (FRONTEN2.TXD)
tSpriteNameMask gFrontendSprites2_940948[8] = {
    {"back2", ""},
    {"back3", ""},
    {"back4", ""},
    {"back5", ""},
    {"back6", ""},
    {"back7", ""},
    {"back8", ""},
    {"map", ""},
};
__forceinline static void LoadSprites_586ad0(const char* slotName, const char* file, tSpriteNameMask* names, int n, CSprite2d* sprites) {
    PushCurrentTxd();
    int slot = FindTxdSlot(slotName);
    if (slot == -1)
        slot = AddTxdSlot(slotName);
    LoadTxd(slot, file);
    AddTxdRef(slot);
    SetCurrentTxd(slot);
    for (int i = 0; i < n; i++) {
        sprites[i].Func_7569f0(names[i].name, names[i].mask);
        sprites[i].SetAddressing(3);
    }
    PopCurrentTxd();
}
// sprites at +0xf4: 13 from frontend1, 8 from frontend2 (+0x128), 2 from frontend_pc (+0x150)
// 0x586ad0
void CMenuMgr::LoadFrontendTextures() {
    if (this->m_bTexturesLoaded)
        return;
    StreamingDisableTimer();
    MakeSpaceFor(0x21000);
    Func_407e80();
    Func_54c2f0(0, true);
    LoadSprites_586ad0("frontend1", "MODELS\\FRONTEN1.TXD", gFrontendSprites1_9408e0, 13, sprites);
    Func_407e90();
    MakeSpaceFor(0x3000);
    Func_407e80();
    Func_54c2f0(0, true);
    LoadSprites_586ad0("frontend_pc", "MODELS/FRONTEN_pc.TXD", gFrontendSpritesPc_940998, 2, &sprites[23]);
    Func_407e90();
    MakeSpaceFor(0x4c000);
    Func_407e80();
    LoadSprites_586ad0("frontend2", "MODELS\\FRONTEN2.TXD", gFrontendSprites2_940948, 8, &sprites[13]);
    Func_407e90();
    this->m_bTexturesLoaded = 1;
    StreamingEnableTimer();
}

extern int gRadioStats[14];                                  // 0xc0c080
extern char gCheated;                                  // 0x9e0cb4
int RandomTrackIndex(int lo, int hi);                  // 0x4e4240: random int
void Func_5a5520(int p);                               // 0x5a5520
void Func_572640(int a);                               // 0x572640
__declspec(noinline) void Func_594c80(const char* a, int b);   // 0x594c80
extern CAudioEngine AudioEngine;                 // 0x93c998
void RemoveTxd(int slot);                              // 0x7664d0
char gMenuBackgroundSet; // 0xc35454 background set in use (0 = frontend2)
// 0x940988 (FRONTEN3.TXD)
tSpriteNameMask gFrontendSprites3_940988[2] = {
    {"back8_top", ""},
    {"back8_right", ""},
};
// swaps the background textures: frontend2 (8 at +0x128) or frontend3 (2 at +0x148)
// 0x586cb0
void CMenuMgr::LoadBackground(char second) {
    if (gMenuBackgroundSet == second)
        return;
    gMenuBackgroundSet = second;
    if (!second && FindTxdSlot("frontend3")) {
        int slot = FindTxdSlot("frontend3");
        for (int i = 0; i < 2; i++)
            sprites[21 + i].DeleteTexture();
        RemoveTxd(slot);
        MakeSpaceFor(0x4c000);
        Func_407e80();
        LoadSprites_586ad0("frontend2", "MODELS/FRONTEN2.TXD", gFrontendSprites2_940948, 8, &sprites[13]);
        Func_407e90();
        return;
    }
    int slot = FindTxdSlot("frontend2");
    for (int i = 0; i < 8; i++)
        sprites[13 + i].DeleteTexture();
    RemoveTxd(slot);
    MakeSpaceFor(0x6800);
    Func_407e80();
    LoadSprites_586ad0("frontend3", "MODELS/FRONTEN3.TXD", gFrontendSprites3_940988, 2, &sprites[21]);
    Func_407e90();
}

// starts the game from the front end (new game, or the slot in 0xbffbe0), with a fade-in
// 0x586f50
void CMenuMgr::Func_586f50() {
    for (int i = 0; i < 14; i++)
        gRadioStats[i] = 0;
    if (this->field_5c)
        AudioEngine.GenerateGameFilename();
    this->m_nRadioStation = (unsigned char)RandomTrackIndex(1, 0xd);
    this->m_bDontDrawFrontEnd = 1;
    this->m_bStartGameLoading = 1;
    if (this->m_nTargetBlipIndex) {
        Func_5a5520(this->m_nTargetBlipIndex);
        this->m_nTargetBlipIndex = 0;
    }
    Func_572640(1);
    gCheated = 0;
    Func_594c80(0, 1);
    gCamera.RestoreWithJumpCut(0, 0, 0);
    gCamera.Fade(0.0f, 0);
    gCamera.ProcessFade();
    gCamera.Fade(2.0f, 1);
}

void Func_54d6c0(); // 0x54d6c0
void Func_54d6e0(); // 0x54d6e0

// 0x586e80
void CMenuMgr::Func_586e80(int resetBindings) {
    if (field_e7) {
        field_e7 = 0;
        StreamingDisableTimer();
        char missionText[8];
        gText.GetNameOfLoadedMissionText(missionText);
        if (g_bffbe0 > 0)
            gText.Load(true);
        else
            gText.Load(false);
        if (missionText[0])
            gText.LoadMissionText(missionText);
        StreamingEnableTimer();
        if (this->field_88 != 1 && this->field_88 != 2) {
            switch (field_84) {
                case 1:
                    Func_54d6e0();
                    break;
                case 0:
                case 2:
                case 3:
                case 4:
                    Func_54d6c0();
                    break;
            }
        }
        if (this->field_88 == 1)
            Func_54d6e0();
        if ((char)resetBindings)
            gControls.Func_541470();
    }
}

// 0x587040
float CMenuMgr::ScaleX(float x) {
    if (gScreenW == 640)
        return x;
    return (float)(x / 640.0) * gScreenW;
}

// 0x587080
float CMenuMgr::ScaleY(float y) {
    if (gScreenH == 448)
        return y;
    y = (float)(y / 448.0);
    return y * gScreenH;
}

float gMouseSensitivityMin_9409a8 = 0.0003125f; // 0x9409a8

// Adjusts the selected slider and saves its new value.
// 0x5870c0
void CMenuMgr::Func_5870c0(signed char dir) {
    switch (gMenuPages[this->m_nCurrentScreen].rows[this->m_nCurrentScreenItem].action) {
        case 0x1b: {
            int v = (int)(field_3c + dir * 24.190000534057617);
            v = v < 0 ? 0 : v;
            field_3c = v;
            float f = (float)v;
            f = 384.0f > f ? f : 384.0f;
            field_3c = (int)f;
            gGammaControl.SetBrightness((float)(field_3c * 0.001953125), false);
            break;
        }
        case 0x1c: {
            m_nRadioVolume += dir * 4;
            int t = (signed char)m_nRadioVolume < 0 ? 0 : m_nRadioVolume;
            m_nRadioVolume = t;
            t = m_nRadioVolume < 64 ? m_nRadioVolume : 64;
            m_nRadioVolume = t;
            AudioEngine.SetMusicMasterVolume(t);
            break;
        }
        case 0x1d: {
            m_nSfxVolume += dir * 4;
            int t = (signed char)m_nSfxVolume < 0 ? 0 : m_nSfxVolume;
            m_nSfxVolume = t;
            t = m_nSfxVolume < 64 ? m_nSfxVolume : 64;
            m_nSfxVolume = t;
            AudioEngine.SetEffectsMasterVolume(t);
            break;
        }
        case 0x3d:
            if (dir > 0)
                field_40 += 0.0546874962747097;
            else
                field_40 -= 0.0546874962747097;
            if (field_40 > 1.7999999523162842)
                field_40 = 1.8f;
            if (field_40 < 0.925000011920929)
                field_40 = 0.925f;
            g_940130 = field_40;
            break;
        case 0x3e:
            g_bfc05c = (float)(g_bfc05c + dir * 0.004999999888241291 / 15.0);
            if (g_bfc05c < gMouseSensitivityMin_9409a8)
                g_bfc05c = gMouseSensitivityMin_9409a8;
            if (g_bfc05c > 0.005f)
                g_bfc05c = 0.005f;
            break;
        default:
            return;
    }
    SaveSettings();
}

// new stick/button short is set and the old one (+0x30 further on) is clear; the pad is evaluated once
static __forceinline bool PadJust_5874d0(CPad* p, short CPad::*now, short CPad::*old) { return p->*now && !(p->*old); }
// switches page: 0 = the selected entry's target, -2 = back (the page's parent), else that page
// 0x587310
void CMenuMgr::SwitchPage(int pageArg) {
    signed char to = (signed char)pageArg;
    this->m_nPrevScreen = this->m_nCurrentScreen;
    this->field_1ae6 = 0;
    Func_590b50();
    if (this->m_nCurrentScreen == 4) {
        this->field_c8 = this->field_c4;
        this->field_d4 = this->field_d0;
    }
    if (to != 0 && to != -2) {
        this->m_nCurrentScreenItem = 0;
        this->m_nCurrentScreen = to;
    }
    if (to == -2) {
        int page = this->m_nCurrentScreen;
        if (this->field_e5) {
            switch (page) {
                case 1:
                    this->m_nCurrentScreenItem = 0;
                    break;
                case 0x21:
                    this->m_nCurrentScreenItem = 1;
                    break;
                case 0x23:
                    this->m_nCurrentScreenItem = 2;
                    break;
                default:
                    this->m_nCurrentScreenItem = gMenuPages[page].prevItem;
                    break;
            }
        } else {
            this->m_nCurrentScreenItem = gMenuPages[page].prevItem;
        }
        this->m_nCurrentScreen = gMenuPages[page].prevScreen;
    } else if (!to) {
        unsigned char t = gMenuPages[this->m_nCurrentScreen].rows[this->m_nCurrentScreenItem].field_a;
        this->m_nCurrentScreenItem = 0;
        this->m_nCurrentScreen = t;
    }
    if (this->m_nCurrentScreen == 0x10)
        this->m_nCurrentScreenItem = 9;
    if (this->m_nPrevScreen == 3) {
        AudioEngine.StopRadio(0, 0);
        AudioEngine.ReportFrontendAudioEvent(0x23, 0.0f, 1.0f);
    }
    if (this->m_nCurrentScreen == 3)
        AudioEngine.StartRadio_5140c0(this->m_nRadioStation, 0);
    if (this->field_e5) {
        switch (this->m_nCurrentScreen) {
            case 6:
                g_bffbe0 = 0;
                Func_586f50();
                this->m_bDontDrawFrontEnd = 1;
                break;
            case 8:
                g_bffbe0 = this->m_nMissionPackGameId;
                Func_586f50();
                this->m_bDontDrawFrontEnd = 1;
                break;
            case 0xb:
                this->m_nCurrentScreen = 0xd;
                break;
        }
    }
}

// menu navigation: key (just pressed), stick edge, or d-pad (just pressed) on the menu's pad (+0xe6)
// 0x5874d0
bool CMenuMgr::Func_5874d0() {
    CPad::GetPad(this->m_nPlayerNumber);
    return (bool)((gNewKeyState.extended[7] && !gOldKeyState.extended[7]) ||CPad::GetPad(this->m_nPlayerNumber)->StickUpJustPushed() || PadJust_5874d0(CPad::GetPad(this->m_nPlayerNumber), &CPad::field_10, &CPad::m_OldDPadUp));
}

// 0x587540
bool CMenuMgr::Func_587540() {
    CPad::GetPad(this->m_nPlayerNumber);
    return (bool)((gNewKeyState.extended[8] && !gOldKeyState.extended[8]) ||CPad::GetPad(this->m_nPlayerNumber)->StickDownJustPushed() || PadJust_5874d0(CPad::GetPad(this->m_nPlayerNumber), &CPad::field_12, &CPad::field_42));
}

// 0x5875b0
bool CMenuMgr::Func_5875b0() {
    CPad::GetPad(this->m_nPlayerNumber);
    bool r = (gNewKeyState.extended[9] && !gOldKeyState.extended[9]) ||CPad::GetPad(this->m_nPlayerNumber)->StickLeftJustPushed();
    if (!r) {
        CPad* pad = CPad::GetPad(this->m_nPlayerNumber);
        if (pad->field_14 == 0 || pad->field_44 != 0)
            return false;
    }
    return true;
}

// 0x587620
bool CMenuMgr::Func_587620() {
    CPad::GetPad(this->m_nPlayerNumber);
    bool r = (gNewKeyState.extended[10] && !gOldKeyState.extended[10]) ||CPad::GetPad(this->m_nPlayerNumber)->StickRightJustPushed();
    if (!r) {
        CPad* pad = CPad::GetPad(this->m_nPlayerNumber);
        if (pad->field_16 == 0 || pad->field_46 != 0)
            return false;
    }
    return true;
}

// front-end render states
extern CAudioEngine AudioEngine; // 0x93c998

// 0x587690
void CMenuMgr::Func_587690(char lr) {
    if (m_nRadioStation && !AudioEngine.IsCutsceneTrackActive()) {
        m_nRadioStation += lr;
        if (m_nRadioStation <= 0)
            m_nRadioStation = 13;
        if (m_nRadioStation >= 14)
            m_nRadioStation = 1;
        AudioEngine.RetuneRadio((unsigned char)m_nRadioStation);
        SaveSettings();
    }
}

// 0x5876e0
void CMenuMgr::Func_5876e0() {
    RwRenderStateSet(6, 0);
    RwRenderStateSet(8, 0);
    RwRenderStateSet(0xe, 0);
    RwRenderStateSet(10, 5);
    RwRenderStateSet(0xb, 6);
    RwRenderStateSet(0xc, 1);
    RwRenderStateSet(9, 2);
    RwRenderStateSet(2, 3);
    RwRenderStateSet(1, 0);
}

// Defaults for one group of settings (menu page ids 3, 4/0x1b, 0x24, from the callers).
// 0x587770
void CMenuMgr::Func_587770(char page) {
    switch (page) {
        case 3:
            m_PrefsAudioOutputMode = 1;
            m_nSfxVolume = 0x40;
            m_nRadioVolume = 0x40;
            m_bRadioEq = 1;
            m_bRadioAutoSelect = 1;
            field_c1 = 0;
            field_a8 = 0;
            field_ac = 0;
            AudioEngine.SetMusicMasterVolume(gMenu.m_nRadioVolume);
            AudioEngine.SetEffectsMasterVolume(gMenu.m_nSfxVolume);
            AudioEngine.SetBassEnhanceOnOff(gMenu.m_bRadioEq);
            AudioEngine.SetRadioAutoRetuneOnOff(gMenu.m_bRadioAutoSelect);
            break;
        case 4:
        case 0x1b:
            gFx.Func_4a4fe0(2);
            field_3c = 0x100;
            gGammaControl.SetBrightness(0.5f, true);
            field_40 = 1.2f;
            g_940130 = 1.2f;
            m_bPrefsFrameLimiter = 1;
            m_bHudOn = 1;
            field_e4 = 1;
            field_c0 = 1;
            field_c4 = 1;
            field_c8 = 1;
            m_bMapLegend = 0;
            m_bWidescreenOn = 0;
            field_24 = 0;
            field_d4 = field_d0;
            m_ShowLocationsBlips = 1;
            m_ShowContactsBlips = 1;
            m_ShowMissionBlips = 1;
            m_ShowOtherBlips = 1;
            m_ShowGangAreaBlips = 1;
            m_bShowSubtitles = 0;
            break;
        case 0x24:
            field_cc = 0;
            g_bfc05c = 0.0025f;
            g_bfc063 = 1;
            gField_c33931 = 0;
            g_cb92d2 = 1;
            g_cb92d3 = 1;
            m_onOffOptions[0] = 0;
            m_onOffOptions[1] = 0;
            m_onOffOptions[2] = 0;
            m_onOffOptions[3] = 0;
            m_onOffOptions[4] = 0;
            m_onOffOptions[5] = 0;
            break;
    }
}

// 0x587900
float* CMenuMgr::Func_587900(float* p0, float* p1, float* p2, float* p3) {
    *p0 = m_vMapOriginY - m_fMapZoom;
    *p1 = m_vMapOriginY + m_fMapZoom;
    *p2 = m_vMapOriginX - m_fMapZoom;
    *p3 = m_vMapOriginX + m_fMapZoom;
    return p2;
}

// 0x587940
bool CMenuMgr::Func_587940() {
    if (field_85 != field_84) {
        field_85 = field_84;
        return true;
    }
    return false;
}

void Func_5a1e20(int x, int y);     // 0x5a1e20: request radar tile
void Func_5a1e70(int x, int y);     // 0x5a1e70: remove radar tile
void LoadRequestedModels();         // 0x40f5b0
void LoadAllRequestedModels_40fc00(bool onlyPriority); // 0x40fc00
// map page (5): requests the 12x12 radar tiles that are on screen, removes the others
// 0x587960
void CMenuMgr::Func_587960(char b) {
    if (!this->field_5c || this->m_nCurrentScreen != 5 || !this->field_78 || this->field_5a)
        return;
    float size = (float)(this->m_fMapZoom / 6.0);
    float ox = this->m_vMapOriginX - this->m_fMapZoom;
    float oy = this->m_vMapOriginY - this->m_fMapZoom;
    double s3 = size * 3.0;
    double lim = 60.0 - s3;
    for (int x = 0; x < 12; x++) {
        double px = x * size + ox;
        for (int y = 0; y < 12; y++) {
            if (lim < px && 40.0 - s3 < y * size + oy && s3 + 580.0 > (x + 1) * size + ox &&
                s3 + 368.0 > (y + 1) * size + oy)
                Func_5a1e20(x, y);
            else
                Func_5a1e70(x, y);
        }
    }
    if (!b)
        LoadRequestedModels();
    else {
        LoadAllRequestedModels_40fc00(false);
        this->m_bAllStreamingStuffLoaded = 0;
    }
}

void Func_764920(int a);       // 0x764920
void Func_7646e0(int a);       // 0x7646e0
int gLastCountedPage = -99; // 0x9409bc page counted last time
unsigned char gLastPageEntryCount; // 0xc35455 its entry count
// selectable entries on the current page (2 for the map and the stats pages); cached
// 0x587ad0
unsigned char CMenuMgr::Func_587ad0() {
    signed char c = this->m_nCurrentScreen;
    if (c == 5 || c == 2)
        return 2;
    int page = c;
    if (gLastCountedPage != page) {
        unsigned char n = 0;
        gLastPageEntryCount = 0;
        for (unsigned char i = 0; i < 12; i++) {
            unsigned char a = gMenuPages[page].rows[i].action;
            if (!a)
                break;
            if (a != 1 && a != 0x14)
                n++;
        }
        gLastCountedPage = page;
        gLastPageEntryCount = n;
        return n;
    }
    return gLastPageEntryCount;
}

// font settings (platform/unit_70a21d.cpp)
void Font_736e90(unsigned char a, unsigned char b); // 0x736e90
void Font_736e80(unsigned char a);                  // 0x736e80
void Font_736ef0(unsigned char a);                  // 0x736ef0: alignment
void Font_736d70(float a);                          // 0x736d70: wrap x
void Font_736d90(float a);                          // 0x736d90
void Font_736d80(float a);                          // 0x736d80
void Font_736d30(unsigned char a);                  // 0x736d30: font style
void FontSetScale(float x, float y);                // 0x736c00: scale
void Func_736c20(float x, float y);                 // 0x736c20: scale (language adjusted)
void Font_736e60(unsigned char a);                  // 0x736e60: edge
void FontSetColor(CRGBA c);                  // 0x736ca0: colour
void Font_736db0(CRGBA c);                   // 0x736db0: drop colour
void PrintString(float x, float y, const char* s);  // 0x738180

// a window: the rect filled in `bg` when `fill`, the title (a text key) at its top left in grey
// 0xe1 - `fade` (ret 0x18; `unused` is never read)
// 0x587b40
void CMenuMgr::DrawWindow_587b40(const CRect* r, const char* title, unsigned char fade, CRGBA bg,
                                      int unused, bool fill) {
    if (fill)
        DrawRect(*r, bg);
    if (title && *title) {
        Font_736d70(r->right);
        FontSetColor(CRGBA(0xe1 - fade, 0xe1 - fade, 0xe1 - fade, 0xff));
        Font_736db0(CRGBA(0, 0, 0, 0xff));
        Font_736e60(2);
        Font_736ef0(1);
        Font_736d30(0);
        Func_736c20(gScreenW / 640.0, gScreenH / 448.0 * 1.4f);
        float y = r->top < r->bottom ? r->top : r->bottom;
        PrintString(gScreenW / 640.0 * 10.0 + r->left, y - gScreenH / 448.0 * 16.0,
                    gText.Get(title));
    }
}

void Func_736e40(unsigned char a);                                                            // 0x736e40
short GetNumberLines_738050(float x, float y, const char* s);                                 // 0x738050
void GxtStrcpy(const char* src, char* dst);                                            // 0x735c40
void InsertNumbers(const char* s, int n0, int n1, int n2, int n3, int n4, int n5, char* out); // 0x6cb9c0
char gCdMessageOverride_949982; // 0x949982
char gCdMessage_94998c[2660]; // 0x94998c

// 0x587c90
void CMenuMgr::ShowMessageBox(const char* key, int value) {
    const float width = (float)gScreenW;
    const float height = (float)gScreenH;
    const float sx = width / 640.0f;
    const float sy = height / 448.0f;
    Font_736e90(0, 0);
    Font_736e80(1);
    Font_736d30(1);
    Font_736d80(sx * 430.0f);
    Font_736ef0(0);
    CRGBA colour(0, 0, 0, 0);
    FontSetColor(*gHudColours.GetRGBA(&colour, 4));
    Func_736e40(0);
    FontSetScale(sx * 0.56f, sy);
    const CRect panel = {sx * 95.0f, height - sy * 165.0f, width - sx * 95.0f, sy * 125.0f};
    DrawRect(panel, CRGBA(0, 0, 0, 255));

    const float x = width * 0.5f;
    const char* text = gText.Get(key);
    const short lines = GetNumberLines_738050(x, sy * 135.0f, text);
    const int y = (int)(lines > 1 ? sy * 200.0f - lines * (sy * 9.0f) : sy * 190.0f);
    if (value != -99) {
        InsertNumbers(text, value, 0, 0, 0, 0, 0, gGxtBuf);
        text = gGxtBuf;
    }
    // The original combines these comparisons with OR, so all keys pass.
    if (!gCdMessageOverride_949982 &&
        (_stricmp("NOCD", key) || _stricmp("OPENCD", key) ||
         _stricmp("WRONGCD", key) || _stricmp("CDERROR", key)))
        GxtStrcpy(gCdMessage_94998c, const_cast<char*>(text));
    PrintString(x, (float)y, text);
}

extern CAudioEngine AudioEngine;    // 0x93c998
extern char g_c007a2;                     // 0xc007a2
extern CAudioEngine AudioEngine; // 0x93c998
void ClearKeyboardStates();                                                           // 0x54fcc0: clear keyboard states
void ClearMouseStates();                                                           // 0x5526e0: clear mouse states
bool Func_779d00();                                                           // 0x779d00: exclusive video mode
void ReleaseMouseDevice();                                                           // 0x77ade0: release the mouse device
HRESULT CreateMouseDevice(bool exclusive);                                    // 0x77ab60
void Func_59d750(unsigned char i);                                            // 0x59d750
void Func_57a910();                                                           // 0x57a910
void StreamingEnableTimer();                                                  // 0x57a920: timer update
bool BeginClearedFrame(char r, char g, char b, char r2, char g2, char b2, short a); // 0x54da10: begin a cleared frame
void Func_54dbc0();                                                           // 0x54dbc0: end the frame
unsigned g_c35470; // 0xc35470
short g_c3546c; // 0xc3546c
char g_c35468; // 0xc35468
extern char gCheated;                                                         // 0x9e0cb4
#define PADD(p, o) (*(int*)((char*)(p) + (o)))
void Func_779cc0(int mode);             // 0x779cc0
void Func_5a2e50();                    // 0x5a2e50
void Func_552b40();                    // 0x552b40
extern CAudioEngine AudioEngine; // 0x93c998

void Func_57a900(); // 0x57a900: pause the timer
// state on opening the menu: selection reset, map view kept on screen, start page 0x2a

// 0x588190
void CMenuMgr::Func_588190() {
    this->m_nPlayerNumber = 0;
    this->field_1b18 = 0;
    this->m_nCurrentScreenItem = 0;
    this->m_SelectedSlot = 0;
    if (this->field_1ada) {
        RwD3D9ChangeMultiSamplingLevels(this->field_c4);
        Func_779cc0(this->field_d0);
        this->field_1ada = 0;
    }
    Func_590350();
    this->m_fMapZoom = 1100.0f;
    this->m_DisplayTheMouse = 0;
    this->m_firstBriefShown = 3;
    float r = (float)1100.0;
    float top = this->m_vMapOriginY - r, bottom = this->m_vMapOriginY + r;
    float left = this->m_vMapOriginX - r, right = r + this->m_vMapOriginX;
    if (left > 0.0f)
        this->m_vMapOriginX = this->m_vMapOriginX - left;
    if (right < 640.0f)
        this->m_vMapOriginX = (640.0 - right) + this->m_vMapOriginX;
    if (top > 0.0f)
        this->m_vMapOriginY = this->m_vMapOriginY - top;
    if (bottom < 448.0)
        this->m_vMapOriginY = (448.0 - bottom) + this->m_vMapOriginY;
    Func_5a2e50();
    Func_552b40();
    if (!this->field_f0) {
        this->m_nCurrentScreen = 0x2a;
        this->field_78 = 1;
        this->field_1af4 = 0;
        this->field_1af8 = 0;
        this->m_DisplayTheMouse = 0;
    }
    this->m_nRadioStation = AudioEngine.GetCurrentRadioStationID();
    this->m_nSysMenu = 0x9d;
    SetWorkDir("");
    gPcSave.PopulateSlotInfo(); // 0x636f30 is a method of the object at 0xca3da0
    Func_57a900();
}

// unloads the front-end textures (reverse of 0x586ad0)
// 0x5882f0
void CMenuMgr::Func_5882f0() {
    if (!this->m_bTexturesLoaded)
        return;
    LoadBackground(0);
    int slot = FindTxdSlot("frontend1");
    for (int i = 0; i < 13; i++)
        sprites[i].DeleteTexture();
    RemoveTxd(slot);
    slot = FindTxdSlot("frontend_pc");
    for (int i = 0; i < 2; i++)
        sprites[23 + i].DeleteTexture();
    RemoveTxd(slot);
    slot = FindTxdSlot("frontend2");
    for (int i = 0; i < 8; i++)
        sprites[13 + i].DeleteTexture();
    RemoveTxd(slot);
    this->m_bTexturesLoaded = 0;
}

void Func_5a2c80();                                  // 0x5a2c80
const CVector* FindMapPlayerPosition(int player);    // 0x560fe0
void WorldToRadar(float* radar, float* world);        // 0x5a06c0
float Func_5a0420(float* radar);                     // 0x5a0420
void RadarToScreen(float* screen, float* radar);       // 0x5a0620
void DrawRadarMapTile(int x, int y, CRect rect);     // 0x5a3950
void DrawRadarTerritories_5a3a80(int map);           // 0x5a3a80
void Func_5a59f0();                                  // 0x5a59f0
bool Func_585a70(float x, float y);                  // 0x585a70
void DrawRadarLegendEntry(int x, int y, int sprite); // 0x59f980
void Func_59f6f0(int sprite);                        // 0x59f6f0
void Func_736e40(unsigned char enable);              // 0x736e40
extern CPlaceName gPauseMapZone;                     // 0xc0fed8
unsigned short gMapKey_c005fc; // 0xc005fc
unsigned short gMapKey_c0063c; // 0xc0063c
char gMapTilesVisible; // 0xc3545c
unsigned gMapTilesStart; // 0xc35460
extern char g_abbe21[6]; // 0xabbe21: six flags (cleared by the loop in InitScripts)
extern short gRadarLegendSprites_5a3[175];           // 0xc36498
extern unsigned short gRadarLegendCount_5a3;         // 0xc36838

// 0x588dc0
void CMenuMgr::Func_588dc0() {
    CPad::GetPad(this->m_nPlayerNumber);
    if (gMapKey_c005fc || (CPad::GetPad(this->m_nPlayerNumber), gMapKey_c0063c)) {
        this->field_78 = 0;
        this->m_DisplayTheMouse = 0;
    }
    this->m_bDrawingMap = 1;
    Func_5a2c80();
    const bool fullMap = this->field_78 != 0;
    if (!fullMap) {
        if ((signed char)this->m_nSysMenu >= 0) {
            Func_59d750(this->m_nSysMenu);
            this->m_nSysMenu = 0x9d;
        }
        this->m_vMapOriginX = 320.0f;
        this->m_vMapOriginY = 206.0f;
        this->m_fMapZoom = 140.0f;
        const CVector* position = FindMapPlayerPosition(0);
        float world[2] = {position->x, position->y};
        float radar[2], screen[2];
        WorldToRadar(radar, world);
        Func_5a0420(radar);
        RadarToScreen(screen, radar);
        if (screen[0] > 460.0f)
            this->m_fMapZoom -= screen[0] - 460.0f;
        else if (screen[1] > 346.0f)
            this->m_fMapZoom -= screen[1] - 346.0f;
        else if (screen[0] < 180.0f)
            this->m_fMapZoom -= 180.0f - screen[0];
        else if (screen[1] < 66.0f)
            this->m_fMapZoom -= 66.0f - screen[1];
        if (this->m_fMapZoom < 70.0f)
            this->m_fMapZoom = 70.0f;
    }

    const int left = (int)ScaleX(60.0f), right = (int)ScaleX(580.0f);
    const int top = (int)ScaleY(40.0f), bottom = (int)ScaleY(368.0f);
    const float zoom = this->m_fMapZoom;
    const float originX = ScaleX(this->m_vMapOriginX - zoom);
    const float originY = ScaleY(this->m_vMapOriginY - zoom);
    const CRGBA black(0, 0, 0, 255), grey(100, 100, 100, 255), water(111, 137, 170, 255);
    const float width = (float)gScreenW, height = (float)gScreenH;
    const CRect fullScreen = {0.0f, height, width, 0.0f};
    if (!fullMap || (this->field_5a && !this->m_bAllStreamingStuffLoaded)) {
        gMapTilesStart = gTime2;
        gMapTilesVisible = 0;
    } else if (gTime2 - gMapTilesStart > 400) {
        gMapTilesVisible = 1;
    }

    if (!fullMap) {
        const float radii[] = {145.0f, 141.0f, 140.0f, zoom};
        const CRGBA colors[] = {grey, black, water, CRGBA(255, 255, 255, 255)};
        for (int i = 0; i < 4; ++i) {
            const float radius = radii[i];
            const CRect rect = {ScaleX(this->m_vMapOriginX - radius), ScaleY(this->m_vMapOriginY + radius),
                                ScaleX(this->m_vMapOriginX + radius), ScaleY(this->m_vMapOriginY - radius)};
            if (i == 3)
                sprites[20].Func_757ee0(rect, colors[i]);
            else
                DrawRect(rect, colors[i]);
        }
    } else {
        if (this->m_bAllStreamingStuffLoaded)
            this->field_5a = 0;
        if (!gMapTilesVisible) {
            DrawRect(fullScreen, black);
            ShowMessageBox("FEM_PWT", -99);
            this->m_bAllStreamingStuffLoaded = 1;
        } else {
            DrawRect(fullScreen, water);
            const float tileW = ScaleX((float)(zoom / 6.0));
            const float tileH = ScaleY((float)(zoom / 6.0));
            for (int x = 0; x < 12; ++x) {
                for (int y = 0; y < 12; ++y) {
                    const CRect tile = {originX + tileW * x, originY + tileH * (y + 1),
                                        originX + tileW * (x + 1), originY + tileH * y};
                    if (tile.left > left - tileW && tile.top > top - tileH &&
                        tile.right < right + tileW && tile.bottom < bottom + tileH)
                        DrawRadarMapTile(x, y, tile);
                }
            }
        }
    }

    if (!fullMap || gMapTilesVisible) {
        DrawRadarTerritories_5a3a80(1);
        if (g_c2eff4 < 80) {
            const float cellW = ScaleX((float)(zoom / 5.0));
            const float cellH = ScaleY((float)(zoom / 5.0));
            const CRGBA hidden(111, 137, 170, 200);
            for (int x = 0; x < 10; ++x) {
                for (int y = 0; y < 10; ++y) {
                    if (!((char(*)[10])&g_c30938_586)[x][y]) {
                        const CRect cell = {originX + cellW * x, originY + cellH * (y + 1),
                                            originX + cellW * (x + 1), originY + cellH * y};
                        DrawRect(cell, hidden);
                    }
                }
            }
        }
        if (!g_abbe21[0] && !g_abbe21[3])
            Func_5a59f0();
    }

    if (fullMap) {
        const char* zone = gPauseMapZone.GetForMap(this->m_vMousePosX, this->m_vMousePosY);
        const unsigned char frameX = (unsigned char)(int)floorf(ScaleX(4.0f) + 0.5f);
        const unsigned char frameY = (unsigned char)(int)floorf(ScaleY(4.0f) + 0.5f);
        const CRect border[] = {{0.0f, (float)top, width, 0.0f}, {0.0f, height, width, (float)bottom}, {0.0f, height, (float)left, 0.0f}, {(float)right, height, width, 0.0f}};
        for (int i = 0; i < 4; ++i)
            DrawRect(border[i], grey);
        const CRect mask[] = {{0.0f, (float)(top - frameY), width, 0.0f},
                              {0.0f, height, width, (float)(bottom + frameY)},
                              {0.0f, height, (float)(left - frameX), 0.0f},
                              {(float)(right + frameX), height, width, 0.0f}};
        for (int i = 0; i < 4; ++i)
            DrawRect(mask[i], black);

        if (gMapTilesVisible) {
            if (g_c2eff4 >= 80 || (Func_585a70(this->m_vMousePosX, this->m_vMousePosY) &&
                                          (CPad::GetPad(this->m_nPlayerNumber), !gMouseCur.lmb))) {
                Font_736d30(3);
                Font_736d70(640.0f);
                Font_736db0(black);
                FontSetScale(ScaleX(0.8f), ScaleY(0.8f));
                FontSetColor(CRGBA(225, 225, 225, 255));
                Font_736e60(2);
                Font_736ef0(2);
                PrintString(right - ScaleX(30.0f), bottom - ScaleY(30.0f), zone);
            }
            if (this->m_bMapLegend) {
                const int midpoint = ((int)gRadarLegendCount_5a3 - 1) / 2;
                const float entryHeight = ScaleY(19.0f);
                int legendBottom = (int)ScaleY(100.0f);
                for (int i = 0; i < midpoint + 3; ++i)
                    legendBottom = (int)(legendBottom + entryHeight);
                const CRect legend = {ScaleX(95.0f), (float)legendBottom,
                                      ScaleX(555.0f), ScaleY(100.0f)};
                DrawWindow_587b40(&legend, "FE_MLG", 0, CRGBA(0, 0, 0, 190), 3, true);
                Font_736d70(width - 40.0f);
                Font_736d90(84.0f);
                Func_736e40(1);
                Font_736db0(black);
                Font_736ef0(1);
                Font_736d30(2);
                FontSetScale(ScaleX(0.3f), ScaleY(0.55f));
                FontSetColor(CRGBA(172, 203, 241, 255));
                int x = (int)ScaleX(160.0f);
                int y = (int)ScaleY(127.0f);
                for (int i = 0; i < gRadarLegendCount_5a3; ++i) {
                    DrawRadarLegendEntry(x, y, gRadarLegendSprites_5a3[i]);
                    if (i == midpoint) {
                        x = (int)ScaleX(350.0f);
                        y = (int)ScaleY(127.0f);
                    } else {
                        y = (int)(y + entryHeight);
                    }
                }
            }
            if ((signed char)this->m_nSysMenu >= 0)
                Func_59f6f0(this->m_nSysMenu);
        }
    }
    this->m_bDrawingMap = 0;
    Font_736d70(width - 10.0f);
    Font_736d90(10.0f);
    if (fullMap)
        Func_5920a0((signed char)this->m_nSysMenu >= 0 ? "FEH_MPB" : "FEH_MPH");
    this->field_78 = 1;
}

// 0x5883c0
void CMenuMgr::Func_5883c0() {
    int slotX = 44;
    CSprite2d* slot = &sprites[1];
    int station = 1;
    int count = 12;
    do {
        if (m_nRadioStation != station) {
            float x = ScaleX((float)slotX);
            slot->Draw(x, ScaleY(300.0f), ScaleX(35.0f), ScaleY(35.0f), CRGBA(255, 255, 255, 30));
        }
        slotX += 47;
        slot++;
        station++;
    } while (--count);
    if (m_nRadioStation > 0 && m_nRadioStation < 13) {
        float y = gScreenH == 448 ? 290.0f : (float)(gScreenH * 0.6473214030265808);
        float width = gScreenW == 640 ? 60.0f : (float)(gScreenW * 0.09375);
        float height = gScreenH == 448 ? 60.0f : (float)(gScreenH * 0.1339285671710968);
        float x = ScaleX((float)(m_nRadioStation * 47 - 15));
        sprites[m_nRadioStation].Draw(x, y, width, height, CRGBA(255, 255, 255, 255));
    }
}

// Draws 16 bars and returns the x-coordinate of the last filled bar for mouse hit-testing.
// 0x58a400
int CMenuMgr::Func_58a400(float x, float y, float minH, float maxH, float w, float value, int barWidth) {
    int lastFilledX = 0;
    for (int i = 0; i < 16; ++i) {
        float left = (float)(x + (i * w) * 0.0625);
        float height = (float)(((16 - i) * minH + i * maxH) * 0.0625);
        bool filled = value > i * 0.0625 + 0.03125;
        if (filled)
            lastFilledX = (int)left;
        CRGBA colour(filled ? 0xac : 0x4a, filled ? 0xcb : 0x5a, filled ? 0xf1 : 0x6b, 0xff);
        float upper = (float)((double)y + (minH < maxH ? minH : maxH) - height);
        float shadowX = ScaleX(2.0f);
        float shadowY = ScaleY(2.0f);
        CRect shadow = {left + shadowX, y + shadowY, left + barWidth + shadowX, upper + shadowY};
        DrawRect(shadow, CRGBA(0, 0, 0, 200));
        CRect bar = {left, y, left + barWidth, upper};
        DrawRect(bar, colour);
    }
    return lastFilledX;
}

// opens / closes the menu (escape or start, or the requests +0x32 close, +0x33 open, +0x5f start)
// 0x58a690
void CMenuMgr::Func_58a690() {
    if (!(g_c35470 & 1)) {
        g_c35470 |= 1;
        g_c3546c = (*(short*)&(CPad::GetPad(this->m_nPlayerNumber))->field_10e);
    }
    char page;
    bool toggle = false;
    if (!this->field_5c || (page = this->m_nCurrentScreen) == 0x29 || page == 0x10 || page == 0x16) {
        CPad::GetPad(this->m_nPlayerNumber);
        if (!gNewKeyState.extended[0] || gOldKeyState.extended[0] || gReplayMode == 1 ||
            (gCamera.field_3d && !this->m_bMenuAccessWidescreen))
            goto check_requests;
        goto check_audio;
    }
check_requests:
    if (this->m_bDontDrawFrontEnd || this->m_bActivateMenuNextFrame)
        goto check_audio;
    goto check_start;
check_audio:
    if (!AudioEngine.IsRadioRetuneInProgress()) {
        toggle = true;
        goto do_toggle;
    }
check_start:
    if (!this->field_5c || ((page = this->m_nCurrentScreen) != 0x29 && page != 0x10 && page != 0x16))
        goto start;
    {
        CPad* p = CPad::GetPad(this->m_nPlayerNumber);
        if (!p->field_22 || p->field_52)
            goto start;
    }
do_toggle:
    if (this->m_nCurrentScreen == 0x12 || this->m_nCurrentScreen == 0x0e) {
        this->m_bDontDrawFrontEnd = 0;
        return;
    }
    if ((!this->field_35 || !this->m_bActivateMenuNextFrame) && !this->field_60) {
        AudioEngine.ReportFrontendAudioEvent(0, 0.0f, 1.0f);
        AudioEngine.Service();
    }
    this->field_5c = !this->field_5c;
    if (this->m_bDontDrawFrontEnd)
        this->field_5c = 0;
    if (this->m_bActivateMenuNextFrame)
        this->field_5c = 1;
    if (!this->field_5c) {
        AudioEngine.StopRadio(0, 0);
        AudioEngine.ReportFrontendAudioEvent(0x23, 0.0f, 1.0f);
        if ((signed char)this->m_nSysMenu >= 0) {
            Func_59d750(this->m_nSysMenu);
            this->m_nSysMenu = 0x9d;
        }
        CPad::GetPad(this->m_nPlayerNumber)->Clear(false, true);
        CPad::GetPad(this->m_nPlayerNumber);
        ClearKeyboardStates();
        CPad::GetPad(this->m_nPlayerNumber);
        ClearMouseStates();
        if (Func_779d00()) {
            ReleaseMouseDevice();
            CreateMouseDevice(true);
        }
        this->m_fStatsScrollSpeed = 150.0f;
        SaveSettings();
        this->m_pKeyPressedCode = 0;
        this->field_e8 = 0;
        this->field_1ae4 = 0;
        this->m_bDontDrawFrontEnd = 0;
        this->m_bActivateMenuNextFrame = 0;
        this->field_1b05 = 0;
        this->field_5f = 0;
        Func_5882f0();
        Func_57a910();
        StreamingEnableTimer();
        (CPad::GetPad(this->m_nPlayerNumber))->m_JustOutOfFrontEnd = 1;
        CPad::GetPad(this->m_nPlayerNumber)->m_lastTouchedTime = 0;
        CPad::GetPad(1)->m_lastTouchedTime = 0;
        gGammaControl.SetBrightness((float)(this->field_3c * 0.001953125), true);
        if (this->field_f0) {
            CPed* ped = (CPed*)(FindPlayerPed(-1));
            signed char t = ped->m_currentWeaponSlot;
            if (ped->m_weapons[t].type != 0x2b || (unsigned)ped->m_weapons[t].field_10 <= (unsigned)gTimeMs) {
                gCamera.RestoreWithJumpCut(0, 0, 0);
                gCamera.Fade(0.0f, 0);
                gCamera.ProcessFade();
                gCamera.Fade(0.2f, 1);
            }
        }
        this->field_f0 = 0;
        if (g_c35468) {
            (*(short*)&(CPad::GetPad(this->m_nPlayerNumber))->field_10e) = g_c3546c;
            g_c35468 = 0;
        }
    } else if (!this->field_f0) {
        BeginClearedFrame(0, 0, 0, 0, 0, 0, 0xff);
        Func_54dbc0();
        BeginClearedFrame(0, 0, 0, 0, 0, 0, 0xff);
        Func_54dbc0();
        CPad::GetPad(this->m_nPlayerNumber)->Clear(false, true);
        CPad::GetPad(this->m_nPlayerNumber);
        ClearKeyboardStates();
        CPad::GetPad(this->m_nPlayerNumber);
        ClearMouseStates();
        if (Func_779d00()) {
            ReleaseMouseDevice();
            CreateMouseDevice(false);
        }
        Func_588190();
        LoadFrontendTextures();
        gGammaControl.SetBrightness((float)(this->field_3c * 0.001953125), true);
    }
start:
    if (this->field_5f) {
        BeginClearedFrame(0, 0, 0, 0, 0, 0, 0xff);
        Func_54dbc0();
        BeginClearedFrame(0, 0, 0, 0, 0, 0, 0xff);
        Func_54dbc0();
        AudioEngine.ReportFrontendAudioEvent(0, 0.0f, 1.0f);
        AudioEngine.Service();
        g_c3546c = (*(short*)&(CPad::GetPad(this->m_nPlayerNumber))->field_10e);
        (*(short*)&(CPad::GetPad(this->m_nPlayerNumber))->field_10e) = 1;
        g_c35468 = 1;
        this->field_5f = 0;
        this->field_5c = 1;
        this->field_f0 = 1;
        if (Func_779d00()) {
            ReleaseMouseDevice();
            CreateMouseDevice(false);
        }
        Func_588190();
        LoadFrontendTextures();
        bool b = gCheated != 0;
        this->m_nCurrentScreenItem = 0;
        if (b) {
            this->m_bDontDrawFrontEnd = 0;
            this->m_bActivateMenuNextFrame = 0;
            this->m_nCurrentScreen = 0x16;
            return;
        }
        this->m_nCurrentScreen = 0x10;
    }
    this->m_bDontDrawFrontEnd = 0;
    this->m_bActivateMenuNextFrame = 0;
}

// acts on the selected entry (enter, or left/right with lr = +-1)
// 0x58ac40
void CMenuMgr::Func_58ac40(char lr, char* back, char enter) {
    if (Func_590b70(lr, enter))
        return;
    int page = this->m_nCurrentScreen;
    int sel = this->m_nCurrentScreenItem;
    switch (gMenuPages[page].rows[sel].action) {
        case 2:
            *back = 1;
            return;
        case 3:
        case 4:
        case 5:
            SwitchPage((signed char)gMenuPages[page].rows[sel].field_a);
            return;
        case 10:
            Func_5913b0();
            return;
        case 0xb:
            this->m_nMissionPackGameId = m_aSlots[sel - 2].used;
            SwitchPage(8);
            return;
        case 0xc:
            g_bffbe0 = this->m_nMissionPackGameId;
            Func_586f50();
            return;
        case 0xd:
            if (gMenuPages[page].rows[sel].type > 0 && gMenuPages[page].rows[sel].type < 9) {
                signed char slot = (signed char)((unsigned char)this->m_nCurrentScreenItem - 1);
                this->m_SelectedSlot = slot;
                if (page == 9) {
                    if (gSaveSlotState[slot] != 1 && gSaveSlotState[slot] != 2) {
                        SwitchPage(0xb);
                        return;
                    }
                } else if (page == 10 && gSaveSlotState[slot] != 1) {
                    SwitchPage(0xc);
                    return;
                }
            }
            break;
        case 0xe:
            g_bffbe0 = 0;
            Func_586f50();
            // fall through
        case 0xf:
            this->m_bDontDrawFrontEnd = 1;
            break;
        case 0x12:
            if (gMenuPages[page].rows[sel].type > 0 && gMenuPages[page].rows[sel].type < 9) {
                this->m_SelectedSlot = (unsigned char)this->m_nCurrentScreenItem - 1;
                SwitchPage(0x11);
                return;
            }
            break;
        case 0x15: {
            float f = this->m_fStatsScrollSpeed;
            if (lr != 1) {
                if (!this->m_nStatsScrollDirection) {
                    if (f == 0.0f) {
                        this->m_fStatsScrollSpeed = 150.0f;
                        this->m_nStatsScrollDirection = 0;
                        return;
                    }
                    if (150.0f == this->m_fStatsScrollSpeed)
                        this->m_fStatsScrollSpeed = 20.0f;
                } else {
                    if (f == 0.0f) {
                        this->m_fStatsScrollSpeed = 150.0f;
                        this->m_nStatsScrollDirection = 0;
                        return;
                    }
                    this->m_fStatsScrollSpeed = 0.0f;
                }
                this->m_nStatsScrollDirection = 0;
                return;
            }
            if (!this->m_nStatsScrollDirection) {
                if (f == 0.0f) {
                    this->m_fStatsScrollSpeed = 150.0f;
                    this->m_nStatsScrollDirection = 1;
                    return;
                }
                this->m_fStatsScrollSpeed = 0.0f;
            } else {
                if (f == 0.0f) {
                    this->m_fStatsScrollSpeed = 150.0f;
                    this->m_nStatsScrollDirection = 1;
                    return;
                }
                if (150.0f == this->m_fStatsScrollSpeed)
                    this->m_fStatsScrollSpeed = 20.0f;
            }
            this->m_nStatsScrollDirection = 1;
            return;
        }
        case 0x16:
            g_c007a2 = !g_c007a2;
            return;
        case 0x17:
            this->m_DisplayControllerOnFoot = !this->m_DisplayControllerOnFoot;
            return;
        case 0x19:
            this->m_bShowSubtitles = !this->m_bShowSubtitles;
            SaveSettings();
            return;
        case 0x1a:
            this->m_bWidescreenOn = !this->m_bWidescreenOn;
            SaveSettings();
            return;
        case 0x1e:
            this->m_bRadioEq = !this->m_bRadioEq;
            AudioEngine.SetBassEnhanceOnOff((this->m_bRadioEq) != 0);
            SaveSettings();
            return;
        case 0x1f:
            this->m_bRadioAutoSelect = !this->m_bRadioAutoSelect;
            AudioEngine.SetRadioAutoRetuneOnOff(this->m_bRadioAutoSelect != 0);
            SaveSettings();
            return;
        case 0x20:
            Func_587690(lr);
            return;
        case 0x21:
            this->m_bMapLegend = !this->m_bMapLegend;
            return;
        case 0x22:
            this->field_24 += lr;
            if (this->field_24 < 0)
                this->field_24 = 2;
            if (this->field_24 > 2)
                this->field_24 = 0;
            SaveSettings();
            return;
        case 0x23:
            this->m_bHudOn = !this->m_bHudOn;
            SaveSettings();
            return;
        case 0x24:
            this->field_85 = (char)0x9d;
            this->field_84 = (unsigned char)((this->field_84 != 0) - 1) & 4;
            this->field_e7 = 1;
            Func_586e80(0);
            SaveSettings();
            return;
    }
}

// extra input for page 0 (pause stats: accept), 2 (briefs: scroll) and 5 (map)
// 0x58b040
void CMenuMgr::Func_58b040(char* up, char* down) {
    char page = this->m_nCurrentScreen;
    if (page == 0) {
        CPad::GetPad(this->m_nPlayerNumber);
        if ((gNewKeyState.standardKeys[83] && (CPad::GetPad(this->m_nPlayerNumber), !gOldKeyState.standardKeys[83])) ||
            (CPad::GetPad(this->m_nPlayerNumber), gNewKeyState.standardKeys[115] && (CPad::GetPad(this->m_nPlayerNumber), !gOldKeyState.standardKeys[115])))
            Func_591c50();
        return;
    }
    if (page == 2) {
        // Func_5874d0 / Func_587540 written out: the original inlines them here
        CPad::GetPad(this->m_nPlayerNumber);
        if ((gNewKeyState.extended[7] && !gOldKeyState.extended[7]) ||CPad::GetPad(this->m_nPlayerNumber)->StickUpJustPushed() || PadJust_5874d0(CPad::GetPad(this->m_nPlayerNumber), &CPad::field_10, &CPad::m_OldDPadUp)) {
            unsigned char i = this->m_firstBriefShown;
            if (i < 0x13 && gPreviousBriefs[i + 1].m_pText) {
                this->m_firstBriefShown = i + 1;
                *up = 1;
            }
        }
        CPad::GetPad(this->m_nPlayerNumber);
        if (!((gNewKeyState.extended[8] && !gOldKeyState.extended[8]) ||CPad::GetPad(this->m_nPlayerNumber)->StickDownJustPushed() || PadJust_5874d0(CPad::GetPad(this->m_nPlayerNumber), &CPad::field_12, &CPad::field_42)) || this->m_firstBriefShown < 4)
            return;
        this->m_firstBriefShown--;
        *down = 1;
        return;
    }
    if (page != 5 || this->m_bAllStreamingStuffLoaded)
        return;
    MapPageInput_58b040();
}

bool LoadSlot(int slot);                         // 0x5ecdb0: load slot
bool __stdcall DeleteSlot(char s);                 // 0x636ec0: delete slot
char __stdcall SaveSlot(char s);                 // 0x636e50: save slot
void SetUserFilesWorkDir();                         // 0x548800
FILE* FileOpen(const char* name, const char* mode); // 0x5488a0
int FileClose(FILE* f);                             // 0x548970
char g_c35478; // 0xc35478
char g_c35479; // 0xc35479
char g_c3547a; // 0xc3547a
extern char gStatNameBuf[356];                             // 0xbfe9b0
// page 13 load / 14 delete / 18 save: the action runs on the frame after the page shows
// 0x58c9c0
void CMenuMgr::Func_58c9c0() {
    char page = this->m_nCurrentScreen;
    if (page == 0xd) {
        if (!g_c35478) {
            g_c35478 = 1;
            return;
        }
        if (!LoadSlot((signed char)this->m_SelectedSlot)) {
            Func_58a600(0x14, "FET_LG", "FES_LCE");
            g_c35478 = 0;
            return;
        }
        if (!this->field_e5)
            Func_586f50();
        this->m_bDontDrawFrontEnd = 1;
        g_bffbe0 = 0;
        this->field_60 = 1;
        g_c35478 = 0;
        return;
    }
    if (page == 0xe) {
        if (g_c35479 != 2) {
            g_c35479 = 2;
            return;
        }
        if (!DeleteSlot(this->m_SelectedSlot)) {
            Func_58a600(0x14, "FES_DEL", "FES_DEE");
            g_c35479 = 0;
            return;
        }
        gPcSave.PopulateSlotInfo();
        SwitchPage(0xf);
        this->m_nCurrentScreenItem = 1;
        g_c35479 = 0;
        return;
    }
    if (page != 0x12)
        return;
    if (g_c3547a != 2) {
        g_c3547a = 2;
        return;
    }
    bool a = true, b;
    if (g_bffbe0) {
        SetUserFilesWorkDir();
        sprintf(gStatNameBuf, "MPACK//MPACK%d//SCR.SCM", (unsigned)g_bffbe0);
        FILE* f = FileOpen(gStatNameBuf, "rb");
        if ((intptr_t)f > 0)
            FileClose(f);
        else {
            a = false;
            b = false;
            if (g_bffbe0)
                goto msg_check;
        }
    }
    {
        bool ok = SaveSlot(this->m_SelectedSlot);
        gPcSave.PopulateSlotInfo();
        b = a;
        if (ok)
            goto msg_check;
        if (a || (a = false, !g_bffbe0)) {
            SwitchPage(0x13);
            g_c3547a = 0;
            return;
        }
        goto msg;
    }
msg_check:
    a = !g_bffbe0;
msg:
    Func_58a600(0x15, "FET_SG", a || b ? "FES_CMP" : "FES_NIM");
    g_c3547a = 0;
}

short GetNumberLines_738050(float x, float y, const char* s); // 0x738050
int GxtStrlen_735ce0(const char* s);                          // 0x735ce0
char* GxtStrcat_735c70(char* dst, const char* s);             // 0x735c70
char* GxtToAnsi(const char* s, unsigned char skip);           // 0x6cd190
char* SaveSlotName(int slot);                                 // 0x5ec940
char* SaveSlotDate_636ae0(int slot);                          // 0x636ae0
char** GetVideoModeNames();                                   // 0x779b40
void* MemCalloc(size_t n, size_t size, unsigned int hint);   // 0x7786b0 (MemoryMgr.cpp: RwUInt32 hint)
void RwFree(void* p);                                         // 0x778680
// static initializer of the HUD colours (red, green, dark blue, light blue, light grey, black, gold,
// purple, dark grey, dark red, dark green, cream, nightvision green, blue, yellow; 0xAABBGGRR)
// shortcut: the atexit registration of the trivial dtor 0x89d850 is left out, upgrade if exit cleanup is written
// 0x89b1a0
void HudColoursInit_89b1a0() {
    static const unsigned c[15] = {0xff1d19b4, 0xff2c6836, 0xff7f3c32, 0xfff1cbac, 0xffe1e1e1,
                                   0xff000000, 0xff106290, 0xfffc6ea8, 0xff969696, 0xff110f68,
                                   0xff1f4726, 0xff63c0e2, 0xff6b5a4a, 0xffc81914, 0xff00ffff};
    for (int i = 0; i < 15; i++)
        gHudColours.m_colours[i] = c[i];
}
extern char gGxtBuf2[552];               // 0xca7a20
extern char gStatNameBuf[356];               // 0xbfe9b0
extern char g_cb92d2;                 // 0xcb92d2
extern float g_bfc05c;                // 0xbfc05c
#define SW gScreenW
#define SH gScreenH
#define SCX(v, k) (SW != 640 ? (float)(SW * (k)) : (v))
#define SCY(v, k) (SH != 448 ? (float)(SH * (k)) : (v))
static const char* OnOff_58d120(char v) { return v ? "FEM_ON" : "FEM_OFF"; }

// the standard page: title, header, then up to 12 entries with their values, the highlight and sliders
// 0x58d120
void CMenuMgr::Func_58d120(bool drawTitle) {
    float textY = 0.0f;
    char sliderInput = 1;
    Font_736e90(0, 0);
    Font_736e80(1);
    Font_736ef0(1);
    Font_736d70((float)(SW - 10));
    Font_736d90(10.0f);
    Font_736d80((float)SW);
    bool title = true;
    switch (this->m_nCurrentScreen) {
        case 0:
            Func_5885a0();
            break;
        case 2:
            Func_589ee0();
            break;
        case 3:
            if (drawTitle)
                Func_5883c0();
            else
                title = false;
            break;
    }
    if (title && drawTitle && gMenuPages[this->m_nCurrentScreen].title[0] && (this->m_nCurrentScreen != 5 || !this->field_78)) {
        Font_736ef0(1);
        Font_736d30(0);
        float sy = SCY(2.1f, 0.004687499720603228);
        float sx = SCX(1.3f, 0.002031249925494194);
        FontSetScale(sx, sy);
        Font_736e60(1);
        CRGBA c(0, 0, 0, 0);
        FontSetColor(*gHudColours.GetRGBA(&c, 3));
        Font_736db0(*gHudColours.GetRGBA(&c, 5));
        float y = SCY(28.0f, 0.0625);
        float x = SCX(40.0f, 0.0625);
        PrintString(x, y, gText.Get(gMenuPages[this->m_nCurrentScreen].title));
    }
    signed char page = this->m_nCurrentScreen;
    MenuPageEntry* P = gMenuPages[page].rows;
    if (P->action == 1) {
        Font_736d70((float)(SW - 40));
        Font_736d30(1);
        float sy = SCY(1.2f, 0.0026785715017467737);
        float sx = SCX(0.49f, 0.0007656249799765646);
        Func_736c20(sx, sy);
        Font_736ef0(1);
        Font_736e60(2);
        Font_736db0(CRGBA(0, 0, 0, 0xff));
        FontSetColor(CRGBA(0x4a, 0x5a, 0x6b, 0xff));
        const char* key = P->key;
        switch (page) {
            case 6:
                if (this->field_e5) key = "FESZ_QQ";
                break;
            case 0xb:
                if (this->field_e5) key = "FES_LCG";
                break;
            case 0x11:
                if (gSaveSlotState[(signed char)this->m_SelectedSlot] == 0)
                    key = "FESZ_QO";
                else if (gSaveSlotState[(signed char)this->m_SelectedSlot] == 2)
                    key = "FESZ_QC";
                break;
            case 0x23:
                if (this->field_e5) key = "FEQ_SRW";
                break;
        }
        const char* t = gText.Get(key);
        float y = SCY(97.0f, 0.2165178507566452);
        float x = SCX(60.0f, 0.09375);
        PrintString(x, y, t);
        Font_736d70((float)(SW - 10));
        Font_736d90(10.0f);
    }
    if (page == 0x26) {
        if (this->field_1b05)
            sliderInput = 0;
        Func_591750((int)(0.0 - 8.0));
    }
    int firstIsHeader = P->action == 1;
    for (int i = 0; i < 12; i++) {
        MenuPageEntry* E = P + i;
        signed char type = E->type;
        const char* value = 0;
        int rowGap = type == 9 ? 20 : 30;
        if (type < 1 || type > 8) {
            Font_736d30(2);
            float fy = ScaleY(1.0f);
            FontSetScale(ScaleX(0.7f), fy);
            Font_736e60(2);
        } else {
            Font_736d30(2);
            Font_736e60(1);
            float fy = ScaleY(0.95f);
            FontSetScale(ScaleX(0.42f), fy);
        }
        Font_736db0(CRGBA(0, 0, 0, 0xff));
        if (i == this->m_nCurrentScreenItem && this->field_78)
            FontSetColor(CRGBA(0xac, 0xcb, 0xf1, 0xff));
        else
            FontSetColor(CRGBA(0x4a, 0x5a, 0x6b, 0xff));
        Font_736ef0(E->field_10 == 1 ? 1 : E->field_10 == 2 ? 2
                                                             : 0);
        short& ex = E->x;
        short& ey = E->y;
        if ((ex == 0 && ey == 0) || type == 9) {
            if (i == 0 || (i == 1 && firstIsHeader)) {
                ex = 0x140;
                ey = 0x82;
            } else {
                ex = (E - 1)->x;
                ey = (E - 1)->y + rowGap;
            }
        }
        if (E->action == 1 || !E->key[0])
            continue;
        const char* text = 0;
        unsigned short highlightX = 0;
        if (type < 1 || type > 8) {
            if (type == 9) {
                CMissionPackSlot* slot = &m_aSlots[i - 2];
                if (!slot->used) {
                    E->action = 0x14;
                    text = 0;
                    ey = (E - 1)->y;
                } else {
                    GxtStrcpy(slot->name, gGxtBuf);
                    text = gGxtBuf;
                    E->action = 0xb;
                }
            } else {
                const char* key = E->key;
                if (type == 10)
                    key = this->field_cc ? "FEJ_TIT" : "FEC_MOU";
                text = gText.Get(key);
            }
        } else {
            ex = 0x50;
            Font_736ef0(1);
            int n = i;
            bool named = false;
            if (gSaveSlotState[i - 1] == 0) {
                n = i - 1;
                SaveSlotName(n);
                sprintf(gStatNameBuf, "%s", GxtToAnsi(SaveSlotName(n), 0));
                GxtStrcpy(gStatNameBuf, gGxtBuf);
                text = gGxtBuf;
                if (GxtStrlen_735ce0(gGxtBuf) > 0xfd) {
                    GxtStrcpy("...", gGxtBuf2);
                    GxtStrcat_735c70(gGxtBuf, gGxtBuf2);
                }
                value = SaveSlotDate_636ae0(n);
                named = *text != 0;
            } else if (gSaveSlotState[i - 1] == 2 && (text = gText.Get("FESZ_CS")) != 0)
                named = *text != 0;
            if (!named) {
                sprintf(gStatNameBuf, "FEM_SL%d", n);
                Font_736ef0(0);
                ex = 0x140;
                text = gText.Get(gStatNameBuf);
                highlightX = (unsigned short)(int)ScaleX(40.0f);
            }
        }
        char buf[96];
        switch (E->action) {
            case 0x18: value = gText.Get(OnOff_58d120(this->m_bPrefsFrameLimiter)); break;
            case 0x19: value = gText.Get(OnOff_58d120(this->m_bShowSubtitles)); break;
            case 0x1a: value = gText.Get(OnOff_58d120(this->m_bWidescreenOn)); break;
            case 0x1e: value = gText.Get(OnOff_58d120((this->m_bRadioEq))); break;
            case 0x1f: value = gText.Get(OnOff_58d120(this->m_bRadioAutoSelect)); break;
            case 0x20: value = AudioEngine.RadioStationName(this->m_nRadioStation); break;
            case 0x21: value = gText.Get(OnOff_58d120(this->m_bMapLegend)); break;
            case 0x22:
                if (this->field_24 == 0) value = gText.Get("FED_RDM");
                else if (this->field_24 == 1) value = gText.Get("FED_RDB");
                else if (this->field_24 == 2) value = gText.Get("FEM_OFF");
                break;
            case 0x23: value = gText.Get(OnOff_58d120(this->m_bHudOn)); break;
            case 0x24: {
                static const char* const langs[5] = {"FEL_ENG", "FEL_FRE", "FEL_GER", "FEL_ITA", "FEL_SPA"};
                if ((unsigned char)this->field_84 < 5)
                    value = gText.Get(langs[(unsigned char)this->field_84]);
                break;
            }
            case 0x2a: {
                static const char* const fx[4] = {"FED_FXL", "FED_FXM", "FED_FXH", "FED_FXV"};
                unsigned q = gFx.GetFxQuality();
                if (q < 4)
                    value = gText.Get(fx[q]);
                break;
            }
            case 0x2b:
                value = gText.Get(OnOff_58d120(this->field_c0));
                if (!this->field_e5)
                    FontSetColor(CRGBA(0xe, 0x1e, 0x2f, 0xff));
                break;
            case 0x2c: {
                char* tmp = (char*)MemCalloc(100, 1, 0);
                if (this->field_c8 < 2) {
                    value = gText.Get("FEM_OFF");
                    RwFree(tmp);
                } else {
                    gRwEngineInstance->stringFuncs.vecSprintf(tmp, "%d", this->field_c8 - 1);
                    GxtStrcpy(tmp, buf);
                    value = buf;
                    RwFree(tmp);
                }
                break;
            }
            case 0x2e: value = gText.Get(OnOff_58d120(!gMouseSettings.invert[1])); break;
            case 0x2f: value = gText.Get(OnOff_58d120(this->m_onOffOptions[0])); break;
            case 0x30: value = gText.Get(OnOff_58d120(this->m_onOffOptions[1])); break;
            case 0x31: value = gText.Get(OnOff_58d120(this->m_onOffOptions[2])); break;
            case 0x32: value = gText.Get(OnOff_58d120(this->m_onOffOptions[3])); break;
            case 0x33: value = gText.Get(OnOff_58d120(this->m_onOffOptions[4])); break;
            case 0x34: value = gText.Get(OnOff_58d120(this->m_onOffOptions[5])); break;
            case 0x38: {
                char** modes = GetVideoModeNames();
                int mode = this->field_d4;
                if (!modes || mode < 0 || mode >= RwEngineGetNumVideoModes() || !modes[mode])
                    break;
                GxtStrcpy(modes[mode], buf);
                int k = 0;
                if (buf[0]) {
                    while (buf[k] && buf[k] != '(')
                        k++;
                    if (buf[k] == '(') {
                        for (; k > 0 && buf[k - 1] == ' '; k--);
                        buf[k] = 0;
                    }
                }
                value = buf;
                break;
            }
            case 0x3a:
                if (this->field_cc == 0) value = gText.Get("FET_SCN");
                else if (this->field_cc == 1) value = gText.Get("FET_CCN");
                break;
            case 0x3b:
                value = gText.Get(OnOff_58d120(g_cb92d2));
                if (this->field_cc == 1)
                    FontSetColor(CRGBA(0xe, 0x1e, 0x2f, 0xff));
                break;
            case 0x3c:
                value = gText.Get(OnOff_58d120(g_cb92d3));
                if (this->field_cc == 1)
                    FontSetColor(CRGBA(0xe, 0x1e, 0x2f, 0xff));
                break;
            case 0x3f:
                if (this->field_ac == 0) value = gText.Get("FEA_PR1");
                else if (this->field_ac == 1) value = gText.Get("FEA_PR2");
                else if (this->field_ac == 2) value = gText.Get("FEA_PR3");
                break;
            case 0x40: value = gText.Get(OnOff_58d120(this->field_c1)); break;
            case 0x41: value = gText.Get(OnOff_58d120(this->field_e4)); break;
        }
        if (text) {
            float x, y;
            if (gSaveSlotState[i - 1] == 0 && type >= 1 && type <= 8) { // sic: state before type, entry 0 reads 0xca3c50 (as 0x58de70)
                y = ScaleY((float)ey);
                x = ScaleX((float)ex + ScaleX(25.0f));
                PrintString(x, y, text);
                sprintf(gStatNameBuf, "%d:", i);
                GxtStrcpy(gStatNameBuf, gGxtBuf);
                y = ScaleY((float)ey);
                x = ScaleX((float)ex);
                PrintString(x, y, gGxtBuf);
            } else {
                y = SH != 448 ? (float)ey / 448.0f * SH : (float)ey;
                x = SW != 640 ? (float)ex / 640.0f * SW : (float)ex;
                PrintString(x, y, text);
            }
        }
        if (value) {
            Font_736d30(2);
            Font_736e60(1);
            Font_736ef0(2);
            float sy, sx;
            if (type < 1 || type > 8) {
                sy = ScaleY(1.0f);
                sx = ScaleX(page == 3 && (i == 5 || i == 4) ? 0.56f : 0.7f);
            } else {
                sy = ScaleY(0.95f);
                sx = ScaleX(0.35f);
            }
            FontSetScale(sx, sy);
            float y = SH != 448 ? (float)ey / 448.0f * SH : (float)ey;
            PrintString((float)SW - ScaleX(40.0f), y, value);
        }
        if (text && i == this->m_nCurrentScreenItem && page != 5 && page != 2) {
            if (!highlightX) {
                if (E->field_10 == 1)
                    highlightX = (unsigned short)(int)((double)ex * ((double)SW / 640.0) - ScaleX(40.0f));
                else if (E->field_10 == 2)
                    highlightX = (unsigned short)(int)(ScaleX(40.0f) + (double)SW / 640.0 * ex);
                else
                    highlightX = (unsigned short)(int)(((double)ex * ((double)SW / 640.0) - ScaleX(40.0f)) -
                                                       Func_737a70(text, true, false) * 0.5);
            }
            if (this->field_78 && page != 0xd && page != 0xe && page != 0x12) {
                CRect hl;
                double y = (double)SH / 448.0 * ey;
                hl.left = (float)highlightX;
                hl.top = (float)(y - ScaleX(5.0f));
                hl.right = ScaleX(32.0f) + highlightX;
                hl.bottom = (float)(ScaleX(47.0f) + y);
                sprites[0].Func_757ee0(hl, CRGBA(0xff, 0xff, 0xff, 0xff));
            }
        }
        const char* cur = (P + this->m_nCurrentScreenItem)->key;
        if (this->field_d4 == this->field_d0 && !strcmp(cur, "FED_RES") && this->field_1b14 == 1)
            Func_590b50();
        if (this->field_c8 == this->field_c4 && !strcmp(cur, "FED_AAS") && this->field_1b14 == 1)
            Func_590b50();
        if (this->field_d4 != this->field_d0 && !strcmp(cur, "FED_RES"))
            Func_590b30(1);
        if (this->field_c8 != this->field_c4 && !strcmp(cur, "FED_AAS"))
            Func_590b30(1);
        if (this->field_c8 != this->field_c4 && strcmp(cur, "FED_AAS") && (page == 4 || page == 0x1b)) {
            this->field_c8 = this->field_c4;
            Func_590b30(3);
        }
        if (this->field_d4 != this->field_d0 && strcmp(cur, "FED_RES") && (page == 4 || page == 0x1b)) {
            this->field_d4 = this->field_d0;
            Func_590b30(3);
        }
        float v = 0.0f, h = 125.0f, y2 = 150.0f;
        int left = 0, right = 0;
        bool slider = true;
        switch (E->action) {
            case 0x1b:
                v = (float)(this->field_3c / 384.0);
                left = 7;
                right = 6;
                break;
            case 0x1c:
                v = (float)((signed char)this->m_nRadioVolume * 0.015625);
                h = 95.0f;
                y2 = 120.0f;
                left = 0xb;
                right = 10;
                break;
            case 0x1d:
                v = (float)((signed char)this->m_nSfxVolume * 0.015625);
                left = 0xd;
                right = 0xc;
                break;
            case 0x3d:
                v = (float)((this->field_40 - 0.925000011920929) / 0.8749999403953552);
                left = 9;
                right = 8;
                break;
            case 0x3e:
                v = g_bfc05c / (float)0.004999999888241291;
                left = 0xf;
                right = 0xe;
                break;
            default: slider = false;
        }
        if (slider) {
            int barWidth = (int)ScaleX(3.0f);
            int sliderX = Func_58a400(ScaleX(500.0f), ScaleY(h), ScaleY(4.0f), ScaleY(20.0f),
                                      ScaleX(100.0f), v, barWidth);
            if (i == this->m_nCurrentScreenItem && sliderInput) {
                float r = (float)sliderX;
                int ya = (int)ScaleY(y2), yb = (int)ScaleY(h);
                if (IsMouseInRect(0, (int)(r - ScaleX(3.0f)), yb, ya))
                    this->field_1afc = left;
                else {
                    int yc = (int)ScaleY(y2), yd = (int)ScaleY(h);
                    int xw = (int)ScaleX((float)SW);
                    bool keep = false;
                    if (IsMouseInRect((int)(ScaleX(3.0f) + r), xw, yd, yc)) {
                        this->field_1afc = right;
                        float mx = (float)this->m_nMousePosX;
                        if (E->action == 0x3e)
                            keep = !(mx < ScaleX(500.0f));
                        else if (ScaleX(500.0f) <= mx) {
                            float my = (float)this->m_nMousePosY;
                            if (ScaleY(h) <= my)
                                keep = !(ScaleY(y2) < my);
                        }
                    }
                    if (!keep)
                        this->field_1afc = 0x10;
                }
            }
        }
        if (text) {
            short lines = GetNumberLines_738050(60.0f, textY, text);
            textY += (float)(unsigned)(lines * 0x1d);
        }
        if (E->action == 0x20)
            textY += 70.0f;
    }
    switch (this->m_nCurrentScreen) {
        case 0:
        case 3:
        case 4:
        case 0x1a:
        case 0x1b:
        case 0x24:
        case 0x27:
        case 0x28:
            Func_5920a0(0);
    }
}

// 0x58f1f0
void CMenuMgr::ProcessMenu() {
    if (this->field_5c) {
        Func_587960(this->m_bAllStreamingStuffLoaded);
        ProcessUserInput();
        Func_58c9c0();
        Func_764920(1);
        Func_7646e0(1);
    }
    Func_58a690();
}

// moves the selection (down/up, skipping 0x14 separators, wrapping), then enter / back / left-right
// 0x58f230
void CMenuMgr::Func_58f230(char down, char up, char enter, char back, char lr) {
    if (this->m_nCurrentScreen == 0x2b || RedefineControl())
        return;
    if (Func_587ad0() > 1 && down) {
        if (this->m_nCurrentScreen != 5)
            AudioEngine.ReportFrontendAudioEvent(3, 0.0f, 1.0f);
        this->m_nCurrentScreenItem++;
        int i = this->m_nCurrentScreenItem;
        while (gMenuPages[this->m_nCurrentScreen].rows[i].action == 0x14)
            this->m_nCurrentScreenItem = ++i;
        if (i >= 12 || !gMenuPages[this->m_nCurrentScreen].rows[i].action)
            this->m_nCurrentScreenItem = gMenuPages[this->m_nCurrentScreen].rows[0].action == 1;
    }
    if (Func_587ad0() > 1 && up) {
        if (this->m_nCurrentScreen != 5)
            AudioEngine.ReportFrontendAudioEvent(3, 0.0f, 1.0f);
        int i = this->m_nCurrentScreenItem;
        if ((int)(gMenuPages[this->m_nCurrentScreen].rows[0].action == 1) < i) {
            this->m_nCurrentScreenItem = --i;
            while (gMenuPages[this->m_nCurrentScreen].rows[i].action == 0x14)
                this->m_nCurrentScreenItem = --i;
        } else {
            while (i < 11 && gMenuPages[this->m_nCurrentScreen].rows[this->m_nCurrentScreenItem + 1].action)
                i = ++this->m_nCurrentScreenItem;
            i = this->m_nCurrentScreenItem;
            while (gMenuPages[this->m_nCurrentScreen].rows[i].action == 0x14)
                this->m_nCurrentScreenItem = --i;
        }
    }
    if (enter) {
        if (this->m_nCurrentScreen == 0x26) {
            this->field_1b04 = 1, this->field_1b05 = 1;
            this->m_pKeyPressedCode = &this->m_KeyPressedCode;
            this->field_1afc = 0x10;
        }
        Func_58ac40(0, &back, enter);
        if (!back) {
            signed char target = gMenuPages[this->m_nCurrentScreen].rows[this->m_nCurrentScreenItem].type;
            int ev = 1;
            if (!this->field_f0 && target >= 1 && target <= 8 && gSaveSlotState[this->m_nCurrentScreenItem - 1])
                ev = 4;
            AudioEngine.ReportFrontendAudioEvent(ev, 0.0f, 1.0f);
        }
    }
    if (lr && gMenuPages[this->m_nCurrentScreen].rows[this->m_nCurrentScreenItem].type == 0xc) {
        Func_58ac40(lr, &back, 0);
        Func_5870c0(lr);
    }
    if (back) {
        if (this->field_1ae5) {
            AudioEngine.ReportFrontendAudioEvent(2, 0.0f, 1.0f);
            SwitchPage(-2);
            return;
        }
        AudioEngine.ReportFrontendAudioEvent(4, 0.0f, 1.0f);
    }
}

void Func_736da0(float a);             // 0x736da0
void Sprite2dInitPerFrame();           // 0x756aa0
void Func_737110();                    // 0x737110
void SetDefaultRenderStates();                    // 0x7615a0
extern CAudioEngine AudioEngine; // 0x93c998
unsigned char gPageBackgroundSprite; // 0xc3548c background sprite of the page
unsigned g_c35488; // 0xc35488
unsigned g_c35484; // 0xc35484
unsigned g_c3547c_m; // 0xc3547c
char g_c35480; // 0xc35480
int g_9409cc = 320; // 0x9409cc
int g_9409c8 = -1; // 0x9409c8
char g_9409c6 = 1; // 0x9409c6
int gUserTrackState; // 0xbfaf44
int RsCameraBeginUpdate(RwCamera* cam);    // 0x6372a0
void Func_7569a0();                    // 0x7569a0
void RenderFontBuffer();               // 0x737150: render the text buffer
// escape just pressed
extern CUserTracks gUserTracks; // 0xbfaf34
// background (black, then the page's sprite), the page, error boxes, the user-track scan box, the cursor
// 0x58f510
void CMenuMgr::DrawBackgroundAndPage() {
    if (!this->m_bTexturesLoaded)
        return;
    switch (this->m_nCurrentScreen) {
        case 5:
        case 0x26: gPageBackgroundSprite = 0; break;
        case 2:
        case 9:
        case 10:
        case 0x10: gPageBackgroundSprite = 0xd; break;
        case 1:
        case 0x1a:
        case 0x21: gPageBackgroundSprite = 0xe; break;
        case 0:
        case 0x1c:
        case 0x23: gPageBackgroundSprite = 0xf; break;
        case 0x24:
        case 0x27: gPageBackgroundSprite = 0x11; break;
        case 3: gPageBackgroundSprite = 0x10; break;
        case 4:
        case 0x1b: gPageBackgroundSprite = 0x12; break;
        default: gPageBackgroundSprite = 0x13; break;
    }
    int w = gScreenW;
    CRect bg = {1000000.0f, -1000000.0f, -1000000.0f, 1000000.0f};
    if (gPageBackgroundSprite) {
        float fw = (float)w;
        if (gPageBackgroundSprite == 0x10) {
            float half = (float)(w / 2);
            float hw = ScaleX(128.0f);
            bg.left = half - hw;
            bg.right = hw + half;
            bg.top = 0.0f;
            bg.bottom = ScaleY(256.0f);
        } else if (gPageBackgroundSprite == 0x13) {
            bg.left = (float)(fw - ScaleX(300.0f));
            bg.top = 0.0f;
            bg.right = fw;
            bg.bottom = ScaleY(200.0f);
        } else {
            bg.left = (float)(fw - ScaleX(256.0f));
            bg.top = 0.0f;
            bg.right = fw;
            bg.bottom = ScaleY(256.0f);
        }
    }
    CRect r = {-5.0f, (float)(gScreenH + 5), (float)(w + 5), -5.0f};
    DrawRect(r, CRGBA(0, 0, 0, 0xff));
    if (gPageBackgroundSprite)
        sprites[gPageBackgroundSprite].Func_757ee0(bg, CRGBA(0xff, 0xff, 0xff, 0xff));
    if (this->m_nCurrentScreen == 5) {
        float z = this->m_fMapZoom, x = this->m_vMapOriginX, y = this->m_vMapOriginY;
        Func_588dc0();
        this->m_fMapZoom = z;
        this->m_vMapOriginX = x;
        this->m_vMapOriginY = y;
    }
    if (this->m_nCurrentScreen == 0x26)
        Func_5933b0();
    else if (this->m_nCurrentScreen == 0x2b)
        Func_5916e0();
    else
        Func_58d120(true);
    char err = this->field_1ae6;
    if (err) {
        if (!(g_c35488 & 1)) {
            g_c35488 |= 1;
            g_c35484 = gTime2;
        }
        if (g_c35480) {
            g_c35484 = gTime2;
            g_c35480 = 0;
        }
        if (RsCameraBeginUpdate(gRwCamera)) {
            Func_7569a0();
            Sprite2dInitPerFrame();
            Func_737110();
            SetDefaultRenderStates();
            CRGBA(0xff, 0xff, 0xff, 0xff);
            ShowMessageBox(err == 1 ? "FEC_ER3" : err == 2 ? "FEC_ER2"
                                                        : "FEC_ERI",
                        -99);
            RenderFontBuffer();
        }
        RenderFontBuffer();
        if (gTime2 - g_c35484 < 7001 &&
            ((CPad::GetPad(this->m_nPlayerNumber), !gNewKeyState.extended[0] || gOldKeyState.extended[0]) ||
             gTime2 - g_c35484 < 1001))
            return;
        g_c35480 = 1;
        this->field_1ae6 = 0;
        return;
    }
    if (!this->field_1ae7) {
        if (!this->m_DisplayTheMouse)
            return;
        RenderFontBuffer();
        int y0 = (int)ScaleY(40.0f);
        int y1 = (int)ScaleY(80.0f);
        int x0 = (int)ScaleX(60.0f);
        int x1 = (int)((float)gScreenW - ScaleX(60.0f));
        bool drag = this->m_nCurrentScreen == 5 && (CPad::GetPad(this->m_nPlayerNumber), gMouseCur.lmb) &&
                    y0 < this->m_nMousePosY && this->m_nMousePosY < (int)((float)gScreenH - y1 + 0) && x0 < this->m_nMousePosX && this->m_nMousePosX < x1;
        CSprite2d* spr = drag ? &sprites[24] : &sprites[23];
        float mx = (float)this->m_nMousePosX, my = (float)this->m_nMousePosY;
        CRect sh = {ScaleX(6.0f) + mx, ScaleY(21.0f) + my, ScaleX(24.0f) + mx, ScaleY(3.0f) + my};
        spr->Func_757ee0(sh, CRGBA(100, 100, 100, 0x32));
        CRect cur = {mx, ScaleY(18.0f) + my, ScaleX(18.0f) + mx, my};
        spr->Func_757ee0(cur, CRGBA(0xff, 0xff, 0xff, 0xff));
        return;
    }
    if (!(g_c35488 & 2)) {
        g_c35488 |= 2;
        g_c3547c_m = gTime2;
    }
    if (RsCameraBeginUpdate(gRwCamera)) {
        Func_7569a0();
        Sprite2dInitPerFrame();
        Func_737110();
        SetDefaultRenderStates();
        CRGBA(0xff, 0xff, 0xff, 0xff);
        ShowMessageBox("FEA_SMP", -99);
        RenderFontBuffer();
    }
    if (gFrameCounter & 4) {
        g_9409cc -= g_9409c8;
        if (g_9409cc > 0x171)
            g_9409c8 = 1;
        if (g_9409cc < 0x10f)
            g_9409c8 = -1;
    }
    int h = gScreenH;
    CRect box;
    box.bottom = h != 448 ? (float)(h * 0.5580357313156128) : 250.0f;
    box.right = w != 640 ? (float)(w * 0.5859375) : 375.0f;
    box.top = h != 448 ? (float)(h * 0.546875) : 245.0f;
    box.left = w != 640 ? (float)(w * 0.421875) : 270.0f;
    DrawRect(box, CRGBA(0x32, 0x32, 0x32, 0xff));
    CRect bar;
    bar.bottom = h == 448 ? 250.0f : (float)(h * 0.5580357313156128);
    bar.top = h == 448 ? 245.0f : (float)(h * 0.546875);
    bar.left = ScaleX((float)g_9409cc);
    bar.right = ScaleX((float)(g_9409cc + 5));
    DrawRect(bar, CRGBA(0xe1, 0xe1, 0xe1, 0xff));
    RenderFontBuffer();
    Func_590b50();
    if (g_9409c6) {
        g_c3547c_m = gTime2;
        g_9409c6 = 0;
    }
    if (!gUserTracks.ScanUserTracks()) {
        CPad::GetPad(this->m_nPlayerNumber);
        if (!gNewKeyState.extended[0] || gOldKeyState.extended[0])
            return;
    }
    if (gTime2 - g_c3547c_m < 3001 && !CPad::GetPad(this->m_nPlayerNumber)->Func_5869a0())
        return;
    int st = gUserTrackState, ev;
    if (st >= 2 && st < 4)
        gUserTrackState = 0;
    if (st == 2 && !CPad::GetPad(this->m_nPlayerNumber)->Func_5869a0()) {
        gUserTracks.Initialise();
        ev = 5;
    } else {
        st = gUserTrackState;
        if (st != 3 && !CPad::GetPad(this->m_nPlayerNumber)->Func_5869a0())
            goto done; // sic: keeps the original's code layout once 0x590b30 is defined in this unit
        ev = 4;
    }
    this->field_1ae7 = 0;
    g_9409c6 = 1;
    Func_590b30(ev);
done:
    Func_5920a0(0);
}

// 0x5900c0
void CMenuMgr::DrawFrontEnd() {
    if (this->m_bDontDrawFrontEnd)
        return;
    Func_736da0(255.0f);
    Sprite2dInitPerFrame();
    Func_737110();
    SetDefaultRenderStates();
    Func_5876e0();
    this->field_1ae5 = 1;
    if (AudioEngine.IsRadioRetuneInProgress())
        this->field_1ae5 = 0;
    if (this->m_nCurrentScreen == 0x2a)
        this->m_nCurrentScreen = this->field_e5 ? 0x22 : 0x29;
    if (!this->m_nCurrentScreenItem && gMenuPages[this->m_nCurrentScreen].rows[0].action == 1)
        this->m_nCurrentScreenItem = 1;
    DrawBackgroundAndPage();
}

// 0x590230
bool CPad::Func_590230() {
    if (gMouseCur.wheelUp && !gMouseOld.wheelUp) {
        return true;
    }
    return false;
}

// 0x590250
bool CPad::Func_590250() {
    if (gMouseCur.wheelDown && !gMouseOld.wheelDown) {
        return true;
    }
    return false;
}

// 0x590270
bool CPad::Func_590270() {
    if (gMouseCur.x1 && !gMouseOld.x1) {
        return true;
    }
    return false;
}

// 0x590290
bool CPad::Func_590290() {
    if (gMouseCur.x2 && !gMouseOld.x2) {
        return true;
    }
    return false;
}

// 0x590320
bool CMenuMgr::IsMouseInRect(int x1, int x2, int y1, int y2) {
    if (this->m_nMousePosX > x1 && this->m_nMousePosX < x2 && this->m_nMousePosY > y1 && this->m_nMousePosY < y2) {
        return true;
    }
    return false;
}

// centres the mouse cursor in the window
// 0x590350
void CMenuMgr::Func_590350() {
    float x = (float)(gScreenW * 0.5);
    float y = (float)(0.5 * gScreenH);
    if (x == 0.0f || y == 0.0f)
        return;
    POINT p = {gScreenW / 2, gScreenH / 2};
    ClientToScreen(gp_ca3dc0->hWnd, &p);
    SetCursorPos(p.x, p.y);
    gp_ca3dc0->field_c = (float)(gScreenW / 2);
    gp_ca3dc0->field_10 = (float)(gScreenH / 2);
}

int FileWrite(FILE* f, const void* buf, int size); // 0x548910
extern const int gSettingsVersion_8b0308 = 7;      // 0x8b0308

// Writes the current video selections; the loader reads them into the pending fields.
// 0x590490
void CMenuMgr::SaveSettings() {
    SetUserFilesWorkDir();
    FILE* f = FileOpen("gta_sa.set", "w+b");
    unsigned char marker1 = 0x54;
    unsigned char marker2 = 0x1d;
    unsigned char marker3 = 0x5f;
    if (f) {
        FileWrite(f, &gSettingsVersion_8b0308, 4);
        gControls.Func_53b370(f);
        FileWrite(f, &g_bfc05c, 4);
        FileWrite(f, &gField_c33931, 1);
        FileWrite(f, &g_cb92d2, 1);
        FileWrite(f, &g_cb92d3, 1);
        FileWrite(f, &m_nSfxVolume, 1);
        FileWrite(f, &m_nRadioVolume, 1);
        FileWrite(f, &m_nRadioStation, 1);
        FileWrite(f, &m_bRadioAutoSelect, 1);
        FileWrite(f, &m_bRadioEq, 1);
        FileWrite(f, &field_3c, 4);
        FileWrite(f, &field_c0, 1);
        FileWrite(f, &field_c1, 1);
        FileWrite(f, &field_c4, 4);
        int fxQuality = gFx.GetFxQuality();
        FileWrite(f, &fxQuality, 4);
        FileWrite(f, &marker1, 1);
        FileWrite(f, &field_40, 4);
        FileWrite(f, &m_bShowSubtitles, 1);
        FileWrite(f, &m_bWidescreenOn, 1);
        FileWrite(f, &m_bPrefsFrameLimiter, 1);
        FileWrite(f, &field_d0, 4);
        FileWrite(f, &field_cc, 1);
        FileWrite(f, &field_84, 1);
        FileWrite(f, &m_bHudOn, 1);
        FileWrite(f, &field_24, 4);
        FileWrite(f, &field_ac, 1);
        FileWrite(f, &field_e4, 1);
        FileWrite(f, &marker2, 1);
        FileWrite(f, &m_onOffOptions[0], 1);
        FileWrite(f, &m_onOffOptions[1], 1);
        FileWrite(f, &m_onOffOptions[2], 1);
        FileWrite(f, &m_onOffOptions[3], 1);
        FileWrite(f, &m_onOffOptions[4], 1);
        FileWrite(f, &m_onOffOptions[5], 1);
        FileWrite(f, &m_bMapLegend, 1);
        FileWrite(f, &field_a8, 4);
        int subsystem = RwEngineGetCurrentSubSystem();
        FileWrite(f, &subsystem, 4);
        FileWrite(f, &marker3, 1);
        FileClose(f);
    }
    SetWorkDir("");
}

// Loads gta_sa.set from the user files directory: a 0x1d-byte header that must not be
// "THIS FILE IS NOT VALID YET", a version >= 7, the 0xbfd4e0 block, then fields of this object and
// a few globals, checked by three marker bytes (0x54, 0x1d, 0x5f). On success applies them (0x8c
// set and the text reloaded if the language changed); else resets via 0x587770 and keeps the language.
// 0x590720
void CMenuMgr::LoadSettings() {
    char header[0x1d + 0x17];
    int version;
    int prevLang;
    int v10;
    unsigned char m1, m2, m3;
    SetUserFilesWorkDir();
    FILE* f = FileOpen("gta_sa.set", "rb");
    bool loaded = false;
    if (f) {
        prevLang = field_84;
        gField_c33931 = 1;
        version = 0;
        FileRead(f, header, 0x1d);
        if (strncmp(header, "THIS FILE IS NOT VALID YET", 0x1a) != 0) {
            FileSeek(f, 0, SEEK_SET);
            FileRead(f, &version, 4);
            if (version >= 7 && gControls.Func_53ebf0(f)) {
                FileRead(f, &g_bfc05c, 4);
                FileRead(f, &gField_c33931, 1);
                FileRead(f, &g_cb92d2, 1);
                FileRead(f, &g_cb92d3, 1);
                FileRead(f, &m_nSfxVolume, 1);
                FileRead(f, &m_nRadioVolume, 1);
                FileRead(f, &m_nRadioStation, 1);
                FileRead(f, &m_bRadioAutoSelect, 1);
                FileRead(f, &m_bRadioEq, 1);
                FileRead(f, &field_3c, 4);
                FileRead(f, &field_c0, 1);
                FileRead(f, &field_c1, 1);
                FileRead(f, &field_c8, 4);
                FileRead(f, &v10, 4);
                FileRead(f, &m1, 1);
                FileRead(f, &field_40, 4);
                FileRead(f, &m_bShowSubtitles, 1);
                FileRead(f, &m_bWidescreenOn, 1);
                FileRead(f, &m_bPrefsFrameLimiter, 1);
                FileRead(f, &field_d4, 4);
                FileRead(f, &field_cc, 1);
                FileRead(f, &field_84, 1);
                FileRead(f, &m_bHudOn, 1);
                FileRead(f, &field_24, 4);
                FileRead(f, &field_ac, 1);
                FileRead(f, &field_e4, 1);
                FileRead(f, &m2, 1);
                FileRead(f, &m_onOffOptions[0], 1);
                FileRead(f, &m_onOffOptions[1], 1);
                FileRead(f, &m_onOffOptions[2], 1);
                FileRead(f, &m_onOffOptions[3], 1);
                FileRead(f, &m_onOffOptions[4], 1);
                FileRead(f, &m_onOffOptions[5], 1);
                FileRead(f, &m_bMapLegend, 1);
                FileRead(f, &field_a8, 4);
                FileRead(f, &field_d8, 4);
                FileRead(f, &m3, 1);
                if (m1 == 0x54 && m2 == 0x1d && m3 == 0x5f) {
                    g_bfc063 = field_cc == 0;
                    g_940130 = field_40;
                    gFx.Func_4a4fe0(v10);
                    gGammaControl.SetBrightness(field_3c * 0.001953125, true);
                    field_c4 = field_c8;
                    field_1ada = 1;
                    AudioEngine.SetMusicMasterVolume(gMenu.m_nRadioVolume);
                    AudioEngine.SetEffectsMasterVolume(gMenu.m_nSfxVolume);
                    AudioEngine.SetBassEnhanceOnOff(gMenu.m_bRadioEq);
                    AudioEngine.SetRadioAutoRetuneOnOff(gMenu.m_bRadioAutoSelect);
                    AudioEngine.RetuneRadio(m_nRadioStation);
                    if (field_84 != prevLang) {
                        field_8c = 1;
                        gText.Load(false);
                        field_e7 = 1;
                        Func_586e80(0);
                        OutputDebugStringA("The previously saved language is now in use");
                    } else
                        field_8c = 0;
                    loaded = true;
                }
            }
        }
        if (!loaded) {
            Func_587770(3);
            Func_587770(4);
            Func_587770(0x1b);
            Func_587770(0x24);
            field_d8 = 0;
            field_84 = (char)prevLang;
            m_nRadioStation = 1;
        }
        FileClose(f);
    }
    SetWorkDir("");
}

// 0x590b30
void CMenuMgr::Func_590b30(int a0) {
    field_1b14 = a0;
    field_1ae8 = 300;
}

// 0x590b50
void CMenuMgr::Func_590b50() {
    field_1b14 = 0;
    field_1ae8 = 300;
}

char g_9409d0 = -99; // 0x9409d0
char g_9409d1 = -99; // 0x9409d1
unsigned g_c354b0; // 0xc354b0
int g_c354ac; // 0xc354ac
unsigned g_c354a8; // 0xc354a8
unsigned g_c354a4; // 0xc354a4
unsigned gMapLastInput; // 0xc35474
bool Func_586a90();                                                                 // 0x586a90
int SetCoordBlip(unsigned char type, CVector pos, int color, unsigned char display, const char* name); // 0x5a09f0
void SetBlipSprite(int handle, char sprite);                                          // 0x5a0f50

char Func_59d7c0_8d8(int id);                                                          // 0x59d7c0
char Func_59d7f0_8d7(int id);                                                          // 0x59d7f0
void Func_59f150_90e(unsigned char menu, unsigned char value);                         // 0x59f150
char Func_59f3d0(unsigned char type, const char* title, float x, float y, float w, unsigned char cols, char interactive,
                 char background, char align);                                         // 0x59f3d0
void Func_59ee90(unsigned char menu, unsigned char col, const char* head, const char* r0, const char* r1,
                 const char* r2, const char* r3, const char* r4, const char* r5, const char* r6, const char* r7,
                 const char* r8, const char* r9, const char* r10, const char* r11); // 0x59ee90

static void ProjectMapCursor(float x, float y, float (&screen)[2]) {
    float world[2] = {x, y};
    float radar[2];
    WorldToRadar(radar, world);
    Func_5a0420(radar);
    RadarToScreen(screen, radar);
}

void CMenuMgr::MapPageInput_58b040() {
    CPad* pad = CPad::GetPad(this->m_nPlayerNumber);
    gMenu.m_bDrawingMap = 1;
    if (((pad->field_22 && !pad->field_52) || (Func_586a90() && !gMouseCur.lmb) ||
         (gNewKeyState.standardKeys[84] && !gOldKeyState.standardKeys[84]) || (gNewKeyState.standardKeys[116] && !gOldKeyState.standardKeys[116])) &&
        !g_abbe21[0] && !g_abbe21[3]) {
        if (!this->m_nTargetBlipIndex) {
            AudioEngine.ReportFrontendAudioEvent(1, 0.0f, 1.0f);
            const CVector position = {this->m_vMousePosX, this->m_vMousePosY, 0.0f};
            this->m_nTargetBlipIndex = SetCoordBlip(4, position, 0, 2, "CODEWAY"); // 0x8b0120
            SetBlipSprite(this->m_nTargetBlipIndex, 0x29);
        } else {
            AudioEngine.ReportFrontendAudioEvent(2, 0.0f, 1.0f);
            Func_5a5520(this->m_nTargetBlipIndex);
            this->m_nTargetBlipIndex = 0;
        }
    }

    const unsigned now = gTime2;
    const bool tick = now - gMapLastInput > 20;
    const bool zoomIn = (pad->m_NewLeftShoulder2 && !pad->m_NewRightShoulder2) || gMouseCur.wheelUp || gNewKeyState.extended[5];
    const bool zoomOut = (pad->m_NewRightShoulder2 && !pad->m_NewLeftShoulder2) || gMouseCur.wheelDown || gNewKeyState.extended[6];
    float& zoom = this->m_fMapZoom;
    float& centreX = this->m_vMapOriginX;
    float& centreY = this->m_vMapOriginY;
    float& cursorX = this->m_vMousePosX;
    float& cursorY = this->m_vMousePosY;
    bool constrainCursor = false;
    if (tick && zoomIn) {
        if (zoom >= 1100.0f) {
            zoom = 1100.0f;
        } else {
            const float oldZoom = zoom;
            zoom += gMouseCur.wheelUp ? 28.0f : 7.0f;
            centreX = 320.0f - (320.0f - centreX) * (zoom / oldZoom);
            centreY = 224.0f - (224.0f - centreY) * (zoom / oldZoom);
        }
        constrainCursor = true;
    }
    float screen[2];
    if (constrainCursor) {
        ProjectMapCursor(cursorX, cursorY, screen);
        while (screen[0] > 576.0f) {
            cursorX -= 1.0f;
            ProjectMapCursor(cursorX, cursorY, screen);
        }
        while (screen[0] < 64.0f) {
            cursorX += 1.0f;
            ProjectMapCursor(cursorX, cursorY, screen);
        }
        while (screen[1] < 44.0f) {
            cursorY -= 1.0f;
            ProjectMapCursor(cursorX, cursorY, screen);
        }
        while (screen[1] > 364.0f) {
            cursorY += 1.0f;
            ProjectMapCursor(cursorX, cursorY, screen);
        }
    }
    if (tick && zoomOut) {
        if (zoom <= 300.0f) {
            zoom = 300.0f;
        } else {
            const float oldZoom = zoom;
            zoom -= gMouseCur.wheelDown ? 28.0f : 7.0f;
            centreX = 320.0f - (320.0f - centreX) * (zoom / oldZoom);
            centreY = 224.0f - (224.0f - centreY) * (zoom / oldZoom);
        }
    }

    ProjectMapCursor(cursorX, cursorY, screen);
    int horizontal = gNewKeyState.extended[10] ? 128 : gNewKeyState.extended[9] ? -128
                                                                                   : 0;
    int vertical = gNewKeyState.extended[8] ? 128 : gNewKeyState.extended[7] ? -128
                                                                                 : 0;
    if (pad->field_0) horizontal = pad->field_0;
    if (pad->field_2) vertical = pad->field_2;
    if (pad->field_10) vertical = (int)(pad->field_10 * -0.5f);
    if (pad->field_12) vertical = (int)(pad->field_12 * 0.5f);
    if (pad->field_14) horizontal = (int)(pad->field_14 * -0.5f);
    if (pad->field_16) horizontal = (int)(pad->field_16 * 0.5f);

    int speed = this->m_DisplayTheMouse ? 50 : 2;
    bool canPan = !this->m_DisplayTheMouse;
    const int mouseX = this->m_nMousePosX, mouseY = this->m_nMousePosY;
    if (this->m_DisplayTheMouse && mouseX > ScaleX(60.0f) && mouseX < ScaleX(580.0f) &&
        mouseY > ScaleY(40.0f) && mouseY < ScaleY(368.0f)) {
        if (gMouseCur.lmb) {
            canPan = true;
            if (mouseX != gScreenW / 2)
                horizontal = (int)(mouseX - ScaleX(320.0f));
            if (mouseY != gScreenH / 2)
                vertical = (int)(mouseY - ScaleY(224.0f));
        } else {
            while (mouseX < ScaleX(screen[0]) && screen[0] > 64.0f) {
                cursorX -= 14.0f;
                ProjectMapCursor(cursorX, cursorY, screen);
            }
            while (mouseX > ScaleX(screen[0]) && screen[0] < 576.0f) {
                cursorX += 14.0f;
                ProjectMapCursor(cursorX, cursorY, screen);
            }
            while (mouseY < ScaleY(screen[1]) && screen[1] > 44.0f) {
                cursorY += 14.0f;
                ProjectMapCursor(cursorX, cursorY, screen);
            }
            while (mouseY > ScaleY(screen[1]) && screen[1] < 364.0f) {
                cursorY -= 14.0f;
                ProjectMapCursor(cursorX, cursorY, screen);
            }
            horizontal = vertical = 0;
        }
    }

    if (horizontal > 0) {
        if (canPan && centreX + zoom >= 580.0f && screen[0] >= 320.0f) {
            if (tick) centreX -= horizontal * (7.0f / 128.0f);
            ProjectMapCursor(cursorX, cursorY, screen);
            while (centreX + zoom > 580.0f && screen[0] < 320.0f) {
                cursorX += 1.0f;
                ProjectMapCursor(cursorX, cursorY, screen);
            }
        } else if (tick && screen[0] < 576.0f) cursorX += horizontal * (speed * 7.0f / 128.0f);
    } else if (horizontal < 0) {
        if (canPan && centreX - zoom < 60.0f && screen[0] <= 320.0f) {
            if (tick) centreX -= horizontal * (7.0f / 128.0f);
            ProjectMapCursor(cursorX, cursorY, screen);
            while (centreX - zoom < 60.0f && screen[0] > 320.0f) {
                cursorX -= 1.0f;
                ProjectMapCursor(cursorX, cursorY, screen);
            }
        } else if (tick && screen[0] > 64.0f) cursorX += horizontal * (speed * 7.0f / 128.0f);
    }
    if (vertical > 0) {
        if (canPan && centreY + zoom >= 368.0f && screen[1] >= 224.0f) {
            if (tick) centreY -= vertical * (7.0f / 128.0f);
            ProjectMapCursor(cursorX, cursorY, screen);
            while (centreY + zoom > 368.0f && screen[1] < 224.0f) {
                cursorY -= 1.0f;
                ProjectMapCursor(cursorX, cursorY, screen);
            }
        } else if (tick && screen[1] < 364.0f) cursorY -= vertical * (speed * 7.0f / 128.0f);
    } else if (vertical < 0) {
        if (canPan && centreY - zoom < 40.0f && screen[1] <= 224.0f) {
            if (tick) centreY -= vertical * (7.0f / 128.0f);
            ProjectMapCursor(cursorX, cursorY, screen);
            while (centreY - zoom < 40.0f && screen[1] > 224.0f) {
                cursorY += 1.0f;
                ProjectMapCursor(cursorX, cursorY, screen);
            }
        } else if (tick && screen[1] > 44.0f) cursorY -= vertical * (speed * 7.0f / 128.0f);
    }

    if (centreX - zoom > 60.0f) centreX = 60.0f + zoom;
    if (centreX + zoom < 580.0f) centreX = 580.0f - zoom;
    if (centreY - zoom > 40.0f) centreY = 40.0f + zoom;
    if (centreY + zoom < 368.0f) centreY = 368.0f - zoom;
    if (cursorX > 3000.0f) cursorX = 3000.0f;
    if (cursorX < -3000.0f) cursorX = -3000.0f;
    if (cursorY > 3000.0f) cursorY = 3000.0f;
    if (cursorY < -3000.0f) cursorY = -3000.0f;

    // the blip filter menu (a script menu of five FED_BLn rows, each showing FEM_ON / FEM_OFF): opened with
    // space, a row accepted toggles its blip class, released space closes it. The original calls
    // CPad::GetPad before each key read (its result unused).
    const unsigned char pn = this->m_nPlayerNumber;
    if ((CPad::GetPad(pn), gNewKeyState.standardKeys[32]) && (CPad::GetPad(pn), gOldKeyState.standardKeys[32]) &&
        this->m_nSysMenu == 0x9d) {
        AudioEngine.ReportFrontendAudioEvent(1, 0.0f, 1.0f);
        this->m_nSysMenu = Func_59f3d0(0, "FEP_OPT", ScaleX(77.0f), ScaleY(230.0f), ScaleX(100.0f), 2, 1, 1, 1);
        Func_59ee90(this->m_nSysMenu, 0, 0, "FED_BL1", "FED_BL2", "FED_BL3", "FED_BL4", "FED_BL5", 0, 0, 0, 0, 0, 0, 0);
        char on[5][10];
        if (this->m_ShowLocationsBlips) strcpy(on[0], "FEM_ON"); else strcpy(on[0], "FEM_OFF");
        if (this->m_ShowContactsBlips) strcpy(on[1], "FEM_ON"); else strcpy(on[1], "FEM_OFF");
        if (this->m_ShowMissionBlips) strcpy(on[2], "FEM_ON"); else strcpy(on[2], "FEM_OFF");
        if (this->m_ShowOtherBlips) strcpy(on[3], "FEM_ON"); else strcpy(on[3], "FEM_OFF");
        if (this->m_ShowGangAreaBlips) strcpy(on[4], "FEM_ON"); else strcpy(on[4], "FEM_OFF");
        Func_59ee90(this->m_nSysMenu, 1, 0, on[0], on[1], on[2], on[3], on[4], 0, 0, 0, 0, 0, 0, 0);
    }
    if ((signed char)this->m_nSysMenu >= 0) {
        const signed char row = Func_59d7c0_8d8(this->m_nSysMenu);
        if (row >= 0) {
            (&this->m_ShowLocationsBlips)[row] = !(&this->m_ShowLocationsBlips)[row];
            char on[5][10];
            if (this->m_ShowLocationsBlips) strcpy(on[0], "FEM_ON"); else strcpy(on[0], "FEM_OFF");
            if (this->m_ShowContactsBlips) strcpy(on[1], "FEM_ON"); else strcpy(on[1], "FEM_OFF");
            if (this->m_ShowMissionBlips) strcpy(on[2], "FEM_ON"); else strcpy(on[2], "FEM_OFF");
            if (this->m_ShowOtherBlips) strcpy(on[3], "FEM_ON"); else strcpy(on[3], "FEM_OFF");
            if (this->m_ShowGangAreaBlips) strcpy(on[4], "FEM_ON"); else strcpy(on[4], "FEM_OFF");
            Func_59ee90(this->m_nSysMenu, 1, 0, on[0], on[1], on[2], on[3], on[4], 0, 0, 0, 0, 0, 0, 0);
            if (Func_59d7f0_8d7(this->m_nSysMenu) == 4)
                Func_59f150_90e(this->m_nSysMenu, 0);
            else
                Func_59f150_90e(this->m_nSysMenu, Func_59d7f0_8d7(this->m_nSysMenu) + 1);
        }
        if (!(CPad::GetPad(pn), gNewKeyState.standardKeys[32]) && !(CPad::GetPad(pn), gOldKeyState.standardKeys[32])) {
            AudioEngine.ReportFrontendAudioEvent(2, 0.0f, 1.0f);
            Func_59d750(this->m_nSysMenu);
            this->m_nSysMenu = 0x9d;
        }
    }

    if ((gNewKeyState.standardKeys[76] && !gOldKeyState.standardKeys[76]) || (gNewKeyState.standardKeys[108] && !gOldKeyState.standardKeys[108]))
        this->m_bMapLegend = !this->m_bMapLegend;
    if (tick)
        gMapLastInput = now;
    gMenu.m_bDrawingMap = 0;
}

static bool IsSliderAction_593ec0(unsigned char a) {
    return a == 0x15 || a == 0x1b || a == 0x1c || a == 0x1d || a == 0x3d || a == 0x3e;
}
int* Func_551ef0(int* key); // 0x551ef0: keyboard key pressed now
// joystick button pressed
extern char gPadValid;                   // 0xbfd70c
void ApplyVideoMode();                     // 0x743af0: apply the video mode
// settings actions of the selected entry (enter, or left/right with lr = +-1); false = not a setting
// 0x590b70
bool CMenuMgr::Func_590b70(char lr, char enter) {
    switch (gMenuPages[this->m_nCurrentScreen].rows[this->m_nCurrentScreenItem].action) {
        case 6:
            this->field_1ae7 = 1;
            return true;
        case 7:
            SwitchPage(this->field_cc == 1 ? 0x28 : 0x27);
            return true;
        case 8:
        case 9:
            this->m_RedefiningControls = gMenuPages[this->m_nCurrentScreen].rows[this->m_nCurrentScreenItem].action == 9;
            SwitchPage(0x26);
            this->m_controlsSelectedRow = 0;
            return true;
        default:
            return false;
        case 0x18:
            this->m_bPrefsFrameLimiter = !this->m_bPrefsFrameLimiter;
            SaveSettings();
            return true;
        case 0x22:
            if (++this->field_24 > 2)
                this->field_24 = 0;
            SaveSettings();
            return true;
        case 0x25:
        case 0x26:
        case 0x27:
        case 0x28:
        case 0x29: {
            unsigned char v = gMenuPages[this->m_nCurrentScreen].rows[this->m_nCurrentScreenItem].action - 0x25;
            if ((unsigned char)this->field_84 == v)
                return true;
            this->field_84 = v;
            this->field_e7 = 1;
            Func_586e80(0);
            SaveSettings();
            return true;
        }
        case 0x2a: {
            int q = gFx.GetFxQuality();
            if (q >= 0 && q <= 3)
                gFx.Func_4a4fe0(q == 3 ? 0 : q + 1);
            SaveSettings();
            return true;
        }
        case 0x2b:
            if (!this->field_e5)
                return true;
            this->field_c0 = !this->field_c0;
            RwTextureSetMipmapping(this->field_c0);
            SaveSettings();
            return true;
        case 0x2c:
            if (!enter) {
                if (lr < 1) {
                    if (--this->field_c8 < 1)
                        this->field_c8 = RwD3D9EngineGetMaxMultiSamplingLevels() > 4 ? 4 : RwD3D9EngineGetMaxMultiSamplingLevels();
                } else if (++this->field_c8 > 4 || RwD3D9EngineGetMaxMultiSamplingLevels() < (unsigned)this->field_c8)
                    this->field_c8 = 1;
            } else if (this->field_c8 != this->field_c4) {
                this->field_c4 = this->field_c8;
                RwD3D9ChangeMultiSamplingLevels(this->field_c8);
                Func_779cc0(this->field_d0);
                SaveSettings();
            }
            return true;
        case 0x2d:
            this->m_controlsWaitingForKey = 1;
            this->field_1b08 = this->m_nCurrentScreenItem;
            this->field_1b04 = 1, this->field_1b05 = 1;
            this->m_pKeyPressedCode = &this->m_KeyPressedCode;
            return true;
        case 0x2e:
            gField_c33931 = !gField_c33931;
            SaveSettings();
            return true;
        case 0x2f:
        case 0x30:
        case 0x31:
        case 0x32:
        case 0x33:
        case 0x34: {
            int o = gMenuPages[this->m_nCurrentScreen].rows[this->m_nCurrentScreenItem].action - 0x2f;
            this->m_onOffOptions[o] = !this->m_onOffOptions[o];
            SaveSettings();
            return true;
        }
        case 0x35:
            SwitchPage(0x2b);
            return true;
        case 0x36:
            this->m_bDontDrawFrontEnd = 1;
            return true;
        case 0x37:
            SwitchPage(-2);
            return true;
        case 0x38:
            if (!enter) {
                int count = RwEngineGetNumVideoModes();
                if (count <= 0)
                    return true;
                char** modes = GetVideoModeNames();
                if (!modes)
                    return true;

                // Wrap before indexing. The original scans past the end before wrapping.
                int mode = this->field_d4;
                for (int i = 0; i < count; ++i) {
                    if (lr < 1)
                        mode = mode <= 0 || mode >= count ? count - 1 : mode - 1;
                    else
                        mode = mode < 0 || mode >= count - 1 ? 0 : mode + 1;
                    if (modes[mode]) {
                        this->field_d4 = mode;
                        break;
                    }
                }
            } else if (this->field_d4 != this->field_d0) {
                this->field_d0 = this->field_d4;
                Func_779cc0(this->field_d4);
                Func_590350();
                this->m_DisplayTheMouse = 1;
                this->m_nCurrentScreenItem = 5;
                SaveSettings();
                ApplyVideoMode();
            }
            return true;
        case 0x39: {
            unsigned char target = gMenuPages[this->m_nCurrentScreen].rows[2].field_a;
            Func_587770(target);
            if (target == 0x1b) {
                RwD3D9ChangeMultiSamplingLevels(this->field_c4);
                Func_779cc0(this->field_d0);
            } else if (target == 0x24)
                gControls.Func_541470();
            SaveSettings();
            SwitchPage(gMenuPages[this->m_nCurrentScreen].rows[2].field_a);
            this->field_1b14 = 2;
            this->field_1ae8 = 300;
            return true;
        }
        case 0x3a:
            if (this->field_cc == 1) {
                this->field_cc = 0;
                g_bfc063 = 1;
            } else {
                this->field_cc = 1;
                g_bfc063 = 0;
            }
            SaveSettings();
            return true;
        case 0x3b:
            if (!this->field_cc) {
                g_cb92d2 = !g_cb92d2;
                SaveSettings();
            }
            return true;
        case 0x3c:
            if (!this->field_cc) {
                g_cb92d3 = !g_cb92d3;
                SaveSettings();
            }
            return true;
        case 0x3f:
            this->field_ac += lr;
            if ((signed char)this->field_ac < 0)
                this->field_ac = 2;
            if ((signed char)this->field_ac > 2)
                this->field_ac = 0;
            SaveSettings();
            return true;
        case 0x40:
            this->field_c1 = !this->field_c1;
            SaveSettings();
            return true;
        case 0x41:
            this->field_e4 = !this->field_e4;
            SaveSettings();
            return true;
    }
}

int FileGetSize(FILE* f); // 0x548980
// "New game": reads MPACK\MPACKn\MPACK.DAT (25 slots, "#id#name#") into the pack list at +0x15d;
// with packs, page 7 (choose), else the confirm page 6
// 0x5913b0
void CMenuMgr::Func_5913b0() {
    char buf[256];
    char any = 0;
    for (int i = 0; i < 0x19; i++)
        m_aSlots[i].used = 0;
    unsigned char n = 0;
    for (int i = 0; i < 0x19; i++) {
        SetUserFilesWorkDir();
        sprintf(gStatNameBuf, "MPACK//MPACK%d//MPACK.DAT", i);
        FILE* f = FileOpen(gStatNameBuf, "rb");
        if ((intptr_t)f <= 0)
            continue;
        any = 1;
        int size = FileGetSize(f);
        unsigned char len = 0;
        char id = 1;
        for (unsigned char k = 0; k < size; k++) {
            char c;
            FileRead(f, &c, 1);
            if (c == '#') {
                if (len) {
                    buf[len] = 0;
                    if (!id) {
                        strcpy(m_aSlots[n].name, buf);
                        n++;
                        id = 1;
                    } else {
                        m_aSlots[n].used = (unsigned char)atoi(buf);
                        id = 0;
                    }
                    len = 0;
                }
            } else if (c != '\n' && c != '\r')
                buf[len++] = c;
        }
        FileClose(f);
    }
    if (any) {
        SwitchPage(7);
        return;
    }
    SwitchPage(6);
    strncpy(gMenuPages[this->m_nCurrentScreen].rows[0].key, g_bffbe0 ? "FESZ_MR" : "FESZ_QR", 8);
}

int Func_637a10(int event, void* param); // 0x637a10

// Saves settings and posts the quit event after the confirmation screen.
// 0x5916e0
void CMenuMgr::Func_5916e0() {
    CRect screen;
    screen.left = 0.0f;
    screen.top = 0.0f;
    this->m_DisplayTheMouse = 0;
    screen.right = (float)gScreenW;
    screen.bottom = (float)gScreenH;
    DrawRect(screen, CRGBA(0, 0, 0, 255));
    SaveSettings();
    Func_637a10(0x1e, 0);
}

unsigned gBindingPromptTime_c35490; // 0xc35490
bool gBindingPromptVisible_c3548d; // 0xc3548d

// 0x591750
void CMenuMgr::Func_591750(int y) {
    int rows = 0;
    int spacing = 0;
    if (this->m_RedefiningControls == 0) {
        rows = this->field_cc == 0 ? 22 : 16;
        spacing = this->field_cc == 0 ? 15 : 11;
    } else if (this->m_RedefiningControls == 1) {
        rows = 25;
        spacing = 13;
    }

    int x = (int)ScaleX(240.0f);
    for (int action = 0; action < rows; ++action) {
        x = (int)ScaleX(240.0f);
        for (int rank = 1; rank <= 4; ++rank) {
            const char* label = gControls.BindingLabel(action, rank);
            if (label) {
                PrintString((float)x, ScaleY((float)y), label);
                x += (int)ScaleX(75.0f);
            }
        }
        if (action == this->m_nCurrentScreenItem && this->field_1b05) {
            if (gTime2 - gBindingPromptTime_c35490 > 150) {
                gBindingPromptVisible_c3548d = !gBindingPromptVisible_c3548d;
                gBindingPromptTime_c35490 = gTime2;
            }
            if (gBindingPromptVisible_c3548d) {
                FontSetColor(CRGBA(0, 0, 0, 255));
                PrintString((float)x, (float)y, gText.Get("FEC_QUE"));
                FontSetColor(CRGBA(0x4a, 0x5a, 0x6b, 255));
            }
        }
        y += spacing;
    }
    if (this->field_1ae4) {
        const char* note = gControls.Func_53d820(this->m_nCurrentScreenItem);
        if (note) {
            FontSetColor(CRGBA(200, 50, 50, 255));
            PrintString((float)x, ScaleY((float)(y + 10)), note);
        }
    }
}

// 0x591980
void CMenuMgr::Func_591980(int kind) {
    int action = this->field_1b08;
    bool cancel = false;
    bool reserved = false;
    int key = 0;
    int slot = kind;
    this->field_1ae4 = 0;
    if (kind == 0) {
        key = *this->m_pKeyPressedCode;
        switch (key) {
            case 1000:
                cancel = true;
                break;
            case 0:
            case 0x3e9:
            case 0x3ea:
            case 0x3eb:
            case 0x3f1:
            case 0x408:
            case 0x41c:
            case 0x41d:
            case 0x41e:
                reserved = true;
                break;
            default:
                int existing = gControls.BindingKey(action, 0);
                slot = existing != 0x420 && existing != key;
        }
    } else if (kind == 2) {
        key = this->field_1adc;
    } else if (kind == 3) {
        key = this->field_1ae0;
        this->field_1ae4 = gControls.Func_53d810(action) != 0;
    }
    AudioEngine.ReportFrontendAudioEvent(cancel || reserved ? 4 : 1, 0.0f, 1.0f);
    if (reserved || this->field_1ae4)
        return;
    if (!cancel && (this->field_1b07)) {
        for (int i = 0; i < 4; ++i)
            gControls.Func_53e3c0(action, i);
        this->field_1b07 = 0;
    }
    if (!cancel) {
        gControls.Func_53e3c0(action, slot);
        if (kind == 0) {
            gControls.RemoveBindingConflicts(action, key, 0);
            gControls.RemoveBindingConflicts(action, key, 1);
        } else {
            gControls.RemoveBindingConflicts(action, key, slot);
        }
        gControls.Func_53eaf0(action, key, slot);
    }
    this->field_1b07 = 0;
    this->m_pKeyPressedCode = 0;
    this->m_KeyPressedCode = -1;
    this->field_1b04 = 0, this->field_1b05 = 0;
    if (!cancel)
        SaveSettings();
}

unsigned gHelpTextFadeTime_c35494; // 0xc35494
void PrintStringFromBottom_738290(float x, float y, const char* s); // 0x738290

// Draws an explicit help label or the context-sensitive help text at the bottom of the page.
// 0x5920a0
void CMenuMgr::Func_5920a0(const char* key) {
    int alpha = 0xff;
    FontSetScale(ScaleX(0.4f), ScaleY(this->m_nCurrentScreen == 5 ? 0.5f : 0.6f));
    Font_736d30(2);
    Font_736ef0(2);
    Font_736e60(0);

    float bottomMargin = 10.0f;
    if (!key) {
        if (this->field_1b14 != 0 && this->field_1b14 != 1) {
            if (gTime2 - gHelpTextFadeTime_c35494 > 10) {
                this->field_1ae8 -= 2;
                gHelpTextFadeTime_c35494 = gTime2;
            }
            if (this->field_1ae8 < 1) {
                this->field_1b14 = 0;
                this->field_1ae8 = 300;
            }
            if (this->field_1ae8 < alpha)
                alpha = this->field_1ae8;
        }
        switch (this->field_1b14) {
            case 1: key = "FET_APP"; break;
            case 2: key = "FET_HRD"; break;
            case 3: key = "FET_RSO"; break;
            case 4: key = "FEA_SCF"; break;
            case 5: key = "FEA_SCS"; break;
            case 6: key = "FET_STS"; break;
            default:
                switch (gMenuPages[this->m_nCurrentScreen].rows[this->m_nCurrentScreenItem].action) {
                    case 2: key = "FEH_BPO"; break;
                    case 5:
                    case 7:
                    case 8:
                    case 9: key = "FEH_JMP"; break;
                    case 6: key = "FEH_SNC"; break;
                    case 0x38: key = "FET_MIG"; break;
                    default:
                        key = this->m_nCurrentScreen == 0 ? "FEH_SSA" : "FET_MIG";
                        if (this->m_nCurrentScreen == 5)
                            bottomMargin = 2.0f;
                        break;
                }
                break;
        }
    }

    FontSetColor(CRGBA(0xff, 0xff, 0xff, (unsigned char)alpha));
    const char* text = gText.Get(key);
    float y = (float)gScreenH - ScaleY(bottomMargin);
    PrintStringFromBottom_738290(ScaleX(610.0f), y, text);
}

// 0x592560
bool CMenuMgr::RedefineControl() {
    if (this->field_1b05) {
        if (this->field_1b04)
            this->field_1b04 = 0;
        else {
            this->m_pKeyPressedCode = Func_551ef0(this->m_pKeyPressedCode);
            this->field_1adc = 0;
            this->field_1ae0 = 0;
            CPad::GetPad(0);
            if (gMouseCur.lmb && !gMouseOld.lmb)
                this->field_1adc = 1;
            else if (CPad::GetPad(0), gMouseCur.rmb && !gMouseOld.rmb)
                this->field_1adc = 3;
            else if (CPad::GetPad(0), gMouseCur.mmb && !gMouseOld.mmb)
                this->field_1adc = 2;
            else if (CPad::GetPad(0)->Func_590230())
                this->field_1adc = 4;
            else if (CPad::GetPad(0)->Func_590250())
                this->field_1adc = 5;
            else if (CPad::GetPad(0)->Func_590270())
                this->field_1adc = 6;
            else if (CPad::GetPad(0)->Func_590290())
                this->field_1adc = 7;
            int joy = gControls.Func_53b320();
            this->field_1ae0 = joy;
            if (gPadValid && joy == 0xc) {
                this->m_pKeyPressedCode = 0;
                this->m_KeyPressedCode = -1;
                this->field_1b04 = 0, this->field_1b05 = 0;
                return false;
            }
            int kind; // sic: uninitialised when joy is 0
            if (joy)
                kind = 3;
            if (this->field_1adc)
                kind = 2;
            if (*this->m_pKeyPressedCode != 0x420)
                kind = 0;
            if (!this->m_controlsWaitingForKey) {
                this->m_pKeyPressedCode = 0;
                this->m_KeyPressedCode = -1;
                this->field_1b04 = 0, this->field_1b05 = 0;
            } else if ((this->field_1b06)) {
                AudioEngine.ReportFrontendAudioEvent(1, 0.0f, 1.0f);
                this->m_controlsWaitingForKey = 0;
                this->field_1b06 = 0;
                this->field_1b07 = 1;
            } else {
                if (*this->m_pKeyPressedCode != 0x420 || this->field_1adc || joy)
                    Func_591980(kind);
                this->field_1b11 = 1;
            }
        }
    }
    return this->field_e8 || this->m_pKeyPressedCode;
}

// 0x8b0318: row -> binding label, on foot (28 entries: loop bound 28 in the row code)
extern const int gFootBindingLabels_8b0318[28] = {0,  2,  3,  12, 13, 11, 10, 4,  5,  6,  7,  14, 15, 16,
                                                  22, 23, 24, 26, 27, 28, 29, 34, 36, 37, 38, 39, 42, 1};
// 0x8b0388: row -> binding label, in a vehicle (25 entries: the vehicle row count 25; the gap to 0x8b03ec is 25 * 4)
extern const int gVehicleBindingLabels_8b0388[25] = {0,  1,  4,  5,  6,  7,  8,  9,  16, 10, 17, 18, 19,
                                                     20, 21, 22, 25, 34, 35, 36, 37, 30, 31, 32, 33};
unsigned gControlsBlinkTime_c3549c; // 0xc3549c
bool gControlsBlink_c35498; // 0xc35498

// The menu's row labels use a separate order from the binding manager's actions.
static int BindingActionForRow(int label, bool vehicle, bool pad) {
    static const signed char footActions[] = {
        0, 1, 2, 3, 4, 5, 6, 7, -1, -1, 0x2f, 0x30, 0x31, 0x32,
        8, 9, 10, -1, -1, -1, -1, -1, 0xb, 0xc, 0xd, -1,
        0x2d, 0xf, 0x10, 0x11, -1, -1, -1, -1, 0xe, -1,
        0x20, 0x21, 0x33, 0x34, -1, -1, 0x2c};
    static const signed char vehicleActions[] = {
        0x12, 0x13, -1, -1, 0x18, 0x19, 0x14, 0x15, 0x16, 0x17, 0x2f,
        -1, -1, -1, -1, -1, 10, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0xb,
        -1, -1, 0x1f, -1, -1, -1, -1, 0x26, 0x27, 0x29, 0x28,
        0x24, 0x25, 0x22, 0x23, -1, -1, -1, -1, -1};
    if (!vehicle && !pad && (label == 0x24 || label == 0x25))
        return -1;
    return vehicle ? vehicleActions[label] : footActions[label];
}

// Draws the bindings, selection highlight and rebind prompt for the current control page.
// 0x592790
void CMenuMgr::Func_592790(unsigned short top, bool measureOnly) {
    bool vehicle = this->m_RedefiningControls == 1;
    bool pad = this->field_cc != 0;
    int rows = vehicle ? 25 : pad ? 16
                                  : 22;
    int spacing = vehicle ? 13 : pad ? 11
                                     : 15;
    const int* labels = vehicle ? gVehicleBindingLabels_8b0388 : gFootBindingLabels_8b0318;
    for (int row = 0; row < rows; ++row) {
        int action = BindingActionForRow(labels[row], vehicle, pad);
        bool selected = this->m_controlsSelectedRow == row;
        float y = (float)(int)ScaleY((float)(top + row * spacing));
        int x = (int)ScaleX(270.0f);
        FontSetColor(CRGBA(255, 255, 255, 255));
        if (selected && !measureOnly) {
            float highlightTop = ScaleY((float)(top + row * spacing + 1));
            float bottom = ScaleY((float)(top + row * spacing + 11));
            CRect highlight = {ScaleX(260.0f), bottom, gScreenW - ScaleX(20.0f), highlightTop};
            DrawRect(highlight, CRGBA(0xac, 0xcb, 0xf1, 255));
        }
        Font_736ef0(1);
        FontSetScale(ScaleX(0.3f), ScaleY(0.6f));
        Font_736d30(1);
        Font_736d70(gScreenW + ScaleX(100.0f));

        if (action < 0) {
            if (selected)
                Func_5920a0("FET_EIG");
            continue;
        }
        int count = 0;
        if (!selected || !(this->field_1b07)) {
            for (int rank = 1; rank <= 4; ++rank) {
                const char* label = gControls.BindingLabel(action, rank);
                if (label) {
                    if (!measureOnly)
                        PrintString((float)x, y, label);
                    x = (int)(x + ScaleX(75.0f));
                    ++count;
                }
            }
        }
        if (!count) {
            this->field_1ae5 = 0;
            if ((!selected || !this->field_1b05) && !measureOnly) {
                FontSetColor(CRGBA(200, 50, 50, 255));
                PrintString((float)x, y, gText.Get("FEC_UNB"));
            }
        }
        if (!selected)
            continue;
        this->field_1b08 = action;
        if (!this->field_1b05) {
            Func_5920a0("FET_CIG");
            this->m_controlsWaitingForKey = 0;
            this->field_1b06 = 0;
            continue;
        }
        if (gTime2 - gControlsBlinkTime_c3549c > 150) {
            gControlsBlink_c35498 = !gControlsBlink_c35498;
            gControlsBlinkTime_c3549c = gTime2;
        }
        if (gControlsBlink_c35498 && !measureOnly) {
            FontSetColor(CRGBA(0, 0, 0, 255));
            PrintString((float)x, y, gText.Get("FEC_QUE"));
        }
        Func_5920a0((this->field_1b06) ? "FET_CIG" : "FET_RIG");
        this->m_controlsWaitingForKey = 1;
    }
}

unsigned gBindingRepeatTime_c354a0; // 0xc354a0

// 0x592ff0
void CMenuMgr::Func_592ff0(char* enter, char* back) {
    if (this->field_1b05)
        return;
    int rows = this->m_RedefiningControls ? 25 : this->field_cc ? 16
                                                                                             : 22;
    CPad* pad = CPad::GetPad(0);
    if ((((gNewKeyState.extended[18] && !gOldKeyState.extended[18]) || (gNewKeyState.extended[33] && !gOldKeyState.extended[33])) &&(signed char)this->m_nSysMenu < 0) || (pad->field_20 && !pad->field_50)) {
        this->m_DisplayTheMouse = 0;
        *enter = 1;
    }
    if ((gNewKeyState.extended[30] && !gOldKeyState.extended[30]) &&!this->field_1b11) {
        this->field_1afc = 0x10;
        this->field_1b04 = 1, this->field_1b05 = 1;
        this->field_1b06 = 1;
        this->m_pKeyPressedCode = &this->m_KeyPressedCode;
    } else {
        this->field_1b11 = 0;
    }
    if (gTime2 - gBindingRepeatTime_c354a0 > 200) {
        memset(&this->m_keyRepeat, 0, sizeof(this->m_keyRepeat));
        this->field_1af0 = 0;
        gBindingRepeatTime_c354a0 = gTime2;
    }
    bool up = gNewKeyState.extended[7] || pad->StickUpJustPushed() || (pad->field_10 && !pad->m_OldDPadUp);
    bool down = gNewKeyState.extended[8] || pad->StickDownJustPushed() || (pad->field_12 && !pad->field_42);
    bool wheelUp = gMouseCur.wheelUp && !gMouseOld.wheelUp;
    bool wheelDown = gMouseCur.wheelDown && !gMouseOld.wheelDown;
    if (up || wheelUp) {
        this->m_DisplayTheMouse = !up;
        if (!this->m_keyRepeat.field_1aee) {
            this->m_keyRepeat.field_1aee = 1;
            gBindingRepeatTime_c354a0 = gTime2;
            this->m_controlsSelectedRow = this->m_controlsSelectedRow == 0 ? rows - 1 : this->m_controlsSelectedRow - 1;
        }
    } else {
        this->m_keyRepeat.field_1aee = 0;
    }
    if (down || wheelDown) {
        this->m_DisplayTheMouse = !down;
        if (!this->m_keyRepeat.field_1aef) {
            this->m_keyRepeat.field_1aef = 1;
            gBindingRepeatTime_c354a0 = gTime2;
            this->m_controlsSelectedRow = this->m_controlsSelectedRow == rows - 1 ? 0 : this->m_controlsSelectedRow + 1;
        }
    } else {
        this->m_keyRepeat.field_1aef = 0;
    }
    if ((gNewKeyState.extended[0] && !gOldKeyState.extended[0]) || (pad->field_1e && !pad->field_4e) || (pad->field_22 && !pad->field_52)) {
        this->m_DisplayTheMouse = 0;
        *back = 1;
    }
    if (gMouseCur.lmb && !gMouseOld.lmb) {
        if (this->field_1afc == 3)
            *back = 1;
        else if (this->field_1afc == 4) {
            AudioEngine.ReportFrontendAudioEvent(1, 0.0f, 1.0f);
            this->field_1afc = 5;
        }
    }
    if (*back) {
        if (!this->field_1ae5) {
            this->field_1ae6 = 3;
        } else {
            this->m_RedefiningControls = !this->m_RedefiningControls;
            Func_592790(69, true);
            if (!this->field_1ae5)
                this->field_1ae6 = this->m_RedefiningControls ? 2 : 1;
        }
    }
}

// 0x5933b0
void CMenuMgr::Func_5933b0() {
    const bool vehicle = this->m_RedefiningControls == 1;
    const bool pad = this->field_cc != 0;
    const char* labels[] = {
        "FEC_FIR", "FEC_FIA", "FEC_NWE", "FEC_PWE",
        vehicle ? "FEC_ACC" : "FEC_FOR", vehicle ? "FEC_BRA" : "FEC_BAC",
        "FEC_LEF", "FEC_RIG", "FEC_PLU", "FEC_PLD", vehicle ? "FEC_TSK" : "FEC_COY",
        "FEC_CON", "FEC_GPF", "FEC_GPB", "FEC_ZIN", "FEC_ZOT", "FEC_EEX", "FEC_RSC",
        "FEC_RSP", "FEC_RTS", "FEC_HRN", "FEC_SUB", "FEC_CMR", "FEC_JMP", "FEC_SPN",
        "FEC_HND", "FEC_TAR", "FEC_CRO", "FEC_ANS", "FEC_PDW", "FEC_TFL", "FEC_TFR",
        "FEC_TFU", "FEC_TFD", "FEC_LBA", "FEC_VML", "FEC_LOL", "FEC_LOR", "FEC_LDU",
        "FEC_LUD", 0, "FEC_CEN"};
    const int* order = vehicle ? gVehicleBindingLabels_8b0388 : gFootBindingLabels_8b0318;
    int rows = vehicle ? 25 : pad ? 16
                                  : 22;
    int spacing = vehicle ? 13 : pad ? 11
                                     : 15;
    int width = gScreenW;
    int height = gScreenH;
    Font_736d30(0);
    FontSetScale(ScaleX(0.9f), ScaleY(1.7f));
    Font_736e60(0);
    CRGBA colour(0, 0, 0, 0);
    FontSetColor(*gHudColours.GetRGBA(&colour, 3));
    Font_736ef0(2);
    PrintString(width - ScaleX(48.0f), ScaleY(11.0f),
                gText.Get(pad ? "FET_CCN" : "FET_SCN"));
    Font_736ef0(1);
    PrintString(ScaleX(48.0f), ScaleY(11.0f),
                gText.Get(vehicle ? "FET_CCR" : "FET_CFT"));

    float marginX = ScaleX(20.0f);
    float marginY = ScaleY(50.0f);
    CRect panel = {marginX, height - marginY, width - marginX, marginY};
    DrawRect(panel, CRGBA(0x31, 0x65, 0x94, 100));
    bool clickedBinding = false;
    for (int row = 0; row < rows; ++row) {
        float y = ScaleY((float)(69 + row * spacing));
        if (!this->field_1b05 && marginX < this->m_nMousePosX && this->m_nMousePosX < ScaleX(600.0f) && y < this->m_nMousePosY && this->m_nMousePosY < ScaleY((float)(69 + (row + 1) * spacing))) {
            this->field_1b00 = row;
            if (this->field_1af4 != this->m_nMousePosX || this->field_1af8 != this->m_nMousePosY)
                this->m_controlsSelectedRow = row;
            if (this->field_1afc == 5) {
                clickedBinding = true;
                if (row == this->m_controlsSelectedRow) {
                    this->field_1b04 = 1, this->field_1b05 = 1;
                    this->m_pKeyPressedCode = &this->m_KeyPressedCode;
                    clickedBinding = false;
                }
            }
            if (!clickedBinding)
                this->field_1afc = 0x10;
        }
        FontSetColor(CRGBA(0x4a, 0x5a, 0x6b, 255));
        FontSetScale(ScaleX(0.4f), ScaleY(0.6f));
        Font_736d30(2);
        Font_736d70(width + ScaleX(100.0f));
        PrintString(ScaleX(40.0f), y, gText.Get(labels[order[row]]));
    }

    Func_592790(69, false);
    const char* back = gText.Get("FEDS_TB");
    if (!this->field_1b05) {
        FontSetScale(ScaleX(0.7f), ScaleY(1.0f));
        float right = ScaleX(Func_737a70(back, true, false)) + ScaleX(35.0f);
        int x = this->m_nMousePosX, y = this->m_nMousePosY;
        if (ScaleX(15.0f) < x && x < right && height - ScaleY(33.0f) < y && y < height - ScaleY(10.0f))
            this->field_1afc = 3;
        else if (marginX < x && x < ScaleX(600.0f) && ScaleY(48.0f) < y && y < height - ScaleY(33.0f))
            this->field_1afc = 4;
        else
            this->field_1afc = 0x10;
    }
    Font_736d30(2);
    FontSetScale(ScaleX(0.7f), ScaleY(1.0f));
    Font_736ef0(1);
    Font_736e60(0);
    FontSetColor(CRGBA(0x4a, 0x5a, 0x6b, 255));
    PrintString(ScaleX(33.0f), height - ScaleY(38.0f), back);
}

// menu input: mouse hover over entries, then keys / pad / mouse into the five flags for 0x58f230
// 0x593ec0
void CMenuMgr::ProcessUserInput() {
    if (this->field_1ae7 || this->field_1ae6)
        return;
    char goBack = 0, enter = 0, up = 0, down = 0;
    if (!this->m_DisplayTheMouse && this->field_1af4 && this->field_1af8 && (this->field_1af4 != this->m_nMousePosX || this->field_1af8 != this->m_nMousePosY))
        this->m_DisplayTheMouse = 1;
    g_9409d1 = (char)this->m_nCurrentScreenItem;
    for (signed char i = 0; i < 12; i++) {
        unsigned char a = gMenuPages[this->m_nCurrentScreen].rows[i].action;
        if (!a || a == 1)
            continue;
        Func_737a70(gText.Get(gMenuPages[this->m_nCurrentScreen].rows[i].key), true, false);
        short y = gMenuPages[this->m_nCurrentScreen].rows[i].y;
        if (ScaleY((float)y) < (double)this->m_nMousePosY && (double)this->m_nMousePosY < ScaleY((float)(y + 0x1a))) {
            if (!(g_c354b0 & 1)) {
                g_c354b0 |= 1;
                g_c354ac = this->m_nCurrentScreen;
            }
            g_9409d0 = (char)this->field_1b00;
            this->field_1b00 = i;
            if (this->field_1af4 && this->field_1af8 && (this->field_1af4 != this->m_nMousePosX || this->field_1af8 != this->m_nMousePosY)) {
                this->m_nCurrentScreenItem = i;
                this->m_DisplayTheMouse = 1;
            }
            unsigned char b = gMenuPages[this->m_nCurrentScreen].rows[i].action;
            if (!(b == 0x1b || b == 0x1c || b == 0x1d || b == 0x3d || b == 0x3e))
                this->field_1afc = 2;
            break;
        }
        if (this->m_DisplayTheMouse) {
            this->field_1b00 = g_9409d1;
            this->m_nCurrentScreenItem = g_9409d1;
        }
    }
    if (this->m_DisplayTheMouse && g_9409d1 != this->m_nCurrentScreenItem) {
        if (gMenuPages[this->m_nCurrentScreen].rows[this->m_nCurrentScreenItem].action == 1) {
            this->field_1b00++;
            this->m_nCurrentScreenItem++;
        }
        AudioEngine.ReportFrontendAudioEvent(3, 0.0f, 1.0f);
    }
    this->field_1af8 = this->m_nMousePosY;
    this->field_1af4 = this->m_nMousePosX;
    this->m_nMousePosX = this->m_mouseXUnclamped;
    this->m_nMousePosY = this->m_mouseYUnclamped;
    if (this->m_mouseXUnclamped < 0)
        this->m_nMousePosX = 0;
    if (gScreenW < this->m_nMousePosX)
        this->m_nMousePosX = gScreenW;
    if (this->m_mouseYUnclamped < 0)
        this->m_nMousePosY = 0;
    if (gScreenH < this->m_nMousePosY)
        this->m_nMousePosY = gScreenH;
    char lr = 0;
    if (this->m_nCurrentScreen == 0x26) {
        if (!this->field_1ae6)
            Func_592ff0(&enter, &goBack);
    } else {
        if (Func_587ad0() > 1) {
            Func_58b040(&up, &down);
            if (Func_587540())
                down = 1, this->m_DisplayTheMouse = 0;
            else if (Func_5874d0())
                up = 1, this->m_DisplayTheMouse = 0;
        }
        if (this->m_nCurrentScreenItem == 0 && this->m_nCurrentScreen == 0x29) {
            CPad::GetPad(0);
            if ((((!gNewKeyState.extended[18] && gOldKeyState.extended[18]) ||
                  (!gNewKeyState.extended[33] && gOldKeyState.extended[33])) &&
                 (signed char)this->m_nSysMenu < 0) ||
                (!CPad::GetPad(0)->field_20 && CPad::GetPad(0)->field_50))
                enter = 1, this->m_DisplayTheMouse = 0;
        } else {
            CPad::GetPad(0);
            if ((((gNewKeyState.extended[18] && !gOldKeyState.extended[18]) ||
                  (gNewKeyState.extended[33] && !gOldKeyState.extended[33])) &&
                 (signed char)this->m_nSysMenu < 0) ||
                (CPad::GetPad(0)->field_20 && !CPad::GetPad(0)->field_50))
                enter = 1, this->m_DisplayTheMouse = 0;
        }
        CPad::GetPad(0);
        if (!gMouseCur.lmb && gMouseOld.lmb && this->field_1afc == 2) {
            if (this->m_nCurrentScreen == 5) {
                if (ScaleY(388.0f) < (double)this->m_nMousePosY)
                    enter = 1;
            } else if (this->m_DisplayTheMouse)
                enter = 1;
        }
        CPad::GetPad(0);
        if (gMouseCur.lmb) {
            int t = this->field_1afc;
            if (t == 6 || t == 8 || t == 10 || t == 12 || t == 14)
                Func_5870c0(1);
            else if (t == 7 || t == 9 || t == 11 || t == 13 || t == 15)
                Func_5870c0(-1);
        }
        CPad::GetPad(0);
        bool sound = false;
        if ((gMouseCur.lmb && !gMouseOld.lmb) ||
            (CPad::GetPad(0), gNewKeyState.extended[9] && !gOldKeyState.extended[9]) ||
            (CPad::GetPad(0), gNewKeyState.extended[10] && !gOldKeyState.extended[10]))
            sound = true;
        else {
            CPad* p = CPad::GetPad(0);
            if (p->field_14 && !p->field_44)
                sound = true;
            else if (CPad::GetPad(0)->Func_443d40() || CPad::GetPad(0)->StickLeftJustPushed() ||
                     CPad::GetPad(0)->StickRightJustPushed() || CPad::GetPad(0)->Func_590230() ||
                     CPad::GetPad(0)->Func_590250())
                sound = true;
        }
        if (sound) {
            switch (gMenuPages[this->m_nCurrentScreen].rows[this->m_nCurrentScreenItem].action) {
                case 0x1b:
                case 0x1c:
                case 0x3d:
                case 0x3e:
                    AudioEngine.ReportFrontendAudioEvent(1, 0.0f, 1.0f);
                    break;
                case 0x1d:
                    AudioEngine.ReportFrontendAudioEvent(5, 0.0f, 1.0f);
                    break;
            }
        }
        CPad* p = CPad::GetPad(0);
        if (((p->field_1e && !p->field_4e) ||
             (p = CPad::GetPad(0), p->field_22 && !p->field_52) ||
             (CPad::GetPad(0), gNewKeyState.extended[0] && !gOldKeyState.extended[0]))) {
            char pg = this->m_nCurrentScreen;
            if (pg != 0x22 && pg != 0x29 && pg != 0x10 && pg != 0x16 && pg != 0x12 && pg != 0x0e && pg != 0x2b) {
                this->m_DisplayTheMouse = 0;
                goBack = 1;
            }
        }
        if (down || up || enter)
            goBack = 0;
    }
    CPad::GetPad(0);
    bool left = false;
    if (!gNewKeyState.extended[9]) {
        CPad::GetPad(0);
        CPad::GetPad(0);
        if (CPad::GetPad(0)->Func_550650() < 0 || CPad::GetPad(0)->field_14)
            left = true;
        else {
            CPad::GetPad(0);
            if (gNewKeyState.extended[10] || (CPad::GetPad(0), CPad::GetPad(0)->Func_550650() > 0) ||
                CPad::GetPad(0)->field_16) {
                if (200 < gTime2 - g_c354a8) {
                    if (IsSliderAction_593ec0(gMenuPages[this->m_nCurrentScreen].rows[this->m_nCurrentScreenItem].action))
                        lr = 1;
                    g_c354a8 = gTime2;
                }
            }
        }
    } else
        left = true;
    if (left && 200 < gTime2 - g_c354a4) {
        if (IsSliderAction_593ec0(gMenuPages[this->m_nCurrentScreen].rows[this->m_nCurrentScreenItem].action))
            lr = -1;
        g_c354a4 = gTime2;
    }
    CPad::GetPad(0);
    char wheel = 0;
    if (!gMouseCur.wheelUp || gMouseOld.wheelUp) {
        CPad::GetPad(0);
        if (gMouseCur.wheelDown && !gMouseOld.wheelDown && this->m_nCurrentScreen != 5)
            wheel = -1, lr = -1;
    } else if (this->m_nCurrentScreen != 5)
        wheel = 1, lr = 1;
    if (Func_587620()) {
        this->m_DisplayTheMouse = 0;
        lr = 1;
    } else if (Func_5875b0()) {
        this->m_DisplayTheMouse = 0;
        lr = -1;
    } else if (!lr && !wheel)
        goto done;
    {
        char pg = this->m_nCurrentScreen;
        if (pg == 3 || pg == 0x1a || pg == 4 || pg == 0x1b || pg == 0x24 || pg == 0x27) {
            switch (gMenuPages[pg].rows[this->m_nCurrentScreenItem].action) {
                case 2:
                case 5:
                case 7:
                case 8:
                case 9:
                case 0x1b:
                case 0x1c:
                case 0x1d:
                case 0x20:
                case 0x39:
                case 0x3d:
                case 0x3e:
                    break;
                default:
                    AudioEngine.ReportFrontendAudioEvent(1, 0.0f, 1.0f);
            }
        }
    }
done:
    Func_58f230(down, up, enter, goBack, lr);
}

// Resets the block of globals around 0xc35500 (the same family as 0x594b00) and copies two fields
// of the current player record (+0xe4, +0xbc).
void RemoveTxdSlot(int slot);                    // 0x766310

// 0x5948b0
void FreeHudSprites_54b() {
    for (int i = 0; i < 6; ++i)
        gFistSprite[i].DeleteTexture();
    RemoveTxdSlot(FindTxdSlot("hud"));
}


// 0x5948e0
void Func_5948e0() {
    gHudOn = 0x1;
    gB_c35529 = 0x1;
    g_c35a60 = 0;
    gHudZoneNameNext = 0;
    g_c362f8_596 = 0;
    g_c35a58 = 0;
    memset(gArr_c355a8, 0, 0x190);
    memset(gArr_c35738, 0, 0x190);
    memset(gArr_c358c8, 0, 0x190);
    g_c35590 = 0.0f;
    gHelpLines = 1.0f;
    g_9409e8 = 200.0f;
    gHelpTime = 0;
    gHelpFade = 0;
    gHelpState = 0;
    gField_c35596 = 0;
    gW_c35598 = 0;
    gW_c35594 = 0x3e8;
    gField_c3552b = 0;
    g_c35588 = 0;
    gVehNameLast_c35584 = 0;
    gField_c35574 = 0;
    gVehNameTime = 0;
    gVehNameFade = 0;
    gVehNameState = 0;
    memset(gArr_c36168, 0, 0x190);
    memset(g_c35de8, 0, 0x380); // all 7 entries
    gHelpYOff = 150.0f;
    gArr_c3550c[0] = 0.0f;
    gF_c354cc = 0.0f;
    gArr_c3550c[1] = 0.0f;
    gArr_c3550c[2] = 0.0f;
    gArr_c3550c[3] = 0.0f;
    gArr_c3550c[4] = 0.0f;
    gArr_c3550c[5] = 0.0f;
    gArr_c3550c[6] = 0.0f;
    memset(gTimerFlash_c354bc, 0, sizeof(gTimerFlash_c354bc));
    gCounterOn_c354c4[0] = 0;
    gCounterOn_c354c4[1] = 0;
    gCounterOn_c354c4[2] = 0;
    gCounterOn_c354c4[3] = 0;
    gB_c354ba = 0;
    gW_c354b8 = 0;
    g_c35528 = 0;
    g_c354d3 = 0;
    g_c354d2_9b9 = 0;
    g_c354bb = 0;
    g_c36304 = 0;
    gW_c354d0 = 0;
    gFlashItem = -1;
    CPlayerInfo* rec = &gPlayerInfos[gPlayerIndex];
    g_c354c8 = 0.0f;
    g_c35570 = rec->m_nLastTimeEnergyLost;
    g_c3556c = 0;
    g_c35568 = 0;
    g_c3555c = 0;
    g_c35558 = 0;
    gD_c35550 = 0;
    gD_c3554c = 0;
    gD_c35548 = 0;
    g_c35540 = 0;
    g_c3553c = 0;
    g_c35538 = 0;
    gBreathBarDueTime = 0;
    g_c35564 = 0x5;
    g_c35560 = rec->m_nDisplayMoney;
    g_c35554 = 0x5;
    gD_c35544 = 0x5;
    g_c35534 = 0x5;
    gD_c35530 = 0x1;
}

// Resets a block of globals; per slot i < 7 with value 0.0 at 0xc3550c, clears its 0x80 bytes
// (slots 1 and 4 kept when keep is set).
// 0x594b00
void Func_594b00(bool keep) {
    g_c35a60 = 0;
    gHudZoneNameNext = 0;
    g_c35a58 = 0;
    memset(gArr_c355a8, 0, 0x190);
    memset(gArr_c35738, 0, 0x190);
    memset(gArr_c358c8, 0, 0x190);
    g_c35590 = 0.0f;
    gHelpLines = 1.0f;
    gHelpTime = 0;
    gHelpFade = 0;
    gHelpState = 0;
    gField_c35596 = 0;
    gW_c35598 = 0;
    gW_c35594 = 1000;
    gField_c3552b = 0;
    g_c35588 = 0;
    gField_c35574 = 0;
    gVehNameTime = 0;
    gVehNameFade = 0;
    gVehNameState = 0;
    memset(gArr_c36168, 0, 0x190);
    for (int i = 0; i < 7; i++) {
        if (gArr_c3550c[i] == 0.0f && (!keep || (i != 1 && i != 4)))
            memset(g_c35de8[i], 0, 0x80);
    }
}

// 0x594c10
char Func_594c10() { return gHelpState != 0; }

// a HUD row's y: moved up by `rows` (448-line units) while the player's max health is below 101 (no
// longer health bar row)
// 0x594c20
float Func_594c20(unsigned char player, float y, char rows) {
    float r = y;
    if ((unsigned char)gPlayerInfos[player].m_nMaxHealth < 101.0)
        r = y - SH / 448.0 * rows;
    return r;
}

extern int g_c35a58;     // 0xc35a58
// 0x594c80
void Func_594c80(const char* v, int force) {
    if ((char)force || (!gCurrArea && !g_c35a58))
        gHudZoneNameNext = v;
}

extern char g_bd6f3d;                                                                             // 0xbd6f3d
extern int gHelpState;                                                                            // 0xc3559c (permanent)
extern float g_c35590;                                                                            // 0xc35590
void GxtStrncpy(char* dst, const char* src, unsigned short n);                                    // 0x6cb690 (copies at most n)
void ExpandKeyTokens(char* s);                                                                    // 0x6cbc50
bool GxtStrncmp(const char* a, const char* b, unsigned short n);                                  // 0x6cb700
void AddToBrief(const char* text, int n1, int n2, int n3, int n4, int n5, int n6, const char* s); // 0x6cb890
// a help box text (not during cutscenes and similar): unless the same permanent text is up, the box
// restarts with it (quick, permanent; optionally also added to the brief list via 0x6cb890)
// 0x594860
int Func_594860(int value) { return (unsigned)value - 10 <= 5; }

// 0x594cb0
void SetHelpMessage(const char* text, char quick, bool permanent, bool addToBrief) {
    if (g_c35de8[4][0] || gMsg[0] || gReplayMode == 1 || g_bd6f3d)
        return;
    memset(gArr_c355a8, 0, 400);
    memset(gArr_c35738, 0, 400);
    memset(gArr_c358c8, 0, 400);
    GxtStrncpy(gArr_c358c8, text, 400);
    ExpandKeyTokens(gArr_c358c8);
    if (gHelpState && GxtStrncmp(gArr_c358c8, gArr_c355a8, 400))
        return;
    memset(gArr_c35738, 0, 400);
    if (!text) {
        gArr_c358c8[0] = 0;
        gArr_c355a8[0] = 0;
    }
    if (permanent) {
        gHelpState = 1;
        GxtStrncpy(gArr_c355a8, gArr_c358c8, 400);
        GxtStrncpy(gArr_c35738, gArr_c358c8, 400);
    } else
        gHelpState = 0;
    if (addToBrief)
        AddToBrief(text, -1, -1, -1, -1, -1, -1, 0);
    g_c35590 = 0.0f;
    gField_c3552b = permanent;
    gField_c35596 = quick;
    gW_c35598 = 0;
    gW_c35594 = 1000;
}

// 0x595080
void Func_595080(const char* a0) { g_c35588 = a0; }

// 0x595090
void SetHelpMessage_595090(const char* s) {
    unsigned short i = 0;
    if (s) {
        while (i < 400) {
            char c = s[i];
            if (!c)
                break;
            gArr_c36168[i] = c;
            i++;
        }
    } else {
        gArr_c36168[0] = 0;
    }
    gArr_c36168[i] = 0;
}

char g_c35a68_595[0x380]; // 0xc35a68 (parallel to 0xc35de8: 7 slots of 0x80)
extern float g_c354c8;            // 0xc354c8
extern short g_c36304;            // 0xc36304
// text into a free slot (5: also 0xc35ce8 / 0xc36068, restarting 0xc354c8 when it changed; other
// slots clear the source's first character)
// 0x5950f0
void SetBigMessage(char* text, unsigned short slot) {
    if (gArr_c3550c[slot] != 0.0f)
        return;
    unsigned short i = 0;
    if (slot == 5) {
        for (; i < 0x80 && text[i]; i++) {
            if (text[i] != g_c35a68_595[5 * 0x80 + i]) {
                g_c354c8 = 0.0f;
                g_c36304 = 0;
            }
            g_c35de8[5][i] = text[i];
            g_c35a68_595[5 * 0x80 + i] = text[i];
        }
    } else {
        for (; i < 0x80 && text[i]; i++)
            g_c35de8[slot][i] = text[i];
        text[0] = 0;
    }
    g_c35de8[slot][i] = 0;
    (&g_c35a68_595[0])[slot * 0x80 + i] = 0;
}

// 0x5951b0
void Func_5951b0() {
    gArr_c3550c[2] = 0.0f;
    g_c35de8[2][0] = 0;
    gArr_c3550c[0] = 0.0f;
    g_c35de8[0][0] = 0;
}

extern short gFlashItem;                  // 0xc36300 (the HUD item flashing: 3 armour, 4 health)
float GetStatModifier(int which); // 0x570260
// the armour bar (flashing while it is the flashing HUD item), shown above 1 armour
// 0x5951d0
void Func_5951d0(int player, int x, int y) {
    if ((gFlashItem != 3 || (gFrameCounter & 8)) &&
        gPlayerInfos[player].m_ped->m_fArmour > 1.0f) {
        CRGBA c;
        DrawBarChart((float)x, (float)y, (unsigned short)(SW / 640.0 * 62.0), (unsigned char)(SH / 448.0 * 9.0),
                         (float)(gPlayerInfos[player].m_ped->m_fArmour /
                                 (unsigned char)gPlayerInfos[player].m_nMaxArmour * 100.0),
                         0, 0, 1, *gHudColours.GetRGBA(&c, 4), CRGBA(0, 0, 0, 0));
    }
}

// the health bar: its width grows with the max health stat (stat modifier 10); flashing below 10 health or
// while it is the flashing HUD item
// 0x595410
void Func_595410(int player, int x, int y) {
    unsigned char frame = (unsigned char)gFrameCounter;
    if (gFlashItem != 4 || (frame & 8)) {
        if ((short)gPlayerInfos[player].m_ped->m_fHealth >= 10 || (frame & 8)) {
            CRGBA c;
            unsigned short w = (unsigned short)(SW / 640.0 * 109.0 * (unsigned char)gPlayerInfos[player].m_nMaxHealth /
                                                GetStatModifier(10));
            float progress = gPlayerInfos[player].m_ped->m_fHealth * 100.0 /
                             (unsigned char)gPlayerInfos[player].m_nMaxHealth;
            DrawBarChart(SW / 640.0 * 109.0 - w + x, (float)y, w, (unsigned char)(SH / 448.0 * 9.0), progress, 0, 0,
                             1, *gHudColours.GetRGBA(&c, 0), CRGBA(0, 0, 0, 0));
        }
    }
}

#define WSLOT_595(p) (&(p)->m_weapons[(p)->m_currentWeaponSlot])
struct CWeaponInfo;
extern char gStatNameBuf[356];                               // 0xbfe9b0
// the ammo count under the weapon icon: "total-clip" for weapons with a clip of 2-999 (tenths for the
// flamethrower), else the total; shown below 9999 unless a frenzy (0x43fa60) is on, not for melee, thrown or
// single-shot weapons
// 0x595580
void Func_595580(CPed* ped, int x, int y, float alpha) {
    int type = WSLOT_595(ped)->type;
    int clipSize = (GetWeaponInfo_7771e0(type, ped->GetCurrentWeaponSkill()))->clipSize;
    int total = WSLOT_595(ped)->total;
    if (clipSize >= 2 && clipSize < 1000) {
        if (WSLOT_595(ped)->type == 0x25) {
            int clip = WSLOT_595(ped)->inClip;
            int n = (total - clip) / 10;
            sprintf(gStatNameBuf, "%d-%d", n > 9999 ? 9999 : n, clip / 10);
        } else {
            int clip = WSLOT_595(ped)->inClip;
            int n = total - clip;
            if (n > 9999)
                n = 9999;
            sprintf(gStatNameBuf, "%d-%d", n, clip);
        }
    } else {
        sprintf(gStatNameBuf, "%d", total);
    }
    GxtStrcpy(gStatNameBuf, gGxtBuf);
    Font_736e90(0, 0);
    FontSetScale(SW / 640.0 * 0.30000001192092896, SH / 448.0 * 0.699999988079071);
    Font_736ef0(0);
    Font_736d80(SW / 640.0 * 640.0);
    Font_736e80(1);
    Font_736e60(1);
    Font_736db0(CRGBA(0, 0, 0, 0xff));
    Font_736d30(1);
    float left = total - WSLOT_595(ped)->inClip;
    if (left <= 9999.0 && left != 9999.0f && !CDarkel::FrenzyOnGoing()) {
        int t = WSLOT_595(ped)->type;
        if (t != 0 && t != 0x28 && (unsigned)(t - 10) > 5 && t != 0x2e && GetWeaponInfo_7771e0(t, 1)->fireType != 5 &&
            (GetWeaponInfo_7771e0(WSLOT_595(ped)->type, 1))->slot > 1) {
            CRGBA c;
            FontSetColor(*gHudColours.GetRGB(&c, 3, (unsigned char)alpha));
            PrintString((float)x, (float)y, gGxtBuf);
        }
    }
    Font_736e60(0);
}

extern char g_d16229;                   // 0xd16229
extern char g_bd6f3e;                   // 0xbd6f3e
extern char g_abb8eb;                   // 0xabb8eb
void Func_596e00();                     // 0x596e00
void Func_5985a0(int a);                // 0x5985a0
void Func_598790();                     // 0x598790
void Func_5998d0();                     // 0x5998d0
void Func_5992a0(int a);                // 0x5992a0
const char* gDisplayedName; // 0xc35a64 name being shown
extern int g_c35a58;                    // 0xc35a58: state 0 off, 1 hold, 2 fade in, 3 fade out, 4 fade to next
int gNameFade; // 0xc35a5c fade (0..1000)
extern int g_c35a60;                    // 0xc35a60: time shown (ms)
char g_abbe20; // 0xabbe20
extern int g_9e22a4;                    // 0x9e22a4
extern int gVehNameState;               // 0xc35578
extern int gScreenH;                    // 0xca3db4
unsigned Func_41cbe0();        // 0x41cbe0: frame time (ms)
void Func_736c90(float a);              // 0x736c90

void Func_5a3fb0();                 // 0x5a3fb0: radar map
void Func_5a59f0();                 // 0x5a59f0: radar blips
static CVector* EntPos_5966(CPlaceable* e) {
    return e->m_matrix ? &e->m_matrix->pos : e->m_placement.GetPos();
}
#define VEH_5966 (FindPlayerVehicle(-1, false))
// the radar: map (0x5a3fb0); in a plane (+0x594 4, not model 0x21b) the horizon quad turned by its roll;
// in a plane or heli (or with weapon 0x2e) the altimeter bar (z / 200, above 200 z / 950); the four
// black disc quarters; then the blips (0x5a59f0)
// 0x5966f0
void Func_5966f0() {
    if (g_9e22a4 == 1 || g_9e22a4 == 2 || gMenu.field_24 == 2 || (gFlashItem == 8 && !(gFrameCounter & 8)))
        return;
    RwRenderStateSet(9, 2);
    RwRenderStateSet(7, 1);
    Func_5a3fb0();
    if (gMenu.field_24 != 1) {
        if (VEH_5966 && VEH_5966->m_nVehicleSubType == 4 && VEH_5966->m_modelIndex != 0x21b) {
            CMatrix* m1 = VEH_5966->m_matrix;
            CMatrix* m2 = VEH_5966->m_matrix;
            float t = (float)atan2(-m2->right.z, m1->at.z);
            float ang = -t;
            ang = (float)(ang - QUARTER_PI);
            double w = gScreenW / 640.0;
            double rx = w * 94.0 - w * 18.0;
            double cx = w * 50.0 + w * 94.0 * 0.5;
            float fh = (float)gScreenH;
            double h = fh / 448.0;
            double ry = h * 76.0 - h * 18.0;
            double cy = fh - h * 104.0 + h * 76.0 * 0.5;
            float c[4][2];
            for (int i = 0; i < 4; i++) {
                float a = (float)(i * HALF_PI + ang);
                float s = (float)cos(a);
                float k = (float)sin(a);
                c[i][0] = (float)((s + k * 0.0f) * rx + cx);
                c[i][1] = (float)((k - s * 0.0f) * ry + cy);
            }
            gFistSprite[4].Func_7580c0(c[1][0], c[1][1], c[0][0], c[0][1], c[2][0], c[2][1], c[3][0], c[3][1],
                                     CRGBA(0xff, 0xff, 0xff, 0xff));
        }
        if (VEH_5966 && (VEH_5966->m_nVehicleSubType == 4 || VEH_5966->m_nVehicleSubType == 3) &&
                VEH_5966->m_modelIndex != 0x21b ||
            FindPlayerPed(-1)->m_weapons[FindPlayerPed(-1)->m_currentWeaponSlot].type == 0x2e) {
            double w = gScreenW / 640.0;
            double h = gScreenH / 448.0;
            CRect r;
            r.left = (float)(w * 50.0 - w * 20.0);
            r.top = (float)(gScreenH - h * 104.0);
            r.right = (float)(w * 50.0 - w * 10.0);
            r.bottom = (float)(gScreenH - h * 104.0 + h * 76.0);
            DrawRect(r, CRGBA(10, 10, 10, 100));
            CVector* p = VEH_5966 ? EntPos_5966(VEH_5966) : EntPos_5966(FindPlayerPed(-1));
            float z = p->z;
            float bar;
            if (z <= 200.0)
                bar = (float)(z / 200.0 * (gScreenH / 448.0 * 76.0));
            else
                bar = (float)(z / 950.0 * (gScreenH / 448.0 * 76.0));
            RwRenderStateSet(1, 0);
            float fh = (float)gScreenH;
            float full = (float)(fh / 448.0 * 76.0);
            float b1 = bar <= full ? bar : full; // the original clamps twice
            float b2 = full < bar ? full : bar;
            double h2 = fh / 448.0;
            double y0 = fh - h2 * 104.0 + h2 * 76.0;
            double w2 = gScreenW / 640.0;
            r.left = (float)(w2 * 50.0 - w2 * 25.0);
            r.top = (float)(y0 - b2);
            r.right = (float)(w2 * 50.0 - 5.0);
            r.bottom = (float)(y0 - b1 + 2.0);
            DrawRect(r, CRGBA(200, 200, 200, 200));
        }
        // the quarters: top left, top right (mirrored), bottom left, bottom right (flipped)
        double w = gScreenW / 640.0;
        double h = gScreenH / 448.0;
        double y0 = gScreenH - h * 104.0;
        CRect r;
        r.left = (float)(w * 50.0 - w * 4.0);
        r.top = (float)(y0 - h * 4.0);
        r.right = (float)(w * 50.0 + w * 94.0 * 0.5);
        r.bottom = (float)(y0 + h * 76.0 * 0.5);
        gFistSprite[3].Func_757ee0(r, CRGBA(0, 0, 0, 0xff));
        r.left = (float)(w * 50.0 + w * 4.0 + w * 94.0);
        r.top = (float)(y0 - h * 4.0);
        r.right = (float)(w * 50.0 + w * 94.0 * 0.5);
        r.bottom = (float)(y0 + h * 76.0 * 0.5);
        gFistSprite[3].Func_757ee0(r, CRGBA(0, 0, 0, 0xff));
        r.left = (float)(w * 50.0 - w * 4.0);
        r.top = (float)(h * 4.0 + y0 + h * 76.0);
        r.right = (float)(w * 50.0 + w * 94.0 * 0.5);
        r.bottom = (float)(y0 + h * 76.0 * 0.5);
        gFistSprite[3].Func_757ee0(r, CRGBA(0, 0, 0, 0xff));
        r.left = (float)(w * 50.0 + w * 4.0 + w * 94.0);
        r.top = (float)(h * 4.0 + y0 + h * 76.0);
        r.right = (float)(w * 50.0 + w * 94.0 * 0.5);
        r.bottom = (float)(y0 + h * 76.0 * 0.5);
        gFistSprite[3].Func_757ee0(r, CRGBA(0, 0, 0, 0xff));
    }
    Func_5a59f0();
}
#undef VEH_5966

// zone name on the HUD: fades in, holds 3 s, fades out (or into the next name)
// 0x596e00
void Func_596e00() {
    if (!gHudZoneNameNext)
        return;
    if (gHudZoneNameNext != g_c362f8_596) {
        switch (g_c35a58) {
            case 0:
                if ((!g_abbe21[3] && g_abbe20) || g_9e22a4 == 1 || g_9e22a4 == 2) {
                    g_c35a58 = 2;
                    g_c35a60 = 0;
                    gNameFade = 0;
                    gDisplayedName = gHudZoneNameNext;
                    if (gVehNameState == 1 || gVehNameState == 2)
                        gVehNameState = 3;
                }
                break;
            case 1:
            case 2:
            case 3:
                g_c35a58 = 4;
                // fall through
            case 4:
                g_c35a60 = 0;
        }
        g_c362f8_596 = gHudZoneNameNext;
    }
    const char* next = g_c362f8_596;
    float alpha = 255.0f;
    if (!g_c35a58)
        return;
    switch (g_c35a58) {
        case 1:
            gNameFade = 1000;
            if ((float)g_c35a60 > 3000.0f) {
                g_c35a58 = 3;
                gNameFade = 1000;
            }
            goto draw;
        case 2:
            if (!gCamera.GetFading() && gCamera.GetScreenFadeStatus() != 2)
                gNameFade += Func_41cbe0();
            if ((double)gNameFade > 1000.0) {
                gNameFade = 1000;
                g_c35a58 = 1;
            }
            if (gCamera.GetScreenFadeStatus() == 2) {
                g_c35a58 = 3;
                gNameFade = 1000;
                goto draw;
            }
            break;
        case 3:
            if (!gCamera.GetFading() && gCamera.GetScreenFadeStatus() != 2)
                gNameFade -= Func_41cbe0();
            if ((float)gNameFade < 0.0f) {
                gNameFade = 0;
                g_c35a58 = 0;
            }
            if (gCamera.GetScreenFadeStatus() == 2) {
                gNameFade = 1000;
                goto draw;
            }
            break;
        case 4:
            gNameFade -= Func_41cbe0();
            if ((float)gNameFade < 0.0f) {
                gNameFade = 0;
                g_c35a58 = 2;
                gDisplayedName = next;
            }
            break;
        default:
            goto draw;
    }
    alpha = (float)gNameFade / (float)1000.0 * (float)255.0;
draw:
    if (gArr_c36168[0] || gArr_c3550c[1] != 0.0f || gArr_c3550c[2] != 0.0f) {
        g_c35a58 = 3;
        return;
    }
    g_c35a60 += Func_41cbe0();
    Font_736e80(1);
    Font_736e90(0, 0);
    Func_736c20((float)SW / (float)640.0 * (float)1.2, (float)gScreenH / (float)448.0 * (float)1.9);
    Font_736e60(2);
    Font_736ef0(2);
    Font_736d90((float)SW / (float)640.0 * (float)180.0);
    int a = (int)alpha;
    Font_736db0(CRGBA(0, 0, 0, (unsigned char)a));
    Font_736d30(0);
    CRGBA c(0, 0, 0, 0);
    if (!g_9e2630 || !gCurrentZoneInfo || !gCurrentZoneInfo->ZoneColor[0] || !gCurrentZoneInfo->ZoneColor[1] || !gCurrentZoneInfo->ZoneColor[2])
        c = *gHudColours.GetRGB(&c, 3, (unsigned char)a);
    else
        c = CRGBA(gCurrentZoneInfo->ZoneColor[0], gCurrentZoneInfo->ZoneColor[1], gCurrentZoneInfo->ZoneColor[2], (unsigned char)a);
    FontSetColor(c);
    float ky = (float)gScreenH / (float)448.0;
    PrintStringFromBottom_738290((float)SW - (float)SW / (float)640.0 * (float)32.0,
                                 ky * (float)76.0 + ((float)gScreenH - ky * (float)104.0), gDisplayedName);
    Func_736c90(0.0f);
}

extern int gVehNameState;               // 0xc35578: 0 off, 1 hold, 2 fade in, 3 fade out, 4 fade to next
extern int gVehNameFade;                // 0xc3557c (0..1000)
extern int gVehNameTime;                // 0xc35580: time shown (ms)
extern float gTimeStep;                // 0xc0fd50
// the vehicle name on the HUD (bottom right): fades in, holds 3 s, fades out (or into the next name)
// 0x597240
void Func_597240() {
    const char* req = g_c35588;
    if (!req) {
        gVehNameState = 0;
        gVehNameTime = 0;
        gVehNameFade = 0;
        gVehNameLast_c35584 = 0;
        return;
    }
    if (req != gVehNameLast_c35584) {
        if (gVehNameState) {
            if ((unsigned)(gVehNameState - 1) <= 3) {
                gVehNameState = 4;
                gVehNameTime = 0;
            }
        } else {
            gVehNameState = 2;
            gVehNameTime = 0;
            gVehNameFade = 0;
            gField_c35574 = req;
            if (g_c35a58 == 1 || g_c35a58 == 2)
                g_c35a58 = 3;
        }
        gVehNameLast_c35584 = req;
    }
    if (!gVehNameState)
        return;
    float alpha;
    switch (gVehNameState) {
        case 1:
            if ((float)gVehNameTime > 3000.0f) {
                gVehNameState = 3;
                gVehNameFade = 1000;
            }
            alpha = 255.0f;
            break;
        case 2:
            gVehNameFade += Func_41cbe0();
            if (1000.0 < (float)gVehNameFade) {
                gVehNameFade = 1000;
                gVehNameState = 1;
            }
            alpha = (float)(gVehNameFade / 1000.0 * 255.0);
            break;
        case 3:
            gVehNameFade -= Func_41cbe0();
            if (gVehNameFade < 0) {
                gVehNameState = 0;
                gVehNameFade = 0;
            }
            alpha = (float)(gVehNameFade / 1000.0 * 255.0);
            break;
        case 4:
            gVehNameFade -= Func_41cbe0();
            if (gVehNameFade < 0) {
                gVehNameTime = 0;
                gVehNameState = 2;
                gField_c35574 = gVehNameLast_c35584;
                gVehNameFade = 0;
            }
            alpha = (float)(gVehNameFade / 1000.0 * 255.0);
            break;
        default:
            alpha = 255.0f;
            break;
    }
    if (gArr_c36168[0])
        return;
    gVehNameTime += (int)(__int64)(gTimeStep / 50.0 * 1000.0);
    Font_736e80(1);
    Font_736e90(0, 0);
    Func_736c20((float)(SW / 640.0), (float)(gScreenH / 448.0 * 1.5));
    Font_736ef0(2);
    Font_736d90(0.0f);
    Font_736d30(2);
    Font_736e60(2);
    unsigned char a = (unsigned char)(int)alpha;
    CRGBA c(0, 0, 0, 0);
    FontSetColor(*gHudColours.GetRGB(&c, 1, a));
    Font_736db0(CRGBA(0, 0, 0, a));
    if (g_abbe20)
        PrintString((float)(SW - SW / 640.0 * 32.0), (float)(gScreenH - gScreenH / 448.0 * 104.0),
                    gField_c35574);
    Func_736c90(0.0f);
}

float Func_594c20(unsigned char player, float y, char a); // 0x594c20
// the on-screen timer and counters (0xc0fd80), right aligned under the money; flashing for 50 frames when they
// start (or a counter flashes); a counter of type 1 is a bar
// 0x597560
void Func_597560() {
    COnscreenTimer* t = &gOnscreenTimer;
    if (g_c35de8[4][0] && !g_c354d3)
        return;
    if (gMsg[0])
        return;
    double h448 = gScreenH / 448.0;
    unsigned char pl = gPlayerIndex;
    float timerY = Func_594c20(1, Func_594c20(pl, (float)(h448 * 148.0), 12), 12);
    float counterY = Func_594c20(1, Func_594c20(pl, (float)(h448 * 20.0 + h448 * 148.0), 12), 12);
    if (gPlayerInfos[1].m_ped) {
        timerY = (float)(timerY + h448 * 72.0);
        counterY = (float)(counterY + h448 * 72.0);
    }
    Font_736e80(1);
    Font_736e90(0, 0);
    FontSetScale((float)(SW / 640.0 * 0.5), (float)(gScreenH / 448.0));
    Font_736ef0(2);
    Font_736d90(0.0f);
    Font_736d30(2);
    Font_736d70((float)(SW / 640.0 * 640.0));
    Font_736e60(2);
    Font_736db0(CRGBA(0, 0, 0, 0xff));
    char shown = t->m_Clock.m_bEnabled;
    if (gPlayerInfos[1].m_ped && !shown)
        gB_c354ba = 0;
    for (int i = 0; i < 4; i++)
        if (!t->m_aCounters[i].m_bEnabled)
            gCounterOn_c354c4[i] = 0;
    if (t->m_bDisplay != 1)
        return;
    unsigned short buf[0x80];
    if (shown == 1) {
        if (!gB_c354ba)
            gW_c354b8 = 1;
        gB_c354ba = 1;
        if (gW_c354b8) {
            gW_c354b8++;
            if (gW_c354b8 > 50)
                gW_c354b8 = 0;
        }
        CRGBA c(0, 0, 0, 0);
        FontSetColor(*gHudColours.GetRGBA(&c, 4));
        if ((gFrameCounter & 4) || !gW_c354b8) {
            GxtStrcpy(t->m_Clock.m_szDisplayedText, (char*)buf);
            PrintString((float)(SW - SW / 640.0 * 32.0), timerY, (const char*)buf);
            if (t->m_Clock.m_szDescriptionTextKey[0])
                PrintString((float)(SW - SW / 640.0 * 32.0 - SW / 640.0 * 90.0), timerY, gText.Get(t->m_Clock.m_szDescriptionTextKey));
        }
    } else {
        counterY = Func_594c20(pl, (float)(h448 * 148.0), 12);
        if (!((float)gPlayerInfos[1].m_nMaxHealth >= 101.0))
            counterY = (float)(counterY - h448 * 12.0);
        if (gPlayerInfos[1].m_ped)
            counterY = (float)(counterY + h448 * 72.0);
    }
    for (int i = 0; i < 4; i++) {
        COnscreenCounterEntry* c = &t->m_aCounters[i];
        if (c->m_bEnabled != 1)
            continue;
        if (!gCounterOn_c354c4[i] && c->m_bFlashWhenFirstDisplayed == 1)
            gTimerFlash_c354bc[i] = 1;
        gCounterOn_c354c4[i] = 1;
        if (gTimerFlash_c354bc[i]) {
            gTimerFlash_c354bc[i]++;
            if (gTimerFlash_c354bc[i] > 50)
                gTimerFlash_c354bc[i] = 0;
        }
        if (!(gFrameCounter & 4) && gTimerFlash_c354bc[i])
            continue;
        CRGBA col(0, 0, 0, 0);
        FontSetColor(*gHudColours.GetRGBA(&col, c->m_nColourId));
        double hh = gScreenH / 448.0;
        float y = (float)(hh * (20.0 * hh * i) + counterY);
        if ((short)c->m_nType != 1) {
            GxtStrcpy(c->m_szDisplayedText, (char*)buf);
            PrintString((float)(SW - SW / 640.0 * 32.0), y, (const char*)buf);
        } else {
            short v = (short)atoi(c->m_szDisplayedText);
            CRGBA bg(0, 0, 0, 0);
            CRGBA fg(0, 0, 0, 0);
            gHudColours.GetRGBA(&fg, c->m_nColourId);
            double ww = (float)SW / 640.0;
            DrawBarChart((float)(SW - ww * 32.0 - ww * 61.0), (float)(hh * 6.0 + y), (unsigned short)(int)(ww * 61.0),
                             (unsigned char)(int)(hh * 9.0), (float)(v / 100.0 * 100.0), 0, 0, 1, fg, bg);
        }
        if (c->m_szDescriptionTextKey[0])
            PrintString((float)(SW - SW / 640.0 * 32.0 - SW / 640.0 * 90.0), y, gText.Get(c->m_szDescriptionTextKey));
    }
}

void FontSetBackground(unsigned char a);                                                            // 0x736ee0
void Func_736eb0(CRGBA c);                                                             // 0x736eb0: background colour
void Func_736e40(unsigned char a);                                                            // 0x736e40: drop shadow
void InsertNumbers(const char* s, int n0, int n1, int n2, int n3, int n4, int n5, char* out); // 0x6cb9c0
void DrawScriptSprites(char beforeFade);                                                      // 0x469980 (script rectangles / sprites of this pass)

extern int gHelpState;                     // 0xc3559c: 0 off, 1 shown, 2 fade in, 3 fade out, 4 fade to the next
extern int gHelpTime;                      // 0xc355a4 (ms shown)
extern int gHelpFade;                      // 0xc355a0 (0..600)
extern float gHelpLines;                   // 0xc3558c (lines + 3: seconds to show)
extern float g_c35590;                     // 0xc35590
extern float g_9409e8;                     // 0x9409e8 (box width, 200 by default)
extern float gHelpYOff;                    // 0x9409ec
extern float gTimeStep;                    // 0xc0fd50
extern char g_bd6f3d;                      // 0xbd6f3d
extern char gStatNameBuf[356];                    // 0xbfe9b0
void Func_736da0(float a);                 // 0x736da0
float Func_56f540(unsigned short stat);   // 0x56f540
// the help box (top left): a new text fades in (with the help sound), shows (lines + 3) s (3 s when quick;
// kept while permanent), fades out or into the next; with a stat id the stat name, a +/- bar and the text
// 0x597b40
void Func_597b40() {
    if (!gArr_c358c8[0]) {
        gHelpState = 0;
        return;
    }
    float kx = (float)(SW / 640.0);
    if (!GxtStrncmp(gArr_c358c8, gArr_c35738, 0x190)) {
        switch (gHelpState) {
            case 0:
                gHelpState = 2;
                gHelpTime = 0;
                gHelpFade = 0;
                GxtStrncpy(gArr_c355a8, gArr_c358c8, 0x190);
                Font_736ef0(1);
                FontSetBackground(0);
                Font_736d70((float)(SW / 640.0 * 34.0 + SW / 640.0 * 200.0 - SW / 640.0 * 4.0));
                Font_736d30(1);
                Font_736e90(1, 1);
                Func_736e40(0);
                gHelpLines = (float)(GetNumberLines_738050((float)(SW / 640.0 * 34.0),
                                                           (float)(gScreenH / 448.0 * 28.0),
                                                           gArr_c355a8) +
                                     3);
                Font_736d70((float)SW);
                AudioEngine.ReportFrontendAudioEvent(0x20, 0.0f, 1.0f);
                break;
            case 1:
            case 2:
            case 3:
            case 4:
                gHelpTime = 5;
                gHelpState = 4;
                break;
        }
        GxtStrncpy(gArr_c35738, gArr_c358c8, 0x190);
    }
    float alpha = 200.0f;
    if (!gHelpState)
        return;
    switch (gHelpState) {
        case 1:
            alpha = 200.0f;
            gHelpFade = 600;
            if (!gField_c3552b) {
                float t = (float)gHelpTime;
                if (gHelpLines * 1000.0 < t || (gField_c35596 && t > 3000.0f)) {
                    gHelpState = 3;
                    gHelpFade = 600;
                }
            }
            break;
        case 2:
            if (gCamera.field_3d)
                break;
            gHelpFade += Func_41cbe0() * 2;
            if ((float)gHelpFade > 0.0f) {
                gHelpState = 1;
                gHelpFade = 0;
            }
            alpha = (float)((float)gHelpFade / 1000.0 * 200.0);
            break;
        case 3:
            gHelpFade -= Func_41cbe0() * 2;
            if ((float)gHelpFade < 0.0f || gCamera.field_3d) {
                gHelpState = 0;
                gHelpFade = 0;
            }
            alpha = (float)((float)gHelpFade / 1000.0 * 200.0);
            break;
        case 4:
            gHelpFade -= Func_41cbe0() * 2;
            if ((float)gHelpFade < 0.0f) {
                GxtStrncpy(gArr_c355a8, gArr_c35738, 0x190);
                gHelpFade = 0;
                gHelpState = 2;
            }
            alpha = (float)((float)gHelpFade / 1000.0 * 200.0);
            break;
    }
    if (g_bd6f3d)
        return;
    gHelpTime += (int)(__int64)(gTimeStep / 50.0 * 1000.0);
    Func_736da0(alpha);
    Font_736e80(1);
    Func_736c20((float)(SW / 640.0 * 0.5199999809265137), (float)(gScreenH / 448.0 * 1.100000023841858));
    unsigned short stat = (unsigned short)gW_c35598;
    CRGBA c(0, 0, 0, 0);
    if (!stat) {
        if (g_c35de8[0][0] || g_c35de8[4][0] || gMsg[0])
            goto done;
        Font_736ef0(1);
        FontSetBackground(0);
        if (g_9409e8 * kx == 200.0 * kx)
            Font_736d70((float)(kx * 34.0 + 200.0 * kx - kx * 4.0));
        else
            Font_736d70((float)((g_9409e8 - 4.0) * kx + kx * 34.0));
        Font_736d30(1);
        Font_736e90(1, 1);
        Func_736e40(0);
        Func_736eb0(CRGBA(0, 0, 0, (unsigned char)(int)alpha));
        FontSetColor(*gHudColours.GetRGBA(&c, 4));
        unsigned char off = 0;
        if (gCamera.field_3d && !gMenu.m_bWidescreenOn)
            off = 0x38;
        double kh = gScreenH / 448.0;
        PrintString((float)(SW / 640.0 * 34.0),
                    (float)(((float)(off + 0x96) - gHelpYOff) * 0.6000000238418579 * kh + kh * 28.0),
                    gArr_c355a8);
        Font_736d70((float)SW);
    } else {
        if (gCamera.field_3d)
            goto done;
        if (stat < 10)
            sprintf(gStatNameBuf, "STAT00%d", stat);
        else if (stat < 100)
            sprintf(gStatNameBuf, "STAT0%d", stat);
        else
            sprintf(gStatNameBuf, "STAT%d", stat);
        Font_736ef0(1);
        FontSetBackground(0);
        Font_736d70((float)SW);
        Font_736d30(1);
        Font_736e90(1, 1);
        Func_736e40(0);
        unsigned char a = (unsigned char)(int)alpha;
        Func_736eb0(CRGBA(0, 0, 0, a));
        FontSetColor(*gHudColours.GetRGBA(&c, 4));
        double k = SW / 640.0;
        float tw = Func_737a70(gText.Get(gStatNameBuf), 1, 0);
        float barX = (float)(tw + k * 34.0 + k * 10.0);
        Font_736d70((float)(k * 75.0 + barX));
        double kh = gScreenH / 448.0;
        PrintString((float)(SW / 640.0 * 34.0), (float)((150.0 - gHelpYOff) * 0.6000000238418579 * kh + kh * 28.0),
                    gText.Get(gStatNameBuf));
        GxtStrcpy("+", gGxtBuf);
        float v;
        if ((unsigned short)gW_c35598 != 0x150)
            v = Func_56f540((unsigned short)gW_c35598);
        else {
            int g = FindPlayerPed(-1)->m_playerData->m_nPlayerGroup;
            v = (float)gPedGroups[g].membership.CountFollowers();
        }
        float maxv = (float)(unsigned short)gW_c35594;
        float r = (float)(g_c35590 / maxv * 100.0);
        if (!(r > 3.0f))
            r = 3.0f;
        float p = (float)(v / maxv * 100.0);
        if (!(p > 2.0f))
            p = 2.0f;
        CRGBA bg(0, 0, 0, 0), fg(0, 0, 0, 0);
        bg = *gHudColours.GetRGB(&bg, gArr_c355a8[0] == gGxtBuf[0] ? 1 : 0, a);
        fg = *gHudColours.GetRGB(&fg, 4, a);
        kh = gScreenH / 448.0;
        DrawBarChart(barX, (float)((155.0 - gHelpYOff) * 0.6000000238418579 + kh * 28.0),
                         (unsigned short)(int)(SW / 640.0 * 62.0), (unsigned char)(int)(kh * 12.0), p, (signed char)(int)r,
                         0, 0, fg, bg);
        PrintString((float)(SW / 640.0 * 65.0 + barX),
                    (float)((150.0 - gHelpYOff) * 0.6000000238418579 * kh + kh * 28.0), gArr_c355a8);
        Font_736d70((float)SW);
    }
done:
    Func_736da0(255.0f);
}
// the script's text lines (0x60 of 0x44 bytes at 0xb08d40, CTheScripts' intro texts) of this pass (before /
// after the fade): scale +0, colour +8, justify +0xc, centre +0xd, background +0xe, wrap +0x10, centre size
// +0x14, background colour +0x18, proportional +0x1c, drop colour +0x1d, shadow +0x21, edge +0x22, pass +0x23,
// right +0x24, font +0x28, x / y (640x448) +0x2c, key +0x34, numbers +0x3c / +0x40
// 0x5985a0
void Func_5985a0(int beforeFade) {
    DrawScriptSprites((char)beforeFade);
    tScriptText* p = &IntroTextLines[0];
    for (int n = 0x60; n != 0; n--, p++) {
        tScriptText* l = p;
        if (!l->GXTKey[0] || (char)l->IsDrawBeforeFade != (char)beforeFade)
            continue;
        FontSetScale((float)(l->Scale[0] * (gScreenW / 640.0)), (float)(gScreenH / 448.0 * l->Scale[1] * 0.5));
        FontSetColor(*(CRGBA*)l->Color);
        FontSetBackground(l->Justify);
        Font_736ef0(l->HasRightJustify ? 2 : l->IsCentered ? 0
                                                           : 1);
        Font_736d70((float)(gScreenW / 640.0 * l->WrapX));
        Font_736d80((float)(gScreenW / 640.0 * l->CentreSize));
        Font_736e90(l->HasBg, 0);
        Func_736eb0(*(CRGBA*)l->BgColor);
        Font_736e80(l->IsProportional);
        Font_736db0(*(CRGBA*)l->DropShadowColor);
        if (l->TextEdge)
            Font_736e60(l->TextEdge);
        else
            Func_736e40(l->DropShadow);
        Font_736d30(l->FontStyle);
        const char* t = gText.Get(l->GXTKey);
        char buf[0x190];
        InsertNumbers(t, l->NumberToInsert1, l->NumberToInsert2, -1, -1, -1, -1, buf);
        ExpandKeyTokens(buf);
        float y = (float)(gScreenH - (448.0 - l->Pos[1]) * (gScreenH / 448.0));
        float x = (float)(gScreenW - (640.0 - l->Pos[0]) * (gScreenW / 640.0));
        PrintString(x, y, buf);
        Font_736e60(0);
    }
}

int CGameLogic_IsCoopGameGoingOn();              // 0x444000
extern char g_bd6f3d;           // 0xbd6f3d
char gSubtitleDrawnInCutscene; // 0xc36324 (the subtitle was drawn in a cutscene)
extern char g_abbe37;           // 0xabbe37 (script-set subtitle position)
char g_c36302; // 0xc36302 (a wider HUD element shown)
// the subtitle (0xc36168): grey on black-shadowed font 1, centred; in cutscenes (0xbfc485) wide near the
// bottom, else above the radar row (narrower with 0xc36302) or at the script-set position; a subtitle shown
// in a cutscene is cleared once it ends
// 0x598790
void Func_598790() {
    if (!gArr_c36168[0])
        return;
    if (g_c35de8[2][0] && !(char)CGameLogic_IsCoopGameGoingOn())
        return;
    if (gVehNameState)
        gVehNameState = 3;
    if (g_c35a58)
        g_c35a58 = 3;
    Font_736e90(0, 0);
    Func_736eb0(CRGBA(0, 0, 0, 0x80));
    Font_736ef0(0);
    Font_736e80(1);
    Func_736e40(0);
    Font_736d30(1);
    FontSetColor(CRGBA(0xe1, 0xe1, 0xe1, 0xff));
    Func_736e40(2);
    Font_736db0(CRGBA(0, 0, 0, 0xff));
    float x, y;
    if (gCamera.field_3d) {
        gSubtitleDrawnInCutscene = 1;
        if (!gMenu.m_bShowSubtitles && g_bd6f3d) {
            Func_736e40(0);
            return;
        }
        Font_736d80((float)gScreenW - (float)gScreenW / 640.0 * 60.0);
        FontSetScale((float)gScreenW / 640.0 * (float)0.44999998807907104, (float)gScreenH / 448.0 * (float)0.8999999761581421);
        y = (float)gScreenH - (float)gScreenH / 448.0 * (float)80.0;
        x = (float)(gScreenW / 2);
    } else {
        if (gSubtitleDrawnInCutscene)
            gArr_c36168[0] = 0;
        gSubtitleDrawnInCutscene = 0;
        Func_736c20((float)gScreenW / 640.0 * (float)0.44999998807907104, (float)gScreenH / 448.0 * (float)0.8999999761581421);
        float ky = (float)gScreenH / 448.0;
        float kx = (float)gScreenW / 640.0;
        if (g_abbe37) {
            Font_736d80((float)g_abc4d0 * kx);
            y = (float)gScreenH - (float)105.0 * ky - (ky + ky);
            x = (float)g_abc4d4 * kx;
        } else {
            float left = kx * (float)140.0 + (float)8.0 * kx;
            float span = (float)gScreenW - kx * (float)20.0 - (float)8.0 * kx - left;
            y = (float)gScreenH - ky * (float)105.0 - (ky + ky);
            if (!g_c36302) {
                Font_736d80(span);
                x = span * (float)0.5 + left;
            } else {
                Func_736c20(kx * (float)0.44999998807907104 * (float)0.800000011920929, ky * (float)0.8999999761581421);
                Font_736d80(span * (float)0.800000011920929);
                x = kx * (float)40.0 + span * (float)0.5 + left;
            }
        }
    }
    PrintString(x, y, gArr_c36168);
    Func_736e40(0);
}

extern float gTimeStep;                // 0xc0fd50
float g_c354f0_598; // 0xc354f0 (slide position)
float g_c354d4_598; // 0xc354d4 (alpha)
// the slot 0 text (0xc35de8) at the screen centre (10 of 448 above the middle; 25 lower with a slot 2 / 4
// text, 15 higher when it takes several lines): placed on its first frame, then it slides / fades in,
// holds 120 frames and fades out
// 0x598c10
void Func_598c10() {
    static float y = (float)(gScreenH / 2) - (float)gScreenH / 448.0 * 10.0;
    if (!g_c35de8[0][0]) {
        gArr_c3550c[0] = 0.0f;
        return;
    }
    float k = (float)(gScreenH / 448.0);
    if (gArr_c3550c[0] == 0.0f) {
        g_c354f0_598 = -60.0f;
        gArr_c3550c[0] = 1.0f;
        g_c354d4_598 = 0.0f;
        if (g_c35de8[3][0] || g_c35de8[5][0])
            y = (float)((float)(gScreenH / 2) - k * 10.0 + k * 25.0);
        else if (g_c35de8[2][0])
            y = (float)((float)(gScreenH / 2) - k * 10.0);
        else if (GetNumberLines_738050((float)(SW / 2), (float)((float)(gScreenH / 2) - k * 10.0), g_c35de8[0]) > 1)
            y = (float)((float)(gScreenH / 2) - k * 10.0 - k * 15.0);
        else
            y = (float)((float)(gScreenH / 2) - k * 10.0);
        return;
    }
    Font_736e90(0, 0);
    FontSetScale((float)(SW / 640.0 * 1.3), (float)(gScreenH / 448.0 * 1.8));
    Font_736e80(1);
    FontSetBackground(0);
    Font_736ef0(0);
    Font_736d80((float)(SW / 640.0 * 590.0));
    Font_736d30(3);
    Font_736e60(2);
    Font_736db0(CRGBA(0, 0, 0, (unsigned char)(int)g_c354d4_598));
    CRGBA c(0, 0, 0, 0);
    FontSetColor(*gHudColours.GetRGB(&c, 6, (unsigned char)(int)g_c354d4_598));
    int w = SW;
    if ((float)(w - 20) > g_c354f0_598) {
        float d = (float)((float)(unsigned)(__int64)(gTimeStep / 50.0 * 1000.0) * 0.30000001192092896);
        g_c354f0_598 = g_c354f0_598 + d;
        g_c354d4_598 = d + g_c354d4_598;
        if (g_c354d4_598 > 255.0)
            g_c354d4_598 = 255.0f;
    } else {
        gArr_c3550c[0] = gTimeStep + gArr_c3550c[0];
        if (!(gArr_c3550c[0] < 120.0)) {
            gArr_c3550c[0] = 120.0f;
            g_c354d4_598 = (float)(g_c354d4_598 - (float)(unsigned)Func_41cbe0() * 0.30000001192092896);
        }
        if (!(0.0f < g_c354d4_598)) {
            g_c354d4_598 = 0.0f;
            g_c35de8[0][0] = 0;
        }
    }
    PrintString((float)(w / 2), y, g_c35de8[0]);
}

float g_c354dc_599; // 0xc354dc (text alpha)
extern float gTimeStep;    // 0xc0fd50
// the slot 2 text (0xc35ee8) fading in at the screen centre, 30 (of 448) above the middle
// 0x599020
void Func_599020() {
    unsigned int c; // CRGBA without a constructor call: GetRGB fills it
    if (g_c35de8[2][0]) {
        static float y = (float)(gScreenH / 2) - (float)gScreenH / 448.0 * 30.0;
        if (gArr_c3550c[2] == 0.0f) {
            gArr_c3550c[2] = 1.0f;
            g_c354dc_599 = 0.0f;
            if (gVehNameState)
                gVehNameState = 0;
            if (g_c35a58)
                g_c35a58 = 0;
            // the original computes y twice here (g_c35de8 picks which copy); the copies are identical
            if (g_c35de8[0][0]) {
                y = (float)(gScreenH / 2) - (float)gScreenH / 448.0 * 30.0;
                return;
            }
            y = (float)(gScreenH / 2) - (float)gScreenH / 448.0 * 30.0;
            return;
        }
        g_c354dc_599 += (float)(unsigned)(gTimeStep / 50.0 * 1000.0) * 0.4;
        if (g_c354dc_599 > 255.0)
            g_c354dc_599 = 255.0f;
        Font_736e90(0, 0);
        FontSetScale((float)(SW / 640.0 * 2.1), (float)(gScreenH / 448.0 * 2.1));
        Font_736e80(1);
        FontSetBackground(0);
        Font_736ef0(0);
        Font_736d30(0);
        Font_736e60(3);
        Font_736db0(CRGBA(0, 0, 0, (unsigned char)g_c354dc_599));
        FontSetColor(*gHudColours.GetRGB((CRGBA*)&c, 4, (unsigned char)g_c354dc_599));
        PrintStringFromBottom_738290((float)(SW / 2), y, g_c35de8[2]);
        return;
    }
    gArr_c3550c[2] = 0.0f;
}

extern char g_abb8f6;                  // 0xabb8f6 (which pass draws the style 3 text)
static __forceinline void BigMsgFont_599(float sx, float sy, float wrap, unsigned char style, unsigned char colour) {
    Font_736e90(0, 0);
    FontSetBackground(0);
    Func_736c20((float)(SW / 640.0 * sx), (float)(SH / 448.0 * sy));
    Font_736ef0(0);
    Font_736e80(1);
    Font_736d80((float)(SW / 640.0 * wrap));
    Font_736d30(style);
    Font_736e60(2);
    CRGBA c(0, 0, 0, 0xff);
    Font_736db0(c);
    FontSetColor(*gHudColours.GetRGBA(&c, colour));
}
// big messages (the per-style texts at 0xc35e68): style 3 in the pass a == 0xabb8f6 (unless style 0 shows),
// then in the after-fade pass styles 5 and 2, and style 4 once its timer 0xc354c8 has run out, sliding
// through the states 0xc36304 (offset 0xc354cc)
// 0x5992a0
void Func_5992a0(int a) {
    char after = (char)a;
    if (after == g_abb8f6 && !g_c35de8[1][0] && g_c35de8[4][0]) {
        BigMsgFont_599(0.6f, 1.35f, 350.0f, 2, 6);
        PrintStringFromBottom_738290((float)(SW / 2), (float)(SH / 448.0 * 140.0), g_c35de8[4]);
    }
    if (!after)
        return;
    if (g_c35de8[6][0]) {
        BigMsgFont_599(1.0f, 1.8f, 500.0f, 3, 3);
        PrintString((float)(SW / 2), (float)(SH / 448.0 * 60.0), g_c35de8[6]);
    }
    if (g_c35de8[3][0]) {
        BigMsgFont_599(0.6f, 1.35f, 500.0f, 2, 6);
        PrintString((float)(SW / 2), (float)(SH / 448.0 * 155.0), g_c35de8[3]);
    }
    if (g_c354c8 > 0.0f)
        g_c354c8 = g_c354c8 - (float)(unsigned)(__int64)(gTimeStep / 50.0 * 1000.0);
    if (!g_c35de8[5][0] || g_c354c8 > 0.0f)
        return;
    switch (g_c36304) {
        case 0:
            gF_c354cc = 380.0f;
            g_c36304 = 1;
            break;
        case 1:
            if (gF_c354cc > 2.0f) {
                float d = (float)(gF_c354cc / 6.0);
                if (40.0f < d)
                    d = 40.0f;
                gF_c354cc = gF_c354cc - d;
            } else {
                g_c36304 = 2;
                gW_c354d0 = 0;
            }
            break;
        case 2:
            gW_c354d0 += (short)Func_41cbe0();
            if (gW_c354d0 > 1500)
                g_c36304 = 3;
            break;
        case 3: {
            float d = (float)(gF_c354cc / 5.0);
            if (!(d >= 30.0))
                d = 30.0f;
            gF_c354cc = gF_c354cc - d;
            if (-380.0f > gF_c354cc) {
                g_c354c8 = 5000.0f;
                g_c36304 = 0;
            }
            break;
        }
    }
    if (g_c35de8[1][0])
        return;
    Font_736e90(0, 0);
    Func_736c20((float)(SW / 640.0 * 0.6000000238418579), (float)(SH / 448.0 * 1.350000023841858));
    Font_736ef0(0);
    Font_736e80(1);
    Font_736d80((float)(SW / 640.0 * 500.0));
    Font_736d30(2);
    Font_736e60(2);
    CRGBA c(0, 0, 0, 0xff);
    Font_736db0(c);
    FontSetColor(*gHudColours.GetRGBA(&c, 4));
    PrintString((float)(SW / 2), (float)(SH / 448.0 * 217.0), g_c35de8[5]);
}

float g_c354f4_599; // 0xc354f4 (slide position)
float g_c354d8_599; // 0xc354d8 (alpha)
// the text at 0xc35e68, bottom right: on its first frame the help box is cleared; it slides in from -60,
// shows 120 frames (0xc35510 counts the time step), then fades by the frame time and ends
// 0x5998d0
void Func_5998d0() {
    if (g_c35de8[1][0]) {
        if (gArr_c3550c[1] == 0.0f) {
            g_c354f4_599 = -60.0f;
            g_c35a58 = 0;
            gArr_c3550c[1] = 1.0f;
            gNameFade = 0;
            SetHelpMessage(0, 1, 0, 0);
            return;
        }
        Font_736e90(0, 0);
        Font_736e80(1);
        Font_736d90(0.0f);
        Font_736ef0(2);
        Font_736d30(3);
        Func_736c20((float)(SW / 640.0 * 0.949999988079071), (float)(gScreenH / 448.0 * 1.2999999523162842));
        if (g_c354f4_599 < (float)(SW - 20)) {
            g_c354f4_599 = (float)((float)(unsigned)(gTimeStep / 50.0 * 1000.0) * 0.30000001192092896 + g_c354f4_599);
            g_c354d8_599 = 255.0f;
        } else {
            gArr_c3550c[1] = gTimeStep + gArr_c3550c[1];
            if (gArr_c3550c[1] >= 120.0) {
                gArr_c3550c[1] = 120.0f;
                g_c354d8_599 = (float)(g_c354d8_599 - (float)(unsigned)Func_41cbe0());
            }
            if (g_c354d8_599 <= 0.0f) {
                g_c354d8_599 = 0.0f;
                g_c35de8[1][0] = 0;
                gArr_c3550c[1] = 0.0f;
            }
        }
        Font_736e60(2);
        Font_736db0(CRGBA(0, 0, 0, (unsigned char)g_c354d8_599));
        {
            unsigned int c; // uninitialised out-param of GetRGB (sic: no ctor in the original)
            FontSetColor(*gHudColours.GetRGB((CRGBA*)&c, 6, (unsigned char)g_c354d8_599));
        }
        PrintStringFromBottom_738290((float)(SW - SW / 640.0 * 20.0),
                                     (float)(gScreenH - gScreenH / 448.0 * 115.0), g_c35de8[1]);
        Font_736e60(0);
    } else {
        gArr_c3550c[1] = 0.0f;
    }
}

// HUD-layer draw (skipped while 0xc0fd3a is set)
// 0x599b80
void Func_599b80() {
    RwRenderStateSet(9, 1);
    RwRenderStateSet(2, 3);
    RwRenderStateSet(0xc, 0);
    if (gUserPause || gReplayMode == 1 || g_d16229)
        return;
    if ((!FindPlayerVehicle(-1, false) || ((FindPlayerVehicle(-1, false))->m_nVehicleSubType != 4 &&
                                     (FindPlayerVehicle(-1, false))->m_nVehicleSubType != 3)) &&
        !g_bd6f3e && !gMenu.field_5c && !gCamera.field_3d && !g_c354bb)
        Func_596e00();
    if (!g_c35de8[0][0])
        Func_5985a0(0);
    if (!g_abb8eb)
        Func_598790();
    Func_5998d0();
    Func_5992a0(0);
}

struct CWeaponInfo;
unsigned AppendKey(unsigned key, const char* s);       // 0x54d0d0
void* FindTextureByKey(void* dict, unsigned key); // 0x761cc0
extern float gNearClip;                                                                                       // 0xccef2c (sprite near z)
// the weapon icon (top right): the weapon model's "ICON" texture, or the fist sprite (with the given alpha)
// 0x599ee0
void Func_599ee0(CPed* ped, int x, int y, float alpha) {
    RwRenderStateSet(9, 2);
    int model = GetWeaponInfo_7771e0(ped->m_weapons[ped->m_currentWeaponSlot].type, 1)->model;
    if (model > 0) {
        CBaseModelInfo* mi = gModelInfos[model];
        int txd = mi->m_nTxdIndex;
        CTxdDef* slot = gTxdPool->flags[txd].free ? 0 : &gTxdPool->objects[txd];
        void* dict = slot->txd;
        if (dict) {
            char** tex = (char**)FindTextureByKey(dict, AppendKey(mi->m_nKey, "ICON"));
            if (tex) {
                RwRenderStateSet(6, 0);
                RwRenderStateSet(1, (intptr_t)*tex);
                float z = gNearClip;
                float h = SH / 448.0 * 58.0 * 0.5;
                float w = SW / 640.0 * 47.0 * 0.5;
                DrawSprite(w + x, h + y, z + 1.0f, w, h, 0xff, 0xff, 0xff, 0xff, 1.0f / (z + 1.0f), 0xff, 0, 0);
                RwRenderStateSet(8, 0);
            }
        }
    } else {
        CRect rc;
        float fx = x, fy = y;
        rc.left = fx;
        rc.top = fy;
        rc.right = SW / 640.0 * 47.0 + fx;
        rc.bottom = SH / 448.0 * 58.0 + fy;
        gFistSprite[0].Func_757ee0(rc, CRGBA(0xff, 0xff, 0xff, (unsigned char)alpha));
    }
}

char gStarsShown_c36338; // 0xc36338
unsigned char gChaosColour_c36354[3]; // 0xc36354 (rgb)
// the wanted stars (top right): the 6 stars fade in when the level changes, hold 10 s and fade out; a star of
// the level flashes during the 2 s after the last crime; stars above it flash in the "chaos" colour (up to
// +0x30) or show as a faint outline
// 0x59a0f0
void Func_59a0f0() {
    int level = (FindPlayerWanted(-1))->m_WantedLevel;
    int chaos = (FindPlayerWanted(-1))->m_WantedLevelBeforeParole;
    float alpha = 255.0f;
    int time = gD_c3554c, fade = gD_c35548, state = gD_c35544;
    bool changed = gD_c35550 != level;
    if (changed) {
        if (state == 0)
            fade = 0;
        if (state == 0 || state == 1 || state == 3) {
            time = 5;
            state = 2;
        }
    }
    if (state != 0 && state != 5) {
        switch (state) {
            case 1:
                alpha = 255.0f;
                fade = 1000;
                if ((float)time > 10000.0f) {
                    state = 3;
                    fade = 3000;
                }
                break;
            case 2:
                fade += Func_41cbe0();
                if (1000.0 < (float)fade) {
                    fade = 1000;
                    state = 1;
                }
                alpha = (float)(fade / 1000.0 * 255.0);
                break;
            case 3:
                fade -= Func_41cbe0();
                if (!((float)fade >= 0.0f)) {
                    fade = 0;
                    state = 0;
                }
                alpha = (float)(fade / 1000.0 * 255.0);
                break;
        }
        time += (int)(__int64)(gTimeStep / 50.0 * 1000.0);
    }
    gD_c35544 = state;
    gD_c3554c = time;
    gD_c35548 = fade;
    if (!(0.0f <= alpha))
        alpha = 0.0f;
    if (!(alpha <= 255.0))
        alpha = 255.0f;
    if (changed) {
        gD_c35550 = level;
        gStarsShown_c36338 = 0;
    } else {
        gStarsShown_c36338 = 1;
    }
    if (!state)
        return;
    double w640 = SW / 640.0, h448 = SH / 448.0;
    Font_736e90(0, 0);
    FontSetScale((float)(w640 * 0.6050000190734863), (float)(h448 * 1.2100000381469727));
    Font_736ef0(2);
    Font_736e80(1);
    Font_736d30(0);
    unsigned short star[2] = {0x5d, 0};
    unsigned short buf[10];
    GxtStrcpy((const char*)star, (char*)buf);
    float x = (float)(SW - w640 * 29.0);
    if (!(level > 0 && gStarsShown_c36338) && chaos <= 0)
        return;
    unsigned char a = (unsigned char)(int)alpha;
    for (int i = 0; i < 6; i++) {
        Font_736e60(1);
        Font_736db0(CRGBA(0, 0, 0, a));
        FontSetScale((float)(SW / 640.0 * 0.6050000190734863), (float)(SH / 448.0 * 1.2100000381469727));
        if (i < level) {
            if ((unsigned)gTimeMs > FindPlayerWanted(-1)->m_LastTimeWantedLevelChanged + 2000 || (gFrameCounter & 4)) {
                CRGBA c(0, 0, 0, 0);
                FontSetColor(*gHudColours.GetRGB(&c, 6, a));
                double hh = SH / 448.0;
                float y = (float)(114.0 * hh);
                if (!((float)(unsigned char)gPlayerInfos[gPlayerIndex].m_nMaxHealth >= 101.0))
                    y = (float)(y - hh * 12.0);
                PrintString(x, y, (const char*)buf);
            }
        } else if (i < chaos && (gFrameCounter & 4)) {
            FontSetColor(CRGBA((unsigned char)(int)(gChaosColour_c36354[0] * 0.800000011920929),
                                      (unsigned char)(int)(gChaosColour_c36354[1] * 0.800000011920929),
                                      (unsigned char)(int)(gChaosColour_c36354[2] * 0.800000011920929), a));
            PrintString(x, Func_594c20(gPlayerIndex, (float)(SH / 448.0 * 114.0), 12), (const char*)buf);
        } else {
            Font_736e60(0);
            FontSetColor(CRGBA(0, 0, 0, (unsigned char)(int)(alpha * 0.699999988079071)));
            FontSetScale((float)(SW / 640.0 * 0.6050000190734863 * 1.2000000476837158),
                         (float)(SH / 448.0 * 1.2100000381469727 * 1.2000000476837158));
            double hh = SH / 448.0;
            float y = (float)(Func_594c20(gPlayerIndex, (float)(hh * 114.0), 12) - (hh + hh));
            PrintString(x, y, (const char*)buf);
        }
        x = (float)(x - SW / 640.0 * 18.0);
    }
    Font_736e60(0);
}

struct CTask;
struct CWeaponInfo;
extern float g_bfc054;                                 // 0xbfc054 (the scope centre, screen fraction)
extern float g_bfc050;                                 // 0xbfc050
int g_abbe14; // 0xabbe14 (crosshair forced: 2 the textured one)
extern float gNearClip;                                // 0xccef2c (sprite near z)
char** gDefaultCrosshairTexture; // 0xc36314 (the default crosshair texture)
unsigned AppendKey(unsigned key, const char* s);       // 0x54d0d0
#define Set_59a(rc, l, t, r, b) (rc.left = (l), rc.top = (t), rc.right = (r), rc.bottom = (b))
#define CAMMODE_59A (gCamera.m_cams[gCamera.m_nActiveCam].m_nMode)
static inline int Weapon_59a(CPlayerPed* p) {
    CPed* ped = (CPed*)p;
    return ped->m_weapons[ped->m_currentWeaponSlot].type;
}
#define WEAPON_59A(p) Weapon_59a(p)
// the crosshair: the sniper scope (4 mirrored quarters of sprite 0xc36310 around the scope centre), the
// weapon model's "CROSSHAIR" texture or the default one at the screen centre, or the plain 4-quarter ring
// 0x59a7f0
void Func_59a7f0() {
    CRect rc;
    CPlayerPed* ped = gPlayerInfos[gPlayerIndex].m_ped;
    short mode = CAMMODE_59A;
    bool show = false;
    bool scope = false;
    if (mode == 7 || mode == 0x10 || mode == 8 || mode == 0x33 || mode == 0x22 || mode == 0x2d || mode == 0x2e) {
        if (mode == 0x10 && FindPlayerVehicle(-1, false) &&
            ((FindPlayerVehicle(-1, false))->m_modelIndex == 0x208 ||
             (FindPlayerVehicle(-1, false))->m_modelIndex == 0x1a9))
            show = true;
        if (CAMMODE_59A != 0x10 && ped && !ped->m_weapons[ped->m_currentWeaponSlot].Func_76dcb0())
            show = true;
    }
    mode = CAMMODE_59A;
    if (mode == 0x2a || mode == 0x28 || mode == 0x34 || mode == 0x27)
        scope = true;
    if (!ped->field_71c && (ped->m_playerData->m_nPlayerFlags & 8) &&
        (!ped->m_intelligence->GetTaskUseGun() ||
         !((CTaskSimpleUseGun*)ped->m_intelligence->GetTaskUseGun())->field_e)) {
        short m = CAMMODE_59A;
        if ((m == 0x35 || m == 0x37 || m == 0x41) && ped->m_pedState != 0x3b && ped->m_pedState != 0x39) {
            int w = WEAPON_59A(ped);
            if ((w >= 0x16 && w <= 0x1f) || w == 0x20 || w == 0x21 || w == 0x26 || w == 0x25) {
                if (m == 0x35 && gCamera.m_bTransitionState)
                    scope = false;
                else
                    scope = true;
            }
        }
    }
    if (!show && !scope && !g_abbe14)
        return;
    RwRenderStateSet(9, 2);
    RwRenderStateSet(8, 0);
    if (scope && (CAMMODE_59A == 0x35 || CAMMODE_59A == 0x37 || CAMMODE_59A == 0x41)) {
        float x = SW * g_bfc054;
        float y = SH * g_bfc050;
        float f = ((CPed*)ped)->GetCrosshairScale();
        if (f == 0.2) {
            Set_59a(rc, x - 1.0f, y - 1.0f, x + 1.0f, y + 1.0f);
            DrawRect(rc, CRGBA(0xff, 0xff, 0xff, 0xff));
        }
        float w = f * (SW / 640.0) * 64.0;
        float h = SH / 448.0 * 64.0 * f;
        float l = x + w * 0.5 - w;
        float t = y + h * 0.5 - h;
        float r = l + w * 0.5;
        float b = h * 0.5 + t;
        Set_59a(rc, l, t, r, b);
        gFistSprite[1].Func_757ee0(rc, CRGBA(0xff, 0xff, 0xff, 0xff));
        Set_59a(rc, l + w, t, r, b);
        gFistSprite[1].Func_757ee0(rc, CRGBA(0xff, 0xff, 0xff, 0xff));
        Set_59a(rc, l, t + h, r, b);
        gFistSprite[1].Func_757ee0(rc, CRGBA(0xff, 0xff, 0xff, 0xff));
        Set_59a(rc, l + w, t + h, r, b);
        gFistSprite[1].Func_757ee0(rc, CRGBA(0xff, 0xff, 0xff, 0xff));
    } else if (g_abbe14 == 2 || (CAMMODE_59A != 0x22 && CAMMODE_59A != 0x2a && CAMMODE_59A != 0x29 &&
                                 CAMMODE_59A != 0x2d)) {
        RwRenderStateSet(9, 2);
        float w, h, ox, oy;
        char** tex;
        if (WEAPON_59A(FindPlayerPed(-1)) == 0x2b || WEAPON_59A(FindPlayerPed(-1)) == 0x22 || g_abbe14 == 2) {
            if (WEAPON_59A(FindPlayerPed(-1)) == 0x2b || g_abbe14 == 2) {
                w = SW / 640.0 * 256.0;
                h = SH / 448.0 * 192.0;
            } else {
                w = SW / 640.0 * 210.0;
                h = SH / 448.0 * 210.0;
            }
            oy = ox = 0.0f;
            int model = GetWeaponInfo_7771e0(WEAPON_59A(ped), 1)->model;
            if (model <= 0)
                goto done;
            CBaseModelInfo* mi = gModelInfos[model];
            int txd = mi->m_nTxdIndex;
            CTxdDef* slot = gTxdPool->flags[txd].free ? 0 : &gTxdPool->objects[txd];
            void* dict = slot->txd;
            if (!dict)
                goto done;
            tex = (char**)FindTextureByKey(dict, AppendKey(mi->m_nKey, "CROSSHAIR"));
        } else {
            if (CAMMODE_59A != 8 && CAMMODE_59A != 0x10 && CAMMODE_59A != 0x28 && CAMMODE_59A != 0x33 &&
                CAMMODE_59A != 0x34)
                goto done;
            w = SW / 640.0 * 24.0;
            h = SH / 448.0 * 24.0;
            ox = SW / 640.0 * 20.0;
            oy = SH / 448.0 * 20.0;
            tex = gDefaultCrosshairTexture;
        }
        if (tex) {
            RwRenderStateSet(6, 0);
            RwRenderStateSet(2, 3);
            RwRenderStateSet(1, (intptr_t)*tex);
            float z = gNearClip;
            DrawSprite(SW / 2 - w * 0.5 - ox, SH / 2 - h * 0.5 - oy, z + 1.0, w * 0.5, h * 0.5, 0xff, 0xff, 0xff, 0xff,
                           0.01f, 0xff, 0, 0);
            DrawSprite(SW / 2 + w * 0.5 + ox, SH / 2 - h * 0.5 - oy, z + 1.0, w * 0.5, h * 0.5, 0xff, 0xff, 0xff, 0xff,
                           0.01f, 0xff, 1, 0);
            DrawSprite(SW / 2 - w * 0.5 - ox, SH / 2 + h * 0.5 + oy, z + 1.0, w * 0.5, h * 0.5, 0xff, 0xff, 0xff, 0xff,
                           0.01f, 0xff, 0, 1);
            DrawSprite(SW / 2 + w * 0.5 + ox, SH / 2 + h * 0.5 + oy, z + 1.0, w * 0.5, h * 0.5, 0xff, 0xff, 0xff, 0xff,
                           0.01f, 0xff, 1, 1);
            RwRenderStateSet(8, 0);
        }
    } else {
        float w = SW / 640.0 * 64.0;
        float h = SH / 448.0 * 64.0;
        float l = SW / 2 - w * 0.5;
        float t = SH / 2 - h * 0.5;
        float r = w * 0.5 + l;
        float b = t + h * 0.5;
        Set_59a(rc, l, t, r, b);
        gFistSprite[1].Func_757ee0(rc, CRGBA(0xff, 0xff, 0xff, 0xff));
        Set_59a(rc, l + w, t, r, b);
        gFistSprite[1].Func_757ee0(rc, CRGBA(0xff, 0xff, 0xff, 0xff));
        Set_59a(rc, l, t + h, r, b);
        gFistSprite[1].Func_757ee0(rc, CRGBA(0xff, 0xff, 0xff, 0xff));
        Set_59a(rc, l + w, t + h, r, b);
        gFistSprite[1].Func_757ee0(rc, CRGBA(0xff, 0xff, 0xff, 0xff));
    }
done:
    RwRenderStateSet(10, 5);
    RwRenderStateSet(11, 6);
    RwRenderStateSet(8, 1);
}

extern unsigned char gClockMinutes; // 0xbfd4c6
extern unsigned char gClockHours;   // 0xbfd4c7
// fade records (state 0 hidden, 1 shown, 2 fading in, 3 fading out, 5 off; fade 0-1000; shown time)
extern int g_c35534;                                           // 0xc35534 weapon
extern int g_c35538;                                           // 0xc35538
extern int g_c3553c;                                           // 0xc3553c
extern int g_c35540;                                           // 0xc35540 (the weapon type shown)
extern int g_c35554;                                           // 0xc35554 money
extern int g_c35558;                                           // 0xc35558
extern int g_c3555c;                                           // 0xc3555c
extern int g_c35560;                                           // 0xc35560 (the money shown)
extern int g_c35564;                                           // 0xc35564 health/armour/breath
extern int g_c35568;                                           // 0xc35568
extern int g_c3556c;                                           // 0xc3556c
extern int g_c35570;                                           // 0xc35570 (the value shown)
void Func_595410(int player, int x, int y);              // 0x595410
void Func_5951d0(int player, int x, int y);              // 0x5951d0
void Func_5952f0(int player, int x, int y);              // 0x5952f0
void Func_599ee0(CPed* ped, int x, int y, float alpha); // 0x599ee0
void Func_595580(CPed* ped, int x, int y, float alpha); // 0x595580
// a HUD element's fade: changed values restart the fade-in, shown ones fade out after 10 s
#define FADERESET_59B(state, fade, time) \
    switch (state) {                     \
        case 0: fade = 0;                \
        case 1:                          \
        case 3: time = 5; state = 2;     \
    }
#define FADESTEP_59B(state, fade, time, ALPHA1, ALPHA)     \
    if (state != 0 && state != 5) {                        \
        switch (state) {                                   \
            case 1:                                        \
                ALPHA1;                                    \
                fade = 1000;                               \
                if (time > 10000.0f) {                     \
                    state = 3;                             \
                    fade = 3000;                           \
                }                                          \
                break;                                     \
            case 2:                                        \
                fade += Func_41cbe0();            \
                if (1000.0 < fade) {                       \
                    fade = 1000;                           \
                    state = 1;                             \
                }                                          \
                ALPHA;                                     \
                break;                                     \
            case 3:                                        \
                fade -= Func_41cbe0();            \
                if (fade < 0.0f) {                         \
                    fade = 0;                              \
                    state = 0;                             \
                }                                          \
                ALPHA;                                     \
                break;                                     \
        }                                                  \
        time += (int)(__int64)(gTimeStep / 50.0 * 1000.0); \
    }
#define FADECLAMP_59B(alpha) \
    if (0.0f > alpha)        \
        alpha = 0.0f;        \
    if (alpha > 255.0)       \
        alpha = 255.0f;
// the player info: the clock, the health/armour/breath bars, the money and the weapon icon/ammo (for both
// players), each faded in when its value changes
// 0x59b2f0
void Func_59b2f0() {
    unsigned short gxt[100];
    char str[200];
    CPlayerPed* ped = gPlayerInfos[gPlayerIndex].m_ped;
    if (gD_c35530 == 1) {
        Font_736e90(0, 0);
        FontSetScale(SW / 640.0 * 0.550000011920929, SH / 448.0 * 1.100000023841858);
        Font_736e80(0);
        Font_736d30(3);
        Font_736ef0(2);
        Font_736d90(0.0f);
        Font_736e60(2);
        Font_736db0(CRGBA(0, 0, 0, 0xff));
        sprintf(str, "%02d:%02d", gClockHours, gClockMinutes);
        GxtStrcpy(str, (char*)gxt);
        CRGBA c;
        FontSetColor(*gHudColours.GetRGBA(&c, 4));
        PrintString(SW - SW / 640.0 * 32.0, SH / 448.0 * 22.0, (const char*)gxt);
        Font_736e60(0);
    }

    int id = gPlayerIndex;
    int state = g_c35564, fade = g_c35568, time = g_c3556c;
    int health = gPlayerInfos[id].m_nLastTimeEnergyLost;
    if (health != g_c35570) {
        FADERESET_59B(state, fade, time)
        FADESTEP_59B(state, fade, time, (void)0, (void)0)
        g_c35570 = health;
    } else {
        FADESTEP_59B(state, fade, time, (void)0, (void)0)
    }
    g_c35568 = fade;
    g_c3556c = time;
    g_c35564 = state;
    if (state) {
        Func_595410(id, (int)(SW - SW / 640.0 * 141.0), (int)Func_594c20(gPlayerIndex, SH / 448.0 * 77.0, 10));
        if ((gPlayerInfos[1].m_ped))
            Func_595410(1, (int)(SW - SW / 640.0 * 141.0),
                              (int)Func_594c20(1, Func_594c20(gPlayerIndex, SH / 448.0 * 194.0, 12), 12));
        unsigned char p = gPlayerIndex;
        Func_5951d0(p, (int)(SW - SW / 640.0 * 94.0), (int)Func_594c20(p, SH / 448.0 * 48.0, 3));
        if ((gPlayerInfos[1].m_ped))
            Func_5951d0(1, (int)(SW - SW / 640.0 * 94.0),
                              (int)Func_594c20(1, Func_594c20(gPlayerIndex, SH / 448.0 * 164.0, 12), 12));
        bool breath = false, breath2 = false;
        CVehicle* v;
        if (ped->m_intelligence->GetTaskSwim() ||
            ((ped->m_nPedFlags & 0x100) && (v = ped->m_pVehicle) && (v->m_physicalFlags & 0x100) &&
             (v->m_vehicleFlagBytes[3] & 0x40)) ||
            (GetStatModifier(8) > ped->m_playerData->m_fBreath &&
             gBreathBarDueTime + 500 > (unsigned)gTimeMs)) {
            breath = true;
            gBreathBarDueTime = gTimeMs;
        }
        if ((gPlayerInfos[1].m_ped) &&
            ((gPlayerInfos[1].m_ped->m_intelligence)->GetTaskSwim() ||
             ((gPlayerInfos[1].m_ped->m_nPedFlags & 0x100) && (v = gPlayerInfos[1].m_ped->m_pVehicle) &&
              (v->m_physicalFlags & 0x100) && (v->m_vehicleFlagBytes[3] & 0x40)) ||
             GetStatModifier(8) > gPlayerInfos[1].m_ped->m_playerData->m_fBreath)) {
            breath2 = true;
            gBreathBarDueTime = gTimeMs;
        }
        if (breath) {
            unsigned char p = gPlayerIndex;
            Func_5952f0(p, (int)(SW - SW / 640.0 * 94.0), (int)Func_594c20(p, SH / 448.0 * 62.0, 6));
        }
        if (breath2 && (gPlayerInfos[1].m_ped))
            Func_5952f0(1, (int)(SW - SW / 640.0 * 94.0),
                              (int)Func_594c20(1, Func_594c20(gPlayerIndex, SH / 448.0 * 179.0, 12), 12));
    }

    float alpha = 255.0f;
    int money = gPlayerInfos[gPlayerIndex].m_nDisplayMoney;
    state = g_c35554, fade = g_c35558, time = g_c3555c;
    if (g_c35560 != money) {
        FADERESET_59B(state, fade, time)
        FADESTEP_59B(state, fade, time, alpha = 255.0f, alpha = fade / 1000.0 * 255.0)
        g_c35554 = state;
        g_c3555c = time;
        g_c35558 = fade;
        FADECLAMP_59B(alpha)
        g_c35560 = money;
    } else {
        FADESTEP_59B(state, fade, time, alpha = 255.0f, alpha = fade / 1000.0 * 255.0)
        g_c35554 = state;
        g_c3555c = time;
        g_c35558 = fade;
        FADECLAMP_59B(alpha)
    }
    if (state) {
        unsigned char a;
        CRGBA c;
        if (money >= 0) {
            a = (unsigned char)alpha;
            FontSetColor(*gHudColours.GetRGB(&c, 1, a));
            int m = gPlayerInfos[gPlayerIndex].m_nDisplayMoney;
            sprintf(str, "$%08d", m < 0 ? -m : m);
        } else {
            a = (unsigned char)alpha;
            FontSetColor(*gHudColours.GetRGB(&c, 0, a));
            int m = gPlayerInfos[gPlayerIndex].m_nDisplayMoney;
            sprintf(str, "-$%07d", m < 0 ? -m : m);
        }
        GxtStrcpy(str, (char*)gxt);
        Font_736e80(0);
        Font_736e90(0, 0);
        FontSetScale(SW / 640.0 * 0.550000011920929, SH / 448.0 * 1.100000023841858);
        Font_736ef0(2);
        Font_736d90(0.0f);
        Font_736d30(3);
        Func_736e40(0);
        Font_736e60(2);
        Font_736db0(CRGBA(0, 0, 0, a));
        PrintString(SW - SW / 640.0 * 32.0, Func_594c20(gPlayerIndex, SH / 448.0 * 89.0, 12),
                    (const char*)gxt);
        Font_736e60(0);
    }

    alpha = 255.0f;
    state = g_c35534, fade = g_c35538, time = g_c3553c;
    if (g_c35540 != WEAPON_59A(ped)) {
        FADERESET_59B(state, fade, time)
        FADESTEP_59B(state, fade, time, alpha = 255.0f, alpha = fade / 1000.0 * 255.0)
        g_c35534 = state;
        g_c3553c = time;
        g_c35538 = fade;
        FADECLAMP_59B(alpha)
        g_c35540 = WEAPON_59A(ped);
    } else {
        FADESTEP_59B(state, fade, time, alpha = 255.0f, alpha = fade / 1000.0 * 255.0)
        g_c35534 = state;
        g_c3553c = time;
        g_c35538 = fade;
        FADECLAMP_59B(alpha)
    }
    float a = alpha;
    if (state) {
        float sw = (float)SW;
        Func_599ee0(ped, (int)(sw - (sw / 640.0 * 32.0 + sw / 5.765999794006348)), (int)(SH / 448.0 * 20.0), a);
        if (CPlayerPed* p2 = gPlayerInfos[1].m_ped)
            Func_599ee0(p2, (int)(SW - (SW / 640.0 * 32.0 + 111.0)),
                               (int)Func_594c20(gPlayerIndex, SH / 448.0 * 138.0, 12), a);
        sw = (float)SW;
        Func_595580(ped, (int)(sw - (sw / 640.0 * 32.0 + sw / 5.765999794006348) + sw / 640.0 * 47.0 * 0.5),
                           (int)(SH / 448.0 * 20.0 + SH / 448.0 * 43.0), a);
        if (CPlayerPed* p2 = gPlayerInfos[1].m_ped) {
            sw = (float)SW;
            Func_595580(p2,
                               (int)(sw - (sw / 640.0 * 32.0 + sw / 5.765999794006348) + sw / 640.0 * 47.0 * 0.5),
                               (int)Func_594c20(gPlayerIndex, SH / 448.0 * 138.0 + SH / 448.0 * 43.0, 12), a);
        }
    }
}
#undef FADERESET_59B
#undef FADESTEP_59B
#undef FADECLAMP_59B

extern char g_c36302;         // 0xc36302
char g_c36339_59c; // 0xc36339
char g_c3647b; // 0xc3647b
void Func_59a7f0();           // 0x59a7f0
void Func_59b2f0();           // 0x59b2f0
void Func_59a0f0();           // 0x59a0f0
void Func_597240();           // 0x597240
void Func_597560();           // 0x597560
void Func_595890();           // 0x595890
void Func_5966f0();           // 0x5966f0
void Func_596520();           // 0x596520
void DrawBlipMarkers();       // 0x5a2f10
void Func_59f6f0(int a);      // 0x59f6f0
void Func_597b40();           // 0x597b40
void Func_598c10();           // 0x598c10
bool SkipCanBeActivated();           // 0x444250
// the HUD draw (behavioural): render states, then the HUD parts unless a cutscene / menu flag is set
// 0x59c440
void Func_59c440() {
    if (gReplayMode == 1 || g_d16229 || gMenu.m_bActivateMenuNextFrame || g_bfc07c == gFrameCounter)
        return;
    RwRenderStateSet(9, 1);
    RwRenderStateSet(0xc, 0);
    RwRenderStateSet(0xe, 0);
    RwRenderStateSet(10, 5);
    RwRenderStateSet(0xb, 6);
    RwRenderStateSet(0xc, 1);
    RwRenderStateSet(9, 2);
    RwRenderStateSet(2, 3);
    RwRenderStateSet(1, 0);
    RwRenderStateSet(7, 1);
    RwRenderStateSet(0x1d, 5);
    RwRenderStateSet(0x1e, 0);
    if (!gCamera.field_3d) {
        Func_59a7f0();
        if (gMenu.m_bHudOn && g_abbe20) {
            Func_59b2f0();
            Func_59a0f0();
        }
        if (!g_c354d2_9b9)
            Func_597240();
        Func_597560();
    }
    if (!g_c35528 && !gCamera.field_3d) {
        if (CPad::GetPad(0)->GetDisplayVitalStats(FindPlayerPed(-1)) &&!FindPlayerVehicle(-1, false)) {
            g_c36302 = 1;
            Func_595890();
        } else {
            g_c36302 = 0;
            Func_5966f0();
        }
        if (SkipCanBeActivated() && !g_c36302) {
            Func_596520();
            if (!g_c36339_59c) {
                SetHelpMessage(gText.Get("SKIP_1"), 1, 0, 0);
                g_c36339_59c = 1;
            }
        } else
            g_c36339_59c = 0;
    }
    if ((char)gB_c35529 == 1 && !gCamera.field_3d)
        DrawBlipMarkers();
    if (gUserPause)
        return;
    if (!g_c35de8[0][0]) {
        if (g_c3647b)
            Func_59f6f0(-99);
        Func_5985a0(1);
    }
    if (g_abb8eb)
        Func_598790();
    Func_597b40();
    Func_5992a0(1);
    Func_598c10();
    Func_599020();
}

// colour i as 0xRRGGBBFF (the original sums three alpha-ored parts, so b gains 2: kept)
// 0x59c6c0
unsigned CHudColours::GetIntColour(unsigned char i) {
    unsigned char* e = (unsigned char*)&m_colours[i];
    return (e[1] << 16 | 0xff) + (e[2] << 8 | 0xff) + (e[0] << 24 | 0xff);
}

// HUD colour table at 0xc3633c: 4-byte RGBA entries
// 0x59c7a0
CRGBA* CHudColours::GetRGBA(CRGBA* out, unsigned char i) {
    unsigned char* e = (unsigned char*)&m_colours[i];
    out->CRGBA::CRGBA(e[0], e[1], e[2], e[3]);
    return out;
}

// colour i with the given alpha
// 0x59c7d0
CRGBA* CHudColours::GetRGB(CRGBA* out, unsigned char i, unsigned char a) {
    unsigned char* e = (unsigned char*)&m_colours[i];
    out->CRGBA::CRGBA(e[0], e[1], e[2], a);
    return out;
}

// 0x59c690
CRGBA* CHudColours::Func_59c690(unsigned char a0, char a1, char a2, char a3, char a4) {
    CRGBA* e = (CRGBA*)&m_colours[a0];
    e->r = a1;
    e->g = a2;
    e->b = a3;
    e->a = a4;
    return e;
}

// The current loading screen over the whole window (5 pixels of overscan). While fading: either a
// cross-fade from the previous screen or a black rect whose alpha follows the fade.
// 0x59c870
void DrawLoadingScreen() {
    Sprite2dInitPerFrame();
    CRect rc;
    rc.left = -5.0f;
    rc.top = -5.0f;
    rc.right = (float)(gScreenW + 5);
    rc.bottom = (float)(gScreenH + 5);
    CRGBA c(0xff, 0xff, 0xff, 0xff);
    RwRenderStateSet(2, 3);
    if (!gLoadingFading) {
        if (!gField_c36432)
            gLoadingSprites[gLoadingScreenIndex].Func_757ee0(rc, c);
        return;
    }
    gLoadingSprites[gLoadingScreenIndex].Func_757ee0(rc, c);
    if (!gField_c3642e && !gField_c3642f) {
        c.a = 0xff - gLoadingAlpha;
        gLoadingSprites[gLoadingScreenIndex - 1].Func_757ee0(rc, c);
        return;
    }
    c.r = c.g = c.b = 0;
    c.a = gField_c3642e ? 0xff - gLoadingAlpha : gLoadingAlpha;
    DrawRect(rc, c);
}

// MODELS\TXD\loadscs.txd: sprite 0 is "title_pc_EU", 1..6 are loadsc<n> for a random order of the
// screens 0..14 (shuffled with srand(QueryPerformanceCounter low part)).
extern "C" void __movsb(unsigned char*, const unsigned char*, size_t);
#pragma intrinsic(__movsb)
// 0x59c9b0
void LoadLoadingScreens() {
    LARGE_INTEGER t;
    char name[0x14];
    unsigned char order[16], picks[16];
    SetWorkDir("MODELS\\TXD\\");
    int slot = AddTxdSlot("loadscs");
    LoadTxd(slot, "loadscs.txd");
    AddTxdRef(slot);
    PushCurrentTxd();
    SetCurrentTxd(slot);
    for (int i = 0; i < 15; i++)
        order[i] = (unsigned char)i;
    QueryPerformanceCounter(&t);
    srand(t.LowPart);
    int i = 0;
    int left = i + 14;
    for (; i < 15; i++, left--) {
        int k;
        if (i == 0)
            k = 0;
        else {
            float f = (float)(rand() & 0xffff) * 3.0517578125e-05;
            k = (int)(f * (left + 1));
        }
        picks[i] = order[k];
        if (k < left)
            __movsb(&order[k], &order[k + 1], left - k);
    }
    picks[14] = order[0];
    for (int i = 0; i < 7; i++) {
        if (i == 0)
            sprintf(name, "title_pc_EU");
        else
            sprintf(name, "loadsc%d", picks[i]);
        gLoadingSprites[i].Func_7569b0(name);
    }
    PopCurrentTxd();
    SetWorkDir("");
}

char gLoadingTitle_c363d8[0x50]; // 0xc363d8
char gLoadingText_c36388[0x50]; // 0xc36388
// loading screen texts (GXT copies)
// 0x59cb00
void SetLoadingText_59cb00(const char* title, const char* text) {
    if (title) {
        GxtStrcpy(title, gLoadingTitle_c363d8);
    } else {
        gLoadingTitle_c363d8[0] = 0;
    }
    if (text) {
        GxtStrcpy(text, gLoadingText_c36388);
        return;
    }
    gLoadingText_c36388[0] = 0;
}

// Once: loads the loading screens and notes the start time.
// 0x59cba0
void InitLoadingScreen(int unused) {
    if (gLoadingInited)
        return;
    LoadLoadingScreens();
    gLoadingLastTime = (float)(Func_637260() / 1000.0);
    gLoadingInited = true;
}

// 0x59cbe0
void Func_59cbe0() {}

extern bool gLoadingInited; // 0xc36428
char g_c36429; // 0xc36429
char g_c3642a; // 0xc3642a
float g_c36438; // 0xc36438
float g_c3643c; // 0xc3643c

// once after loading: adds the time since 0xc36438 (s) to 0xc3643c
// 0x59cbf0
void CdStreamRead() {
    if (gLoadingInited) {
        g_c36429 = 0;
        if (g_c3642a) {
            g_c3642a = 0;
            float t = (float)Func_637260() / 1000.0;
            g_c3643c = t - g_c36438 + g_c3643c;
        }
    }
}

char g_c3642d_59c; // 0xc3642d
float gLoadingProgress; // 0xc36440
float gLoadingBarTime_c36448; // 0xc36448 when the bar first showed
extern float g_c3643c;                     // 0xc3643c
// loading progress bar (HUD colour 4) at the bottom left
// 0x59cc50
void DrawLoadingBar() {
    CRGBA t(0, 0, 0, 0);
    CRGBA c(0, 0, 0, 0);
    c.r = gHudColours.GetRGBA(&t, 4)->r;
    c.g = gHudColours.GetRGBA(&t, 4)->g;
    c.b = gHudColours.GetRGBA(&t, 4)->b;
    float kx = (float)gScreenW / (float)640.0;
    float x = (float)50.0 * kx;
    float ky = (float)gScreenH / (float)448.0;
    float y = (float)gScreenH - (float)40.0 * ky;
    int w = (int)(kx * 180.0);
    int h = (int)(ky * 10.0);
    c.a = 0xff;
    if (g_c3642d_59c || !(gLoadingProgress > 0.0f) || !(gLoadingProgress < 100.0f))
        return;
    DrawBarChart(x, y, (unsigned short)w, (unsigned char)h, gLoadingProgress, 0, 0, 1, c,
                        CRGBA(0, 0, 0, 0));
    if (gLoadingBarTime_c36448 == 0.0f)
        gLoadingBarTime_c36448 = (float)Func_637260() / (float)1000.0 - g_c3643c;
}

// one loading screen frame
char g_c36378[16]; // 0xc36378
// 0x59cae0
void Func_59cae0(const char* text) { strcpy(g_c36378, text); }

// 0x59ce60
void RenderLoadingScreen_59ce60(int unused) {
    if (!RwCameraBeginUpdate(gRwCamera))
        return;
    SetDefaultRenderStates();
    RwRenderStateSet(0xc, 1);
    DrawLoadingScreen();
    if (gLoadingScreenIndex > 0 && (!gLoadingFading || gLoadingScreenIndex != 1))
        DrawLoadingBar();
    RwCameraEndUpdate(gRwCamera);
    ShowFrame(gRwCamera);
}

// Fades the loading screen in over 50 frames (alpha 0, 5, ... 245), then one frame at 255.
// 0x59d160
void Func_59d160(int unused) {
    gField_c3642e = true;
    if (gLoadingScreenIndex == -1)
        gLoadingScreenIndex = 0;
    gLoadingFading = true;
    for (unsigned i = 0; i < 50; i++) {
        gLoadingAlpha = (unsigned char)(int)(i * 5.0f);
        RenderLoadingFrame();
    }
    gLoadingAlpha = 0xff;
    RenderLoadingFrame();
    gLoadingFading = false;
}

// Shows the loading screen for 200 frames at full alpha, then fades it out over 51 frames.
// 0x59d2b0
void Func_59d2b0(int unused) {
    gField_c3642e = true;
    gLoadingFading = true;
    for (int i = 200; i; i--) {
        gLoadingAlpha = 0xff;
        RenderLoadingFrame();
    }
    for (int k = 50; k >= 0; k--) {
        gLoadingAlpha = (unsigned char)(int)(k * 5.0);
        RenderLoadingFrame();
    }
    gField_c3642e = true;
}
extern bool gLoadingInited; // 0xc36428
// (audio: loading music fade)
extern CAudioEngine AudioEngine; // 0x93c998
void RemoveTxdSlot(int slot);          // 0x766310
// 0x59c820
void FreeLoadingSprites_54b(int unused) {
    gLoadingInited = false;
    for (int i = 0; i < 7; ++i)
        if (gLoadingSprites[i].m_pTexture)
            gLoadingSprites[i].DeleteTexture();
    int slot = FindTxdSlot("loadscs");
    if (slot != -1) {
        RemoveTxd(slot);
        RemoveTxdSlot(slot);
    }
}

// next loading screen (or, with last set, the final fade out): 20 frames, a 50-frame cross fade,
// one frame at full alpha; at the end the screens are unloaded
// 0x59d3f0
void NextLoadingScreen_59d3f0(int last) {
    gLoadingFading = true;
    if (last) {
        gField_c3642f = true;
    } else {
        if (++gLoadingScreenIndex >= 6)
            gLoadingScreenIndex = 6;
    }
    for (int i = 20; i; i--) {
        gLoadingAlpha = 0;
        RenderLoadingFrame();
    }
    for (unsigned i = 0; i < 0x32; i++) {
        gLoadingAlpha = (unsigned char)(int)(i * 5.0f);
        if (last || gField_c3642e)
            AudioEngine.ServiceLoadingTune(gField_c3642f ? (255.0f - gLoadingAlpha) / 255.0f : 1.0f);
        RenderLoadingFrame();
    }
    gLoadingAlpha = 0xff;
    RenderLoadingFrame();
    gField_c3642e = false;
    gLoadingFading = false;
    if (last) {
        gLoadingInited = false;
        for (int i = 0; i < 7; i++)
            if (gLoadingSprites[i].m_pTexture)
                gLoadingSprites[i].DeleteTexture();
        int slot = FindTxdSlot("loadscs");
        if (slot != -1) {
            RemoveTxd(slot);
            RemoveTxdSlot(slot);
        }
    }
}

int gLoadingCount_940a08 = -1; // 0x940a08 loading steps so far (0x8c in all)
int gLoadingFirst_940a0c = -1; // 0x940a0c step of the first screen change, -1 before
extern float gLoadingProgress;   // 0xc36440: percent
extern float gLoadingLastTime;   // 0xc3644c: seconds
DWORD GetTimeMsPrecise();        // 0x779260
// one loading step: progress, a new screen every 5.5 s (6 s after the first), the final fade at
// step 0x8c, else just a frame
// 0x59d660
void LoadingScreenStep() {
    if (gLoadingInited == 0)
        return;
    gLoadingCount_940a08++;
    if (gLoadingFirst_940a0c != -1)
        gLoadingProgress = (float)(gLoadingCount_940a08 - gLoadingFirst_940a0c) * (float)100.0 /
                           (float)(0x8c - gLoadingFirst_940a0c);
    float t = (float)GetTimeMsPrecise() / (float)1000.0;
    float d = t - gLoadingLastTime;
    if (gLoadingCount_940a08 == 0x8c) {
        NextLoadingScreen_59d3f0(1);
        return;
    }
    if (gLoadingScreenIndex == 0 ? d >= 5.5f : d >= 6.0f) {
        NextLoadingScreen_59d3f0(0);
        gLoadingLastTime = t;
        if (gLoadingFirst_940a0c == -1)
            gLoadingFirst_940a0c = gLoadingCount_940a08;
        return;
    }
    RenderLoadingScreen_59ce60(-1);
}

// script menus (0x418 bytes each): +0x40 type, +0x41 row labels (10 chars, 12 per column of 4),
// +0x224 / +0x2e4 per-row numbers, +0x3a4 column headers (10 each), +0x3cc title, +0x3e2 row flags,
// +0x3ee / +0x3f2 per-column alignment / colour, +0x3f6 rows, +0x3f7 columns, +0x3f8 interactive,
// +0x3f9, +0x3fc column widths, +0x40c / +0x410 position, +0x414 background, +0x415, +0x416
CMenuPanel* gMenus_c36470[2]; // 0xc36470
char gMenuUsed_c36478[2]; // 0xc36478
void Func_59ea50_59f(unsigned char menu, char a, char b, char c, char d, char e, char f, char g, char h, char i,
                     char j, char k, char l); // 0x59ea50 (rows enabled)
void Func_59f170_59f(unsigned char menu);     // 0x59f170
char gActiveScriptMenu; // 0xc3647a

// 0x59d750
void Func_59d750(unsigned char menu) {
    if (!gMenuUsed_c36478[menu])
        return;
    operator delete(gMenus_c36470[menu]);
    --g_c3647b;
    gMenuUsed_c36478[menu] = 0;
    gActiveScriptMenu = 0;
    if (!gMenuUsed_c36478[0]) {
        signed char a = 0;
        do {
            if (a >= 2)
                break;
            a++;
        } while (!gMenuUsed_c36478[a]);
        gActiveScriptMenu = a;
        if (a == 2)
            gActiveScriptMenu = 0;
    }
}

// 0x59d7c0
char Func_59d7c0_8d8(int id) {
    unsigned char menu = (unsigned char)id;
    if (gMenuUsed_c36478[menu])
        return gMenus_c36470[menu]->m_nAcceptedRow;
    return (char)0x9d;
}

// 0x59d7f0
char Func_59d7f0_8d7(int id) {
    unsigned char menu = (unsigned char)id;
    if (gMenuUsed_c36478[menu])
        return gMenus_c36470[menu]->m_nSelectedRow;
    return (char)0x9d;
}

// 0x59eca0
void Func_59eca0(unsigned char menu, unsigned char row, char flag) {
    gMenus_c36470[menu]->m_abRowAlreadyBought[row] = flag;
    gMenus_c36470[menu]->m_abRowSelectable[row] = 1;
}

// 0x59ed20
void Func_59ed20(unsigned char menu, char value) { gMenus_c36470[menu]->m_abColumnInteractive[1] = value; }

// 0x59ed40
void Func_59ed40(unsigned char menu, float* x, float* y) {
    *x = gMenus_c36470[menu]->m_vPosnX;
    *y = gMenus_c36470[menu]->m_vPosnY;
}

// a menu's column (head and 12 row labels, NULL = empty); its row numbers -1; column 0 sets the row
// count (up to the last labelled row)
// 0x59ee90
void Func_59ee90(unsigned char menu, unsigned char col, const char* head, const char* r0, const char* r1,
                 const char* r2, const char* r3, const char* r4, const char* r5, const char* r6, const char* r7,
                 const char* r8, const char* r9, const char* r10, const char* r11) {
    // copies a string with its NUL, or writes an empty one (inlined by the original's strcpy loops)
#define COPY_OR_EMPTY(dst, src)     \
    do {                            \
        if (src) {                  \
            char* d_ = (dst);       \
            const char* s_ = (src); \
            char c_;                \
            do {                    \
                c_ = *s_;           \
                *d_ = c_;           \
                d_++;               \
                s_++;               \
            } while (c_ != 0);      \
        } else {                    \
            *(dst) = 0;             \
        }                           \
    } while (0)
    CMenuPanel* m = gMenus_c36470[menu];
    COPY_OR_EMPTY(m->m_aacColumnHeaders[col], head);
    char* lab = m->m_aaacRowTitles[col][0];
    COPY_OR_EMPTY(lab + 0 * 10, r0);
    COPY_OR_EMPTY(lab + 1 * 10, r1);
    COPY_OR_EMPTY(lab + 2 * 10, r2);
    COPY_OR_EMPTY(lab + 3 * 10, r3);
    COPY_OR_EMPTY(lab + 4 * 10, r4);
    COPY_OR_EMPTY(lab + 5 * 10, r5);
    COPY_OR_EMPTY(lab + 6 * 10, r6);
    COPY_OR_EMPTY(lab + 7 * 10, r7);
    COPY_OR_EMPTY(lab + 8 * 10, r8);
    COPY_OR_EMPTY(lab + 9 * 10, r9);
    COPY_OR_EMPTY(lab + 10 * 10, r10);
    COPY_OR_EMPTY(lab + 11 * 10, r11);
#undef COPY_OR_EMPTY
    for (int r = 0; r < 12; r++) {
        m->m_aanNumberInRowTitle[col][r] = -1;
        m->m_aadw2ndNumberInRowTitle[col][r] = -1;
    }
    if (col)
        return;
    m->m_nNumRows = 0;
    char n = 0;
    for (int r = 0; r < 12; r++) {
        n++;
        if (m->m_aaacRowTitles[0][r][0]) {
            m->m_nNumRows += n;
            n = 0;
        }
    }
}

// 0x59f0e0
void Func_59f0e0_9db(unsigned char menu, unsigned char col, unsigned short width) {
    gMenus_c36470[menu]->m_afColumnWidth[col] = width;
}

// 0x59f110
void Func_59f110_8d6(unsigned char menu, unsigned char col, unsigned char value) {
    gMenus_c36470[menu]->m_anColumnAlignment[col] = value;
}

// 0x59f130
void Func_59f130(unsigned char menu, unsigned char col, unsigned char value) {
    gMenus_c36470[menu]->m_anColumnHeaderAlignment[col] = value;
}

// 0x59f150
void Func_59f150_90e(unsigned char menu, unsigned char value) {
    gMenus_c36470[menu]->m_nSelectedRow = value;
}

// 0x59f330
unsigned char Func_59f330_a22(unsigned char menu, unsigned char index) {
    return (unsigned char)gMenus_c36470[menu]->m_anUsedCarColors[index];
}

// a new script menu (id = the count 0xc3647b): type 0 a list (title, up to 4 columns of width w), type 1 a
// grid (cols x cols, at most 8); other types only take a slot
// 0x59f3d0
char Func_59f3d0(unsigned char type, const char* title, float x, float y, float w, unsigned char cols, char interactive,
                 char background, char align) {
    unsigned char id = (unsigned char)g_c3647b;
    gMenus_c36470[id] = (CMenuPanel*)::operator new(sizeof(CMenuPanel));
    gMenuUsed_c36478[id] = 1;
    gMenus_c36470[id]->m_nType = type;
    switch (type) {
        case 0: {
            gMenus_c36470[id]->m_nNumRows = 0;
            gMenus_c36470[id]->m_nNumColumns = cols < 4 ? cols : 4;
            gMenus_c36470[id]->m_nSelectedRow = 0;
            gMenus_c36470[id]->m_abColumnInteractive[0] = interactive;
            gMenus_c36470[id]->m_abColumnInteractive[1] = 1;
            gMenus_c36470[id]->m_vPosnX = x;
            gMenus_c36470[id]->m_vPosnY = y;
            gMenus_c36470[id]->m_bColumnBackground = background != 0;
            if (title)
                strcpy(gMenus_c36470[id]->m_szTitle, title);
            else
                gMenus_c36470[id]->m_szTitle[0] = 0;
            gMenus_c36470[id]->m_nAcceptedRow = (char)0x9d;
            Func_59ea50_59f(id, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1);
            int k = 0;
            for (int c = 0; c < 4; c++) {
                gMenus_c36470[id]->m_afColumnWidth[c] = w;
                gMenus_c36470[id]->m_anColumnAlignment[c] = align;
                gMenus_c36470[id]->m_anColumnHeaderAlignment[c] = (char)0xff;
                gMenus_c36470[id]->m_aacColumnHeaders[c][0] = 0;
                for (int r = 0; r < 12; r++, k += 10) {
                    gMenus_c36470[id]->m_aaacRowTitles[c][r][0] = 0;
                    gMenus_c36470[id]->m_abRowAlreadyBought[r] = 0;
                }
            }
            break;
        }
        case 1:
            gMenus_c36470[id]->m_afColumnWidth[0] = w;
            gMenus_c36470[id]->m_bColumnBackground = background != 0;
            gMenus_c36470[id]->m_abColumnInteractive[0] = interactive;
            gMenus_c36470[id]->m_abColumnInteractive[1] = 1;
            gMenus_c36470[id]->m_nNumColumns = cols < 8 ? cols : 8;
            gMenus_c36470[id]->m_vPosnX = x;
            gMenus_c36470[id]->m_vPosnY = y;
            gMenus_c36470[id]->m_nAcceptedRow = (char)0x9d;
            gMenus_c36470[id]->m_nSelectedRow = 0;
            gMenus_c36470[id]->m_nNumRows = (char)(gMenus_c36470[id]->m_nNumColumns * gMenus_c36470[id]->m_nNumColumns);
            Func_59f170_59f(id);
            break;
    }
    g_c3647b++;
    return id;
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
float g_9409b4 = 0.0004f; // 0x9409b4
// 0x89af40 target: ??__Eg_c3392c@@YAXXZ
float g_c3392c = g_9409b4 * 10.0; // 0xc3392c
float g_9409e0 = 0.0004f; // 0x9409e0
// 0x89b130 target: ??__Eg_c354b4@@YAXXZ
float g_c354b4 = g_9409e0 * 10.0; // 0xc354b4
float g_9409fc = 0.0004f; // 0x9409fc
// 0x89b150 target: ??__Eg_c36308@@YAXXZ
float g_c36308 = g_9409fc * 10.0; // 0xc36308
float g_940a1c = 0.0004f; // 0x940a1c
// 0x89b260 target: ??__Eg_c36450@@YAXXZ
float g_c36450 = g_940a1c * 10.0; // 0xc36450

// 0x89b170 target: ??__EgFistSprite@@YAXXZ
// 0x89d830 target: ??__FgFistSprite@@YAXXZ
CSprite2d gFistSprite[6]; // 0xc3630c
// 0x89b280 target: ??__EgLoadingSprites@@YAXXZ
// 0x89d870 target: ??__FgLoadingSprites@@YAXXZ
CSprite2d gLoadingSprites[7]; // 0xc36454

// ---- bulk pass (agent 5): the rest of the unit, address order ----
extern char gStatNameBuf[356]; // 0xbfe9b0 scratch string buffer
short g_c0076c; // 0xc0076c (pad state, see 0x591590)
short g_c004fc; // 0xc004fc
short g_c0078a; // 0xc0078a
short g_c0051a; // 0xc0051a
void FontRender();     // 0x737b80 (jumps to 0x737150, RenderFontBuffer)
void Func_77aa40();     // 0x77aa40
void Func_552d70();     // 0x552d70

// the menu manager's ctor
// 0x588010
// __forceinline: the original's initializer of gMenu (0x89af80) has this body inlined; the compiler does not inline it by itself.
// The out-of-line copy still matches; the initializer is 88.8% (store order differs).
__forceinline CMenuMgr::CMenuMgr() {
    this->m_nPlayerNumber = 0;
    this->field_1ada = 0;
    this->field_1b06 = 0;
    this->field_1b07 = 0;
    this->field_d8 = 0;
    Func_587770(0x1b);
    Func_587770(0x24);
    this->field_e8 = 0;
    this->m_pKeyPressedCode = 0;
    this->field_1ae4 = 0;
    this->field_7c = 9;
    this->field_a8 = 0;
    this->field_cc = 0;
    g_bfc063 = 1;
    this->m_nMousePosX = this->m_mouseXUnclamped;
    this->m_controlsSelectedRow = 0;
    this->field_e5 = 1;
    this->m_nMousePosY = this->m_mouseYUnclamped;
    this->field_1af4 = 0;
    this->field_1af8 = 0;
    this->m_DisplayTheMouse = 0;
    this->field_1afc = 0x10;
    this->m_nTargetBlipIndex = 0;
    this->m_bMenuAccessWidescreen = 0;
    Func_587770(3);
    Func_587770(4);
    char track = (char)RandomTrackIndex(1, 0xd);
    this->m_fStatsScrollSpeed = 150.0f;
    this->m_nRadioStation = track;
    this->m_fMapZoom = 300.0f;
    this->field_5a = 0, this->m_bAllStreamingStuffLoaded = 0;
    this->m_vMapOriginX = 320.0f;
    this->field_e7 = 0;
    this->field_80 = 0;
    this->field_84 = 0, this->field_85 = 0;
    this->m_vMapOriginY = 224.0f;
    this->field_88 = 0;
    this->m_DisplayControllerOnFoot = 0, this->m_bDontDrawFrontEnd = 0;
    this->m_bActivateMenuNextFrame = 0;
    this->field_5c = 0;
    this->field_5f = 0, this->field_60 = 0;
    this->field_f0 = 0;
    this->m_nStatsScrollDirection = 1;
    this->m_KeyPressedCode = -1;
    this->field_20 = 1;
}

// a message page: switched to, its title / text keys set (pages 0x14 / 0x15 get their flags)
// 0x58a600
void CMenuMgr::Func_58a600(int page, const char* title, const char* text) {
    SwitchPage(page);
    switch ((char)page) {
        case 0x14:
            gMenuPages[this->m_nCurrentScreen].rows[1].field_a = 1;
            break;
        case 0x15:
            gMenuPages[this->m_nCurrentScreen].rows[1].field_a = 0x10;
            break;
    }
    strncpy(gMenuPages[this->m_nCurrentScreen].title, title, 8);
    strncpy(gMenuPages[this->m_nCurrentScreen].rows[0].key, text, 8);
}

// a whole-screen message box frame (optionally on black); unless inFrame, only when the camera update begins
// 0x58cfd0
void CMenuMgr::ShowMessage(const char* key, char black, char inFrame) {
    if (!inFrame) {
        if (!RsCameraBeginUpdate(gRwCamera))
            return;
        if (black) {
            CRect r;
            r.left = 0.0f;
            r.top = 0.0f;
            r.right = (float)gScreenW;
            r.bottom = (float)gScreenH;
            DrawRect(r, CRGBA(0, 0, 0, 0xff));
        }
    }
    Func_7569a0();
    Sprite2dInitPerFrame();
    Func_737110();
    SetDefaultRenderStates();
    CRGBA white(0xff, 0xff, 0xff, 0xff); // named: gives the original's stack slot
    if (black) {
        CRect r;
        r.left = 0.0f;
        r.top = 0.0f;
        r.right = (float)gScreenW;
        r.bottom = (float)gScreenH;
        DrawRect(r, CRGBA(0, 0, 0, 0xff));
    }
    ShowMessageBox(key, -99);
    FontRender();
}

// the menu manager's dtor
// 0x58d0c0
CMenuMgr::~CMenuMgr() {
    Func_5882f0();
}

// 0x89af80 target: ??__EgMenu@@YAXXZ
// 0x89d7d0 target: ??__FgMenu@@YAXXZ
CMenuMgr gMenu; // 0xc33938

extern int gQuitFlag; // 0xca3dbc (0: no CD)
// no game disc: the "NO_PCCD" message for a frame; a click sets +0x58 and posts event 0x1e
// 0x590410
void CMenuMgr::Func_590410() {
    BeginClearedFrame(0, 0, 0, 0, 0, 0, 0);
    if (gQuitFlag)
        return;
    Func_77aa40();
    Func_552d70();
    ShowMessage("NO_PCCD", 1, 0);
    FontRender();
    Func_54dbc0();
    CPad::GetPad(0);
    if (g_c00748 && !g_c004d8) {
        this->field_58 = 1;
        Func_637a10(0x1e, 0);
    }
}

// the selected mission pack's script and text exist; else "NO_PAK" until a key / click, pack 0
// 0x591590
bool CMenuMgr::CheckMissionPackValidMenu() {
    SetUserFilesWorkDir();
    sprintf(gStatNameBuf, "MPACK//MPACK%d//SCR.SCM", g_bffbe0);
    FILE* scr = FileOpen(gStatNameBuf, "rb");
    sprintf(gStatNameBuf, "MPACK//MPACK%d//TEXT.GXT", g_bffbe0);
    FILE* txt = FileOpen(gStatNameBuf, "rb");
    SetWorkDir("");
    if ((intptr_t)scr > 0) {
        FileClose(scr);
        if ((intptr_t)txt > 0) {
            FileClose(txt);
            return true;
        }
    } else if ((intptr_t)txt > 0) {
        FileClose(txt);
    }
    Func_57a900();
    for (;;) {
        Func_77aa40();
        Func_552d70();
        ShowMessage("NO_PAK", 1, 0);
        BeginClearedFrame(0, 0, 0, 0, 0, 0, 0);
        Func_54dbc0();
        CPad::GetPad(0);
        if (g_c0076c && !g_c004fc || g_c0078a && !g_c0051a)
            break;
        CPad* pad = CPad::GetPad(0);
        if (pad->field_20 && !pad->field_50)
            break;
    }
    Func_57a910();
    g_bffbe0 = 0;
    Func_586f50();
    this->m_bActivateMenuNextFrame = 0;
    return false;
}

// a help message (text key) shown for time ms (sign '+'/'-' in front), unless the same one is up
// 0x594e20
void Func_594e20(char plus, short a, float b, float time) {
    if (g_c35de8[4][0] || gMsg[0] || gReplayMode == 1 || g_bd6f3e)
        return;
    memset(gArr_c355a8, 0, 400);
    memset(gArr_c35738, 0, 400);
    memset(gArr_c358c8, 0, 400);
    if (gHelpState && GxtStrncmp(gArr_c358c8, gArr_c355a8, 400))
        return;
    memset(gArr_c35738, 0, 400);
    gW_c35598 = a;
    g_c35590 = b;
    gHelpState = 0;
    gField_c35596 = 0;
    gField_c3552b = 0;
    gW_c35594 = (unsigned short)time; // original: inline fistp dword + 16-bit store; (unsigned char) inlines but truncates
    short* sg = (short*)gStatNameBuf;
    if (plus)
        *sg = '+';
    else
        *sg = '-';
    GxtStrcpy(gStatNameBuf, gArr_c358c8);
}

int GxtStrlen(const char* s); // 0x6cb670
// a help message from a text with a number inserted; quick: also kept as the previous / permanent one
// 0x594f60
void Func_594f60(const char* text, int number, unsigned char a, char quick) {
    char buf[0x320];
    if (g_c35de8[4][0] || gMsg[0] || gReplayMode == 1 || g_bd6f3e)
        return;
    InsertNumbers(text, number, -1, -1, -1, -1, -1, buf);
    GxtStrlen(buf);
    GxtStrncpy(gArr_c358c8, buf, 400);
    ExpandKeyTokens(gArr_c358c8);
    memset(gArr_c35738, 0, 400);
    if (!quick) {
        gHelpState = 0;
    } else {
        gHelpState = 1;
        GxtStrncpy(gArr_c355a8, gArr_c358c8, 400);
        GxtStrncpy(gArr_c35738, gArr_c358c8, 400);
    }
    g_c35590 = 0.0f;
    gField_c3552b = quick;
    gField_c35596 = a;
    gW_c35598 = 0;
    gW_c35594 = 0x3e8;
}

// the player's breath bar (flashing when item 10 flashes)
// 0x5952f0
void Func_5952f0(int player, int x, int y) {
    if (gFlashItem == 10 && !(gFrameCounter & 8))
        return;
    unsigned char cbuf[4];                                                                     // the original passes the out buffer uninitialised
    double breath = gPlayerInfos[player].m_ped->m_playerData->m_fBreath; // ped's player data, breath
    float f = (float)(breath / GetStatModifier(8));
    DrawBarChart((float)x, (float)y, (unsigned short)(int)(gScreenW / 640.0 * 62.0),
                     (unsigned char)(int)(gScreenH / 448.0 * 9.0), f * 100.0, 0, 0, 1,
                     *gHudColours.GetRGBA((CRGBA*)cbuf, 3), CRGBA(0, 0, 0, 0));
}

// the "FEC_TSK" box at the bottom left
// 0x596520
void Func_596520() {
    {
        CRect r;
        r.left = gScreenW / 640.0 * 54.0;
        r.top = gScreenH - 104.0 * (gScreenH / 448.0) - 85.0 * (gScreenH / 448.0);
        r.right = gScreenW / 640.0 * 54.0 + gScreenW / 640.0 * 64.0;
        r.bottom = gScreenH - 104.0 * (gScreenH / 448.0) - 85.0 * (gScreenH / 448.0) + 64.0 * (gScreenH / 448.0);
        gFistSprite[5].Func_757ee0(r, CRGBA(0xff, 0xff, 0xff, 0xff));
    }
    Font_736e90(0, 0);
    FontSetScale(gScreenW / 640.0 * 0.3, gScreenH / 448.0 * 0.7);
    Font_736ef0(0);
    Font_736d80((float)gScreenW);
    Font_736e80(1);
    Font_736e60(1);
    Font_736db0(CRGBA(0, 0, 0, 0xff));
    Font_736d30(2);
    unsigned char cbuf[4];
    FontSetColor(*gHudColours.GetRGBA((CRGBA*)cbuf, 4));
    double yy = gScreenH / 448.0;
    double xx = gScreenW / 640.0;
    char* s = gText.Get("FEC_TSK");
    PrintString(xx * 64.0 * 0.5 + xx * 54.0, (gScreenH - 104.0 * yy - yy * 85.0 + 64.0 * yy) - (yy + yy), s);
}

unsigned Func_41cbe0(); // 0x41cbe0
// the fade of a HUD item (0 weapon, 1 health/armour/breath, 2 money, 3 wanted): state (0 off, 1 shown,
// 2 fading in, 3 fading out, 5 forced), timer, shown time; force fades it in; the alpha (0-255)
// 0x599c70
float Func_599c70(int item, int force) {
    int shown, state, timer;
    float alpha = 255.0f;
    switch (item) {
        case 0:
            shown = gD_c3554c;
            state = gD_c35544;
            timer = gD_c35548;
            break;
        case 1:
            shown = g_c3556c;
            state = g_c35564;
            timer = g_c35568;
            break;
        case 2:
            shown = g_c3555c;
            state = g_c35554;
            timer = g_c35558;
            break;
        case 3:
            shown = g_c3553c;
            state = g_c35534;
            timer = g_c35538;
            break;
    }
    if (force && (state == 0 || state == 1 || state == 3)) {
        if (state == 0)
            timer = 0;
        state = 2;
        shown = 5;
    } else if (state == 0 || state == 5) {
        goto store;
    }
    if (state == 1) {
        timer = 1000;
        if ((float)shown > 10000.0f) {
            state = 3;
            timer = 3000;
        }
    } else if (state == 2) {
        timer += Func_41cbe0();
        if ((float)timer >= 1000.0) {
            timer = 1000;
            state = 1;
        }
        alpha = (float)(timer / 1000.0 * 255.0);
    } else if (state == 3) {
        timer -= Func_41cbe0();
        if ((float)timer <= 0.0f) {
            timer = 0;
            state = 0;
        }
        alpha = (float)(timer / 1000.0 * 255.0);
    }
    shown += (int)(gTimeStep / 50.0 * 1000.0);
store:
    switch (item) {
        case 0:
            gD_c35544 = state;
            gD_c35548 = timer;
            gD_c3554c = shown;
            break;
        case 1:
            g_c35564 = state;
            g_c35568 = timer;
            g_c3556c = shown;
            break;
        case 2:
            g_c35554 = state;
            g_c35558 = timer;
            g_c3555c = shown;
            break;
        case 3:
            g_c35534 = state;
            g_c35538 = timer;
            g_c3553c = shown;
            break;
    }
    if (alpha < 0.0f)
        alpha = 0.0f;
    if (alpha > 255.0)
        return 255.0f;
    return alpha;
}

// seconds since the loading screen started (raw: since the clock's zero)
// 0x59cb50
float Func_59cb50(char raw) {
    float t = (float)Func_637260() / 1000.0;
    if (raw)
        return t;
    return t - g_c3643c;
}

// the next loading screen (up to 6), drawn unless fading
// 0x59cdb0
void Func_59cdb0() {
    if (gLoadingScreenIndex == 6 || gLoadingFading)
        return;
    gLoadingAlpha = 0xff;
    if (RwCameraBeginUpdate(gRwCamera)) {
        SetDefaultRenderStates();
        DrawLoadingScreen();
        DrawLoadingBar();
        RwCameraEndUpdate(gRwCamera);
        ShowFrame(gRwCamera);
    }
    gLoadingScreenIndex++;
}

float gFadeStartTime; // 0xc36434 fade start time
// the loading screens start fading out
// 0x59ce10
void Func_59ce10() {
    gLoadingFading = 1;
    gLoadingAlpha = 0;
    gFadeStartTime = (float)Func_637260() / 1000.0 - g_c3643c;
}

float gLoadingStartTime; // 0xc36444 loading start
bool gField_c36431_59c; // 0xc36431
// the loading screens' step: progress from the bar time, the next screen when due, the fade in / out
// and the music volume following it
// 0x59ced0
void Func_59ced0() {
    if (gLoadingBarTime_c36448 > 0.0f) {
        float t = (float)Func_637260() / 1000.0;
        float a = t - g_c3643c;
        gLoadingProgress = ((a - gLoadingBarTime_c36448) * 100.0) / (36.0 - (gLoadingBarTime_c36448 - gLoadingStartTime));
        if (gLoadingProgress > 100.0)
            gLoadingProgress = 100.0f;
    }
    if (!gField_c36432) {
        if (g_c3642d_59c) {
            float t = (float)Func_637260() / 1000.0;
            float a = t - g_c3643c;
            if (a - gLoadingStartTime > 5.5)
                Func_59cdb0();
        } else {
            if (gLoadingProgress > gLoadingScreenIndex * 16.666666)
                Func_59cdb0();
        }
        if (gField_c36431_59c) {
            if (!gLoadingFading) {
                if (gLoadingProgress >= 100.0) {
                    gField_c36432 = 1;
                    gField_c3642f = 1;
                    Func_59ce10();
                } else {
                    gLoadingAlpha = 0xff;
                    goto volume;
                }
            }
        }
    }
    if (!gLoadingFading) {
        gLoadingAlpha = 0xff;
    } else {
        float t = (float)Func_637260() / 1000.0;
        float elapsed = t - g_c3643c - gFadeStartTime;
        float dur = 2.0f;
        if (gLoadingScreenIndex >= 0 && (g_c3642d_59c || gField_c3642e))
            dur = 0.6f;
        if (dur < elapsed) {
            gLoadingFading = 0;
            gLoadingAlpha = 0xff;
            if (g_c3642d_59c && gField_c3642f) {
                gField_c3642f = 0;
                gField_c3642e = 1;
                g_c3642d_59c = 0;
                Func_59cdb0();
            } else {
                gField_c3642e = 0;
                gField_c3642f = 0;
            }
        } else {
            gLoadingAlpha = (unsigned char)(int)(elapsed / dur * 255.0);
        }
    }
volume:
    if (!g_c3642d_59c) {
        float v;
        if (gField_c3642e)
            v = gLoadingAlpha / 255.0;
        else if (gField_c3642f)
            v = (255.0 - gLoadingAlpha) / 255.0;
        else
            v = 1.0f;
        AudioEngine.ServiceLoadingTune(v);
    }
}

void Func_59d820(unsigned char menu);              // 0x59d820
void Func_59de10(unsigned char menu, char active); // 0x59de10
void Func_59e7c0(unsigned char menu, char active); // 0x59e7c0
// a grid menu's input: accept (pad / mouse click) when the cell is enabled, arrows move by the row length
// 0x59dbf0
void Func_59dbf0(unsigned char menu) {
    CPad* pad = CPad::GetPad(0);
    if (pad->field_20 && !pad->field_50 || (gUserPause || gCodePause) && (CPad::GetPad(0), g_c0078a) && (CPad::GetPad(0), !g_c0051a)) {
        CMenuPanel* m = gMenus_c36470[menu];
        if (m->m_abRowSelectable[m->m_nSelectedRow])
            m->m_nAcceptedRow = m->m_nSelectedRow;
    }
    CMenuPanel* m = gMenus_c36470[menu];
    if (m->m_nAcceptedRow != m->m_nSelectedRow)
        m->m_nAcceptedRow = (char)0x9d;
    if (CPad::GetPad(0)->StickUpJustPushed() || gMenus_c36470[menu]->m_abColumnInteractive[1] && (pad = CPad::GetPad(0), pad->field_10) && !pad->m_OldDPadUp) {
        unsigned char c = gMenus_c36470[menu]->m_nNumColumns; // a local: the selection gets edx, the step edi
        if (gMenus_c36470[menu]->m_nSelectedRow >= c)
            gMenus_c36470[menu]->m_nSelectedRow -= c;
    }
    if (CPad::GetPad(0)->StickDownJustPushed() || gMenus_c36470[menu]->m_abColumnInteractive[1] && (pad = CPad::GetPad(0), pad->field_12) && !pad->field_42) {
        if (gMenus_c36470[menu]->m_nSelectedRow < (int)((unsigned char)gMenus_c36470[menu]->m_nNumRows - (unsigned char)gMenus_c36470[menu]->m_nNumColumns))
            gMenus_c36470[menu]->m_nSelectedRow += gMenus_c36470[menu]->m_nNumColumns;
    }
    if ((CPad::GetPad(0)->StickLeftJustPushed() || gMenus_c36470[menu]->m_abColumnInteractive[1] && (pad = CPad::GetPad(0), pad->field_14) && !pad->field_44) && gMenus_c36470[menu]->m_nSelectedRow > 0)
        gMenus_c36470[menu]->m_nSelectedRow--;
    if (!CPad::GetPad(0)->StickRightJustPushed()) {
        if (!gMenus_c36470[menu]->m_abColumnInteractive[1])
            return;
        pad = CPad::GetPad(0);
        if (!pad->field_16 || pad->field_46)
            return;
    }
    if (gMenus_c36470[menu]->m_nSelectedRow < (unsigned char)gMenus_c36470[menu]->m_nNumRows - 1)
        gMenus_c36470[menu]->m_nSelectedRow++;
}

// the selection moved to the next enabled, labelled row (wrapping to the first)
static inline void FixSelection_59e(unsigned char menu) {
    CMenuPanel* m;
    for (;;) {
        m = gMenus_c36470[menu];
        int r = m->m_nSelectedRow;
        if (m->m_abRowSelectable[r] && m->m_aaacRowTitles[0][r][0] || r >= (unsigned char)m->m_nNumRows)
            break;
        m->m_nSelectedRow++;
    }
    if (m->m_nSelectedRow >= (unsigned char)m->m_nNumRows) {
        m->m_nSelectedRow = 0;
        for (;;) {
            m = gMenus_c36470[menu];
            int r = m->m_nSelectedRow;
            if (m->m_abRowSelectable[r] && m->m_aaacRowTitles[0][r][0] || r >= (unsigned char)m->m_nNumRows)
                break;
            m->m_nSelectedRow++;
        }
    }
    m = gMenus_c36470[menu];
    if (m->m_nSelectedRow >= (unsigned char)m->m_nNumRows)
        m->m_nSelectedRow = 0;
}

// the selection moved to the next enabled, labelled row (wrapping to the first)
static __forceinline void FixSelectionInl_59e(unsigned char menu) {
    CMenuPanel* m;
    for (;;) {
        m = gMenus_c36470[menu];
        if (m->m_abRowSelectable[m->m_nSelectedRow] && m->m_aaacRowTitles[0][m->m_nSelectedRow][0] || m->m_nSelectedRow >= (unsigned char)m->m_nNumRows)
            break;
        gMenus_c36470[menu]->m_nSelectedRow++;
    }
    if (m->m_nSelectedRow >= (unsigned char)m->m_nNumRows) {
        m->m_nSelectedRow = 0;
        for (;;) {
            m = gMenus_c36470[menu];
            if (m->m_abRowSelectable[m->m_nSelectedRow] && m->m_aaacRowTitles[0][m->m_nSelectedRow][0] || m->m_nSelectedRow >= (unsigned char)m->m_nNumRows)
                break;
            gMenus_c36470[menu]->m_nSelectedRow++;
        }
    }
    m = gMenus_c36470[menu];
    if (m->m_nSelectedRow >= (unsigned char)m->m_nNumRows)
        m->m_nSelectedRow = 0;
}

// the twelve rows' enabled flags, then the selection fixed up
// 0x59ea50
void Func_59ea50_59f(unsigned char menu, char a, char b, char c, char d, char e, char f, char g, char h, char i,
                     char j, char k, char l) {
    int mi = menu;
    gMenus_c36470[mi]->m_abRowSelectable[0] = a;
    gMenus_c36470[mi]->m_abRowSelectable[1] = b;
    gMenus_c36470[mi]->m_abRowSelectable[2] = c;
    gMenus_c36470[mi]->m_abRowSelectable[3] = d;
    gMenus_c36470[mi]->m_abRowSelectable[4] = e;
    gMenus_c36470[mi]->m_abRowSelectable[5] = f;
    gMenus_c36470[mi]->m_abRowSelectable[6] = g;
    gMenus_c36470[mi]->m_abRowSelectable[7] = h;
    gMenus_c36470[mi]->m_abRowSelectable[8] = i;
    gMenus_c36470[mi]->m_abRowSelectable[9] = j;
    gMenus_c36470[mi]->m_abRowSelectable[10] = k;
    gMenus_c36470[mi]->m_abRowSelectable[11] = l;
    FixSelectionInl_59e(mi);
}

// one row's enabled flag, then the selection fixed up
// 0x59ebd0
void Func_59ebd0(unsigned char menu, unsigned char row, char on) {
    gMenus_c36470[menu]->m_abRowSelectable[row] = on;
    FixSelection_59e(menu);
}

// a column header (NULL: empty)
// 0x59ecd0
void Func_59ecd0(unsigned char menu, unsigned char col, const char* text) {
    if (text) {
        strcpy(gMenus_c36470[menu]->m_aacColumnHeaders[col], text);
        return;
    }
    gMenus_c36470[menu]->m_aacColumnHeaders[col][0] = 0;
}

static inline void CountRows_59e(CMenuPanel* m) {
    char n = 0;
    m->m_nNumRows = 0;
    for (int r = 0; r < 12; r++) {
        n++;
        if (m->m_aaacRowTitles[0][r][0]) {
            m->m_nNumRows += n;
            n = 0;
        }
    }
}

// one cell's label (NULL: empty), its numbers -1; the row count recounted
// 0x59ed70
void Func_59ed70(unsigned char menu, unsigned char col, unsigned char row, const char* text) {
    int i = col * 12 + row;
    CMenuPanel** pm = &gMenus_c36470[menu];
    if (text)
        strcpy((*pm)->m_aaacRowTitles[0][i], text);
    else
        (*pm)->m_aaacRowTitles[0][i][0] = 0;
    (*pm)->m_aanNumberInRowTitle[0][i] = -1;
    (*pm)->m_aadw2ndNumberInRowTitle[0][i] = -1;
    CountRows_59e(*pm);
}

// the same with the cell's two numbers
// 0x59ee00
void Func_59ee00(unsigned char menu, unsigned char col, unsigned char row, const char* text, int n0, int n1) {
    int i = col * 12 + row;
    CMenuPanel** pm = &gMenus_c36470[menu];
    if (text)
        strcpy((*pm)->m_aaacRowTitles[0][i], text);
    else
        (*pm)->m_aaacRowTitles[0][i][0] = 0;
    (*pm)->m_aanNumberInRowTitle[0][i] = n0;
    (*pm)->m_aadw2ndNumberInRowTitle[0][i] = n1;
    CountRows_59e(*pm);
}

unsigned gCarColours[128]; // 0xbc5bc0 (RGB); 128 entries: the gap to the next global (g_bc5dc1) is 128 * 4 + 1
// a colour grid menu: 64 car colours (+0..+0x3f of the menu), each the first not within 15 per channel
// of one taken before (the next index otherwise, giving up at 0x80)
// 0x59f170
void Func_59f170_59f(unsigned char menu) {
    CRGBAOutOfLine taken[64];
    for (int i = 0; i < 64; i++) {
        CRGBA c(0, 0, 0, 0xff);
        CRGBAOutOfLine* d = &taken[i];
        d->r = c.r;
        d->g = c.g;
        d->b = c.b;
        d->a = c.a;
    }
    unsigned char idx = 0;
    unsigned char n = 0;
    unsigned char total = 1;
    do {
        unsigned rgb = gCarColours[idx];
        unsigned char start = idx;
        CRGBA c((unsigned char)rgb, (unsigned char)(rgb >> 8), (unsigned char)(rgb >> 16), 0xff);
        bool similar = false;
        CRGBAOutOfLine* t = &taken[0];
        for (int k = total; k; k--, t++) {
            if (n && c.r > t->r - 15 && c.g > t->g - 15 && c.b > t->b - 15 && c.r < t->r + 15 && c.g < t->g + 15 && c.b < t->b + 15)
                similar = true;
        }
        if (similar) {
            idx++;
            if (idx < 0x80)
                continue;
            idx = start;
        }
        total++;
        memcpy(&taken[n], &c, 4);
        gMenus_c36470[menu]->m_anUsedCarColors[n] = idx;
        n++;
        idx = 0;
    } while (total < 0x41);
}

// every script menu deleted
// 0x59f350
void Func_59f350() {
    for (unsigned i = 0; i < 2; i++) {
        if (!gMenuUsed_c36478[i])
            continue;
        unsigned char k = (unsigned char)i;
        if (!gMenuUsed_c36478[k])
            continue;
        operator delete(gMenus_c36470[k]);
        --g_c3647b;
        gMenuUsed_c36478[k] = 0;
        char c = 0;
        gActiveScriptMenu = c;
        if (gMenuUsed_c36478[0] == c) {
            while (c < 2 && !gMenuUsed_c36478[++c]);
            gActiveScriptMenu = c;
            if (c == 2)
                gActiveScriptMenu = 0;
        }
    }
    gActiveScriptMenu = 0;
}

// a menu's input by its type (0 list, 1 grid)
// 0x59f670
void Func_59f670(unsigned char menu) {
    switch ((unsigned char)gMenus_c36470[menu]->m_nType) {
        case 0:
            Func_59d820(menu);
            break;
        case 1:
            Func_59dbf0(menu);
            break;
    }
}

// a menu drawn by its type
// 0x59f6b0
void Func_59f6b0(unsigned char menu, char active) {
    switch ((unsigned char)gMenus_c36470[menu]->m_nType) {
        case 0:
            Func_59de10(menu, active);
            break;
        case 1:
            Func_59e7c0(menu, active);
            break;
    }
}

// one menu (or, for -99, every menu with the active one last) drawn, the active / given one's input
// processed when interactive
// 0x59f6f0
void Func_59f6f0(int a) {
    char id = (char)a;
    if (id == -99) {
        unsigned char act = (unsigned char)gActiveScriptMenu;
        for (unsigned char i = 0; i < 2; i++) {
            if (i != (char)act && gMenuUsed_c36478[i]) {
                if (gMenus_c36470[i]->m_nType == 0) {
                    Func_59de10(i, 0);
                    act = (unsigned char)gActiveScriptMenu;
                } else if (gMenus_c36470[i]->m_nType == 1) {
                    Func_59e7c0(i, 0);
                    act = (unsigned char)gActiveScriptMenu;
                }
            }
        }
        if (!gMenuUsed_c36478[(char)act])
            return;
        if (gMenus_c36470[act]->m_nType == 0) {
            Func_59de10(act, 1);
            act = (unsigned char)gActiveScriptMenu;
        } else if (gMenus_c36470[act]->m_nType == 1) {
            Func_59e7c0(act, 1);
            act = (unsigned char)gActiveScriptMenu;
        }
        if (gMenus_c36470[(char)act]->m_abColumnInteractive[0]) {
            if (gMenus_c36470[act]->m_nType == 0)
                Func_59d820(act);
            else if (gMenus_c36470[act]->m_nType == 1)
                Func_59dbf0(act);
        }
    } else if (gMenuUsed_c36478[id]) {
        if (gMenus_c36470[(unsigned char)a]->m_nType == 0)
            Func_59de10((unsigned char)a, 1);
        else if (gMenus_c36470[(unsigned char)a]->m_nType == 1)
            Func_59e7c0((unsigned char)a, 1);
        if (gMenus_c36470[id]->m_abColumnInteractive[0])
            Func_59f670((unsigned char)a);
    }
}

// out = a + b (2d)
// 0x59f850
CVector2D* Func_59f850(CVector2D* out, const CVector2D* a, const CVector2D* b) {
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    return out;
}

// 0x59f870 target: ??_0CVector2D@@QAEAAV0@M@Z
CVector2D& CVector2D::operator/=(float f) {
    f = 1.0 / f;
    x = f * x;
    y = f * y;
    return *this;
}

extern short gMouseWheelUp; // 0xc00756 (mouse wheel up, see 0x59d820)
extern short g_c004e6; // 0xc004e6
extern short gMouseWheelDown; // 0xc00758 (mouse wheel down)
extern short g_c004e8; // 0xc004e8
static inline bool RowSelectable_59d(CMenuPanel* m, int r) { return m->m_abRowSelectable[r] && m->m_aaacRowTitles[0][r][0]; }
// a list menu's input: the active menu kept on a used one, accept / back sounds, up / down (pad, mouse
// wheel) to the previous / next enabled labelled row, wrapping
// 0x59d820
void Func_59d820(unsigned char menu) {
    if (gActiveScriptMenu < 0)
        gActiveScriptMenu = 1;
    while (!gMenuUsed_c36478[gActiveScriptMenu] && gActiveScriptMenu > 0)
        gActiveScriptMenu--;
    if (gActiveScriptMenu >= 2)
        gActiveScriptMenu = 0;
    while (!gMenuUsed_c36478[gActiveScriptMenu] && gActiveScriptMenu < 2)
        gActiveScriptMenu++;
    CPad* pad = CPad::GetPad(0);
    if (pad->field_1e && !pad->field_4e && !gUserPause && !gCodePause)
        AudioEngine.ReportFrontendAudioEvent(2, 0.0f, 1.0f);
    pad = CPad::GetPad(0);
    if (pad->field_20 && !pad->field_50 || (gUserPause || gCodePause) && (CPad::GetPad(0), g_c0078a) && (CPad::GetPad(0), !g_c0051a)) {
        if (!gUserPause && !gCodePause)
            AudioEngine.ReportFrontendAudioEvent(1, 0.0f, 1.0f);
        CMenuPanel* m = gMenus_c36470[menu];
        if (m->m_abRowSelectable[m->m_nSelectedRow])
            m->m_nAcceptedRow = m->m_nSelectedRow;
    }
    CMenuPanel* m = gMenus_c36470[menu];
    if (m->m_nAcceptedRow != m->m_nSelectedRow)
        m->m_nAcceptedRow = (char)0x9d;
    if ((unsigned char)gMenus_c36470[menu]->m_nNumRows <= 1)
        return;
    if (CPad::GetPad(0)->StickUpJustPushed() || gMenus_c36470[menu]->m_abColumnInteractive[1] && (pad = CPad::GetPad(0), pad->field_10) && !pad->m_OldDPadUp || (gUserPause || gCodePause) && (CPad::GetPad(0), gMouseWheelUp) && (CPad::GetPad(0), !g_c004e6)) {
        AudioEngine.ReportFrontendAudioEvent(3, 0.0f, 1.0f);
        char c;
        do {
            gMenus_c36470[menu]->m_nSelectedRow--;
            m = gMenus_c36470[menu];
            c = m->m_nSelectedRow;
            if (RowSelectable_59d(m, c))
                break;
        } while (c >= 0);
    }
    if (CPad::GetPad(0)->StickDownJustPushed() || gMenus_c36470[menu]->m_abColumnInteractive[1] && (pad = CPad::GetPad(0), pad->field_12) && !pad->field_42 || (gUserPause || gCodePause) && (CPad::GetPad(0), gMouseWheelDown) && (CPad::GetPad(0), !g_c004e8)) {
        AudioEngine.ReportFrontendAudioEvent(3, 0.0f, 1.0f);
        int r;
        do {
            gMenus_c36470[menu]->m_nSelectedRow++;
            m = gMenus_c36470[menu];
            r = m->m_nSelectedRow;
            if (RowSelectable_59d(m, r))
                break;
        } while (r < (unsigned char)m->m_nNumRows);
    }
    m = gMenus_c36470[menu];
    if (m->m_nSelectedRow < 0) {
        m->m_nSelectedRow = m->m_nNumRows - 1;
        for (;;) {
            m = gMenus_c36470[menu];
            char c = m->m_nSelectedRow;
            if (RowSelectable_59d(m, c) || c < 0)
                break;
            m->m_nSelectedRow--;
        }
    }
    m = gMenus_c36470[menu];
    if (m->m_nSelectedRow >= (unsigned char)m->m_nNumRows) {
        m->m_nSelectedRow = 0;
        for (;;) {
            m = gMenus_c36470[menu];
            int r = m->m_nSelectedRow;
            if (RowSelectable_59d(m, r) || r >= (unsigned char)m->m_nNumRows)
                break;
            m->m_nSelectedRow++;
        }
    }
}

// a colour grid menu drawn: the window (when it has a background; faded when not active), each cell's
// car colour inset by 3, the selected one framed in light grey
// 0x59e7c0
void Func_59e7c0(unsigned char menu, char active) {
    unsigned char fade = 0;
    if (!active)
        fade = 0x78;
    CMenuPanel* m = gMenus_c36470[menu];
    if (m->m_bColumnBackground) {
        float y = m->m_vPosnY;
        float size = (unsigned char)m->m_nNumColumns * m->m_afColumnWidth[0];
        float right = m->m_vPosnX + size;
        float bottom = size + y;
        CRect r;
        r.left = m->m_vPosnX;
        r.top = y;
        r.right = right;
        r.bottom = bottom;
        gMenu.DrawWindow_587b40(&r, 0, fade, CRGBA(0, 0, 0, 0xbe), 0, true);
    }
    m = gMenus_c36470[menu];
    unsigned char cols = m->m_nNumColumns;
    unsigned char idx = 0;
    for (unsigned char row = 0; row < cols; row++) {
        double dRow = row;
        for (unsigned char col = 0; col < (unsigned char)m->m_nNumColumns; col++) {
            unsigned rgb = gCarColours[(unsigned char)m->m_anUsedCarColors[idx]];
            float w = m->m_afColumnWidth[0];
            if (idx == m->m_nSelectedRow) {
                CRect r;
                r.left = col * w + m->m_vPosnX;
                r.bottom = m->m_vPosnY + w + w * dRow;
                r.right = m->m_vPosnX + w + col * w;
                r.top = m->m_vPosnY + w * dRow;
                DrawRect(r, CRGBA(0xe1, 0xe1, 0xe1, 0xff));
            }
            m = gMenus_c36470[menu];
            w = m->m_afColumnWidth[0];
            double fy = gScreenH / 448.0 * 3.0;
            double fx = gScreenW / 640.0 * 3.0;
            CRect r;
            r.top = m->m_vPosnY + fy + w * dRow;
            r.right = m->m_vPosnX + w - fx + col * w;
            r.bottom = m->m_vPosnY + w - fy + w * dRow;
            r.left = fx + m->m_vPosnX + col * w;
            DrawRect(r, CRGBA(rgb, rgb >> 8, rgb >> 16, 0xff));
            m = gMenus_c36470[menu];
            idx++;
        }
        m = gMenus_c36470[menu];
        cols = m->m_nNumColumns;
    }
}

static inline CRGBA HudColourFaded_59e(int i, unsigned char fade) {
    unsigned* colours = gHudColours.m_colours;
    unsigned char* c = (unsigned char*)&colours[i];
    return CRGBA(c[0] - fade, c[1] - fade, c[2] - fade, 0xff);
}
// x of a list menu column's text by its alignment (0 centred, 2 right, else left)
static inline float ColumnX_59e(CMenuPanel* m, int col, unsigned short xoff, char align) {
    if (align == 0)
        return m->m_afColumnWidth[col] * 0.5 + xoff + gScreenW / 640.0 * 10.0 + m->m_vPosnX;
    if (align == 2)
        return xoff + gScreenW / 640.0 * 10.0 + m->m_vPosnX + m->m_afColumnWidth[col];
    return xoff + gScreenW / 640.0 * 10.0 + m->m_vPosnX;
}
// a list menu drawn: window with the title, column headers, then each row's cells in the colour of their
// state (selected, flagged, enabled, disabled), with their numbers; text shrunk to fit the column
// 0x59de10
void Func_59de10(unsigned char menu, char active) {
    double sy = gScreenH / 448.0;
    unsigned short rowY = (unsigned short)(int)(sy * 20.0);
    unsigned char fade = 0;
    if (!active)
        fade = 0x78;
    CMenuPanel* m = gMenus_c36470[menu];
    if (m->m_bColumnBackground) {
        unsigned short width = 0;
        unsigned char head = 0x32;
        for (int c = 0; c < (unsigned char)m->m_nNumColumns; c++) {
            width = (unsigned short)(int)((float)width + m->m_afColumnWidth[c]);
            if (m->m_aacColumnHeaders[c][0]) {
                head = 0x46;
                rowY = (unsigned short)(int)(sy * 40.0);
            }
        }
        CRect r;
        r.top = m->m_vPosnY;
        r.right = (float)width + gScreenW / 640.0 * 20.0 + m->m_vPosnX;
        r.bottom = sy * 16.0 * (unsigned char)m->m_nNumRows + m->m_vPosnY + head * sy;
        r.left = m->m_vPosnX;
        gMenu.DrawWindow_587b40(&r, gMenus_c36470[menu]->m_szTitle, fade, CRGBA(0, 0, 0, 0xbe), 0, true);
    }
    Font_736d30(1);
    FontSetScale(gScreenW / 640.0 * 0.52, gScreenH / 448.0);
    Func_736e40(2);
    Font_736db0(CRGBA(0, 0, 0, 0xff));
    Font_736ef0(0);
    m = gMenus_c36470[menu];
    for (unsigned char col = 0; col < (unsigned char)m->m_nNumColumns; col++) {
        if (m->m_aacColumnHeaders[col][0]) {
            char align = m->m_anColumnHeaderAlignment[col];
            if (align < 0)
                align = m->m_anColumnAlignment[col];
            Font_736ef0(align);
            unsigned char g = 0xe1 - fade;
            FontSetColor(CRGBA(g, g, g, 0xff));
            unsigned short xoff = 0;
            for (int c = 0; c < col; c++)
                xoff = (unsigned short)(int)((float)xoff + gMenus_c36470[menu]->m_afColumnWidth[c]);
            m = gMenus_c36470[menu];
            char* text = gText.Get(m->m_aacColumnHeaders[col]);
            float y = gScreenH / 448.0 * 20.0 + m->m_vPosnY;
            PrintString(ColumnX_59e(m, col, xoff, align), y, text);
        }
        m = gMenus_c36470[menu];
    }
    m = gMenus_c36470[menu];
    for (unsigned char row = 0; row < (unsigned char)m->m_nNumRows; row++) {
        for (unsigned char col = 0; col < (unsigned char)m->m_nNumColumns; col++) {
            int i = row + col * 12;
            if (!m->m_aaacRowTitles[0][i][0])
                continue;
            int colour;
            if (m->m_abColumnInteractive[0]) {
                if (row == m->m_nSelectedRow && m->m_abRowSelectable[row])
                    colour = 3;
                else if (m->m_abRowAlreadyBought[row])
                    colour = 1;
                else if (m->m_abRowSelectable[row])
                    colour = 12;
                else
                    colour = 8;
            } else if (m->m_abRowAlreadyBought[row]) {
                colour = 1;
            } else if (m->m_abRowSelectable[row]) {
                colour = 3;
            } else {
                colour = 12;
            }
            FontSetColor(HudColourFaded_59e(colour, fade));
            m = gMenus_c36470[menu];
            char* label = m->m_aaacRowTitles[0][i];
            if (*label) {
                char buf[0x1c8];
                InsertNumbers(gText.Get(label), m->m_aanNumberInRowTitle[0][i], m->m_aadw2ndNumberInRowTitle[0][i], -1, -1,
                              -1, -1, buf);
                Font_736ef0(gMenus_c36470[menu]->m_anColumnAlignment[col]);
                ExpandKeyTokens(buf);
                float scale = 0.52f;
                FontSetScale(gScreenW / 640.0 * 0.52, gScreenH / 448.0);
                while (gMenus_c36470[menu]->m_afColumnWidth[col] < Func_737a70(buf, true, false)) {
                    scale -= 0.05;
                    FontSetScale(gScreenW / 640.0 * scale, gScreenH / 448.0);
                }
                unsigned short xoff = 0;
                for (int c = 0; c < col; c++)
                    xoff = (unsigned short)(int)((float)xoff + gMenus_c36470[menu]->m_afColumnWidth[c]);
                m = gMenus_c36470[menu];
                float y = (float)rowY + m->m_vPosnY;
                PrintString(ColumnX_59e(m, col, xoff, m->m_anColumnAlignment[col]), y, buf);
            }
            m = gMenus_c36470[menu];
        }
        rowY = (unsigned short)(int)((double)rowY + gScreenH / 448.0 * 16.0);
        m = gMenus_c36470[menu];
    }
}

void GetTextRect_7380b0(CRect* r, float x, float y, const char* s); // 0x7380b0 the text's screen rect
// a help box: the text (in a dark box sized to it) at (x, y) within width w, with the title above
// 0x58cbc0
void CMenuMgr::Func_58cbc0(float x, float y, float w, const char* title, const char* text, char align) {
    CRect r;
    r.left = 1000000.0f;
    r.top = 1000000.0f;
    r.bottom = -1000000.0f;
    r.right = -1000000.0f;
    double xr = x + w;
    Font_736d70((float)(xr - gScreenW / 640.0 * 10.0));
    double xl = x - w;
    Font_736d90((float)(gScreenW / 640.0 * 10.0 + xl));
    Font_736d80((float)(w - (gScreenW / 640.0 * 10.0 + gScreenW / 640.0 * 10.0)));
    Font_736d30(1);
    Font_736ef0(align);
    float sy = gScreenH == 448 ? 1.0f : (float)(gScreenH * 0.0022321429);
    float sx = gScreenW == 640 ? 0.7f : (float)(gScreenW * 0.00109375);
    FontSetScale(sx, sy);
    GetTextRect_7380b0(&r, x, y, gText.Get(text));
    r.left = r.left - 4.0;
    float h = gScreenH == 448 ? 22.0f : (float)(gScreenH * 0.049107142);
    r.top = h + r.top;
    DrawRect(r, CRGBA(0, 0, 0, 0xbe));
    FontSetColor(CRGBA(0xe1, 0xe1, 0xe1, 0xff));
    Font_736db0(CRGBA(0, 0, 0, 0xff));
    Font_736e60(2);
    Font_736ef0(1);
    Font_736d30(0);
    Func_736c20(gScreenW / 640.0 * 1.1, gScreenH / 448.0 * 1.4);
    Font_736d70(r.right);
    if (title && *title)
        PrintString(gScreenW / 640.0 * 20.0 + r.left, r.bottom - gScreenH / 448.0 * 16.0, gText.Get(title));
    if (text && *text) {
        Font_736d70((float)(xr - gScreenW / 640.0 * 10.0));
        Font_736d90((float)(gScreenW / 640.0 * 10.0 + xl));
        Font_736d80((float)(w - (gScreenW / 640.0 * 10.0 + gScreenW / 640.0 * 10.0)));
        Font_736d30(1);
        Font_736ef0(align);
        sy = gScreenH == 448 ? 1.0f : (float)(gScreenH * 0.0022321429);
        sx = gScreenW == 640 ? 0.7f : (float)(gScreenW * 0.00109375);
        FontSetScale(sx, sy);
        CRGBA c(0, 0, 0, 0);
        FontSetColor(*gHudColours.GetRGBA(&c, 3));
        Func_736e40(2);
        Font_736db0(CRGBA(0, 0, 0, 0xff));
        PrintString(x, gScreenH / 448.0 * 15.0 + y, gText.Get(text));
    }
}

extern char gStatsC[8];                     // 0xc0bc28 the last mission's text key ("" at the start)
extern short gCurrStatId;                      // 0xc0c6f4 (the value is a percentage when set)
int GetCriminalRatingRank();                          // 0x56f710 the criminal rating's rank
int FormatStatLine(int i, unsigned char page); // 0x571120 stat line i of a page into 0xca7c48 / 0xca7a20 (99999: the line count)
// the stats page written to stats.html (in the user files), then the page's "saved" message state
// 0x591c50
void CMenuMgr::Func_591c50() {
    char date[12];
    SetUserFilesWorkDir();
    _strdate(date);
    char* last = gText.Get(gStatsC[0] ? (const char*)gStatsC : "ITBEG");
    FILE* f = fopen("stats.html", "w");
    if (f) {
        fprintf(f, "<title>Grand Theft Auto San Andreas Stats</title>\n");
        fprintf(f, "<body bgcolor=\"#000000\" leftmargin=\"10\" topmargin=\"10\" marginwidth=\"10\" marginheight=\"10\">\n");
        fprintf(f, "<table width=\"560\" align=\"center\" border=\"0\" cellpadding=\"5\" cellspacing=\"0\">\n");
        fprintf(f, "<tr align=\"center\" valign=\"top\"> \n");
        fprintf(f, "<td height=\"59\" colspan=\"2\" bgcolor=\"#000000\"><div align=\"center\"><font color=\"#FFFFFF\" size=\"5\" face=\"Arial, \n");
        fprintf(f, "Helvetica, sans-serif\">-------------------------------------------------------------------</font><font \n");
        fprintf(f, "size=\"5\" face=\"Arial, Helvetica, sans-serif\"><br>\n");
        fprintf(f, "<strong><font color=\"#FFFFFF\">GRAND THEFT AUTO SAN ANDREAS ");
        fprintf(f, "%s</font></strong><br><font\n", _strupr(GxtToAnsi(gText.Get("FEH_STA"), 0)));
        fprintf(f, "color=\"#FFFFFF\">-------------------------------------------------------------------</font></font></div></td> </tr>\n");
        fprintf(f, "<tr align=\"center\" valign=\"top\" bgcolor=\"#000000\">     <td height=\"22\" colspan=\"2\">&nbsp;</td>  </tr>\n");
        fprintf(f, "<tr align=\"center\" valign=\"top\" bgcolor=\"#000000\"> \n");
        fprintf(f, "<td height=\"40\" colspan=\"2\"> <p><font color=\"#F0000C\" size=\"2\" face=\"Arial, Helvetica, sans-serif\"><strong><font color=\"#F0000C\" size=\"1\">%s: \n",
                GxtToAnsi(gText.Get("FES_DAT"), 0));
        fprintf(f, "%s</font><br>        %s: </strong>", date, GxtToAnsi(gText.Get("FES_CMI"), 0));
        fprintf(f, "%s<strong><br></strong> </font></p></td></tr>\n", _strupr(GxtToAnsi(last, 0)));
        fprintf(f, "<tr align=\"center\" valign=\"top\" bgcolor=\"#000000\"> <td height=\"5\" colspan=\"2\"></td> </tr> <tr align=\"center\" valign=\"top\" bgcolor=\"#000000\"> \n");
        fprintf(f, "<td height=\"10\" colspan=\"2\"></td> </tr> <tr align=\"center\" valign=\"top\" bgcolor=\"#000000\"> \n");
        fprintf(f, "<td height=\"20\" colspan=\"2\"><font color=\"#F0000C\" size=\"2\" face=\"Arial, Helvetica, sans-serif\"><strong>%s</strong>\n",
                GxtToAnsi(gText.Get("CRIMRA"), 0));
        Func_735cb0(gGxtBuf, Func_570ae0());
        char* rating = GxtToAnsi(gGxtBuf, 0);
        fprintf(f, "%s (%d)</font></td>  </tr>  <tr align=\"left\" valign=\"top\" bgcolor=\"#000000\"><td height=\"10\" colspan=\"2\"></td>  </tr>\n",
                rating, GetCriminalRatingRank());
        unsigned char page = 0;
        int p = 0;
        do {
            int lines = FormatStatLine(99999, page);
            fprintf(f, "</font></strong></div></td> </tr> <tr align=\"left\" valign=\"top\" bgcolor=\"#000000\">  <td height=\"25\" colspan=\"2\"></td> </tr>\n");
            fprintf(f, "<tr align=\"left\" valign=\"top\"><td height=\"30\" bgcolor=\"#000000\"><font color=\"#009900\" size=\"4\" face=\"Arial, Helvetica, sans-serif\"><strong>\n");
            const char* key = 0;
            switch (p) {
                case 0: key = "FES_PLA"; break;
                case 1: key = "FES_MON"; break;
                case 2: key = "FES_WEA"; break;
                case 3: key = "FES_GAN"; break;
                case 4: key = "FES_CRI"; break;
                case 5: key = "FES_ACH"; break;
                case 6: key = "FES_MIS"; break;
                case 7: key = "FES_MSC"; break;
            }
            if (key)
                fprintf(f, "%s", GxtToAnsi(gText.Get(key), 0));
            fprintf(f, "</strong></font></td> <td width=\"500\" align=\"right\" valign=\"middle\" bgcolor=\"#000000\"> <div align=\"right\"><strong><font color=\"#FF0CCC\">\n");
            for (int i = 0; i < lines; i++) {
                FormatStatLine(i, page);
                char* label = GxtToAnsi(gGxtBuf, 0);
                if (*label)
                    fprintf(f, "</font></strong></div></td> </tr> <tr align=\"left\" valign=\"top\" bgcolor=\"#000000\">  <td height=\"10\" colspan=\"2\"></td> </tr>\n");
                fprintf(f, "<tr align=\"left\" valign=\"top\"><td width=\"500\" height=\"22\" bgcolor=\"#555555\"><font color=\"#FFFFFF\" size=\"2\" face=\"Arial, Helvetica, sans-serif\"><strong>\n");
                if (!*label)
                    fprintf(f, " ");
                else
                    fprintf(f, "%s", label);
                fprintf(f, "</strong></font></td> <td width=\"500\" align=\"right\" valign=\"middle\" bgcolor=\"#555555\"> <div align=\"right\"><strong><font color=\"#FFFFFF\">\n");
                char* value = GxtToAnsi(gGxtBuf2, 0);
                if (gCurrStatId) {
                    float pc = (float)(atoi(value) / 1000.0 * 100.0);
                    if (pc >= 100.0)
                        pc = 100.0f;
                    sprintf(value, "%0.0f%%", (double)pc);
                }
                for (char* c = value; *c; c++) {
                    if (*c == '|')
                        *c = (char)0xba;
                }
                fprintf(f, "%s", value);
            }
            p++;
            page++;
        } while (page < 8);
        fprintf(f, "</font></strong></div></td> </tr> <tr align=\"left\" valign=\"top\" bgcolor=\"#000000\">  <td height=\"10\" colspan=\"2\"></td> </tr>\n");
        fprintf(f, "</table><br><table width=\"560\" border=\"0\"  align=\"center\" cellspacing=\"0\" cellpadding=\"5\"><tr align=\"center\" valign=\"middle\" bgcolor=\"#000000\">");
        fprintf(f, "<td><font color=\"#F0000C\" size=\"2\" face=\"Arial, Helvetica, sans-serif\"><a href=\"http://www.rockstargames.com/sanandreas\">rockstargames.com/sanandreas</a></font></td>\n");
        fprintf(f, "<td><font color=\"#F0000C\" size=\"2\" face=\"Arial, Helvetica, sans-serif\"><a href=\"http://www.rockstargames.com\">rockstargames.com</a></font></td>\n");
        fprintf(f, "<td><font color=\"#F0000C\" size=\"2\" face=\"Arial, Helvetica, sans-serif\">&nbsp;<a href=\"http://www.rockstarnorth.com\">rockstarnorth.com</a></font></td></tr>\n");
        fprintf(f, "</table>\n</body>\n");
        fclose(f);
    }
    SetWorkDir("");
    this->field_1b14 = 6;
    this->field_1ae8 = 300;
}

void InsertString(char* s, const char* sub); // 0x6cbb40 the string inserted into s
void DrawQuad_758150(float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4,
                     const CRGBA& c); // 0x758150
char gBriefArrowOn_9409c5 = 1; // 0x9409c5
unsigned gBriefArrowTime_c35464; // 0xc35464
// the briefs page: the four messages up to the selected one (+8), newest at the top, with blinking arrows
// when there are older (above) / newer (below) ones
// 0x589ee0
void CMenuMgr::Func_589ee0() {
    FontSetColor(CRGBA(0xe1, 0xe1, 0xe1, 0xff));
    Font_736db0(CRGBA(0, 0, 0, 0xff));
    Font_736ef0(1);
    Font_736d30(1);
    float sy = gScreenH == 448 ? 0.7f : (float)(gScreenH * 0.0015625);
    float sx = gScreenW == 640 ? 0.49f : (float)(gScreenW * 0.000765625);
    Func_736c20(sx, sy);
    Font_736d70(gScreenW == 640 ? 560.0f : (float)(gScreenW * 0.875));
    Func_736e40(1);
    FontSetBackground(0);
    float y = 100.0f;
    for (int i = this->m_firstBriefShown; i >= (int)this->m_firstBriefShown - 3; i--) {
        tPreviousBrief* b = &gPreviousBriefs[i];
        if (b->m_pText) {
            InsertNumbers(b->m_pText, b->m_nNumber[0], b->m_nNumber[1], b->m_nNumber[2], b->m_nNumber[3], b->m_nNumber[4], b->m_nNumber[5], gGxtBuf);
            InsertString(gGxtBuf, b->m_pString);
            ExpandKeyTokens(gGxtBuf);
            float sy2 = gScreenH == 448 ? y : y / 448.0f * gScreenH;
            PrintString(ScaleX(70.0f), sy2, gGxtBuf);
            y = y + 70.0;
        }
    }
    FontSetBackground(0);
    if (!this->field_78)
        return;
    if (gTime2 - gBriefArrowTime_c35464 > 700) {
        gBriefArrowOn_9409c5 = !gBriefArrowOn_9409c5;
        gBriefArrowTime_c35464 = gTime2;
    }
    if (!gBriefArrowOn_9409c5)
        return;
    if ((unsigned char)this->m_firstBriefShown < 0x13 && gPreviousBriefs[(unsigned char)this->m_firstBriefShown + 1].m_pText) {
        float y4 = gScreenH == 448 ? 100.0f : (float)(gScreenH * 0.2232142835855484);
        float x4 = gScreenW == 640 ? 50.0f : (float)(gScreenW * 0.078125);
        float y3 = gScreenH == 448 ? 110.0f : (float)(gScreenH * 0.2455357164144516);
        float x3 = gScreenW == 640 ? 45.0f : (float)(gScreenW * 0.0703125);
        float y2 = gScreenH == 448 ? 110.0f : (float)(0.2455357164144516 * gScreenH);
        float x2 = gScreenW == 640 ? 55.0f : (float)(gScreenW * 0.0859375);
        float y1 = gScreenH == 448 ? 100.0f : (float)(gScreenH * 0.2232142835855484);
        float x1 = gScreenW == 640 ? 50.0f : (float)(0.078125 * gScreenW);
        DrawQuad_758150(x1, y1, x2, y2, x3, y3, x4, y4, CRGBA(0xe1, 0xe1, 0xe1, 0xff));
    }
    if ((unsigned char)this->m_firstBriefShown > 3) {
        float y4 = gScreenH == 448 ? 348.0f : (float)(gScreenH * 0.7767857313156128);
        float x4 = gScreenW == 640 ? 50.0f : (float)(gScreenW * 0.078125);
        float y3 = gScreenH == 448 ? 338.0f : (float)(gScreenH * 0.7544642686843872);
        float x3 = gScreenW == 640 ? 45.0f : (float)(gScreenW * 0.0703125);
        float y2 = gScreenH == 448 ? 338.0f : (float)(0.7544642686843872 * gScreenH);
        float x2 = gScreenW == 640 ? 55.0f : (float)(gScreenW * 0.0859375);
        float y1 = gScreenH == 448 ? 348.0f : (float)(0.7767857313156128 * gScreenH);
        float x1 = gScreenW == 640 ? 50.0f : (float)(0.078125 * gScreenW);
        DrawQuad_758150(x1, y1, x2, y2, x3, y3, x4, y4, CRGBA(0xe1, 0xe1, 0xe1, 0xff));
    }
}

unsigned char gStatsPage_9409c4 = 15; // 0x9409c4 the page the scroll belongs to
float gStatsScroll_9409c0 = -120.0f; // 0x9409c0
unsigned gStatsScrollTime_c35458; // 0xc35458
float Func_56f540(unsigned short stat);  // 0x56f540 a stat's value
// the stats page (+0x54, at most 8): its lines scrolling (+4 speed, +0 direction) and wrapping, faded in
// and out at the top and bottom, values as text or as a bar; the criminal rating at the top right
// 0x5885a0
void CMenuMgr::Func_5885a0() {
    float pf = (float)this->m_nCurrentScreenItem;
    if (pf >= 8.0f)
        pf = 8.0f;
    unsigned char page = (unsigned char)(int)pf;
    if (gStatsPage_9409c4 != page) {
        gStatsPage_9409c4 = page;
        gStatsScroll_9409c0 = -120.0f;
    }
    int lines = FormatStatLine(99999, page);
    Font_736d30(2);
    float sy = gScreenH == 448 ? 0.75f : (float)(gScreenH * 0.0016741071594879031);
    float sx = gScreenW == 640 ? 0.3f : (float)(gScreenW * 0.00046875);
    FontSetScale(sx, sy);
    if (gTime2 - gStatsScrollTime_c35458 > 0x28) {
        if (this->m_fStatsScrollSpeed > 0.0f) {
            if (this->m_nStatsScrollDirection) {
                float d = gScreenH == 448 ? 100.0f : (float)(gScreenH * 0.2232142835855484);
                gStatsScroll_9409c0 = d / this->m_fStatsScrollSpeed + gStatsScroll_9409c0;
            } else {
                float d = gScreenH == 448 ? 100.0f : (float)(gScreenH * 0.2232142835855484);
                gStatsScroll_9409c0 = gStatsScroll_9409c0 - d / this->m_fStatsScrollSpeed;
            }
        }
        gStatsScrollTime_c35458 = gTime2;
    }
    for (int i = 0; i < lines; i++) {
        float top = ScaleY(50.0f);
        float y = top + ScaleY(54.0f) * i - gStatsScroll_9409c0;
        while (y < top) {
            float d = (float)((lines + 7) * 54.0);
            if (gScreenH != 448)
                d = d / 448.0f * gScreenH;
            y = y + d;
        }
        float bottom = (float)gScreenH;
        while (y > bottom - top) {
            float d = (float)((lines + 7) * 54.0);
            if (gScreenH != 448)
                d = (float)(d / 448.0) * gScreenH;
            y = y - d;
        }
        float alpha = 0.0f;
        if (!(y > top) || !(ScaleY(360.0f) > y))
            continue;
        FormatStatLine(i, page);
        if (!gGxtBuf[0])
            y = (float)(y - ScaleY(37.0f));
        float f1 = ScaleY(330.0f);
        if (f1 > y && y > ScaleY(300.0f))
            alpha = (f1 - y) * 8.0;
        float f2 = ScaleY(80.0f);
        if (f2 < y && y < ScaleY(110.0f))
            alpha = (y - f2) * 8.0;
        if (y >= ScaleY(110.0f) && y <= ScaleY(300.0f))
            alpha = 255.0f;
        if (alpha > 255.0)
            alpha = 255.0f;
        unsigned char a = (unsigned char)(int)alpha;
        Font_736db0(CRGBA(0, 0, 0, a));
        Font_736e60(1);
        Font_736ef0(0);
        FontSetColor(CRGBA(0xe1, 0xe1, 0xe1, a));
        PrintString(ScaleX(450.0f), y, gGxtBuf);
        if (!gCurrStatId) {
            FontSetColor(CRGBA(0xac, 0xcb, 0xf1, a));
            float vy = ScaleY(17.0f) + y;
            PrintString(ScaleX(450.0f), vy, gGxtBuf2);
        } else {
            float v = (float)(Func_56f540(gCurrStatId) / 1000.0 * 100.0);
            if (v >= 1000.0)
                v = 1000.0f;
            CRGBA bg(0, 0, 0, 0);
            CRGBA c(0xac, 0xcb, 0xf1, a);
            unsigned char h = (unsigned char)(int)(gScreenH / 448.0 * 10.0);
            unsigned short w = (unsigned short)(int)(gScreenW / 640.0 * 100.0);
            float vy = ScaleY(17.0f) + y;
            DrawBarChart(ScaleX(400.0f), vy, w, h, v, 0, 0, 1, c, bg);
        }
    }
    Font_736e60(1);
    Font_736db0(CRGBA(0, 0, 0, 0xff));
    FontSetColor(CRGBA(0xe1, 0xe1, 0xe1, 0xff));
    Font_736d30(3);
    float ry = gScreenH == 448 ? 0.8f : (float)(gScreenH * 0.0017857142956927419);
    float rx = gScreenW == 640 ? 0.6f : (float)(gScreenW * 0.000937500037252903);
    FontSetScale(rx, ry);
    Font_736ef0(0);
    char rank[0x80];
    sprintf(gStatNameBuf, "%d", GetCriminalRatingRank());
    GxtStrcpy(gStatNameBuf, rank);
    Func_735cb0(gGxtBuf, Func_570ae0());
    float y1 = gScreenH == 448 ? 40.0f : (float)(gScreenH * 0.0892857164144516);
    float x = gScreenW == 640 ? 450.0f : (float)(gScreenW * 0.703125);
    PrintString(x, y1, gGxtBuf);
    float y2 = gScreenH == 448 ? 57.0f : (float)(gScreenH * 0.1272321492433548);
    x = gScreenW == 640 ? 450.0f : (float)(gScreenW * 0.703125);
    PrintString(x, y2, rank);
}

int Func_777250(int weaponType);                                                                                                           // 0x777250 the weapon type's skill stat
extern unsigned char gClockDayOfWeek;                                                                                                          // 0xbfd4c3 day of the week
static inline CPedIntelligence* PlayerIntel_595() { return gPlayerInfos[gPlayerIndex].m_ped->m_intelligence; } // the current player ped's intelligence
// a stat line: its label and a grey bar of the stat (0-1000 shown as percent)
static inline void StatBar_595(float x, short y, short barX, short barOff, float value) {
    DrawBarChart((float)barX, (float)(barOff + y), (unsigned short)(int)(gScreenW / 640.0 * 70.0),
                     (unsigned char)(int)(gScreenH / 448.0 * 10.0), value, 0, 0, 1, CRGBA(200, 200, 200, 0xff),
                     CRGBA(0, 0, 0, 0));
}
// the player's stats box (bottom left): stat 0x40, the lung capacity when swimming or the current
// weapon's skill, then stats 0x16, 0x17, 0x15, 0x19, and the day of the week
extern float gStatReactions_c0c138[0x3c]; // 0xc0c138 (unit_568ca0.cpp): 12.. and 46.. are the weapon skill entries, stat - 0x45
// 0x595890
void Func_595890() {
    if (gReplayMode == 1 || gCamera.field_3d)
        return;
    CPlayerPed* ped = FindPlayerPed(-1);
    int weapon = ped->m_weapons[ped->m_currentWeaponSlot].type; // the current slot's weapon type
    if (weapon == 0x20)
        weapon = 0x1c;
    Font_736e90(0, 0);
    FontSetColor(CRGBA(0xe1, 0xe1, 0xe1, 0xff));
    Font_736d70((float)(gScreenW / 640.0 * 640.0));
    Font_736d90(0.0f);
    Font_736e80(1);
    double sx = gScreenW / 640.0;
    short x = (short)(int)(sx * 10.0 + 40.0);
    short barX = (short)(int)(sx * 90.0 + 40.0);
    short barOff = (short)(int)(gScreenH / 448.0 * 5.0);
    short y;
    if (!PlayerIntel_595()->GetTaskSwim() && (weapon < 0x16 || weapon > 0x20)) {
        double sy = gScreenH / 448.0;
        double top = gScreenH - 165.0 * sy;
        CRect r;
        r.left = 40.0f;
        r.top = (float)(15.0 * sy + top);
        r.right = (float)(sx * 170.0 + 40.0);
        r.bottom = (float)(sy * 127.0 + top);
        gMenu.DrawWindow_587b40(&r, "FEH_STA", 0, CRGBA(0, 0, 0, 0xbe), 0, true);
        sy = gScreenH / 448.0;
        y = (short)(int)(gScreenH - 165.0 * sy + 15.0 * sy * 2);
    } else {
        double sy = gScreenH / 448.0;
        double top = gScreenH - 165.0 * sy;
        CRect r;
        r.left = 40.0f;
        r.top = (float)top;
        r.right = (float)(sx * 170.0 + 40.0);
        r.bottom = (float)(sy * 127.0 + top);
        gMenu.DrawWindow_587b40(&r, "FEH_STA", 0, CRGBA(0, 0, 0, 0xbe), 0, true);
        sy = gScreenH / 448.0;
        y = (short)(int)(gScreenH - 165.0 * sy + 15.0 * sy);
    }
    Font_736d30(1);
    Font_736ef0(1);
    FontSetScale(gScreenW / 640.0 * 0.35, gScreenH / 448.0 * 0.9);
    FontSetColor(CRGBA(0xe1, 0xe1, 0xe1, 0xff));
    Font_736e60(0);
    float lx = (float)x;
    PrintString(lx, (float)y, gText.Get("STAT068"));
    StatBar_595(lx, y, barX, barOff, (float)(Func_56f540(0x40) / 1000.0 * 100.0));
    y = (short)(int)(gScreenH / 448.0 * 15.0 + y);
    if (PlayerIntel_595()->GetTaskSwim()) {
        PrintString(lx, (float)y, gText.Get("STAT225"));
        StatBar_595(lx, y, barX, barOff, (float)(Func_56f540(0xe1) / 1000.0 * 100.0));
        y = (short)(int)(gScreenH / 448.0 * 15.0 + y);
    } else if ((unsigned)(weapon - 0x16) <= 10) {
        PrintString(lx, (float)y, gText.Get("CURWSKL"));
        int stat = Func_777250(weapon);
        float level = gStatReactions_c0c138[46 + stat - 0x45] * gStatReactions_c0c138[12 + stat - 0x45];
        float v = Func_56f540(stat);
        float f;
        if (v > 999.0) {
            f = 1.0f;
        } else {
            float t = (float)(gStatReactions_c0c138[12 + stat - 0x45] * 0.1 + v) / level;
            t = (float)floor(t);
            f = (float)(level / 1000.0 * t);
        }
        StatBar_595(lx, y, barX, barOff, (float)(f * 100.0));
        y = (short)(int)(gScreenH / 448.0 * 15.0 + y);
    }
    PrintString(lx, (float)y, gText.Get("STAT022"));
    StatBar_595(lx, y, barX, barOff, (float)(Func_56f540(0x16) / 1000.0 * 100.0));
    y = (short)(int)(gScreenH / 448.0 * 15.0 + y);
    PrintString(lx, (float)y, gText.Get("STAT023"));
    StatBar_595(lx, y, barX, barOff, (float)(Func_56f540(0x17) / 1000.0 * 100.0));
    y = (short)(int)(gScreenH / 448.0 * 15.0 + y);
    PrintString(lx, (float)y, gText.Get("STAT021"));
    StatBar_595(lx, y, barX, barOff, (float)(Func_56f540(0x15) / 1000.0 * 100.0));
    y = (short)(int)(gScreenH / 448.0 * 15.0 + y);
    PrintString(lx, (float)y, gText.Get("STAT025"));
    StatBar_595(lx, y, barX, barOff, (float)(Func_56f540(0x19) / 1000.0 * 100.0));
    double sy = gScreenH / 448.0;
    y = (short)(int)(sy * 15.0 + sy * 3.0 + y);
    Font_736d30(3);
    Font_736ef0(2);
    FontSetScale(gScreenW / 640.0 * 0.7, gScreenH / 448.0 * 0.7);
    Font_736e60(1);
    FontSetColor(CRGBA(200, 200, 200, 0xff));
    Font_736db0(CRGBA(0, 0, 0, 0xff));
    sprintf(gStatNameBuf, "DAY_%d", gClockDayOfWeek);
    PrintString(gScreenW / 640.0 * 160.0 + 40.0, (float)y, gText.Get(gStatNameBuf));
}
