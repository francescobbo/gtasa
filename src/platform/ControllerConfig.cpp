#define DIRECTINPUT_VERSION 0x0800
#include "JoyStruct.h"
#include "Common.h"
#include "ColourSet_577.h"
#include "ColPoint.h"
#include "Maths.h"
#include "tasks/TaskSimpleClasses.h"
#include "AEAudioPlatform.h"
#include "AEAudioData.h"
#include "DataGlobals.h"
#include "RdataConsts.h"
#include "IkMgr.h"
#include "tasks/TaskComplexClasses.h"
#include <stdio.h>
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
#include "KeyboardState.h"
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <new>
#include <windows.h>
#include <dinput.h>
#include "Matrix.h"
#include "Ped.h"
#include "Vehicle.h"
#include "RwGlobals.h"
#include "BaseModelInfo.h"
#include "StaticObjects.h"
#include "Camera.h"
#include "CHeliCamSettings.h"
#include "ControllerCameraDrafts.h"
#include "RecordBuffer.h"
#include "PlayerInfo.h"
#include "Weapon.h"
#include "Clothes.h"
#include "Bike.h"
#include "Automobile.h"
#include "Directory.h"
#include "DirEntry.h"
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
#include "Im3DVertex.h"
#include "DataGlobalsC.h"
#include "AEAudioGameState.h"
#include "Pools.h"
#include "World.h"
#include "PsGlobal.h"
#include "rw_api.h"
#include "MenuMgr.h"
#include "Vector.h"
#include "HandlingMgr.h"
#include "BugstarInterface.h"
#include "BugstarMessage.h"
#include "VehicleModelInfo.h"
#include "AccidentManager.h"

// Boundary: CControllerConfig (0x53b320-0x541470); the controller binding tables and helpers, contiguous run.
CKeyboardState gNewKeyState; // 0xc00530
extern CText gText;         // 0x949960
int FileRead(FILE* f, void* buf, int size);      // 0x5488f0
bool FileSeek(FILE* f, int offset, int origin); // 0x548930
void GxtStrcpy(const char* src, char* dst);                        // 0x735c40
void GxtStrncpy(char* dst, const char* src, unsigned short n); // 0x6cb690
// the action names (GXT strings of 0x28 bytes from +0x22d, index (offset - 0x22d) / 0x28)
int FileWrite(FILE* f, const void* buf, int size); // 0x548910
extern CText gText; // 0x949960
void InsertNumbers(const char* s, int n0, int n1, int n2, int n3, int n4, int n5, char* out); // 0x6cb9c0
char g_bfe7cc[0x20]; // 0xbfe7cc
unsigned char ToGameChar(unsigned char c);                                                    // 0x736be0
int GxtStrlen(const char* s);                                                                 // 0x6cb670
char gKeyName_bfe80c[0x32]; // 0xbfe80c
char gKeyName_bfe7ec[0x20]; // 0xbfe7ec
extern char g_bfe7cc[0x20];                                                            // 0xbfe7cc
void SendShiftKeyEvents(LPARAM* key, int down); // 0x77bd20
extern char gDebugKeyboardPad;                 // 0xc007a0
int FileRead(FILE* f, void* buf, int size);     // 0x5488f0
float GetATanOfXY(float x, float y); // 0x54cbd0 (the angle of (x, y))

// store from the original (layout not reconstructed), not matched.
// 0x89aa00 target: ??__EgControls@@YAXXZ
CControllerConfig gControls;        // 0xbfd4e0

// Mouse binding in slot 2 with priority = (bindings used) + 1; no renumbering (inlined in the original).
static void SetMouseBinding(CControllerConfig* c, int action, int button) {
    int n = 0;
    if (c->ConfigurationForAction[action][0].key != 0x420) n = 1;
    if (c->ConfigurationForAction[action][1].key != 0x420) n++;
    if (c->ConfigurationForAction[action][2].key != 0) n++;
    if (c->ConfigurationForAction[action][3].key != 0) n++;
    c->ConfigurationForAction[action][2].priority = n + 1;
    c->ConfigurationForAction[action][2].key = button;
}

// The last binding of each block stores the key before the priority in the original (sic).
static void SetMouseBindingLast(CControllerConfig* c, int action, int button) {
    int n = 0;
    if (c->ConfigurationForAction[action][0].key != 0x420) n = 1;
    if (c->ConfigurationForAction[action][1].key != 0x420) n++;
    if (c->ConfigurationForAction[action][2].key != 0) n++;
    if (c->ConfigurationForAction[action][3].key != 0) n++;
    c->ConfigurationForAction[action][2].key = button;
    c->ConfigurationForAction[action][2].priority = n + 1;
}

// the key is re-read for each use (an accessor in the original?); reading it once into a local doesn't match
static inline int GetKey_53e(CControllerConfig* c, int action, int type) { return c->ConfigurationForAction[action][type].key; }

// one bound key (slot 0/1 keyboard, 2 mouse) is down: feed the pad state at stateOffset
__forceinline void CControllerConfig::ApplyKey_540600(int key, int slot, CControllerState CPad::* stateMember) {
    CPad* pad = CPad::GetPad(0);
    bool inCar = false, special = false;
    if (FindPlayerVehicle(-1, 0)) {
        CPlayerPed* ped = FindPlayerPed(-1);
        if (ped && ped->m_pedState == 0x32) {
            inCar = true;
            if (pad->DisablePlayerControls)
                inCar = false;
        }
    }
    short mode = gCamera.m_cams[gCamera.m_nActiveCam].GetMode();
    if (mode == 0x10 || mode == 7 || mode == 8 || mode == 0x33 || mode == 0x22 || mode == 0x2e)
        special = true;
    CControllerState* st = &(CPad::GetPad(0)->*stateMember);
    if (!pad)
        return;
    if (inCar) {
        AffectControllerStateOn_ButtonDown_Driving(key, slot, st);
        if (ConfigurationForAction[10][slot].key == key)
            st->w[0xf] = 0xff;
    } else {
        AffectControllerStateOn_ButtonDown_FirstAndThirdPersonOnly(key, slot, st);
        if (special)
            AffectControllerStateOn_ButtonDown_FirstPersonOnly(key, slot, st);
        else {
            AffectControllerStateOn_ButtonDown_ThirdPersonOnly(key, slot, st);
            if (ConfigurationForAction[10][slot].key == key)
                st->w[0xf] = 0xff;
        }
    }
    AffectControllerStateOn_ButtonDown_AllStates(key, slot, st);
}

// writes the bindings: for each slot 0..3, every action's index then its 8-byte binding
// name: Android CControllerConfigManager::GetJoyButtonJustDown
// 0x53b320
int CControllerConfig::GetJoyButtonJustDown() {
    for (int i = 0; i < 16; ++i) {
        if (!m_bPadPolled) {
            if ((m_NewJoyState[0x30 + i] & 0x80) && !(m_OldJoyState[0x30 + i] & 0x80))
                return i + 1;
        } else {
            unsigned mask = 1u << i;
            if ((m_NewXInputButtons & mask) && !(m_OldXInputButtons & mask))
                return i + 1;
        }
    }
    return 0;
}

// The original addresses the table absolutely and never reads ecx (this + 0xb78).
// 0x53b370
void CControllerConfig::Func_53b370(FILE* f) {
    if (!f)
        return;
    for (int slot = 0; slot < 4; slot++)
        for (int i = 0; i < 0x3b; i++) {
            FileWrite(f, &i, 4);
            FileWrite(f, &gControls.ConfigurationForAction[i][slot], 8);
        }
}

// 0x53b3d0
void CControllerConfig::Func_53b3d0() {
    char buf[0x28];
    GxtStrcpy("PED_LOOKBEHIND", buf);
    GxtStrncpy(field_22d[14], buf, 0x28);
    GxtStrcpy("PED_CYCLE_WEAPON_LEFT", buf);
    GxtStrncpy(field_22d[3], buf, 0x28);
    GxtStrcpy("PED_CYCLE_WEAPON_RIGHT", buf);
    GxtStrncpy(field_22d[2], buf, 0x28);
    GxtStrcpy("PED_LOCK_TARGET", buf);
    GxtStrncpy(field_22d[45], buf, 0x28);
    GxtStrcpy("PED_JUMPING", buf);
    GxtStrncpy(field_22d[12], buf, 0x28);
    GxtStrcpy("PED_SPRINT", buf);
    GxtStrncpy(field_22d[13], buf, 0x28);
    GxtStrcpy("SNEAK_ABOUT", buf);
    GxtStrncpy(field_22d[17], buf, 0x28);
    GxtStrcpy("PED_CYCLE_TARGET_LEFT", buf);
    GxtStrncpy(field_22d[42], buf, 0x28);
    GxtStrcpy("PED_CYCLE_TARGET_RIGHT", buf);
    GxtStrncpy(field_22d[43], buf, 0x28);
    GxtStrcpy("PED_LOCK_TARGET", buf);
    GxtStrncpy(field_22d[45], buf, 0x28);
    GxtStrcpy("PED_CENTER_CAMERA_BEHIND_PLAYER", buf);
    GxtStrncpy(field_22d[44], buf, 0x28);
    GxtStrcpy("VEHICLE_LOOKBEHIND", buf);
    GxtStrncpy(field_22d[36], buf, 0x28);
    GxtStrcpy("PED_DUCK", buf);
    GxtStrncpy(field_22d[15], buf, 0x28);
    GxtStrcpy("PED_ANSWER_PHONE", buf);
    GxtStrncpy(field_22d[16], buf, 0x28);
    GxtStrcpy("VEHICLE_STEERLEFT", buf);
    GxtStrncpy(field_22d[20], buf, 0x28);
    GxtStrcpy("VEHICLE_STEERRIGHT", buf);
    GxtStrncpy(field_22d[21], buf, 0x28);
    GxtStrcpy("VEHICLE_STEERUP", buf);
    GxtStrncpy(field_22d[22], buf, 0x28);
    GxtStrcpy("VEHICLE_STEERDOWN", buf);
    GxtStrncpy(field_22d[23], buf, 0x28);
    GxtStrcpy("VEHICLE_LOOKLEFT", buf);
    GxtStrncpy(field_22d[34], buf, 0x28);
    GxtStrcpy("VEHICLE_LOOKRIGHT", buf);
    GxtStrncpy(field_22d[35], buf, 0x28);
    GxtStrcpy("VEHICLE_MOUSELOOK", buf);
    GxtStrncpy(field_22d[37], buf, 0x28);
    GxtStrcpy("VEHICLE_HORN", buf);
    GxtStrncpy(field_22d[29], buf, 0x28);
    GxtStrcpy("VEHICLE_HANDBRAKE", buf);
    GxtStrncpy(field_22d[31], buf, 0x28);
    GxtStrcpy("VEHICLE_ACCELERATE", buf);
    GxtStrncpy(field_22d[24], buf, 0x28);
    GxtStrcpy("VEHICLE_BRAKE", buf);
    GxtStrncpy(field_22d[25], buf, 0x28);
    GxtStrcpy("VEHICLE_RADIO_STATION_UP", buf);
    GxtStrncpy(field_22d[26], buf, 0x28);
    GxtStrcpy("VEHICLE_RADIO_STATION_DOWN", buf);
    GxtStrncpy(field_22d[27], buf, 0x28);
    GxtStrcpy("TOGGLE_SUBMISSIONS", buf);
    GxtStrncpy(field_22d[30], buf, 0x28);
    GxtStrcpy("PED_SNIPER_ZOOM_IN", buf);
    GxtStrncpy(field_22d[8], buf, 0x28);
    GxtStrcpy("PED_SNIPER_ZOOM_OUT", buf);
    GxtStrncpy(field_22d[9], buf, 0x28);
    GxtStrcpy("PED_1RST_PERSON_LOOK_LEFT", buf);
    GxtStrncpy(field_22d[32], buf, 0x28);
    GxtStrcpy("PED_1RST_PERSON_LOOK_RIGHT", buf);
    GxtStrncpy(field_22d[33], buf, 0x28);
    GxtStrcpy("PED_1RST_PERSON_LOOK_UP", buf);
    GxtStrncpy(field_22d[51], buf, 0x28);
    GxtStrcpy("PED_1RST_PERSON_LOOK_DOWN", buf);
    GxtStrncpy(field_22d[52], buf, 0x28);
    GxtStrcpy("SHOW_MOUSE_POINTER_TOGGLE", buf);
    GxtStrncpy(field_22d[57], buf, 0x28);
    GxtStrcpy("CAMERA_CHANGE_VIEW_ALL_SITUATIONS", buf);
    GxtStrncpy(field_22d[11], buf, 0x28);
    GxtStrcpy("PED_FIREWEAPON", buf);
    GxtStrncpy(field_22d[0], buf, 0x28);
    GxtStrcpy("PED_FIREWEAPON_ALT", buf);
    GxtStrncpy(field_22d[1], buf, 0x28);
    GxtStrcpy("VEHICLE_FIREWEAPON", buf);
    GxtStrncpy(field_22d[18], buf, 0x28);
    GxtStrcpy("VEHICLE_FIREWEAPON_ALT", buf);
    GxtStrncpy(field_22d[19], buf, 0x28);
    GxtStrcpy("VEHICLE_ENTER_EXIT", buf);
    GxtStrncpy(field_22d[10], buf, 0x28);
    GxtStrcpy("CONVERSATION_NO", buf);
    GxtStrncpy(field_22d[48], buf, 0x28);
    GxtStrcpy("CONVERSATION_YES", buf);
    GxtStrncpy(field_22d[47], buf, 0x28);
    GxtStrcpy("GROUP_CONTROL_FWD", buf);
    GxtStrncpy(field_22d[49], buf, 0x28);
    GxtStrcpy("GROUP_CONTROL_BWD", buf);
    GxtStrncpy(field_22d[50], buf, 0x28);
    GxtStrcpy("GO_LEFT", buf);
    GxtStrncpy(field_22d[6], buf, 0x28);
    GxtStrcpy("GO_RIGHT", buf);
    GxtStrncpy(field_22d[7], buf, 0x28);
    GxtStrcpy("GO_FORWARD", buf);
    GxtStrncpy(field_22d[4], buf, 0x28);
    GxtStrcpy("GO_BACK", buf);
    GxtStrncpy(field_22d[5], buf, 0x28);
    GxtStrcpy("VEHICLE_TURRETLEFT", buf);
    GxtStrncpy(field_22d[38], buf, 0x28);
    GxtStrcpy("VEHICLE_TURRETRIGHT", buf);
    GxtStrncpy(field_22d[39], buf, 0x28);
    GxtStrcpy("VEHICLE_TURRETUP", buf);
    GxtStrncpy(field_22d[40], buf, 0x28);
    GxtStrcpy("VEHICLE_TURRETDOWN", buf);
    GxtStrncpy(field_22d[41], buf, 0x28);
    GxtStrcpy("NETWORK_TALK", buf);
    GxtStrncpy(field_22d[46], buf, 0x28);
    GxtStrcpy("TOGGLE_DPAD", buf);
    GxtStrncpy(field_22d[54], buf, 0x28);
    GxtStrcpy("SWITCH_DEBUG_CAM_ON", buf);
    GxtStrncpy(field_22d[55], buf, 0x28);
    GxtStrcpy("TAKE_SCREEN_SHOT", buf);
    GxtStrncpy(field_22d[56], buf, 0x28);
}

// 0x53bb30
void CControllerConfig::Func_53bb30(int a0, char a1) {
    if (a0 == 1) {
        gMouseNew.lmb = a1;
        return;
    }
    if (a0 == 2) {
        gMouseNew.mmb = a1;
        return;
    }
    if (a0 == 3) {
        gMouseNew.rmb = a1;
        return;
    }
    if (a0 == 4) {
        gMouseNew.wheelUp = a1;
        return;
    }
    if (a0 == 5) {
        gMouseNew.wheelDown = a1;
        return;
    }
    if (a0 == 6) {
        gMouseNew.x1 = a1;
        return;
    }
    if (a0 == 7) {
        gMouseNew.x2 = a1;
        return;
    }
}

// 0x53bbc0
void __stdcall Draft_53bbc0(int param_1, int param_2) {
    CPad* iVar1;

    if ((param_1 != 0) && (iVar1 = CPad::GetPad(param_2), iVar1 != 0)) {
        switch (param_1) {
            case 5:
                iVar1->PCTempJoyState.LeftShoulder2 = 0xff;
                break;
            case 6:
                iVar1->PCTempJoyState.RightShoulder2 = 0xff;
                break;
            case 7:
                iVar1->PCTempJoyState.LeftShoulder1 = 0xff;
                break;
            case 8:
                iVar1->PCTempJoyState.RightShoulder1 = 0xff;
                break;
            case 9:
                iVar1->PCTempJoyState.Select = 0xff;
                break;
            case 10:
                iVar1->PCTempJoyState.ShockButtonL = 0xff;
                break;
            case 0xb:
                iVar1->PCTempJoyState.ShockButtonR = 0xff;
                break;
            case 0xc:
                if (param_2 == 1) {
                    iVar1->PCTempJoyState.Start = 0xff;
                }
                break;
            case 0xd:
                iVar1->PCTempJoyState.DPadUp = 0xff;
                break;
            case 0xe:
                iVar1->PCTempJoyState.DPadRight = 0xff;
                break;
            case 0xf:
                iVar1->PCTempJoyState.DPadDown = 0xff;
                break;
            case 0x10:
                iVar1->PCTempJoyState.DPadLeft = 0xff;
        }
        if ((AllValidWinJoys.JoyStickNum[0].wVendorID == 0x3427) && (AllValidWinJoys.JoyStickNum[0].wProductID == 0x1190)) {
            switch (param_1) {
                case 1:
                    iVar1->PCTempJoyState.ButtonTriangle = 0xff;
                    return;
                case 2:
                    iVar1->PCTempJoyState.ButtonCircle = 0xff;
                    return;
                case 3:
                    iVar1->PCTempJoyState.ButtonCross = 0xff;
                    return;
                case 4:
                    iVar1->PCTempJoyState.ButtonSquare = 0xff;
                    return;
            }
        } else {
            switch (param_1) {
                case 1:
                    iVar1->PCTempJoyState.ButtonCircle = 0xff;
                    break;
                case 2:
                    iVar1->PCTempJoyState.ButtonCross = 0xff;
                    return;
                case 3:
                    iVar1->PCTempJoyState.ButtonSquare = 0xff;
                    return;
                case 4:
                    iVar1->PCTempJoyState.ButtonTriangle = 0xff;
                    return;
            }
        }
    }
    return;
}

// 0x53bde0
void __stdcall Draft_53bde0(int param_1, int param_2) {
    CPad* iVar1;

    if ((param_1 != 0) && (iVar1 = CPad::GetPad(param_2), iVar1 != 0)) {
        switch (param_1) {
            case 5:
                iVar1->PCTempJoyState.LeftShoulder2 = 0;
                break;
            case 6:
                iVar1->PCTempJoyState.RightShoulder2 = 0;
                break;
            case 7:
                iVar1->PCTempJoyState.LeftShoulder1 = 0;
                break;
            case 8:
                iVar1->PCTempJoyState.RightShoulder1 = 0;
                break;
            case 9:
                iVar1->PCTempJoyState.Select = 0;
                break;
            case 10:
                iVar1->PCTempJoyState.ShockButtonL = 0;
                break;
            case 0xb:
                iVar1->PCTempJoyState.ShockButtonR = 0;
                break;
            case 0xc:
                if (param_2 == 1) {
                    iVar1->PCTempJoyState.Start = 0;
                }
                break;
            case 0xd:
                iVar1->PCTempJoyState.DPadUp = 0;
                break;
            case 0xe:
                iVar1->PCTempJoyState.DPadRight = 0;
                break;
            case 0xf:
                iVar1->PCTempJoyState.DPadDown = 0;
                break;
            case 0x10:
                iVar1->PCTempJoyState.DPadLeft = 0;
        }
        if ((AllValidWinJoys.JoyStickNum[0].wVendorID == 0x3427) && (AllValidWinJoys.JoyStickNum[0].wProductID == 0x1190)) {
            switch (param_1) {
                case 1:
                    iVar1->PCTempJoyState.ButtonTriangle = 0;
                    return;
                case 2:
                    iVar1->PCTempJoyState.ButtonCircle = 0;
                    return;
                case 3:
                    iVar1->PCTempJoyState.ButtonCross = 0;
                    return;
                case 4:
                    iVar1->PCTempJoyState.ButtonSquare = 0;
                    return;
            }
        } else {
            switch (param_1) {
                case 1:
                    iVar1->PCTempJoyState.ButtonCircle = 0;
                    break;
                case 2:
                    iVar1->PCTempJoyState.ButtonCross = 0;
                    return;
                case 3:
                    iVar1->PCTempJoyState.ButtonSquare = 0;
                    return;
                case 4:
                    iVar1->PCTempJoyState.ButtonTriangle = 0;
                    return;
            }
        }
    }
    return;
}

// name: Android CControllerConfigManager::ClearSimButtonPressCheckers
// 0x53bfb0
void CControllerConfig::ClearSimButtonPressCheckers() {
    char zero = 0;
    for (int j = 0; j < 4; ++j) {
        m_bStickMovementBothDown[0][j] = zero;
        m_bStickMovementBothDown[1][j] = zero;
        m_bStickMovementBothDown[2][j] = zero;
        m_bStickMovementBothDown[3][j] = zero;
    }
}

// name: Android CControllerConfigManager::GetIsKeyboardKeyDown
// 0x53bfd0
bool CControllerConfig::GetIsKeyboardKeyDown(int key) {
    if (key < 0xff) {
        CPad::GetPad(0);
        if (gNewKeyState.standardKeys[key])
            return true;
    }
    for (int i = 0; i < 12; ++i) {
        if (0x3e9 + i == key) {
            CPad::GetPad(0);
            if (gNewKeyState.fKeys[i])
                return true;
        }
    }
    switch (key) {
        case 0x3e8:
            CPad::GetPad(0);
            if (gNewKeyState.extended[0]) return true;
            break;
        case 0x3f5:
            CPad::GetPad(0);
            if (gNewKeyState.extended[1]) return true;
            break;
        case 0x3f6:
            CPad::GetPad(0);
            if (gNewKeyState.extended[2]) return true;
            break;
        case 0x3f7:
            CPad::GetPad(0);
            if (gNewKeyState.extended[3]) return true;
            break;
        case 0x3f8:
            CPad::GetPad(0);
            if (gNewKeyState.extended[4]) return true;
            break;
        case 0x3f9:
            CPad::GetPad(0);
            if (gNewKeyState.extended[5]) return true;
            break;
        case 0x3fa:
            CPad::GetPad(0);
            if (gNewKeyState.extended[6]) return true;
            break;
        case 0x3fb:
            CPad::GetPad(0);
            if (gNewKeyState.extended[7]) return true;
            break;
        case 0x3fc:
            CPad::GetPad(0);
            if (gNewKeyState.extended[8]) return true;
            break;
        case 0x3fd:
            CPad::GetPad(0);
            if (gNewKeyState.extended[9]) return true;
            break;
        case 0x3fe:
            CPad::GetPad(0);
            if (gNewKeyState.extended[10]) return true;
            break;
        case 0x410:
            CPad::GetPad(0);
            if (gNewKeyState.extended[11]) return true;
            break;
        case 0x411:
            CPad::GetPad(0);
            if (gNewKeyState.extended[12]) return true;
            break;
        case 0x409:
            CPad::GetPad(0);
            if (gNewKeyState.extended[13]) return true;
            break;
        case 0x3ff:
            CPad::GetPad(0);
            if (gNewKeyState.extended[14]) return true;
            break;
        case 0x400:
            CPad::GetPad(0);
            if (gNewKeyState.extended[15]) return true;
            break;
        case 0x402:
            CPad::GetPad(0);
            if (gNewKeyState.extended[16]) return true;
            break;
        case 0x401:
            CPad::GetPad(0);
            if (gNewKeyState.extended[17]) return true;
            break;
        case 0x40f:
            CPad::GetPad(0);
            if (gNewKeyState.extended[18]) return true;
            break;
        case 0x403:
            CPad::GetPad(0);
            if (gNewKeyState.extended[19]) return true;
            break;
        case 0x404:
            CPad::GetPad(0);
            if (gNewKeyState.extended[20]) return true;
            break;
        case 0x405:
            CPad::GetPad(0);
            if (gNewKeyState.extended[21]) return true;
            break;
        case 0x406:
            CPad::GetPad(0);
            if (gNewKeyState.extended[22]) return true;
            break;
        case 0x407:
            CPad::GetPad(0);
            if (gNewKeyState.extended[23]) return true;
            break;
        case 0x408:
            CPad::GetPad(0);
            if (gNewKeyState.extended[24]) return true;
            break;
        case 0x40a:
            CPad::GetPad(0);
            if (gNewKeyState.extended[25]) return true;
            break;
        case 0x40b:
            CPad::GetPad(0);
            if (gNewKeyState.extended[26]) return true;
            break;
        case 0x40c:
            CPad::GetPad(0);
            if (gNewKeyState.extended[27]) return true;
            break;
        case 0x40d:
            CPad::GetPad(0);
            if (gNewKeyState.extended[28]) return true;
            break;
        case 0x40e:
            CPad::GetPad(0);
            if (gNewKeyState.extended[29]) return true;
            break;
        case 0x412:
            CPad::GetPad(0);
            if (gNewKeyState.extended[30]) return true;
            break;
        case 0x413:
            CPad::GetPad(0);
            if (gNewKeyState.extended[31]) return true;
            break;
        case 0x414:
            CPad::GetPad(0);
            if (gNewKeyState.extended[32]) return true;
            break;
        case 0x415:
            CPad::GetPad(0);
            if (gNewKeyState.extended[33]) return true;
            break;
        case 0x416:
            CPad::GetPad(0);
            if (gNewKeyState.extended[34]) return true;
            break;
        case 0x418:
            CPad::GetPad(0);
            if (gNewKeyState.extended[36]) return true;
            break;
        case 0x417:
            CPad::GetPad(0);
            if (gNewKeyState.extended[35]) return true;
            break;
        case 0x419:
            CPad::GetPad(0);
            if (gNewKeyState.extended[37]) return true;
            break;
        case 0x41a:
            CPad::GetPad(0);
            if (gNewKeyState.extended[38]) return true;
            break;
        case 0x41b:
            CPad::GetPad(0);
            if (gNewKeyState.extended[39]) return true;
            break;
        case 0x41c:
            CPad::GetPad(0);
            if (gNewKeyState.extended[40]) return true;
            break;
        case 0x41d:
            CPad::GetPad(0);
            if (gNewKeyState.extended[41]) return true;
            break;
        case 0x41e:
            CPad::GetPad(0);
            if (gNewKeyState.extended[42]) return true;
            break;
        case 0x41f:
            CPad::GetPad(0);
            if (gNewKeyState.extended[43]) return true;
            break;
    }
    return false;
}

// keyboard state, 0x270 bytes: F1..F12 shorts (+0), 255 standard keys (+0x18), the special keys
// (+0x218..); the current one at 0xc00530, the previous frame's at 0xc002c0
// key pressed this frame and not in the last: < 0xff a standard key, 0x3e9.. F1..F12, else the
// special keys of 0x3e8.. (byte offsets into the state, 0: none)
// 0x53c6a0
char CControllerConfig::GetIsKeyboardKeyJustDown(int key) {
    if (key < 0xff) {
        CPad::GetPad(0);
        if (gNewKeyState.standardKeys[key]) {
            CPad::GetPad(0);
            if (!gOldKeyState.standardKeys[key])
                return 1;
        }
    }
    for (int i = 0; i < 12; i++) {
        if (0x3e9 + i == key) {
            CPad::GetPad(0);
            if (gNewKeyState.fKeys[i]) {
                CPad::GetPad(0);
                if (!gOldKeyState.fKeys[i])
                    return 1;
            }
        }
    }
    unsigned k = key - 1000;
    if (k > 0x37)
        return 0;
    switch (k) {
        case 0x0:
            CPad::GetPad(0);
            if (gNewKeyState.extended[0]) {
                CPad::GetPad(0);
                if (!gOldKeyState.extended[0]) return 1;
            }
            break;
        case 0xd:
            CPad::GetPad(0);
            if (gNewKeyState.extended[1]) {
                CPad::GetPad(0);
                if (!gOldKeyState.extended[1]) return 1;
            }
            break;
        case 0xe:
            CPad::GetPad(0);
            if (gNewKeyState.extended[2]) {
                CPad::GetPad(0);
                if (!gOldKeyState.extended[2]) return 1;
            }
            break;
        case 0xf:
            CPad::GetPad(0);
            if (gNewKeyState.extended[3]) {
                CPad::GetPad(0);
                if (!gOldKeyState.extended[3]) return 1;
            }
            break;
        case 0x10:
            CPad::GetPad(0);
            if (gNewKeyState.extended[4]) {
                CPad::GetPad(0);
                if (!gOldKeyState.extended[4]) return 1;
            }
            break;
        case 0x11:
            CPad::GetPad(0);
            if (gNewKeyState.extended[5]) {
                CPad::GetPad(0);
                if (!gOldKeyState.extended[5]) return 1;
            }
            break;
        case 0x12:
            CPad::GetPad(0);
            if (gNewKeyState.extended[6]) {
                CPad::GetPad(0);
                if (!gOldKeyState.extended[6]) return 1;
            }
            break;
        case 0x13:
            CPad::GetPad(0);
            if (gNewKeyState.extended[7]) {
                CPad::GetPad(0);
                if (!gOldKeyState.extended[7]) return 1;
            }
            break;
        case 0x14:
            CPad::GetPad(0);
            if (gNewKeyState.extended[8]) {
                CPad::GetPad(0);
                if (!gOldKeyState.extended[8]) return 1;
            }
            break;
        case 0x15:
            CPad::GetPad(0);
            if (gNewKeyState.extended[9]) {
                CPad::GetPad(0);
                if (!gOldKeyState.extended[9]) return 1;
            }
            break;
        case 0x16:
            CPad::GetPad(0);
            if (gNewKeyState.extended[10]) {
                CPad::GetPad(0);
                if (!gOldKeyState.extended[10]) return 1;
            }
            break;
        case 0x28:
            CPad::GetPad(0);
            if (gNewKeyState.extended[11]) {
                CPad::GetPad(0);
                if (!gOldKeyState.extended[11]) return 1;
            }
            break;
        case 0x29:
            CPad::GetPad(0);
            if (gNewKeyState.extended[12]) {
                CPad::GetPad(0);
                if (!gOldKeyState.extended[12]) return 1;
            }
            break;
        case 0x21:
            CPad::GetPad(0);
            if (gNewKeyState.extended[13]) {
                CPad::GetPad(0);
                if (!gOldKeyState.extended[13]) return 1;
            }
            break;
        case 0x17:
            CPad::GetPad(0);
            if (gNewKeyState.extended[14]) {
                CPad::GetPad(0);
                if (!gOldKeyState.extended[14]) return 1;
            }
            break;
        case 0x18:
            CPad::GetPad(0);
            if (gNewKeyState.extended[15]) {
                CPad::GetPad(0);
                if (!gOldKeyState.extended[15]) return 1;
            }
            break;
        case 0x1a:
            CPad::GetPad(0);
            if (gNewKeyState.extended[16]) {
                CPad::GetPad(0);
                if (!gOldKeyState.extended[16]) return 1;
            }
            break;
        case 0x19:
            CPad::GetPad(0);
            if (gNewKeyState.extended[17]) {
                CPad::GetPad(0);
                if (!gOldKeyState.extended[17]) return 1;
            }
            break;
        case 0x27:
            CPad::GetPad(0);
            if (gNewKeyState.extended[18]) {
                CPad::GetPad(0);
                if (!gOldKeyState.extended[18]) return 1;
            }
            break;
        case 0x1b:
            CPad::GetPad(0);
            if (gNewKeyState.extended[19]) {
                CPad::GetPad(0);
                if (!gOldKeyState.extended[19]) return 1;
            }
            break;
        case 0x1c:
            CPad::GetPad(0);
            if (gNewKeyState.extended[20]) {
                CPad::GetPad(0);
                if (!gOldKeyState.extended[20]) return 1;
            }
            break;
        case 0x1d:
            CPad::GetPad(0);
            if (gNewKeyState.extended[21]) {
                CPad::GetPad(0);
                if (!gOldKeyState.extended[21]) return 1;
            }
            break;
        case 0x1e:
            CPad::GetPad(0);
            if (gNewKeyState.extended[22]) {
                CPad::GetPad(0);
                if (!gOldKeyState.extended[22]) return 1;
            }
            break;
        case 0x1f:
            CPad::GetPad(0);
            if (gNewKeyState.extended[23]) {
                CPad::GetPad(0);
                if (!gOldKeyState.extended[23]) return 1;
            }
            break;
        case 0x20:
            CPad::GetPad(0);
            if (gNewKeyState.extended[24]) {
                CPad::GetPad(0);
                if (!gOldKeyState.extended[24]) return 1;
            }
            break;
        case 0x22:
            CPad::GetPad(0);
            if (gNewKeyState.extended[25]) {
                CPad::GetPad(0);
                if (!gOldKeyState.extended[25]) return 1;
            }
            break;
        case 0x23:
            CPad::GetPad(0);
            if (gNewKeyState.extended[26]) {
                CPad::GetPad(0);
                if (!gOldKeyState.extended[26]) return 1;
            }
            break;
        case 0x24:
            CPad::GetPad(0);
            if (gNewKeyState.extended[27]) {
                CPad::GetPad(0);
                if (!gOldKeyState.extended[27]) return 1;
            }
            break;
        case 0x25:
            CPad::GetPad(0);
            if (gNewKeyState.extended[28]) {
                CPad::GetPad(0);
                if (!gOldKeyState.extended[28]) return 1;
            }
            break;
        case 0x26:
            CPad::GetPad(0);
            if (gNewKeyState.extended[29]) {
                CPad::GetPad(0);
                if (!gOldKeyState.extended[29]) return 1;
            }
            break;
        case 0x2a:
            CPad::GetPad(0);
            if (gNewKeyState.extended[30]) {
                CPad::GetPad(0);
                if (!gOldKeyState.extended[30]) return 1;
            }
            break;
        case 0x2b:
            CPad::GetPad(0);
            if (gNewKeyState.extended[31]) {
                CPad::GetPad(0);
                if (!gOldKeyState.extended[31]) return 1;
            }
            break;
        case 0x2c:
            CPad::GetPad(0);
            if (gNewKeyState.extended[32]) {
                CPad::GetPad(0);
                if (!gOldKeyState.extended[32]) return 1;
            }
            break;
        case 0x2d:
            CPad::GetPad(0);
            if (gNewKeyState.extended[33]) {
                CPad::GetPad(0);
                if (!gOldKeyState.extended[33]) return 1;
            }
            break;
        case 0x2e:
            CPad::GetPad(0);
            if (gNewKeyState.extended[34]) {
                CPad::GetPad(0);
                if (!gOldKeyState.extended[34]) return 1;
            }
            break;
        case 0x30:
            CPad::GetPad(0);
            if (gNewKeyState.extended[36]) {
                CPad::GetPad(0);
                if (!gOldKeyState.extended[36]) return 1;
            }
            break;
        case 0x2f:
            CPad::GetPad(0);
            if (gNewKeyState.extended[35]) {
                CPad::GetPad(0);
                if (!gOldKeyState.extended[35]) return 1;
            }
            break;
        case 0x31:
            CPad::GetPad(0);
            if (gNewKeyState.extended[37]) {
                CPad::GetPad(0);
                if (!gOldKeyState.extended[37]) return 1;
            }
            break;
        case 0x32:
            CPad::GetPad(0);
            if (gNewKeyState.extended[38]) {
                CPad::GetPad(0);
                if (!gOldKeyState.extended[38]) return 1;
            }
            break;
        case 0x33:
            CPad::GetPad(0);
            if (gNewKeyState.extended[39]) {
                CPad::GetPad(0);
                if (!gOldKeyState.extended[39]) return 1;
            }
            break;
        case 0x34:
            CPad::GetPad(0);
            if (gNewKeyState.extended[40]) {
                CPad::GetPad(0);
                if (!gOldKeyState.extended[40]) return 1;
            }
            break;
        case 0x35:
            CPad::GetPad(0);
            if (gNewKeyState.extended[41]) {
                CPad::GetPad(0);
                if (!gOldKeyState.extended[41]) return 1;
            }
            break;
        case 0x36:
            CPad::GetPad(0);
            if (gNewKeyState.extended[42]) {
                CPad::GetPad(0);
                if (!gOldKeyState.extended[42]) return 1;
            }
            break;
        case 0x37:
            CPad::GetPad(0);
            if (gNewKeyState.extended[43]) {
                CPad::GetPad(0);
                if (!gOldKeyState.extended[43]) return 1;
            }
            break;
    }
    return 0;
}

// mouse binding 1..7 = left, middle, right, wheel up, wheel down, x1, x2 -> byte in the mouse state (gMouseCur, 0xc007b8)
// name: Android CControllerConfigManager::GetIsMouseButtonDown
// 0x53d1b0
bool CControllerConfig::GetIsMouseButtonDown(int key) {
    switch (key) {
        case 1:
            CPad::GetPad(0);
            if (gMouseCur.lmb != 0) return true;
            break;
        case 2:
            CPad::GetPad(0);
            if (gMouseCur.mmb != 0) return true;
            break;
        case 3:
            CPad::GetPad(0);
            if (gMouseCur.rmb != 0) return true;
            break;
        case 4:
            CPad::GetPad(0);
            if (gMouseCur.wheelUp != 0) return true;
            break;
        case 5:
            CPad::GetPad(0);
            if (gMouseCur.wheelDown != 0) return true;
            break;
        case 6:
            CPad::GetPad(0);
            if (gMouseCur.x1 != 0) return true;
            break;
        case 7:
            CPad::GetPad(0);
            if (gMouseCur.x2 != 0) return true;
            break;
    }
    return false;
}

// name: Android CControllerConfigManager::GetIsMouseButtonUp
// 0x53d2a0
bool CControllerConfig::GetIsMouseButtonUp(int key) {
    switch (key) {
        case 1:
            CPad::GetPad(0);
            if (gMouseCur.lmb == 0) return true;
            break;
        case 2:
            CPad::GetPad(0);
            if (gMouseCur.mmb == 0) return true;
            break;
        case 3:
            CPad::GetPad(0);
            if (gMouseCur.rmb == 0) return true;
            break;
        case 4:
            CPad::GetPad(0);
            if (gMouseCur.wheelUp == 0) return true;
            break;
        case 5:
            CPad::GetPad(0);
            if (gMouseCur.wheelDown == 0) return true;
            break;
        case 6:
            CPad::GetPad(0);
            if (gMouseCur.x1 == 0) return true;
            break;
        case 7:
            CPad::GetPad(0);
            if (gMouseCur.x2 == 0) return true;
            break;
    }
    return false;
}

// 0x53d390
bool __stdcall Draft_53d390(int param_1) {
    switch (param_1 + -1) {
        case 0:
            CPad::GetPad(0);
            if ((gMouseCur.lmb == '\0') && ((intptr_t)CPad::GetPad(0), gMouseOld.lmb != '\0')) {
                return 1;
            }
            break;
        case 1:
            CPad::GetPad(0);
            if ((gMouseCur.rmb == '\0') && ((intptr_t)CPad::GetPad(0), gMouseOld.rmb != '\0')) {
                return 1;
            }
            break;
        case 2:
            CPad::GetPad(0);
            if ((gMouseCur.mmb == '\0') && ((intptr_t)CPad::GetPad(0), gMouseOld.mmb != '\0')) {
                return 1;
            }
            break;
        case 3:
            CPad::GetPad(0);
            if ((gMouseCur.wheelUp == '\0') && ((intptr_t)CPad::GetPad(0), gMouseOld.wheelUp != '\0')) {
                return 1;
            }
            break;
        case 4:
            CPad::GetPad(0);
            if ((gMouseCur.wheelDown == '\0') && ((intptr_t)CPad::GetPad(0), gMouseOld.wheelDown != '\0')) {
                return 1;
            }
            break;
        case 5:
            CPad::GetPad(0);
            if ((gMouseCur.x1 == '\0') && ((intptr_t)CPad::GetPad(0), gMouseOld.x1 != '\0')) {
                return 1;
            }
            break;
        case 6:
            CPad::GetPad(0);
            if ((gMouseCur.x2 == '\0') && ((intptr_t)CPad::GetPad(0), gMouseOld.x2 != '\0')) {
                return 1;
            }
    }
    return 0;
}

// 0x53d520
bool __stdcall Draft_53d520(int param_1, unsigned int param_2) {
    switch (param_2) {
        case 0:
        case 1:
            if (param_1 != 0x420) {
                return 0;
            }
            break;
        case 2:
        case 3:
            if (param_1 != 0) {
                return 0;
            }
    }
    return 1;
}

// 0x53d570
int __stdcall Draft_53d570(unsigned int param_1) {
    switch (param_1) {
        case 0xb:
        case 0x2e:
        case 0x36:
        case 0x37:
        case 0x38:
        case 0x39:
            return 4;
        case 2:
        case 3:
        case 0xc:
        case 0xd:
        case 0xe:
        case 0xf:
        case 0x10:
        case 0x11:
        case 0x2a:
        case 0x2b:
        case 0x2c:
        case 0x2f:
        case 0x30:
        case 0x31:
        case 0x32:
            return 1;
        case 0x12:
        case 0x13:
        case 0x14:
        case 0x15:
        case 0x16:
        case 0x17:
        case 0x18:
        case 0x19:
        case 0x1a:
        case 0x1b:
        case 0x1c:
        case 0x1d:
        case 0x1e:
        case 0x1f:
        case 0x22:
        case 0x23:
        case 0x24:
        case 0x25:
        case 0x26:
        case 0x27:
        case 0x28:
        case 0x29:
            return 2;
        case 10:
            return 3;
        case 0:
        case 1:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 0x20:
        case 0x21:
        case 0x2d:
        case 0x33:
        case 0x34:
            return 5;
        default:
            return 6;
    }
}

// Name of the mouse button bound to action (slot 2), from the GXT, or 0.
// 0x53d620
char* CControllerConfig::Func_53d620(int action) {
    switch (ConfigurationForAction[action][2].key) {
        case 1: return gText.Get("FEC_MSL");
        case 2: return gText.Get("FEC_MSM");
        case 3: return gText.Get("FEC_MSR");
        case 4: return gText.Get("FEC_MWF");
        case 5: return gText.Get("FEC_MWB");
        case 6: return gText.Get("FEC_MXO");
        case 7: return gText.Get("FEC_MXT");
    }
    return 0;
}

#ifdef GTA_PORT
// Port: the name of a pad button for the binding lists and the help texts, in g_bfe7cc, in place of "JOY<n>".
// The port's pads are XInput pads: the key is the bit of the flags ProcessXInputState builds, plus one (the flag
// table of PlatformHelpers.cpp). The face buttons are the text codes ~x~ ~o~ ~q~ ~t~ (PlayStation symbols, drawn
// by the port: PortMakeButtonIcon); the others are names.
static void JoyButtonName(int key) {
    static const char* const names[17] = {0,
        "~o~",       // JOY1: B, right face button: circle
        "~x~",       // JOY2: A, bottom: cross
        "~q~",       // JOY3: X, left: square
        "~t~",       // JOY4: Y, top: triangle
        "L1",        // JOY5: left shoulder
        "R1",        // JOY6: right shoulder
        "L2",        // JOY7: left trigger
        "R2",        // JOY8: right trigger
        "SELECT",    // JOY9: back
        "L3",        // JOY10: left stick pressed
        "R3",        // JOY11: right stick pressed
        "START",     // JOY12: start
        "D-PAD UP",  // JOY13
        "D-PAD RIGHT",  // JOY14
        "D-PAD DOWN",   // JOY15
        "D-PAD LEFT"};  // JOY16
    if (key >= 1 && key <= 16)
        strcpy(g_bfe7cc, names[key]);
    else
        sprintf(g_bfe7cc, "JOY%d", key);
}
#endif

// 0x53d6f0
char* CControllerConfig::Func_53d6f0(int action) {
    int key = ConfigurationForAction[action][3].key;
    if (!key)
        return 0;
#ifdef GTA_PORT
    JoyButtonName(key);
#else
    InsertNumbers(gText.Get("FEC_JBO"), key, -1, -1, -1, -1, -1, g_bfe7cc);
#endif
    return g_bfe7cc;
}

// 0x53d740
char CControllerConfig::GetNumOfSettingsForAction(int action) {
    int n = 0;
    if (ConfigurationForAction[action][0].key != 0x420) n = 1;
    if (ConfigurationForAction[action][1].key != 0x420) n++;
    if (ConfigurationForAction[action][2].key != 0) n++;
    if (ConfigurationForAction[action][3].key != 0) n++;
    return (char)n;
}

// 0x53d790
int CControllerConfig::BindingKey(int action, int slot) {
    return ConfigurationForAction[action][slot].key;
}

// 0x53d7b0
void CControllerConfig::Func_53d7b0(int unused0) {
    memset(field_b65, 0, sizeof(field_b65));
    int i = 0;
    unsigned int mask = 1;
    do {
        if (m_bPadPolled == 0) {
            if (m_NewJoyState[0x30 + i] & 0x80) goto set;
        } else {
            if (this->m_NewXInputButtons & mask) goto set;
        }
        field_b65[i] = 0;
        goto next;
    set:
        field_b65[i] = 1;
    next:
        mask = (mask << 1) | (mask >> 31);
        i++;
    } while (i < 0x11);
}

// 0x53d810
char CControllerConfig::Func_53d810(int a0) { return 0; }

// 0x53d820
const char* CControllerConfig::Func_53d820(int a0) {
    if (a0 != 36) {
        return 0;
    }
    return gText.Get("FEC_LBC");
}

// 0x53d850
int CControllerConfig::GetMouseBindingKey(int action) {
    return ConfigurationForAction[action][2].key;
}

// 0x53d870
void CControllerConfig::SetMouseButtonAssociatedWithAction(int action, int button) {
    unsigned int n = 0;
    if (ConfigurationForAction[action][0].key != 0x420) n = 1;
    if (ConfigurationForAction[action][1].key != 0x420) {
        n = n + 1;
    }
    if (ConfigurationForAction[action][2].key != 0) {
        n = n + 1;
    }
    if (ConfigurationForAction[action][3].key != 0) {
        n = n + 1;
    }
    ConfigurationForAction[action][2].key = button;
    ConfigurationForAction[action][2].priority = n + 1;
}

// Renumbers the priorities of one action's four bindings: for each rank 1..4 that no binding
// has, the binding with the lowest higher priority takes it.
// name: Android CControllerConfigManager::ResetSettingOrder
// 0x53d8d0
void CControllerConfig::ResetSettingOrder(int action) {
    // Initializing rank before best keeps the original loop alignment.
    int rank = 1;
    int best = 0;
    for (; rank < 5; rank++) {
        bool haveRank = false;
        for (int k = 0; k < 4; k++)
            if (ConfigurationForAction[action][k].priority == rank)
                haveRank = true;
        bool found = false;
        if (!haveRank) {
            for (int k = 0; k < 4; k++) {
                int priority = ConfigurationForAction[action][k].priority;
                if (priority > rank && priority != 0) {
                    if (found) {
                        if (priority < ConfigurationForAction[action][best].priority)
                            best = k;
                    } else {
                        found = true;
                        best = k;
                    }
                }
            }
            if (found)
                ConfigurationForAction[action][best].priority = rank;
        }
    }
}

// Default mouse bindings for the buttons / wheel the mouse has (codes 1..5).
// name: Android CControllerConfigManager::InitDefaultControlConfigMouse
// 0x53d9f0
void CControllerConfig::InitDefaultControlConfigMouse(const CMouseControllerState& mouse, bool unused) {
    if (mouse.lmb) {
        MouseFoundInitSet = 1;
        SetMouseBinding(this, 0x0, 1);
        SetMouseBindingLast(this, 0x12, 1);
    }
    if (mouse.rmb) {
        SetMouseBinding(this, 0x2d, 3);
        SetMouseBindingLast(this, 0x25, 3);
    }
    if (mouse.mmb) {
        SetMouseBinding(this, 0x24, 2);
        SetMouseBindingLast(this, 0xe, 2);
    }
    if (mouse.wheelUp || mouse.wheelDown) {
        SetMouseBinding(this, 0x3, 4);
        SetMouseBinding(this, 0x2, 5);
        SetMouseBinding(this, 0x1a, 4);
        SetMouseBinding(this, 0x1b, 5);
        SetMouseBinding(this, 0x8, 4);
        SetMouseBindingLast(this, 0x9, 5);
    }
}

// Pad-state helpers for key down (0x53dcf0..0x53e2d0) and up (0x53e380): each sets the shorts of the
// pad state for the actions bound to key in slot; see 0x53e090 for the stick axes.
// name: Android CControllerConfigManager::AffectControllerStateOn_ButtonDown_Driving
// 0x53dcf0
void CControllerConfig::AffectControllerStateOn_ButtonDown_Driving(int key, int slot, CControllerState* state) {
    short* s = state->w;
    if (ConfigurationForAction[0x12][slot].key == key)
        s[0x11] = 0xff;
    if (ConfigurationForAction[0x13][slot].key == key)
        s[4] = 0xff;
    if (ConfigurationForAction[0x24][slot].key == key) {
        s[5] = 0xff;
        s[7] = 0xff;
    }
    if (ConfigurationForAction[0x22][slot].key == key)
        s[5] = 0xff;
    if (ConfigurationForAction[0x23][slot].key == key)
        s[7] = 0xff;
    if (ConfigurationForAction[0x25][slot].key == key)
        s[0x16] = 0xff;
    if (ConfigurationForAction[0x1d][slot].key == key)
        s[0x12] = 0xff;
    if (ConfigurationForAction[0x1f][slot].key == key)
        s[6] = 0xff;
    if (ConfigurationForAction[0x18][slot].key == key)
        s[0x10] = 0xff;
    if (ConfigurationForAction[0x19][slot].key == key)
        s[0xe] = 0xff;
    if (ConfigurationForAction[0x16][slot].key == key) {
        if (m_bStickMovementBothDown[1][slot]) {
            s[1] = 0;
            m_bStickMovementBothDown[1][slot] = 1;
        } else
            s[1] = -128;
    }
    if (ConfigurationForAction[0x17][slot].key == key) {
        if (m_bStickMovementBothDown[1][slot]) {
            s[1] = 0;
            m_bStickMovementBothDown[1][slot] = 1;
        } else
            s[1] = 128;
    }
    if (ConfigurationForAction[0x14][slot].key == key) {
        if (m_bStickMovementBothDown[0][slot]) {
            s[0] = 0;
            m_bStickMovementBothDown[0][slot] = 1;
        } else
            s[0] = -128;
    }
    if (ConfigurationForAction[0x15][slot].key == key) {
        if (m_bStickMovementBothDown[0][slot]) {
            s[0] = 0;
            m_bStickMovementBothDown[0][slot] = 1;
        } else
            s[0] = 128;
    }
    if (ConfigurationForAction[0x1a][slot].key == key)
        s[8] = 0xff;
    if (ConfigurationForAction[0x1b][slot].key == key)
        s[9] = 0xff;
    if (ConfigurationForAction[0x1c][slot].key == key)
        s[0x17] = 0xff;
    if (ConfigurationForAction[0x1e][slot].key == key)
        s[0x13] = 0xff;
    if (ConfigurationForAction[0x26][slot].key == key) {
        if (s[2] == 128 || m_bStickMovementBothDown[2][slot]) {
            s[2] = 0;
            m_bStickMovementBothDown[2][slot] = 1;
        } else
            s[2] = -128;
    }
    if (ConfigurationForAction[0x27][slot].key == key) {
        if (s[2] == -128 || m_bStickMovementBothDown[2][slot]) {
            s[2] = 0;
            m_bStickMovementBothDown[2][slot] = 1;
        } else
            s[2] = 128;
    }
    if (ConfigurationForAction[0x28][slot].key == key) {
        if (s[3] == -128 || m_bStickMovementBothDown[3][slot]) {
            s[3] = 0;
            m_bStickMovementBothDown[3][slot] = 1;
        } else
            s[3] = 128;
    }
    if (ConfigurationForAction[0x29][slot].key == key) {
        if (s[3] == 128 || m_bStickMovementBothDown[3][slot]) {
            s[3] = 0;
            m_bStickMovementBothDown[3][slot] = 1;
        } else
            s[3] = -128;
    }
}

// name: Android CControllerConfigManager::AffectControllerStateOn_ButtonDown_FirstPersonOnly
// 0x53df90
void CControllerConfig::AffectControllerStateOn_ButtonDown_FirstPersonOnly(int key, int slot, CControllerState* state) {
    short* s = state->w;
    if (ConfigurationForAction[8][slot].key == key)
        s[0xe] = 0xff;
    if (ConfigurationForAction[9][slot].key == key)
        s[0x10] = 0xff;
    if (ConfigurationForAction[0xf][slot].key == key)
        s[0x12] = 0xff;
}

// name: Android CControllerConfigManager::AffectControllerStateOn_ButtonDown_ThirdPersonOnly
// 0x53dfe0
void CControllerConfig::AffectControllerStateOn_ButtonDown_ThirdPersonOnly(int key, int slot, CControllerState* state) {
    short* s = state->w;
    if (ConfigurationForAction[0xe][slot].key == key)
        s[0x13] = 0xff;
    if (ConfigurationForAction[0xc][slot].key == key)
        s[0xe] = 0xff;
    if (ConfigurationForAction[0x10][slot].key == key)
        s[4] = 0xff;
    if (ConfigurationForAction[3][slot].key == key)
        s[5] = 0xff;
    if (ConfigurationForAction[2][slot].key == key)
        s[7] = 0xff;
    if (ConfigurationForAction[0xd][slot].key == key)
        s[0x10] = 0xff;
    if (ConfigurationForAction[0xf][slot].key == key)
        s[0x12] = 0xff;
    if (gMenu.m_ControlMethod == 1 && ConfigurationForAction[0x2c][slot].key == key)
        s[4] = 0xff;
}

// Key down for the on-foot actions: sets the pad state's shorts for actions bound to key in slot.
// The stick pairs use m_bStickMovementBothDown[axis][slot]: pressing the second direction while the first is held
// (flag set, or the opposite value already there for 0x20/0x21, 0x33/0x34) centres the axis and sets the flag.
// name: Android CControllerConfigManager::AffectControllerStateOn_ButtonDown_FirstAndThirdPersonOnly
// 0x53e090
void CControllerConfig::AffectControllerStateOn_ButtonDown_FirstAndThirdPersonOnly(int key, int slot, CControllerState* state) {
    CPad::GetPad(0);
    short* s = state->w;
    if (ConfigurationForAction[0][slot].key == key)
        s[0x11] = 0xff;
    if (ConfigurationForAction[1][slot].key == key)
        s[4] = 0xff;
    if (ConfigurationForAction[0x2d][slot].key == key)
        s[6] = 0xff;
    if (ConfigurationForAction[4][slot].key == key) {
        if (m_bStickMovementBothDown[1][slot]) {
            s[1] = 0;
            m_bStickMovementBothDown[1][slot] = 1;
        } else
            s[1] = -128;
    }
    if (ConfigurationForAction[5][slot].key == key) {
        if (m_bStickMovementBothDown[1][slot]) {
            s[1] = 0;
            m_bStickMovementBothDown[1][slot] = 1;
        } else
            s[1] = 128;
    }
    if (ConfigurationForAction[6][slot].key == key) {
        if (m_bStickMovementBothDown[0][slot]) {
            s[0] = 0;
            m_bStickMovementBothDown[0][slot] = 1;
        } else
            s[0] = -128;
    }
    if (ConfigurationForAction[7][slot].key == key) {
        if (m_bStickMovementBothDown[0][slot]) {
            s[0] = 0;
            m_bStickMovementBothDown[0][slot] = 1;
        } else
            s[0] = 128;
    }
    if (ConfigurationForAction[0x11][slot].key == key)
        s[0x15] = 0xff;
    if (ConfigurationForAction[0x31][slot].key == key) {
        if (s[9]) {
            s[9] = 0;
            s[8] = 0;
        } else
            s[8] = 0xff;
    }
    if (ConfigurationForAction[0x32][slot].key == key) {
        if (s[8]) {
            s[9] = 0;
            s[8] = 0;
        } else
            s[9] = 0xff;
    }
    if (ConfigurationForAction[0x20][slot].key == key) {
        if (s[2] == 128 || m_bStickMovementBothDown[2][slot]) {
            s[2] = 0;
            m_bStickMovementBothDown[2][slot] = 1;
        } else
            s[2] = -128;
    }
    if (ConfigurationForAction[0x21][slot].key == key) {
        if (s[2] == -128 || m_bStickMovementBothDown[2][slot]) {
            s[2] = 0;
            m_bStickMovementBothDown[2][slot] = 1;
        } else
            s[2] = 128;
    }
    if (gMenu.m_ControlMethod == 1) {
        if (ConfigurationForAction[0x33][slot].key == key) {
            if (s[3] == -128 || m_bStickMovementBothDown[3][slot]) {
                s[3] = 0;
                m_bStickMovementBothDown[3][slot] = 1;
            } else
                s[3] = 128;
        }
        if (ConfigurationForAction[0x34][slot].key == key) {
            if (s[3] == 128 || m_bStickMovementBothDown[3][slot]) {
                s[3] = 0;
                m_bStickMovementBothDown[3][slot] = 1;
            } else
                s[3] = -128;
        }
    }
}

// name: Android CControllerConfigManager::AffectControllerStateOn_ButtonDown_AllStates
// 0x53e2d0
void CControllerConfig::AffectControllerStateOn_ButtonDown_AllStates(int key, int slot, CControllerState* state) {
    short* s = state->w;
    if (ConfigurationForAction[0xb][slot].key == key)
        s[0xd] = 0xff;
    if (ConfigurationForAction[0x30][slot].key == key) {
        if (s[0xb]) {
            s[0xa] = 0;
            s[0xb] = 0;
        } else
            s[0xa] = 0xff;
    }
    if (ConfigurationForAction[0x2f][slot].key == key) {
        if (s[0xa]) {
            s[0xa] = 0;
            s[0xb] = 0;
        } else
            s[0xb] = 0xff;
    }
    if (ConfigurationForAction[0x2e][slot].key == key)
        s[0x14] = 0xff;
}

// 0x53e350
void CControllerConfig::Func_53e350(int key, int slot, void* state) {
    if (ConfigurationForAction[10][slot].key == key)
        ((short*)state)[0xf] = 0xff;
}

// 0x53e380
void CControllerConfig::Func_53e380(int key, int slot, void* state) {
    short* s = (short*)state;
    if (ConfigurationForAction[0x2e][slot].key == key)
        s[0x14] = 0;
    if (ConfigurationForAction[0x25][slot].key == key)
        s[0x16] = 0;
}

// Clears the binding of action in slot (key 0x420 for the keyboard slots 0/1, 0 for mouse/pad), then renumbers.
// 0x53e3c0
void CControllerConfig::Func_53e3c0(int action, int slot) {
    switch (slot) {
        case 0:
            ConfigurationForAction[action][slot].key = 0x420;
            ConfigurationForAction[action][slot].priority = 0;
            break;
        case 1:
            ConfigurationForAction[action][slot].key = 0x420;
            ConfigurationForAction[action][slot].priority = 0;
            break;
        case 2:
            ConfigurationForAction[action][slot].key = 0;
            ConfigurationForAction[action][slot].priority = 0;
            break;
        case 3:
            ConfigurationForAction[action][slot].key = 0;
            ConfigurationForAction[action][slot].priority = 0;
            break;
    }
    ResetSettingOrder(action);
}

// Name of the keyboard key bound to action in slot type (0/1): the character itself, or a GXT "FEC_*" text; 0 if none.
// 0x53e440
char* CControllerConfig::Func_53e440(int action, int type) {
    memset(gKeyName_bfe80c, 0, sizeof(gKeyName_bfe80c));
    if (GetKey_53e(this, action, type) == 0x420)
        return 0;
    if (GetKey_53e(this, action, type) >= 0 && GetKey_53e(this, action, type) <= 0xff) {
        char cs[8]; // only to match: the original keeps the character in an 8-byte frame slot
        cs[0] = (char)GetKey_53e(this, action, type);
        char& c = cs[0];
        if (c == '*')
            return gText.Get("FEC_AST");
        if (c == ' ')
            return gText.Get("FEC_SPC");
        if (c == '^') {
            if (gMenu.m_PrefsKeyboardLanguage == 2) {
                gKeyName_bfe80c[0] = '|';
                gKeyName_bfe80c[1] = 0;
                return gKeyName_bfe80c;
            }
        } else if (c == (char)0xb2 && gMenu.m_PrefsKeyboardLanguage == 1) {
            gKeyName_bfe80c[0] = '2';
            gKeyName_bfe80c[1] = 0;
            return gKeyName_bfe80c;
        }
        gKeyName_bfe80c[0] = ToGameChar(c);
        if (!gKeyName_bfe80c[0])
            gKeyName_bfe80c[0] = ToGameChar('#');
        gKeyName_bfe80c[1] = 0;
        return gKeyName_bfe80c;
    }
    int key = GetKey_53e(this, action, type);
    switch (key) {
        case 0x3e9:
        case 0x3ea:
        case 0x3eb:
        case 0x3ec:
        case 0x3ed:
        case 0x3ee:
        case 0x3ef:
        case 0x3f0:
        case 0x3f1:
        case 0x3f2:
        case 0x3f3:
        case 0x3f4:
            InsertNumbers(gText.Get("FEC_FNC"), key - 1000, -1, -1, -1, -1, -1, gKeyName_bfe7ec);
            return gKeyName_bfe7ec;
        case 0x3f5: return gText.Get("FEC_IRT");
        case 0x3f6: return gText.Get("FEC_DLL");
        case 0x3f7: return gText.Get("FEC_HME");
        case 0x3f8: return gText.Get("FEC_END");
        case 0x3f9: return gText.Get("FEC_PGU");
        case 0x3fa: return gText.Get("FEC_PGD");
        case 0x3fb: return gText.Get("FEC_UPA");
        case 0x3fc: return gText.Get("FEC_DWA");
        case 0x3fd: return gText.Get("FEC_LFA");
        case 0x3fe: return gText.Get("FEC_RFA");
        case 0x3ff: return gText.Get("FEC_FWS");
        case 0x400: return gText.Get("FECSTAR");
        case 0x401: return gText.Get("FEC_PLS");
        case 0x402: return gText.Get("FEC_MIN");
        case 0x403: return gText.Get("FEC_DOT");
        case 0x404: InsertNumbers(gText.Get("FEC_NMN"), 1, -1, -1, -1, -1, -1, gKeyName_bfe7ec); return gKeyName_bfe7ec;
        case 0x405: InsertNumbers(gText.Get("FEC_NMN"), 2, -1, -1, -1, -1, -1, gKeyName_bfe7ec); return gKeyName_bfe7ec;
        case 0x406: InsertNumbers(gText.Get("FEC_NMN"), 3, -1, -1, -1, -1, -1, gKeyName_bfe7ec); return gKeyName_bfe7ec;
        case 0x407: InsertNumbers(gText.Get("FEC_NMN"), 4, -1, -1, -1, -1, -1, gKeyName_bfe7ec); return gKeyName_bfe7ec;
        case 0x408: InsertNumbers(gText.Get("FEC_NMN"), 5, -1, -1, -1, -1, -1, gKeyName_bfe7ec); return gKeyName_bfe7ec;
        case 0x409: return gText.Get("FEC_NLK");
        case 0x40a: InsertNumbers(gText.Get("FEC_NMN"), 6, -1, -1, -1, -1, -1, gKeyName_bfe7ec); return gKeyName_bfe7ec;
        case 0x40b: InsertNumbers(gText.Get("FEC_NMN"), 7, -1, -1, -1, -1, -1, gKeyName_bfe7ec); return gKeyName_bfe7ec;
        case 0x40c: InsertNumbers(gText.Get("FEC_NMN"), 8, -1, -1, -1, -1, -1, gKeyName_bfe7ec); return gKeyName_bfe7ec;
        case 0x40d: InsertNumbers(gText.Get("FEC_NMN"), 9, -1, -1, -1, -1, -1, gKeyName_bfe7ec); return gKeyName_bfe7ec;
        case 0x40e: InsertNumbers(gText.Get("FEC_NMN"), 0, -1, -1, -1, -1, -1, gKeyName_bfe7ec); return gKeyName_bfe7ec;
        case 0x40f: return gText.Get("FEC_ETR");
        case 0x410: return gText.Get("FEC_SLK");
        case 0x411: return gText.Get("FEC_PSB");
        case 0x412: return gText.Get("FEC_BSP");
        case 0x413: return gText.Get("FEC_TAB");
        case 0x414: return gText.Get("FEC_CLK");
        case 0x415: return gText.Get("FEC_RTN");
        case 0x416: return gText.Get("FEC_LSF");
        case 0x417: return gText.Get("FEC_RSF");
        case 0x419: return gText.Get("FEC_LCT");
        case 0x41a: return gText.Get("FEC_RCT");
        case 0x41b: return gText.Get("FEC_LAL");
        case 0x41c: return gText.Get("FEC_RAL");
        case 0x41d: return gText.Get("FEC_LWD");
        case 0x41e: return gText.Get("FEC_RWD");
        case 0x41f: return gText.Get("FEC_WRC");
        case 0x418: return gText.Get("FEC_SFT");
    }
    return 0;
}

// Name of what action is bound to, into out: joystick button first when the pad is the
// controller (0xc33a04), else mouse; then keyboard slots 0 and 1, then the other of joystick/mouse.
// 0x53ea30
void CControllerConfig::Func_53ea30(unsigned short action, char* out, int size) {
    char* s;
    if (gMenu.m_ControlMethod && ConfigurationForAction[action][3].key) {
#ifdef GTA_PORT
        JoyButtonName(ConfigurationForAction[action][3].key);
#else
        InsertNumbers(gText.Get("FEC_JBO"), ConfigurationForAction[action][3].key, -1, -1, -1, -1, -1, g_bfe7cc);
#endif
        s = g_bfe7cc;
    } else if (!gMenu.m_ControlMethod && (s = Func_53d620(action)) != 0) {
    } else if ((s = Func_53e440(action, 0)) == 0 && (s = Func_53e440(action, 1)) == 0) {
        if (ConfigurationForAction[action][3].key) {
#ifdef GTA_PORT
            JoyButtonName(ConfigurationForAction[action][3].key);
#else
            InsertNumbers(gText.Get("FEC_JBO"), ConfigurationForAction[action][3].key, -1, -1, -1, -1, -1, g_bfe7cc);
#endif
            s = g_bfe7cc;
        } else {
            s = Func_53d620(action);
        }
    }
    unsigned short len = (unsigned short)GxtStrlen(s);
    GxtStrncpy(out, s, size - len); // sic: size minus the name's length
}

// Binds key to slot of action, with priority = (bindings already used) + 1, after renumbering.
// Unused = key 0x420 in slots 0 and 1, 0 in slots 2 and 3 (see 0x53eb60).
// name: Android CControllerConfigManager::SetControllerKeyAssociatedWithAction
// 0x53eaf0
void CControllerConfig::SetControllerKeyAssociatedWithAction(int action, int key, int slot) {
    ResetSettingOrder(action);
    int n = 0;
    if (ConfigurationForAction[action][0].key != 0x420) n = 1;
    if (ConfigurationForAction[action][1].key != 0x420) n++;
    if (ConfigurationForAction[action][2].key != 0) n++;
    if (ConfigurationForAction[action][3].key != 0) n++;
    // The dead store only exists to match: it emits nothing, but it gives the two stores below the
    // original's alias classes. Without it, from the 20th inlined copy in 0x53ed00 on (once the
    // compiler's points-at sets run out), the key store sinks below the next call's push.
    ConfigurationForAction[action][slot].priority = 0;
    ConfigurationForAction[action][slot].key = key;
    ConfigurationForAction[action][slot].priority = n + 1;
}

// Default bindings: slots 0 and 1 key 0x420 / priority 0, slots 2 and 3 cleared, then renumbered.
// name: Android CControllerConfigManager::MakeControllerActionsBlank
// 0x53eb60
void CControllerConfig::MakeControllerActionsBlank() {
    for (int slot = 0; slot < 4; slot++) {
        for (int i = 0; i < 0x3b; i++) {
            Func_53e3c0(i, slot);
        }
    }
}

// Binding block of gta_sa.set (file positioned after the header; version >= 7): false if any of
// the 4 x 0x3b 12-byte records does not start with its action index; else resets to defaults and
// reads the other 8 bytes of each record into the table at +0xb78. True also when there is nothing to read.
// name: Android CControllerConfigManager::LoadSettings (same "THIS FILE IS NOT VALID YET" check)
// 0x53ebf0
bool CControllerConfig::LoadSettings(FILE* f) {
    int version = 0;
    bool valid = true;
    if (f) {
        char header[50];
        FileRead(f, header, 0x1d);
        if (strncmp(header, "THIS FILE IS NOT VALID YET", 0x1a) == 0)
            valid = false;
        else {
            FileSeek(f, 0, SEEK_SET);
            FileRead(f, &version, 4);
        }
    }
    if (valid && version >= 7) {
        int action = 0;
        for (int slot = 0; slot < 4; slot++) {
            for (int i = 0; i < 0x3b; i++) {
                FileRead(f, &action, 4);
                if (action != i) // each entry starts with its action index
                    return false;
                FileSeek(f, 8, SEEK_CUR);
            }
        }
        FileSeek(f, 4, SEEK_SET);
        gControls.MakeControllerActionsBlank();
        for (int slot = 0; slot < 4; slot++) {
            for (int i = 0; i < 0x3b; i++) {
                FileSeek(f, 4, SEEK_CUR);
                FileRead(f, &gControls.ConfigurationForAction[i][slot], 8); // into the table at +0xb78 (0xbfe058 + 8 * slot + 0x20 * i)
            }
        }
    }
    return true;
}

// Default keyboard bindings (keys are the game's key codes: letters as ASCII, specials 0x3e8+),
// with AZERTY / QWERTZ variants; then clears m_bStickMovementBothDown. The original inlines most of the
// 0x53eaf0 calls.
// name: Android CControllerConfigManager::InitDefaultControlConfiguration
// 0x53ed00
void CControllerConfig::InitDefaultControlConfiguration() {
    SetControllerKeyAssociatedWithAction(0x4, 0x3fb, 0);
    SetControllerKeyAssociatedWithAction(0x5, 0x3fc, 0);
    SetControllerKeyAssociatedWithAction(0x6, 0x3fd, 0);
    SetControllerKeyAssociatedWithAction(0x7, 0x3fe, 0);
    if (gMenu.m_PrefsKeyboardLanguage == 2) { // German (QWERTZ): Y and Z swapped
        SetControllerKeyAssociatedWithAction(0x2f, 0x5a, 0);
        SetControllerKeyAssociatedWithAction(0x8, 0x59, 1);
    } else {
        SetControllerKeyAssociatedWithAction(0x2f, 0x59, 0);
        SetControllerKeyAssociatedWithAction(0x8, 0x58, 1);
    }
    if (gMenu.m_PrefsKeyboardLanguage == 1) { // French (AZERTY)
        SetControllerKeyAssociatedWithAction(0x4, 0x5a, 1);
        SetControllerKeyAssociatedWithAction(0x6, 0x51, 1);
        SetControllerKeyAssociatedWithAction(0x3, 0x41, 0);
        SetControllerKeyAssociatedWithAction(0x9, 0x57, 1);
    } else {
        SetControllerKeyAssociatedWithAction(0x4, 0x57, 1);
        SetControllerKeyAssociatedWithAction(0x6, 0x41, 1);
        SetControllerKeyAssociatedWithAction(0x3, 0x51, 0);
        SetControllerKeyAssociatedWithAction(0x9, 0x5a, 1);
    }
    SetControllerKeyAssociatedWithAction(0x5, 0x53, 1);
    SetControllerKeyAssociatedWithAction(0x7, 0x44, 1);
    SetControllerKeyAssociatedWithAction(0x2, 0x45, 0);
    SetControllerKeyAssociatedWithAction(0x2, 0x40f, 1);
    SetControllerKeyAssociatedWithAction(0x3, 0x403, 1);
    SetControllerKeyAssociatedWithAction(0x0, 0x40e, 0);
    SetControllerKeyAssociatedWithAction(0x0, 0x419, 1);
    SetControllerKeyAssociatedWithAction(0x8, 0x3f9, 0);
    SetControllerKeyAssociatedWithAction(0x9, 0x3fa, 0);
    SetControllerKeyAssociatedWithAction(0x1, 0x5c, 0);
    SetControllerKeyAssociatedWithAction(0x31, 0x47, 0);
    SetControllerKeyAssociatedWithAction(0x32, 0x48, 0);
    SetControllerKeyAssociatedWithAction(0x30, 0x4e, 0);
    SetControllerKeyAssociatedWithAction(0xa, 0x46, 1);
    SetControllerKeyAssociatedWithAction(0xa, 0x415, 0);
    SetControllerKeyAssociatedWithAction(0xb, 0x56, 0);
    SetControllerKeyAssociatedWithAction(0xb, 0x3f7, 1);
    SetControllerKeyAssociatedWithAction(0xc, 0x416, 0);
    SetControllerKeyAssociatedWithAction(0xc, 0x41a, 1);
    SetControllerKeyAssociatedWithAction(0xd, 0x20, 0);
    SetControllerKeyAssociatedWithAction(0xf, 0x43, 0);
    SetControllerKeyAssociatedWithAction(0x10, 0x413, 0);
    SetControllerKeyAssociatedWithAction(0x11, 0x41b, 0);
    SetControllerKeyAssociatedWithAction(0x2d, 0x3f6, 0);
    SetControllerKeyAssociatedWithAction(0x2d, 0x414, 1);
    SetControllerKeyAssociatedWithAction(0x20, 0x407, 0);
    SetControllerKeyAssociatedWithAction(0x21, 0x40a, 0);
    SetControllerKeyAssociatedWithAction(0x33, 0x405, 0);
    SetControllerKeyAssociatedWithAction(0x34, 0x40c, 0);
    SetControllerKeyAssociatedWithAction(0x2c, 0x23, 0);
    SetControllerKeyAssociatedWithAction(0xe, 0x404, 0);
    SetControllerKeyAssociatedWithAction(0x16, 0x3fb, 0);
    SetControllerKeyAssociatedWithAction(0x17, 0x3fc, 0);
    SetControllerKeyAssociatedWithAction(0x1a, 0x3f5, 0);
    if (gMenu.m_PrefsKeyboardLanguage == 1) {
        SetControllerKeyAssociatedWithAction(0x14, 0x51, 0);
        SetControllerKeyAssociatedWithAction(0x22, 0x41, 0);
        SetControllerKeyAssociatedWithAction(0x1a, 0x60, 1);
        SetControllerKeyAssociatedWithAction(0x1e, 0xe9, 0);
        SetControllerKeyAssociatedWithAction(0x18, 0x5a, 0);
    } else {
        SetControllerKeyAssociatedWithAction(0x14, 0x41, 0);
        SetControllerKeyAssociatedWithAction(0x22, 0x51, 0);
        SetControllerKeyAssociatedWithAction(0x1a, 0x34, 1);
        SetControllerKeyAssociatedWithAction(0x1e, 0x32, 0);
        SetControllerKeyAssociatedWithAction(0x18, 0x57, 0);
    }
    SetControllerKeyAssociatedWithAction(0x1e, 0x401, 1);
    SetControllerKeyAssociatedWithAction(0x12, 0x41a, 0);
    SetControllerKeyAssociatedWithAction(0x12, 0x41b, 1);
    SetControllerKeyAssociatedWithAction(0x13, 0x419, 0);
    SetControllerKeyAssociatedWithAction(0x13, 0x40e, 1);
    SetControllerKeyAssociatedWithAction(0x19, 0x53, 0);
    SetControllerKeyAssociatedWithAction(0x15, 0x44, 0);
    SetControllerKeyAssociatedWithAction(0x14, 0x3fd, 1);
    SetControllerKeyAssociatedWithAction(0x15, 0x3fe, 1);
    SetControllerKeyAssociatedWithAction(0x1d, 0x414, 0);
    SetControllerKeyAssociatedWithAction(0x1d, 0x48, 1);
    SetControllerKeyAssociatedWithAction(0x1f, 0x20, 0);
    SetControllerKeyAssociatedWithAction(0x1f, 0x41a, 1);
    SetControllerKeyAssociatedWithAction(0x23, 0x45, 0);
    SetControllerKeyAssociatedWithAction(0x26, 0x407, 0);
    SetControllerKeyAssociatedWithAction(0x27, 0x40a, 0);
    SetControllerKeyAssociatedWithAction(0x28, 0x405, 0);
    SetControllerKeyAssociatedWithAction(0x29, 0x40c, 0);
    SetControllerKeyAssociatedWithAction(0x28, 0x3f8, 1);
    SetControllerKeyAssociatedWithAction(0x29, 0x3f6, 1);
    SetControllerKeyAssociatedWithAction(0x1c, 0x3ed, 0);
    SetControllerKeyAssociatedWithAction(0x1b, 0x3f6, 0);
    SetControllerKeyAssociatedWithAction(0x1b, 0x52, 1);
    SetControllerKeyAssociatedWithAction(0x2a, 0x5b, 0);
    SetControllerKeyAssociatedWithAction(0x2b, 0x5d, 0);
    for (int i = 0; i < 4; i++) {
        m_bStickMovementBothDown[0][i] = 0;
        m_bStickMovementBothDown[1][i] = 0;
        m_bStickMovementBothDown[2][i] = 0;
        m_bStickMovementBothDown[3][i] = 0;
    }
}

// Default joystick bindings (slot 3) for a pad with the given number of buttons (at most 16; each case
// falls through to the lower buttons); one layout for the pad with vendor 0x3427 / product 0x1190, another for the rest.
// name: Android CControllerConfigManager::InitDefaultControlConfigJoyPad (same 0x3427/0x1190 pad)
// 0x53ff90
void CControllerConfig::InitDefaultControlConfigJoyPad(int buttons) {
    m_bJoyJustInitialised = 1;
    if ((unsigned)buttons > 16)
        buttons = 16;
    if (AllValidWinJoys.JoyStickNum[0].wVendorID == 0x3427 && AllValidWinJoys.JoyStickNum[0].wProductID == 0x1190) {
        switch (buttons) {
            case 16:
                SetControllerKeyAssociatedWithAction(0x30, 16, 3);
            case 15:
                SetControllerKeyAssociatedWithAction(0x32, 15, 3);
                SetControllerKeyAssociatedWithAction(0x1b, 15, 3);
            case 14:
                SetControllerKeyAssociatedWithAction(0x2f, 14, 3);
            case 13:
                SetControllerKeyAssociatedWithAction(0x31, 13, 3);
                SetControllerKeyAssociatedWithAction(0x1a, 13, 3);
            case 12:
            case 11:
                SetControllerKeyAssociatedWithAction(0xe, 11, 3);
                SetControllerKeyAssociatedWithAction(0x1e, 11, 3);
            case 10:
                SetControllerKeyAssociatedWithAction(0x1d, 10, 3);
                SetControllerKeyAssociatedWithAction(0xf, 10, 3);
            case 9:
                SetControllerKeyAssociatedWithAction(0xb, 9, 3);
            case 8:
                SetControllerKeyAssociatedWithAction(0x1f, 8, 3);
                SetControllerKeyAssociatedWithAction(0x2d, 8, 3);
            case 7:
                SetControllerKeyAssociatedWithAction(0x10, 7, 3);
                SetControllerKeyAssociatedWithAction(0x1, 7, 3);
                SetControllerKeyAssociatedWithAction(0x13, 7, 3);
            case 6:
                SetControllerKeyAssociatedWithAction(0x2, 6, 3);
                SetControllerKeyAssociatedWithAction(0x23, 6, 3);
            case 5:
                SetControllerKeyAssociatedWithAction(0x3, 5, 3);
                SetControllerKeyAssociatedWithAction(0x22, 5, 3);
            case 4:
                SetControllerKeyAssociatedWithAction(0x19, 4, 3);
                SetControllerKeyAssociatedWithAction(0xc, 4, 3);
                SetControllerKeyAssociatedWithAction(0x8, 4, 3);
            case 3:
                SetControllerKeyAssociatedWithAction(0x18, 3, 3);
                SetControllerKeyAssociatedWithAction(0xd, 3, 3);
                SetControllerKeyAssociatedWithAction(0x9, 3, 3);
            case 2:
                SetControllerKeyAssociatedWithAction(0x0, 2, 3);
                SetControllerKeyAssociatedWithAction(0x12, 2, 3);
            case 1:
                SetControllerKeyAssociatedWithAction(0xa, 1, 3);
        }
    } else {
        switch (buttons) {
            case 16:
                SetControllerKeyAssociatedWithAction(0x30, 16, 3);
            case 15:
                SetControllerKeyAssociatedWithAction(0x32, 15, 3);
                SetControllerKeyAssociatedWithAction(0x1b, 15, 3);
            case 14:
                SetControllerKeyAssociatedWithAction(0x2f, 14, 3);
            case 13:
                SetControllerKeyAssociatedWithAction(0x31, 13, 3);
                SetControllerKeyAssociatedWithAction(0x1a, 13, 3);
            case 12:
            case 11:
                SetControllerKeyAssociatedWithAction(0xe, 11, 3);
                SetControllerKeyAssociatedWithAction(0x1e, 11, 3);
            case 10:
                SetControllerKeyAssociatedWithAction(0x1d, 10, 3);
                SetControllerKeyAssociatedWithAction(0xf, 10, 3);
            case 9:
                SetControllerKeyAssociatedWithAction(0xb, 9, 3);
            case 8:
                SetControllerKeyAssociatedWithAction(0x1f, 8, 3);
                SetControllerKeyAssociatedWithAction(0x2d, 8, 3);
            case 7:
                SetControllerKeyAssociatedWithAction(0x10, 7, 3);
                SetControllerKeyAssociatedWithAction(0x1, 7, 3);
                SetControllerKeyAssociatedWithAction(0x13, 7, 3);
            case 6:
                SetControllerKeyAssociatedWithAction(0x2, 6, 3);
                SetControllerKeyAssociatedWithAction(0x23, 6, 3);
            case 5:
                SetControllerKeyAssociatedWithAction(0x3, 5, 3);
                SetControllerKeyAssociatedWithAction(0x22, 5, 3);
            case 4:
                SetControllerKeyAssociatedWithAction(0xa, 4, 3);
            case 3:
                SetControllerKeyAssociatedWithAction(0x19, 3, 3);
                SetControllerKeyAssociatedWithAction(0xc, 3, 3);
                SetControllerKeyAssociatedWithAction(0x8, 3, 3);
            case 2:
                SetControllerKeyAssociatedWithAction(0x18, 2, 3);
                SetControllerKeyAssociatedWithAction(0xd, 2, 3);
                SetControllerKeyAssociatedWithAction(0x9, 2, 3);
            case 1:
                SetControllerKeyAssociatedWithAction(0x0, 1, 3);
                SetControllerKeyAssociatedWithAction(0x12, 1, 3);
        }
    }
}

// 0x540360
void CControllerConfig::Func_540360(int param_1, unsigned int param_2) {
    short sVar1;
    bool bVar2;
    unsigned int uVar3;
    CPad* iVar4;
    CVehicle* iVar5;
    CControllerState* uVar6;

    uVar3 = param_2;
    bVar2 = true;
    if (((param_2 == 0) || (param_2 == 1)) && (param_1 == 0x420)) {
        bVar2 = false;
    }
    if (param_2 == 3) {
        if (param_1 == 0) {
            return;
        }
    } else if ((param_2 == 2) && (param_1 == 0)) {
        return;
    }
    if (bVar2) {
        iVar4 = CPad::GetPad(0);
        *((unsigned char*)&param_2 + 3) = 0;
        bVar2 = false;
        iVar5 = FindPlayerVehicle(0xffffffff, 0);
        CPlayerPed* pPlayer;
        if (((iVar5 != 0) && ((pPlayer = FindPlayerPed(0xffffffff)) != 0)) &&
            (pPlayer->m_pedState == 0x32)) {
            *((unsigned char*)&param_2 + 3) = (iVar4->DisablePlayerControls == 0);
        }
        sVar1 = gCamera.m_cams[gCamera.m_nActiveCam].GetMode();
        if (((((sVar1 == 0x10) || (sVar1 == 7)) || (sVar1 == 8)) || (sVar1 == 0x33 || (sVar1 == 0x22))) || (sVar1 == 0x2e)) {
            bVar2 = true;
        }
        switch (uVar3) {
            case 0:
            case 1:
                uVar6 = &CPad::GetPad(0)->PCTempKeyState;
                break;
            case 2:
                uVar6 = &CPad::GetPad(0)->PCTempMouseState;
                break;
            case 3:
                uVar6 = &CPad::GetPad(0)->PCTempJoyState;
                break;
            default:
                break; // sic: the original passes the slot number itself as the state here (no such slot exists)
        }
        if (iVar4 != 0) {
            if (*((unsigned char*)&param_2 + 3) == 0) {
                this->AffectControllerStateOn_ButtonDown_FirstAndThirdPersonOnly(param_1, uVar3, uVar6);
                if (bVar2) {
                    this->AffectControllerStateOn_ButtonDown_FirstPersonOnly(param_1, uVar3, uVar6);
                    this->AffectControllerStateOn_ButtonDown_AllStates(param_1, uVar3, uVar6);
                    return;
                }
                this->AffectControllerStateOn_ButtonDown_ThirdPersonOnly(param_1, uVar3, uVar6);
                if (((CControllerBinding*)ConfigurationForAction)[40 + uVar3].key == param_1) {
                    uVar6->w[0xf] = 0xff;
                }
            } else {
                this->AffectControllerStateOn_ButtonDown_Driving(param_1, uVar3, uVar6);
                if (((CControllerBinding*)ConfigurationForAction)[40 + uVar3].key == param_1) {
                    uVar6->w[0xf] = 0xff;
                }
            }
            this->AffectControllerStateOn_ButtonDown_AllStates(param_1, uVar3, uVar6);
        }
    }
    return;
}

// 0x540520
void CControllerConfig::Func_540520(int param_2, unsigned int param_3) {
    bool bVar1 = true;
    CControllerState* esi;
    if ((param_3 == 0 || param_3 == 1) && param_2 == 0x420)
        bVar1 = false;
    if ((param_3 == 3 || param_3 == 2) && param_2 == 0)
        bVar1 = false;
    switch (param_3) {
        case 0:
        case 1:
            esi = &CPad::GetPad(0)->PCTempKeyState;
            break;
        case 2:
            esi = &CPad::GetPad(0)->PCTempMouseState;
            break;
        case 3:
            esi = &CPad::GetPad(0)->PCTempJoyState;
            break;
        default:
            break; // sic: the original uses the key code itself as the state here (no such slot exists)
    }
    if (bVar1 && (intptr_t)CPad::GetPad(0) != 0 && !gMenu.InOptionsMenu) {
        if (((CControllerBinding*)ConfigurationForAction)[184 + param_3].key == param_2)
            esi->w[0x14] = 0;
        if (((CControllerBinding*)ConfigurationForAction)[148 + param_3].key == param_2)
            esi->w[0x16] = 0;
    }
}

// keyboard -> pad for each of the 0x3b actions (both keyboard slots); keys 0x420 = none
// name: Android CControllerConfigManager::AffectPadFromKeyBoard
// 0x540600
void CControllerConfig::AffectPadFromKeyBoard() {
    LPARAM kb;
    bool enabled = false;
    SendShiftKeyEvents(&kb, 0);
    if (!gDebugKeyboardPad && !gMenu.InOptionsMenu) enabled = true;
    for (int i = 0; i < 0x3b; i++) {
        int k1 = ConfigurationForAction[i][0].key;
        if (GetIsKeyboardKeyDown(k1) && enabled && k1 != 0x420)
            ApplyKey_540600(k1, 0, &CPad::PCTempKeyState);
        int k2 = ConfigurationForAction[i][1].key;
        if (GetIsKeyboardKeyDown(k2) && enabled && k2 != 0x420)
            ApplyKey_540600(k2, 1, &CPad::PCTempKeyState);
        if (!GetIsKeyboardKeyDown(k1))
            Func_540520(k1, 0);
        else if (!GetIsKeyboardKeyDown(k2))
            Func_540520(k2, 1);
    }
}

// mouse -> pad (slot 2), state at +0xd8
// name: Android CControllerConfigManager::AffectPadFromMouse
// 0x540990
void CControllerConfig::AffectPadFromMouse() {
    bool enabled = false;
    if (!gDebugKeyboardPad && !gMenu.InOptionsMenu)
        enabled = true;
    for (int i = 0; i < 0x3b; i++) {
        int k = ConfigurationForAction[i][2].key;
        if (GetIsMouseButtonDown(k) && enabled && k)
            ApplyKey_540600(k, 2, &CPad::PCTempMouseState);
        if (GetIsMouseButtonUp(k))
            Func_540520(k, 2);
    }
}

// 0x540b70
void CControllerConfig::Func_540b70(int param_2, int param_3, int param_4) {
    CControllerConfig* param_1 = this;
    switch (param_4) {
        case 0:
        case 1:
            if (param_3 == 0x420) goto switchD_00540b84_default;
            break;
        case 2:
        case 3:
            if (param_3 == 0) goto switchD_00540b84_default;
            break;
        default:
            goto switchD_00540b84_default;
    }
    {
        if (param_3 == param_1->ConfigurationForAction[11][param_4].key) {
            param_1->Func_53e3c0(0xb, param_4);
        }
        if (param_3 == param_1->ConfigurationForAction[46][param_4].key) {
            param_1->Func_53e3c0(0x2e, param_4);
        }
        if (param_3 == param_1->ConfigurationForAction[55][param_4].key) {
            param_1->Func_53e3c0(0x37, param_4);
        }
        if (param_3 == param_1->ConfigurationForAction[54][param_4].key) {
            param_1->Func_53e3c0(0x36, param_4);
        }
        if (param_3 == param_1->ConfigurationForAction[56][param_4].key) {
            param_1->Func_53e3c0(0x38, param_4);
        }
        if (param_3 == param_1->ConfigurationForAction[57][param_4].key) {
            param_1->Func_53e3c0(0x39, param_4);
        }
    }
switchD_00540b84_default:
    return;
}

// 0x540c30
void CControllerConfig::Func_540c30(int param_2, int param_3, int param_4) {
    CControllerConfig* param_1 = this;

    switch (param_4) {
        case 0:
        case 1:
            if (param_3 == 0x420) goto switchD_00540c44_default;
            break;
        case 2:
        case 3:
            if (param_3 == 0) goto switchD_00540c44_default;
            break;
        default:
            goto switchD_00540c44_default;
    }
    {
        if (param_3 == param_1->ConfigurationForAction[6][param_4].key) {
            param_1->Func_53e3c0(6, param_4);
        }
        if (param_3 == param_1->ConfigurationForAction[7][param_4].key) {
            param_1->Func_53e3c0(7, param_4);
        }
        if (param_3 == param_1->ConfigurationForAction[49][param_4].key) {
            param_1->Func_53e3c0(0x31, param_4);
        }
        if (param_3 == param_1->ConfigurationForAction[50][param_4].key) {
            param_1->Func_53e3c0(0x32, param_4);
        }
        if (param_3 == param_1->ConfigurationForAction[48][param_4].key) {
            param_1->Func_53e3c0(0x30, param_4);
        }
        if (param_3 == param_1->ConfigurationForAction[47][param_4].key) {
            param_1->Func_53e3c0(0x2f, param_4);
        }
        if (param_3 == param_1->ConfigurationForAction[3][param_4].key) {
            param_1->Func_53e3c0(3, param_4);
        }
        if (param_3 == param_1->ConfigurationForAction[2][param_4].key) {
            param_1->Func_53e3c0(2, param_4);
        }
        if (param_3 == param_1->ConfigurationForAction[12][param_4].key) {
            param_1->Func_53e3c0(0xc, param_4);
        }
        if (param_3 == param_1->ConfigurationForAction[13][param_4].key) {
            param_1->Func_53e3c0(0xd, param_4);
        }
        if (param_3 == param_1->ConfigurationForAction[14][param_4].key) {
            param_1->Func_53e3c0(0xe, param_4);
        }
        if (param_3 == param_1->ConfigurationForAction[15][param_4].key) {
            param_1->Func_53e3c0(0xf, param_4);
        }
        if ((param_3 == param_1->ConfigurationForAction[16][param_4].key) &&
            ((param_2 != 1 && (gMenu.m_ControlMethod == '\x01')) || (gMenu.m_ControlMethod == '\0'))) {
            param_1->Func_53e3c0(0x10, param_4);
        }
        if (param_3 == param_1->ConfigurationForAction[17][param_4].key) {
            param_1->Func_53e3c0(0x11, param_4);
        }
        if ((gMenu.m_ControlMethod == '\x01') && (param_3 == param_1->ConfigurationForAction[44][param_4].key)) {
            param_1->Func_53e3c0(0x2c, param_4);
        }
    }
switchD_00540c44_default:
    return;
}

// 0x540db0
void CControllerConfig::Func_540db0(int param_2, int param_3, int param_4) {
    CControllerConfig* param_1 = this;

    switch (param_4) {
        case 0:
        case 1:
            if (param_3 == 0x420)
                goto switchD_00540dc4_default;
            break;
        case 2:
        case 3:
            if (param_3 == 0)
                goto switchD_00540dc4_default;
            break;
        default:
            goto switchD_00540dc4_default;
    }
    {
        if ((param_3 == param_1->ConfigurationForAction[1][param_4].key) &&
            ((param_2 != 0x10 && (gMenu.m_ControlMethod == '\x01')) || (gMenu.m_ControlMethod == '\0'))) {
            param_1->Func_53e3c0(1, param_4);
        }
        if (param_3 == param_1->ConfigurationForAction[0][param_4].key) {
            param_1->Func_53e3c0(0, param_4);
        }
        if (param_3 == param_1->ConfigurationForAction[45][param_4].key) {
            param_1->Func_53e3c0(0x2d, param_4);
        }
        if (param_3 == param_1->ConfigurationForAction[4][param_4].key) {
            param_1->Func_53e3c0(4, param_4);
        }
        if (param_3 == param_1->ConfigurationForAction[5][param_4].key) {
            param_1->Func_53e3c0(5, param_4);
        }
        if (gMenu.m_ControlMethod == '\x01') {
            if (param_3 == param_1->ConfigurationForAction[32][param_4].key) {
                param_1->Func_53e3c0(0x20, param_4);
            }
            if (param_3 == param_1->ConfigurationForAction[33][param_4].key) {
                param_1->Func_53e3c0(0x21, param_4);
            }
            if (param_3 == param_1->ConfigurationForAction[52][param_4].key) {
                param_1->Func_53e3c0(0x34, param_4);
            }
            if (param_3 == param_1->ConfigurationForAction[51][param_4].key) {
                param_1->Func_53e3c0(0x33, param_4);
            }
        }
    }
switchD_00540dc4_default:
    return;
}

// 0x540ec0
void CControllerConfig::Func_540ec0(int param_2, int param_3, int param_4) {
    CControllerConfig* param_1 = this;

    switch (param_4) {
        case 0:
        case 1:
            if (param_3 == 0x420) goto switchD_00540ed4_default;
            break;
        case 2:
        case 3:
            if (param_3 == 0) goto switchD_00540ed4_default;
            break;
        default:
            goto switchD_00540ed4_default;
    }
    {
        if (param_3 == param_1->ConfigurationForAction[19][param_4].key) {
            param_1->Func_53e3c0(0x13, param_4);
        }
        if (param_3 == param_1->ConfigurationForAction[18][param_4].key) {
            param_1->Func_53e3c0(0x12, param_4);
        }
        if (param_3 == param_1->ConfigurationForAction[20][param_4].key) {
            param_1->Func_53e3c0(0x14, param_4);
        }
        if (param_3 == param_1->ConfigurationForAction[21][param_4].key) {
            param_1->Func_53e3c0(0x15, param_4);
        }
        if (param_3 == param_1->ConfigurationForAction[22][param_4].key) {
            param_1->Func_53e3c0(0x16, param_4);
        }
        if (param_3 == param_1->ConfigurationForAction[23][param_4].key) {
            param_1->Func_53e3c0(0x17, param_4);
        }
        if (param_3 == param_1->ConfigurationForAction[24][param_4].key) {
            param_1->Func_53e3c0(0x18, param_4);
        }
        if (param_3 == param_1->ConfigurationForAction[25][param_4].key) {
            param_1->Func_53e3c0(0x19, param_4);
        }
        if (param_3 == param_1->ConfigurationForAction[26][param_4].key) {
            param_1->Func_53e3c0(0x1a, param_4);
        }
        if (param_3 == param_1->ConfigurationForAction[27][param_4].key) {
            param_1->Func_53e3c0(0x1b, param_4);
        }
        if (param_3 == param_1->ConfigurationForAction[28][param_4].key) {
            param_1->Func_53e3c0(0x1c, param_4);
        }
        if (param_3 == param_1->ConfigurationForAction[29][param_4].key) {
            param_1->Func_53e3c0(0x1d, param_4);
        }
        if (param_3 == param_1->ConfigurationForAction[30][param_4].key) {
            param_1->Func_53e3c0(0x1e, param_4);
        }
        if (param_3 == param_1->ConfigurationForAction[31][param_4].key) {
            param_1->Func_53e3c0(0x1f, param_4);
        }
        if (param_3 == param_1->ConfigurationForAction[34][param_4].key) {
            param_1->Func_53e3c0(0x22, param_4);
        }
        if (param_3 == param_1->ConfigurationForAction[35][param_4].key) {
            param_1->Func_53e3c0(0x23, param_4);
        }
        if (param_3 == param_1->ConfigurationForAction[36][param_4].key) {
            param_1->Func_53e3c0(0x24, param_4);
        }
        if (param_3 == param_1->ConfigurationForAction[37][param_4].key) {
            param_1->Func_53e3c0(0x25, param_4);
        }
        if (param_3 == param_1->ConfigurationForAction[38][param_4].key) {
            param_1->Func_53e3c0(0x26, param_4);
        }
        if (param_3 == param_1->ConfigurationForAction[39][param_4].key) {
            param_1->Func_53e3c0(0x27, param_4);
        }
        if (param_3 == param_1->ConfigurationForAction[40][param_4].key) {
            param_1->Func_53e3c0(0x28, param_4);
        }
        if (param_3 == param_1->ConfigurationForAction[41][param_4].key) {
            param_1->Func_53e3c0(0x29, param_4);
        }
    }
switchD_00540ed4_default:
    return;
}

// 0x5410b0
void CControllerConfig::ClearConflictingAction10(int param_2, int param_3, int param_4) {
    CControllerConfig* param_1 = this;
    // `if (set) break; return;` in the first two groups keeps their returns apart from the last case's (the plain
    // `if (blank) return; break;` form merges the three tests into one block).
    switch (param_4) {
        case 0:
        case 1:
            if (param_3 != 0x420)
                break;
            return;
        case 3:
            if (param_3 != 0)
                break;
            return;
        case 2:
            if (param_3 == 0)
                return;
            break;
        default:
            return;
    }
    if (param_3 == param_1->ConfigurationForAction[10][param_4].key) {
        param_1->Func_53e3c0(10, param_4);
    }
}

// 0x541110
void CControllerConfig::Func_541110(int param_2, int param_3, int param_4) {
    CControllerConfig* param_1 = this;

    switch (param_4) {
        case 0:
        case 1:
            if (param_3 == 0x420) return;
            break;
        case 2:
        case 3:
            if (param_3 == 0) return;
            break;
        default:
            return;
    }
    if (param_3 == param_1->ConfigurationForAction[8][param_4].key) {
        param_1->Func_53e3c0(8, param_4);
    }
    if (param_3 == param_1->ConfigurationForAction[9][param_4].key) {
        param_1->Func_53e3c0(9, param_4);
    }
}

// 0x541180
// The helpers above (shared/8-9/foot/movement/vehicle/10 checks) are called per action group.
void CControllerConfig::RemoveBindingConflicts(int action, int key, int slot) {
    CControllerConfig* v = this;
    switch (slot) {
        case 0:
        case 1:
            if (key == 0x420) return;
            break;
        case 2:
        case 3:
            if (key == 0) return;
            break;
        default:
            return;
    }
    int group;
    switch (action) {
        case 0:
        case 1:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 0x20:
        case 0x21:
        case 0x2d:
        case 0x33:
        case 0x34:
            group = 5;
            break;
        case 2:
        case 3:
        case 0xc:
        case 0xd:
        case 0xe:
        case 0xf:
        case 0x10:
        case 0x11:
        case 0x2a:
        case 0x2b:
        case 0x2c:
        case 0x2f:
        case 0x30:
        case 0x31:
        case 0x32:
            group = 1;
            break;
        case 10:
            group = 3;
            break;
        case 0xb:
        case 0x2e:
        case 0x36:
        case 0x37:
        case 0x38:
        case 0x39:
            group = 4;
            break;
        default:
            if ((action >= 0x12 && action <= 0x1f) || (action >= 0x22 && action <= 0x29))
                group = 2;
            else
                return;
    }
    switch (group) {
        case 5:
            v->Func_540b70(action, key, slot);
            v->Func_541110(action, key, slot);
            v->Func_540db0(action, key, slot);
            v->Func_540c30(action, key, slot);
            v->ClearConflictingAction10(action, key, slot);
            break;
        case 1:
            v->Func_540b70(action, key, slot);
            v->Func_540db0(action, key, slot);
            v->Func_540c30(action, key, slot);
            v->ClearConflictingAction10(action, key, slot);
            break;
        case 3:
            v->Func_540b70(action, key, slot);
            v->Func_540db0(action, key, slot);
            v->Func_540c30(action, key, slot);
            v->Func_540ec0(action, key, slot);
            break;
        case 4:
            v->Func_540b70(action, key, slot);
            v->Func_541110(action, key, slot);
            v->Func_540db0(action, key, slot);
            v->Func_540c30(action, key, slot);
            v->Func_540ec0(action, key, slot);
            v->ClearConflictingAction10(action, key, slot);
            break;
        case 2:
            v->Func_540b70(action, key, slot);
            v->Func_540ec0(action, key, slot);
            v->ClearConflictingAction10(action, key, slot);
            break;
    }
}

// 0x541370
char* CControllerConfig::BindingLabel(int action, int rank) {
    CControllerBinding* binding = ConfigurationForAction[action];
    for (int slot = 0; slot < 4; ++slot) {
        if (binding[slot].priority != rank)
            continue;
        if (slot == 0 || slot == 1)
            return Func_53e440(action, slot);
        if (slot == 2)
            return Func_53d620(action);
        if (slot == 3)
            return Func_53d6f0(action);
    }
    return 0;
}

// 0x5413e0
char* CControllerConfig::Func_5413e0(int action) {
    int i = 0;
    ResetSettingOrder(action);
    do {
        if (ConfigurationForAction[action][i].priority != 0) {
            return Func_53e440(action, i);
        }
        i = i + 1;
    } while (i < 2);
    return 0;
}

// the constructor out of line: the bindings cleared, the mouse flag, then the three default fills
// 0x541430
CControllerConfig* CControllerConfig::Func_541430() {
    CControllerBinding* b = &ConfigurationForAction[0][0];
    int n = 0xeb;
    do {
        b->key = 0;
        b->priority = 0;
        b = b + 1;
        n = n - 1;
    } while (n >= 0);
    m_bJoyJustInitialised = 0;
    MouseFoundInitSet = 0;
    MakeControllerActionsBlank();
    InitDefaultControlConfiguration();
    Func_53b3d0();
    return this;
}

// All default bindings (keyboard, mouse, then pad slot 3: a layout for the pad with VID/PID
// 0x3427/0x1190, another one otherwise; or 0x53ff90 by button count when this+0x22c is clear and
// pad 0 exists).
// name: Android CControllerConfigManager::ReinitControls (PC adds the joypad part)
// 0x541470
void CControllerConfig::ReinitControls() {
    gControls.MakeControllerActionsBlank();
    gControls.InitDefaultControlConfiguration();
    gControls.InitDefaultControlConfigMouse(gMouseSettings.GetMouseSetUp(), gMenu.m_ControlMethod == 0);
    if (!m_bPadPolled && AllValidWinJoys.JoyStickNum[0].bJoyAttachedToPort) {
        DIDEVCAPS caps;
        caps.dwSize = sizeof(caps);
        gRsGlobalPs->diJoy1->GetCapabilities(&caps);
        gControls.InitDefaultControlConfigJoyPad(caps.dwButtons);
        return;
    }
    gControls.m_bJoyJustInitialised = 1;
    if (AllValidWinJoys.JoyStickNum[0].wVendorID == 0x3427 && AllValidWinJoys.JoyStickNum[0].wProductID == 0x1190) {
        gControls.SetControllerKeyAssociatedWithAction(0x30, 0x10, 3);
        gControls.SetControllerKeyAssociatedWithAction(0x32, 0xf, 3);
        gControls.SetControllerKeyAssociatedWithAction(0x1b, 0xf, 3);
        gControls.SetControllerKeyAssociatedWithAction(0x2f, 0xe, 3);
        gControls.SetControllerKeyAssociatedWithAction(0x31, 0xd, 3);
        gControls.SetControllerKeyAssociatedWithAction(0x1a, 0xd, 3);
        gControls.SetControllerKeyAssociatedWithAction(0xe, 0xb, 3);
        gControls.SetControllerKeyAssociatedWithAction(0x1e, 0xb, 3);
        gControls.SetControllerKeyAssociatedWithAction(0x1d, 0xa, 3);
        gControls.SetControllerKeyAssociatedWithAction(0xf, 0xa, 3);
        gControls.SetControllerKeyAssociatedWithAction(0xb, 0x9, 3);
        gControls.SetControllerKeyAssociatedWithAction(0x1f, 0x8, 3);
        gControls.SetControllerKeyAssociatedWithAction(0x2d, 0x8, 3);
        gControls.SetControllerKeyAssociatedWithAction(0x10, 0x7, 3);
        gControls.SetControllerKeyAssociatedWithAction(0x1, 0x7, 3);
        gControls.SetControllerKeyAssociatedWithAction(0x13, 0x7, 3);
        gControls.SetControllerKeyAssociatedWithAction(0x2, 0x6, 3);
        gControls.SetControllerKeyAssociatedWithAction(0x23, 0x6, 3);
        gControls.SetControllerKeyAssociatedWithAction(0x3, 0x5, 3);
        gControls.SetControllerKeyAssociatedWithAction(0x22, 0x5, 3);
        gControls.SetControllerKeyAssociatedWithAction(0x19, 0x4, 3);
        gControls.SetControllerKeyAssociatedWithAction(0xc, 0x4, 3);
        gControls.SetControllerKeyAssociatedWithAction(0x8, 0x4, 3);
        gControls.SetControllerKeyAssociatedWithAction(0x18, 0x3, 3);
        gControls.SetControllerKeyAssociatedWithAction(0xd, 0x3, 3);
        gControls.SetControllerKeyAssociatedWithAction(0x9, 0x3, 3);
        gControls.SetControllerKeyAssociatedWithAction(0x0, 0x2, 3);
        gControls.SetControllerKeyAssociatedWithAction(0x12, 0x2, 3);
        gControls.SetControllerKeyAssociatedWithAction(0xa, 0x1, 3);
    } else {
        gControls.SetControllerKeyAssociatedWithAction(0x30, 0x10, 3);
        gControls.SetControllerKeyAssociatedWithAction(0x32, 0xf, 3);
        gControls.SetControllerKeyAssociatedWithAction(0x1b, 0xf, 3);
        gControls.SetControllerKeyAssociatedWithAction(0x2f, 0xe, 3);
        gControls.SetControllerKeyAssociatedWithAction(0x31, 0xd, 3);
        gControls.SetControllerKeyAssociatedWithAction(0x1a, 0xd, 3);
        gControls.SetControllerKeyAssociatedWithAction(0xe, 0xb, 3);
        gControls.SetControllerKeyAssociatedWithAction(0x1e, 0xb, 3);
        gControls.SetControllerKeyAssociatedWithAction(0x1d, 0xa, 3);
        gControls.SetControllerKeyAssociatedWithAction(0xf, 0xa, 3);
        gControls.SetControllerKeyAssociatedWithAction(0xb, 0x9, 3);
        gControls.SetControllerKeyAssociatedWithAction(0x1f, 0x8, 3);
        gControls.SetControllerKeyAssociatedWithAction(0x2d, 0x8, 3);
        gControls.SetControllerKeyAssociatedWithAction(0x10, 0x7, 3);
        gControls.SetControllerKeyAssociatedWithAction(0x1, 0x7, 3);
        gControls.SetControllerKeyAssociatedWithAction(0x13, 0x7, 3);
        gControls.SetControllerKeyAssociatedWithAction(0x2, 0x6, 3);
        gControls.SetControllerKeyAssociatedWithAction(0x23, 0x6, 3);
        gControls.SetControllerKeyAssociatedWithAction(0x3, 0x5, 3);
        gControls.SetControllerKeyAssociatedWithAction(0x22, 0x5, 3);
        gControls.SetControllerKeyAssociatedWithAction(0xa, 0x4, 3);
        gControls.SetControllerKeyAssociatedWithAction(0x19, 0x3, 3);
        gControls.SetControllerKeyAssociatedWithAction(0xc, 0x3, 3);
        gControls.SetControllerKeyAssociatedWithAction(0x8, 0x3, 3);
        gControls.SetControllerKeyAssociatedWithAction(0x18, 0x2, 3);
        gControls.SetControllerKeyAssociatedWithAction(0xd, 0x2, 3);
        gControls.SetControllerKeyAssociatedWithAction(0x9, 0x2, 3);
        gControls.SetControllerKeyAssociatedWithAction(0x0, 0x1, 3);
        gControls.SetControllerKeyAssociatedWithAction(0x12, 0x1, 3);
    }
}
