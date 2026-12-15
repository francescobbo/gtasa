// Boundary: unproven: objmap low confidence; CPad, CControllerState, keyboard and mouse state of one address run (0x54f8d0-0x552df0 and 0x5505d0-0x552810)
#include "Common.h"
#include "ShadowLights.h"
#include "ColourSet_577.h"
#include "RwFileFunctions.h"
#include "CColFileHeader.h"
#include "ColPoint.h"
#include "Maths.h"
#include "Rect.h"
#include "Pickups.h"
#include "Darkel.h"
#include "TheScriptsData.h"
#include "Sprite2d.h"
#include "DataGlobals.h"
#include "RdataConsts.h"
#include "AudioZones.h"
#include "RealTimeShadowManager.h"
#include "App.h"
#include "Text.h"
#include "Pad.h"
#include "AudioEngine.h"
#include "TaskManager.h"
#include "PedIntelligence.h"
#include "AudioEngine.h"
#include "Camera.h"
#include "Ped.h"
#include "Physical.h"
#include "Vehicle.h"
#include "PlayerPed.h"
#include "Automobile.h"
#include <new>
#include "Task.h"
#include "RGBA.h"
#include "PathFind.h"
#include "FxManager.h"
#include "BreakManager.h"
#include "InteriorMgr.h"
#include "ProcObjMan.h"
#include "WaterCreatureManager.h"
#include "Object.h"
#include "ColModel.h"
#include "ColData.h"
#include "Vector2D.h"
#include "Fire.h"
#include "VehicleModelInfo.h"
#include "EntryInfoNode.h"
#include "EntryInfoList.h"
#include "FireMgr.h"
#include "Vector.h"
#include "World.h"
#include "Fx.h"
#include "RpAtomic.h"
#include "ColData.h"
#include "DamageMgr.h"
#include "PedIntelligence.h"
#include "TaskManager.h"
#include "Pad.h"
#include "Cam.h"
#include "PtrVec.h"
#include "LoadMonitor.h"
#include <math.h>
#include <string.h>
#include <direct.h>
#include <stdio.h>
#include <ctype.h>
#include <windows.h>
#include <d3d9.h>
#include <dinput.h>
#include "RwGlobals.h"
#include "BaseModelInfo.h"
#include "StaticObjects.h"
#include "RwCamera.h"
#include "Timer.h"
#include "Zone.h"
#include "TimeInfo.h"
#include "IkMgr.h"
#include "MenuMgr.h"
#include "InterestingEvents.h"
#include "Im3DVertex.h"
#include "DataGlobalsC.h"
#include "OnscreenTimer.h"
#include "AEAudioGameState.h"
#include "List.h"
#include "Pools.h"
#include "PlayerInfo.h"
#include "PsGlobal.h"
#include "KeyboardState.h"
#include "MouseState.h"
#include "FileObjectInstance.h"
#include "ColPool.h"
#include "ControllerState.h"
#include "ControllerConfig.h"
#include "IKBone.h"
#include <vector>
#include "PtrListDouble.h"
#include "ControllerCameraDrafts.h"
#include "rw_api.h"
#include "TextFunctions.h"
#include "RwHelpers.h"
static CVector* CameraPos_54b() {
    return gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
}
unsigned char gDraft_940014 = 1; // 0x940014
unsigned char gDraft_c007a3; // 0xc007a3
extern float gLODDistance;                                   // 0xccef24
float Func_734240();                                   // 0x734240
extern float gAspectRatio;                                 // 0xccef30
int RsCameraBeginUpdate(RwCamera* cam);                    // 0x6372a0
void Sprite2dInitPerFrame();                                           // 0x756aa0
void Func_541b70();                                                    // 0x541b70
void Func_761290();                                                    // 0x761290
void ShowFrame(RwCamera* cam);                                           // 0x637290
extern int gScreenH;                                                   // 0xca3db4
void Func_7612a0();         // 0x7612a0
float Func_734240();         // 0x734240
void Sprite2dInitPerFrame(); // 0x756aa0
void UpdatePads();          // 0x552d70
extern CAudioEngine AudioEngine;               // 0x93c998
int RsCameraBeginUpdate(RwCamera* cam);                    // 0x6372a0: begin frame
void Func_7612a0();                                    // 0x7612a0
void FontRender();                                     // 0x737b80
void Func_541b70();                                    // 0x541b70
void Func_761290();                                    // 0x761290
void ShowFrame(RwCamera* cam);                           // 0x637290: show raster
extern float gAspectRatio;                                 // 0xccef30: aspect ratio
extern int gScreenH;                                             // 0xca3db4
extern CAudioEngine AudioEngine;                          // 0x93c998
extern int gScreenH;                         // 0xca3db4
void FontRender();                        // 0x737b80
extern float gTimeStep;        // 0xc0fd50
extern char gCutsceneRunning;            // 0xbd6f3d
extern char gInvertControls;            // 0xc007a2
extern int gScreenH;             // 0xca3db4
extern float gLODDistance;           // 0xccef24
bool IsVideoModeExclusive();                       // 0x779d00: current video mode is exclusive (fullscreen)?
HRESULT CreateMouseDevice(bool exclusive); // 0x77ab60 (platform/PlatformHelpers.cpp)

void Func_552b60();             // 0x552b60

struct RwRect;



CKeyboardState gOldKeyState; // 0xc002c0
CMouseControllerState gMouseNew; // 0xc007a4
// 0x89ac20 target: ??__EgPads@@YAXXZ
// 0x89d6d0 target: ??__FgPads@@YAXXZ
CPad gPads[2]; // 0xc007e8
CMouseSettings gMouseSettings; // 0xc33930
RpWorld* gWorld; // 0xca3da4
RwCamera* gRwCamera; // 0xca3da8
char gFadeRed; // 0xccef34 name: Android CDraw::FadeRed (CCamera::SetFadeColour's first argument)

// real callees of the draft calls (definitions elsewhere; one declaration per line)
class CEntity;
class CPed;
// Unit row 0x5483f0-0x5531f0 (no RTTI; boundaries not determined).
#define DIRECTINPUT_VERSION 0x0800

// 0x134-byte records (CPad), two of them at 0xc007e8, cleared by 0x552b60 (every byte but padding).
char gDebugKeyboardPad; // 0xc007a0
char gField_c007a1; // 0xc007a1
// 0x54f8d0
CPad::~CPad() {}

// 0x54f8e0
void Func_54f8e0(char value) { gDebugKeyboardPad = value; }

// 0x54f8f0
void Func_54f8f0(char value) { gField_c007a1 = value; }

// name: Android CPad::LeftShoulder1JustDown (same body)
// 0x54f930 target: ?LeftShoulder1JustDown@CPad@@QAE_NXZ
__declspec(noinline) bool CPad::LeftShoulder1JustDown() {
    return this->NewState.LeftShoulder1 && !this->OldState.LeftShoulder1;
}

// name: Android CPad::RightShoulder1JustDown (same body)
// 0x54f990
bool CPad::RightShoulder1JustDown() {
    return this->NewState.RightShoulder1 && !this->OldState.RightShoulder1;
}

// name: Android CPad::DPadUpJustDown (same body)
// 0x54f9d0
bool CPad::DPadUpJustDown() {
    return this->NewState.DPadUp && !this->OldState.DPadUp;
}

// name: Android CPad::ButtonCircleJustDown (ButtonCircle new && !old)
// 0x54faf0
bool CPad::ButtonCircleJustDown() {
    return this->NewState.ButtonCircle && !this->OldState.ButtonCircle;
}

// name: Android CPad::SetInputOccured (LastTimeTouched = now; same body)
// 0x54fce0
void CPad::SetInputOccured() {
    this->LastTimeTouched = gTimeMs;
}

// name: Android CPad::InputHowLongAgo (now - LastTimeTouched; same body)
// 0x54fcf0
int CPad::InputHowLongAgo() {
    return gTimeMs - this->LastTimeTouched;
}

// any stick, button or d-pad input?
// 0x54fb40
bool CControllerState::HasInput() {
    return (w[2] ||
            w[3] ||
            w[0] ||
            w[1] ||
            w[8] ||
            w[9] ||
            w[10] ||
            w[11] ||
            w[15] ||
            w[16] ||
            w[17] ||
            w[14] ||
            w[12] ||
            w[13] ||
            w[4] ||
            w[5] ||
            w[6] ||
            w[7] ||
            w[18] ||
            w[19])
               ? true
               : false;
}

// Zeroes the object; the original writes fields one by one (word-pattern fills, rep stos for
// 0x18..0x218), skipping +0x23c..+0x23d. Behaviourally equal, not matched.
// 0x54fbe0
void CKeyboardState::Clear() {
    short i;
    for (i = 0; i < 12; ++i)
        fKeys[i] = 0;
    for (i = 0; i < 256; ++i)
        standardKeys[i] = 0;
    // The original leaves NUMPAD_ENTER (extended[18]) untouched, also in Android Pad.cpp.
    extended[0] = extended[1] = extended[2] = extended[3] = extended[4] = extended[5] = extended[6] = 0;
    extended[7] = extended[8] = extended[9] = extended[10] = 0;
    extended[13] = 0;
    extended[14] = extended[15] = extended[16] = extended[17] = 0;
    extended[19] = extended[20] = extended[21] = extended[22] = extended[23] = 0;
    extended[24] = extended[25] = extended[26] = extended[27] = 0;
    extended[11] = extended[12] = 0;
    extended[28] = extended[29] = 0;
    extended[30] = extended[31] = extended[32] = extended[33] = 0;
    extended[34] = extended[35] = extended[36] = extended[37] = extended[38] = extended[39] = extended[40] = 0;
    extended[41] = extended[42] = extended[43] = 0;
}

// Mouse state: buttons (left, right, middle, wheel up, wheel down, x1, x2), then wheel, x, y.
// 0x54fcc0
void ClearKeyboardStates() {
    gNewKeyState.Clear();
    gOldKeyState.Clear();
    gTempKeyState.Clear();
}

// 0x54fd40
bool CMouseControllerState::HasInput() {
    if (lmb || rmb || mmb || wheelUp || wheelDown || x1 || x2)
        return true;
    if (x != 0.0f || y != 0.0f)
        return true;
    return false;
}

// Mouse capabilities (creating the mouse device first if needed, exclusive in a fullscreen mode
// unless 0xc33994): buttons and whether there is a third axis.
// name: Android CMousePointerStateHelper::GetMouseSetUp (ReinitControls passes it to InitDefaultControlConfigMouse)
// 0x54fd90
CMouseControllerState CMouseSettings::GetMouseSetUp() {
    CMouseControllerState r;
    r.z = 0.0f;
    r.lmb = 0, r.rmb = 0, r.mmb = 0, r.wheelUp = 0; // buttons 1..3 present, wheel up
    r.x = 0.0f;
    r.wheelDown = 0;
    r.x1 = 0;
    r.y = 0.0f;
    r.x2 = 0;
    if (!gRsGlobalPs->diMouse) {
        bool exclusive = false;
        if (!gMenu.InOptionsMenu && IsVideoModeExclusive())
            exclusive = true;
        CreateMouseDevice(exclusive);
        if (!gRsGlobalPs->diMouse)
            return r;
    }
    DIDEVCAPS caps;
    caps.dwSize = sizeof(caps);
    gRsGlobalPs->diMouse->GetCapabilities(&caps);
    switch (caps.dwButtons) {
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            r.mmb = 1;
        case 2:
            r.rmb = 1;
        case 1:
            r.lmb = 1;
    }
    if (caps.dwAxes == 3) {
        r.wheelUp = 1;
        r.wheelDown = 1;
    }
    return r;
}

HRESULT GetMouseState(DIMOUSESTATE2* st);         // 0x77ad30
// reads the mouse into 0xc007a4 and shifts the current/old states; +0x120: time of last mouse input
// 0x54fe60
void CPad::UpdateMouse() {
    if (!IsForegroundApp())
        return;
    if (!gPlatform.diMouse) {
        bool exclusive = false;
        if (!gMenu.InOptionsMenu && IsVideoModeExclusive())
            exclusive = true;
        CreateMouseDevice(exclusive);
        if (!gPlatform.diMouse)
            return;
    }
    DIMOUSESTATE2 st;
    if (FAILED(GetMouseState(&st)))
        return;
    int sx = 1, sy = 1;
    if (!gMenu.InOptionsMenu) {
        if (gMouseSettings.invert[1])
            sy = -1;
        if (gMouseSettings.invert[0])
            sx = -1;
    }
    gMouseNew.x = (float)(st.lX * sx);
    gMouseNew.y = (float)(st.lY * sy);
    gMouseNew.z = (float)st.lZ;
    gMouseNew.lmb = st.rgbButtons[0] & 0x80;
    gMouseNew.rmb = st.rgbButtons[1] & 0x80;
    gMouseNew.mmb = st.rgbButtons[2] & 0x80;
    gMouseNew.wheelUp = 0;
    gMouseNew.wheelDown = 0;
    gMouseNew.x1 = st.rgbButtons[3] & 0x80;
    gMouseNew.x2 = st.rgbButtons[4] & 0x80;
    if (st.lZ > 0)
        gMouseNew.wheelUp = 1;
    else if (st.lZ < 0)
        gMouseNew.wheelDown = 1;
    gMouseOld = gMouseCur;
    gMouseCur = gMouseNew;
    if (gMouseCur.HasInput())
        this->LastTimeTouched = gTimeMs;
}

CControllerState gReconState; // 0xc00a50 name: Android CPad::ReconcileTwoControllersInput static ReconState
static short CombineAxis_550010(short a, short b) {
    short r = 0;
    if (a >= 0 && b >= 0)
        r = a > b ? a : b;
    if (a <= 0 && b <= 0)
        r = a < b ? a : b;
    if ((a > 0 && b < 0) || (a < 0 && b > 0))
        r = 0;
    return r;
}
// merges two controller states: buttons or'ed (0xff), sticks by the larger deflection (0 if opposed);
// a d-pad direction against the stick cancels both
// name: Android CPad::ReconcileTwoControllersInput (merges two controller states)
// 0x550010
CControllerState* CPad::ReconcileTwoControllersInput(CControllerState* out, CControllerState* a, CControllerState* b) {
    CControllerState& r = gReconState;
    for (int i = 0; i < 24; i++)
        r.w[i] = 0;
    static const unsigned char btn[] = {4, 5, 6, 7, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 23, 22};
    for (int i = 0; i < sizeof(btn); i++)
        if (a->w[btn[i]] || b->w[btn[i]])
            r.w[btn[i]] = 0xff;
    for (int i = 0; i < 4; i++)
        r.w[i] = CombineAxis_550010(a->w[i], b->w[i]);
    for (int i = 8; i < 12; i++)
        if (a->w[i] || b->w[i])
            r.w[i] = 0xff;
    if ((r.w[8] || r.w[1] < 0) && (r.w[9] || r.w[1] > 0)) {
        r.w[8] = r.w[9] = 0;
        r.w[1] = 0;
    }
    if ((r.w[10] || r.w[0] < 0) && (r.w[11] || r.w[0] > 0)) {
        r.w[10] = r.w[11] = 0;
        r.w[0] = 0;
    }
    *out = r;
    return out;
}

// name: Android CPad::SetDrunkInputDelay (same body)
// 0x550470
void CPad::SetDrunkInputDelay(int a) { DrunkDrivingBufferUsed = a; }

extern char gCutsceneRunning;               // 0xbd6f3d
// pad shake: freq 0 stops it; otherwise (unless a stronger one still runs) the longer duration and its
// frequency (+0x10c / +0x110), the frequency and end time (+0x130 / +0x12c) of this one
// 0x550480
void CPad::StartShake(int dur, unsigned char freq, int time) { // dur is an int: CBike::ProcessControl passes one (the stored value is the short)
    if (!gMenu.field_20 || gCutsceneRunning)
        return;
    if (!freq) {
        this->ShakeDur = 0;
        this->ShakeFreq = 0;
        return;
    }
    if (gTimeMs < this->NoShakeBeforeThis && freq <= this->NoShakeFreq)
        return;
    if ((short)dur > this->ShakeDur) {
        this->ShakeDur = (short)dur;
        this->ShakeFreq = freq;
    }
    this->NoShakeFreq = freq;
    this->NoShakeBeforeThis = gTimeMs + time;
}

// name: Android CPad::StopShaking (empty, as Android's; GameLogic calls GetPad(0)->StopShaking(0) at the same places)
// 0x550510
void CPad::StopShaking(int) {}

// &gPads[i] (pads, by the WinMain unit's use).
// noinline: the original's callers call it
// 0x550530 target: ?GetPad@CPad@@SAPAV1@H@Z
__declspec(noinline) CPad* CPad::GetPad(int i) { return &gPads[i]; }

// the left stick x (+0x0) stored as the newest +0x60 entry; returns the entry the +0x74 index picks
// 0x550550
short CPad::GetSteeringLeftRight() {
    if (this->DisablePlayerControls)
        return 0;
    switch (this->Mode) {
        case 0: break;
        case 1: break;
        case 2: break;
        case 3: break;
        default: return 0;
    }
    this->SteeringLeftRightBuffer[0] = this->NewState.LeftStickX;
    return this->SteeringLeftRightBuffer[this->DrunkDrivingBufferUsed];
}

// the left stick y (+0x2) in pad modes 0-3
// name: Android CPad::GetSteeringUpDown (the left stick y; Android's bikes, planes, quad bike lean/pitch call it at the same places)
// 0x550590
short CPad::GetSteeringUpDown() {
    if (this->DisablePlayerControls)
        return 0;
    switch (this->Mode) {
        case 0: return this->NewState.LeftStickY;
        case 1: return this->NewState.LeftStickY;
        case 2: return this->NewState.LeftStickY;
        case 3: return this->NewState.LeftStickY;
    }
    return 0;
}

// name: Android CPad::GetPedWalkLeftRight (the left stick x, Android's fallback GetLeftStickX; same callers: jump, swim, player on foot)
// 0x550650
short CPad::GetPedWalkLeftRight() {
    if (this->DisablePlayerControls)
        return 0;
    // four separate case bodies: identical bodies fold to a non-table switch, the original keeps a jump table
    switch (this->Mode) {
        case 0:
            return this->NewState.LeftStickX;
        case 1:
            return this->NewState.LeftStickX;
        case 2:
            return this->NewState.LeftStickX;
        case 3:
            return this->NewState.LeftStickX;
        default:
            return 0;
    }
}

short g_c00a80; // 0xc00a80
short g_c00a84; // 0xc00a84
short g_c00a88; // 0xc00a88
short g_c00a8c; // 0xc00a8c
// pad state words: new state +0x0, old +0x30 (shorts), mode +0x10a, disabled +0x10e
// name: Android CPad::GetPedWalkUpDown (the left stick y, Android's fallback GetLeftStickY; same callers)
// 0x550700
short CPad::GetPedWalkUpDown() {
    if (this->DisablePlayerControls)
        return 0;
    switch (this->Mode) {
        case 0: return this->NewState.LeftStickY;
        case 1: return this->NewState.LeftStickY;
        case 2: return this->NewState.LeftStickY;
        case 3: return this->NewState.LeftStickY;
    }
    return 0;
}

// button +0xa held (now and last frame) and +0xe not (now nor last frame)
// 0x5507b0
bool CPad::GetLookLeft() {
    if (this->DisablePlayerControls)
        return false;
    if (this->NewState.LeftShoulder2 && !this->OldState.LeftShoulder2)
        return false;
    if (!this->NewState.RightShoulder2 && this->OldState.RightShoulder2)
        return false;
    return this->NewState.LeftShoulder2 && !this->NewState.RightShoulder2;
}

// the same with +0xe and +0xa swapped
// 0x5507f0
bool CPad::GetLookRight() {
    if (this->DisablePlayerControls)
        return false;
    if (this->NewState.RightShoulder2 && !this->OldState.RightShoulder2)
        return false;
    if (!this->NewState.LeftShoulder2 && this->OldState.LeftShoulder2)
        return false;
    return this->NewState.RightShoulder2 && !this->NewState.LeftShoulder2;
}

// both buttons +0xa and +0xe held, now or last frame (+0x3a, +0x3e)
// 0x550850
bool CPad::GetLookBehindForCar() {
    if (this->DisablePlayerControls)
        return false;
    bool a = this->NewState.LeftShoulder2 || this->OldState.LeftShoulder2;
    bool b = this->NewState.RightShoulder2 || this->OldState.RightShoulder2;
    return a && b;
}

// name: Android CPad::GetLookBehindForPed (ShockButtonR held; LookAroundLeftRight 0x5518b0 inlines it where Android calls it)
// 0x5508a0
bool CPad::GetLookBehindForPed() {
    if (this->DisablePlayerControls)
        return false;
    return this->NewState.ShockButtonR ? true : false;
}

// 0x5508c0
bool CPad::GetHorn() {
    if (!this->DisablePlayerControls) {
        switch (this->Mode) {
            case 0:
            case 3:
                return this->NewState.ShockButtonL ? true : false;
            case 1:
                return this->NewState.LeftShoulder1 ? true : false;
            case 2:
                return this->NewState.RightShoulder1 ? true : false;
        }
    }
    return false;
}

// name: Android CPad::GetHydraulicJump (ShockButtonR; Android calls it in the automobile hydraulics code)
// 0x550980
bool CPad::GetHydraulicJump() {
    if (DisablePlayerControls)
        return false;
    return this->NewState.ShockButtonR ? true : false;
}

// name: Android CPad::CarGunJustDown (the just-pressed form of GetCarGunFired 0x5509a0; Android calls it at the same places: remote detonation, crane release)
// 0x5509f0
short CPad::CarGunJustDown() {
    if (!this->DisablePlayerControls) {
        switch (this->Mode) {
            case 0:
            case 1:
            case 2:
                if (this->NewState.ButtonCircle && !this->OldState.ButtonCircle)
                    return 1;
                if (!this->bDisablePlayerFireWeaponWithL1 && LeftShoulder1JustDown())
                    return 2;
                break;
            case 3:
                if (this->NewState.RightShoulder1 && !this->OldState.RightShoulder1)
                    return 1;
                break;
        }
    }
    return 0;
}

// 0x550a50
short CPad::GetHandBrake() {
    if (this->DisablePlayerControls)
        return 0;
    switch (this->Mode) {
        case 0:
        case 1:
            return this->NewState.RightShoulder1;
        case 2:
            return this->NewState.ButtonTriangle;
        case 3:
            return this->NewState.LeftShoulder1;
    }
    return 0;
}

// the button at +0x1e (mode 2: +0x8) held; false while the pad is disabled (+0x10e) or +0x119 is set
// 0x550ae0
bool CPad::GetExitVehicle() {
    if (this->DisablePlayerControls || this->bDisablePlayerEnterCar)
        return false;
    switch (this->Mode) {
        case 0:
        case 1:
        case 3:
            return this->NewState.ButtonTriangle ? true : false;
        case 2:
            return this->NewState.LeftShoulder1 ? true : false;
    }
    return false;
}

// 0x550b30
bool CPad::ExitVehicleJustDown() {
    if (this->DisablePlayerControls)
        return false;
    if (this->bDisablePlayerEnterCar)
        return false;
    switch (this->Mode) {
        case 0:
        case 1:
        case 3:
            return this->NewState.ButtonTriangle && !this->OldState.ButtonTriangle;
        case 2:
            return LeftShoulder1JustDown();
    }
    return false;
}

// a button by mode (0, 1: +0x22 just pressed, or with the ped aiming / using task 0x3fe / on
// something, also 0x54f930; 2: 0x4dfb60; 3: 0x54f990); none while disabled or flagged +0x11b
// name: Android CPad::WeaponJustDown (the just-pressed form of GetWeapon 0x550b90, same bDisablePlayerFireWeapon test)
// 0x550c60
bool CPad::WeaponJustDown(CPed* ped) {
    if (this->DisablePlayerControls)
        return false;
    if (this->bDisablePlayerFireWeapon)
        return false;
    bool alt = false;
    if (ped) {
        // ped->+0x47c is re-read for every call (the original does not keep it in a register)
        if (ped->m_intelligence->GetTaskUseGun())
            alt = true;
        else {
            if (ped->m_intelligence->m_TaskMgr.GetSimplestActiveTask() &&
                ped->m_intelligence->m_TaskMgr.GetSimplestActiveTask()->GetTaskType() == 0x3fe)
                alt = true;
            else if (ped->m_attachedTo)
                alt = true;
        }
    }
    if (this->bDisablePlayerFireWeaponWithL1)
        alt = false;
    switch (this->Mode) {
        case 0:
        case 1:
            if (ButtonCircleJustDown() || (alt && LeftShoulder1JustDown()))
                return true;
            return false;
        case 2:
            return ButtonCrossJustDown();
        case 3:
            return RightShoulder1JustDown();
    }
    return false;
}

// 0x550a90
short CPad::GetBrake() {
    if (this->DisablePlayerControls)
        return 0;
    switch (this->Mode) {
        case 0: return this->NewState.ButtonSquare;
        case 1: return this->NewState.ButtonSquare;
        case 2: return this->NewState.ButtonSquare;
        case 3: {
            int v = (short)this->NewState.RightStickY * 2;
            return (short)(v < 0 ? 0 : v);
        }
    }
    return 0;
}

// 1..4 by which of four buttons was pressed (2..4 only with b), else 0
// 0x550db0
char CPad::MeleeAttackJustDown(bool b) {
    if (!this->DisablePlayerControls) {
        if (this->NewState.ButtonCircle && !this->OldState.ButtonCircle)
            return 1;
        if (b) {
            if (this->NewState.ButtonCross && !this->OldState.ButtonCross)
                return 2;
            if (this->NewState.ButtonSquare)
                return 3;
            if (ButtonTriangleJustDown())
                return 4;
        }
    }
    return 0;
}

// name: Android CPad::ButtonTriangleJustDown (ButtonTriangle new && !old; same body)
// 0x54fad0
bool CPad::ButtonTriangleJustDown() {
    return this->NewState.ButtonTriangle && !this->OldState.ButtonTriangle;
}

// 0x550e10
short CPad::GetAccelerate() {
    if (this->DisablePlayerControls)
        return 0;
    switch (this->Mode) {
        case 0: return this->NewState.ButtonCross;
        case 1: return this->NewState.ButtonCross;
        case 2: return this->NewState.ButtonCross;
        case 3: {
            int v = -(short)this->NewState.RightStickY * 2;
            return (short)(v < 0 ? 0 : v);
        }
    }
    return 0;
}

// 0x550e60
bool CPad::GetAccelerateJustDown() {
    if (this->DisablePlayerControls)
        return false;
    switch (this->Mode) {
        case 0: return this->NewState.ButtonCross && !this->OldState.ButtonCross ? 1 : 0;
        case 1: return this->NewState.ButtonCross && !this->OldState.ButtonCross ? 1 : 0;
        case 2: return this->NewState.ButtonCross && !this->OldState.ButtonCross ? 1 : 0;
        case 3:
            return this->NewState.RightStickY && !this->OldState.RightStickY ? 1 : 0;
    }
    return false;
}

// just pressed: +0x1a (mode 1: +0x10)
// name: behaviour: the other direction of CycleCameraModeDownJustDown (Select, mode 1 DPadUp; the car zoom goes down by one); Android has only the Down one
// 0x550ec0
bool CPad::CycleCameraModeUpJustDown() {
    switch (this->Mode) {
        case 0:
        case 2:
        case 3:
            return this->NewState.Select && !this->OldState.Select;
        case 1:
            return this->NewState.DPadUp && !this->OldState.DPadUp;
    }
    return false;
}

// just pressed: +0x12 in mode 1
// name: Android CPad::CycleCameraModeDownJustDown (DPadDown in mode 1; Android uses it to cycle the car zoom up, as our caller does)
// 0x550f20
bool CPad::CycleCameraModeDownJustDown() {
    switch (this->Mode) {
        case 0:
        case 2:
        case 3:
            return false;
        case 1:
            return this->NewState.DPadDown && !this->OldState.DPadDown;
    }
    return false;
}

// either of the two above
// name: behaviour: CycleCameraModeUpJustDown || CycleCameraModeDownJustDown; no Android counterpart
// 0x550f60
bool CPad::CycleCameraModeJustDown() {
    return CycleCameraModeUpJustDown() || CycleCameraModeDownJustDown();
}

// 0x550fe0
bool CPad::NextStationJustUp() {
    if (DisablePlayerControls)
        return false;
    return !this->NewState.DPadUp && this->OldState.DPadUp;
}

// 0x551010
bool CPad::LastStationJustUp() {
    if (DisablePlayerControls)
        return false;
    return !NewState.DPadDown && OldState.DPadDown;
}

// 0x551040
bool CPad::CycleWeaponLeftJustDown() {
    if (this->DisablePlayerControls)
        return false;
    if (this->bDisablePlayerCycleWeapon)
        return false;
    return this->NewState.LeftShoulder2 && !this->OldState.LeftShoulder2;
}

// 0x551070
bool CPad::CycleWeaponRightJustDown() {
    if (this->DisablePlayerControls)
        return false;
    if (this->bDisablePlayerCycleWeapon)
        return false;
    return this->NewState.RightShoulder2 && !this->OldState.RightShoulder2;
}

// 0x5510a0
bool CPad::GetTarget() {
    if (!this->DisablePlayerControls) {
        int m = this->Mode;
        if (m >= 0) {
            if (m > 2) {
                if (m == 3)
                    return this->NewState.LeftShoulder1 ? true : false;
            } else
                return this->NewState.RightShoulder1 ? true : false;
        }
    }
    return false;
}

// name: Android CPad::DuckJustDown (ShockButtonL just pressed, bDisablePlayerDuck as Android's; Android takes a CPed*)
// 0x551150
bool CPad::DuckJustDown() {
    if (this->DisablePlayerControls)
        return false;
    if (this->bDisablePlayerDuck)
        return false;
    return this->NewState.ShockButtonL && !this->OldState.ShockButtonL;
}

// name: Android CPad::JumpJustDown (ButtonSquare just pressed, bDisablePlayerJump as Android's)
// 0x5511a0
bool CPad::JumpJustDown() {
    if (this->DisablePlayerControls)
        return false;
    if (this->bDisablePlayerJump)
        return false;
    return this->NewState.ButtonSquare && !this->OldState.ButtonSquare;
}

// 0x5511d0
bool CPad::GetSprint() {
    if (this->DisablePlayerControls)
        return false;
    switch (this->Mode) {
        case 0:
        case 1:
        case 3:
            return this->NewState.ButtonCross ? true : false;
        case 2:
            return this->NewState.ButtonCircle ? true : false;
    }
    return false;
}

// as 0x5511d0, on the press only (not held in the old state)
// 0x551220
bool CPad::SprintJustDown() {
    if (this->DisablePlayerControls)
        return false;
    switch (this->Mode) {
        case 0:
        case 1:
        case 3:
            return this->NewState.ButtonCross && !this->OldState.ButtonCross;
        case 2:
            return this->NewState.ButtonCircle && !this->OldState.ButtonCircle;
    }
    return false;
}

// the skip button (+8) held, unless the pad is disabled (+0x10e / +0x11f), in a mode above 3, or the ped
// is busy (intelligence 0x61d310, or its simplest active task is 0x3fe)
// name: Android CPad::ShiftTargetLeftJustDown (LeftShoulder2 just pressed; Android's lock-on target switch calls it at the same place)
// 0x551280
bool CPad::ShiftTargetLeftJustDown() {
    if (DisablePlayerControls)
        return false;
    return this->NewState.LeftShoulder2 && !this->OldState.LeftShoulder2;
}

// name: Android CPad::ShiftTargetRightJustDown (RightShoulder2 just pressed; the pair of ShiftTargetLeftJustDown)
// 0x5512b0
bool CPad::ShiftTargetRightJustDown() {
    if (DisablePlayerControls)
        return false;
    return this->NewState.RightShoulder2 && !this->OldState.RightShoulder2;
}

// 0x5512e0
short CPad::GetDisplayVitalStats(CPed* ped) {
    if (this->DisablePlayerControls)
        return 0;
    if (this->bDisablePlayerDisplayVitalStats)
        return 0;
    bool busy = false;
    if (ped) {
        if (ped->m_intelligence->GetTaskUseGun())
            busy = true;
        else if (ped->m_intelligence->m_TaskMgr.GetSimplestActiveTask()) {
            CTask* t = ped->m_intelligence->m_TaskMgr.GetSimplestActiveTask();
            if (t->GetTaskType() == 0x3fe)
                busy = true;
        }
    }
    if (this->Mode > 3 || busy)
        return 0;
    return 0 != this->NewState.LeftShoulder1;
}

// edge detectors on pad 1's left stick (past +-15 after being within +-5); `this` is unused
// 0x551380
bool CPad::StickUpJustPushed() {
    short v = gPads[0].NewState.LeftStickY;
    if (v < -15 && g_c00a80 >= -5) {
        g_c00a80 = v;
        return true;
    }
    g_c00a80 = v;
    return false;
}

// 0x5513b0
bool CPad::StickDownJustPushed() {
    short v = gPads[0].NewState.LeftStickY;
    if (v > 15 && g_c00a84 <= 5) {
        g_c00a84 = v;
        return true;
    }
    g_c00a84 = v;
    return false;
}

// 0x5513e0
bool CPad::StickLeftJustPushed() {
    short v = gPads[0].NewState.LeftStickX;
    if (v < -15 && g_c00a88 >= -5) {
        g_c00a88 = v;
        return true;
    }
    g_c00a88 = v;
    return false;
}

// 0x551410
bool CPad::StickRightJustPushed() {
    short v = gPads[0].NewState.LeftStickX;
    if (v > 15 && g_c00a8c <= 5) {
        g_c00a8c = v;
        return true;
    }
    g_c00a8c = v;
    return false;
}

// 0x5514a0
bool CPad::CollectPickupJustDown() {
    if (this->DisablePlayerControls)
        return false;
    switch (this->Mode) {
        case 0:
        case 1:
            return this->NewState.LeftShoulder1 && !this->OldState.LeftShoulder1;
        case 2:
            return this->NewState.ButtonTriangle && !this->OldState.ButtonTriangle;
        case 3:
            return this->NewState.ButtonCircle && !this->OldState.ButtonCircle;
    }
    return false;
}

// a pad button by control mode (+0x10a: 0/1 +0x8, 2 +0x1e, 3 +0x22); none while disabled (+0x10e)
// name: Android CPad::GetForceCameraBehindPlayer (Android's CPlayerPed code tests it with AimWeaponLeftRight, as ours does)
// 0x551510
bool CPad::GetForceCameraBehindPlayer() {
    if (this->DisablePlayerControls)
        return false;
    switch (this->Mode) {
        case 0:
        case 1:
            if (this->NewState.LeftShoulder1)
                return true;
            return false;
        case 2:
            if (this->NewState.ButtonTriangle)
                return true;
            return false;
        case 3:
            if (this->NewState.ButtonCircle)
                return true;
            return false;
    }
    return false;
}

char gInvertControls; // 0xc007a2 (invert) name: behaviour: toggled by menu action 22 (Android enum MENUOPT_ONOFF_INVERT_CONTROLS), negates the look y axis
// a ped on foot or a vehicle passenger also steers with the left stick when it is deflected more
static bool UsesBothSticks_551(CPed* ped) {
    if (gUseMouse3rdPerson || !ped)
        return false;
    if (ped->m_attachedTo)
        return true;
    if (!(ped->m_nPedFlags & 0x100))
        return false;
    CVehicle* veh = ped->m_pVehicle;
    return veh && veh->m_driver != ped;
}
// right stick x (+0x4), or the left one (+0x0) when larger for such a ped
// 0x551a80
short CPad::AimWeaponLeftRight(CPed* ped) {
    if (this->DisablePlayerControls)
        return 0;
    short r = (short)this->NewState.RightStickX, l = this->NewState.LeftStickX;
    if (UsesBothSticks_551(ped) && fabs((float)l) > fabs((float)r))
        r = l;
    return r;
}

// right stick y (+0x6) the same way (+0x2), negated with 0xc007a2
// name: Android CPad::AimWeaponUpDown (the y pair of AimWeaponLeftRight, inverted with the invert-look option as Android's)
// 0x551b10
short CPad::AimWeaponUpDown(CPed* ped) {
    if (this->DisablePlayerControls)
        return 0;
    short r = (short)this->NewState.RightStickY, l = this->NewState.LeftStickY;
    if (UsesBothSticks_551(ped) && fabs((float)l) > fabs((float)r))
        r = l;
    if (gInvertControls)
        r = -r;
    return r;
}

// name: Android CPad::GetGroupControlForward (DPadUp held; the group recruit control)
// 0x551bf0
bool CPad::GetGroupControlForward() {
    if (this->DisablePlayerControls)
        return false;
    return this->NewState.DPadUp ? true : false;
}

// name: Android CPad::GetGroupControlBack (DPadDown held; the group disband control)
// 0x551c10
bool CPad::GetGroupControlBack() {
    if (this->DisablePlayerControls)
        return false;
    return this->NewState.DPadDown ? true : false;
}

// Pad reset: zeroes the record (field by field in the original) except +0x108 (only with b),
// +0x10e and +0x119..+0x11f (only with a); also the three keyboard states and 7-byte groups.
// Behaviourally equal, not matched.
int g_c00a98_551; // 0xc00a98 a counter
// 0x551d80
void Func_551d80() { g_c00a98_551++; }


// 0x551ef0
int* Func_551ef0(int* key) {
    *key = 0x420;
    for (int i = 0; i < 255; ++i) {
        if (gNewKeyState.standardKeys[i] && !gOldKeyState.standardKeys[i])
            *key = i;
    }
    for (int i = 0; i < 12; ++i) {
        if (gNewKeyState.fKeys[i] && !gOldKeyState.fKeys[i])
            *key = 0x3e9 + i;
    }
    // the original is this chain unrolled; 0x416, 0x418 and 0x417 are checked in that order
    if (gNewKeyState.extended[0] && !gOldKeyState.extended[0]) *key = 1000;
    if (gNewKeyState.extended[1] && !gOldKeyState.extended[1]) *key = 0x3f5;
    if (gNewKeyState.extended[2] && !gOldKeyState.extended[2]) *key = 0x3f6;
    if (gNewKeyState.extended[3] && !gOldKeyState.extended[3]) *key = 0x3f7;
    if (gNewKeyState.extended[4] && !gOldKeyState.extended[4]) *key = 0x3f8;
    if (gNewKeyState.extended[5] && !gOldKeyState.extended[5]) *key = 0x3f9;
    if (gNewKeyState.extended[6] && !gOldKeyState.extended[6]) *key = 0x3fa;
    if (gNewKeyState.extended[7] && !gOldKeyState.extended[7]) *key = 0x3fb;
    if (gNewKeyState.extended[8] && !gOldKeyState.extended[8]) *key = 0x3fc;
    if (gNewKeyState.extended[9] && !gOldKeyState.extended[9]) *key = 0x3fd;
    if (gNewKeyState.extended[10] && !gOldKeyState.extended[10]) *key = 0x3fe;
    if (gNewKeyState.extended[11] && !gOldKeyState.extended[11]) *key = 0x410;
    if (gNewKeyState.extended[12] && !gOldKeyState.extended[12]) *key = 0x411;
    if (gNewKeyState.extended[13] && !gOldKeyState.extended[13]) *key = 0x409;
    if (gNewKeyState.extended[14] && !gOldKeyState.extended[14]) *key = 0x3ff;
    if (gNewKeyState.extended[15] && !gOldKeyState.extended[15]) *key = 0x400;
    if (gNewKeyState.extended[16] && !gOldKeyState.extended[16]) *key = 0x402;
    if (gNewKeyState.extended[17] && !gOldKeyState.extended[17]) *key = 0x401;
    if (gNewKeyState.extended[18] && !gOldKeyState.extended[18]) *key = 0x40f;
    if (gNewKeyState.extended[19] && !gOldKeyState.extended[19]) *key = 0x403;
    if (gNewKeyState.extended[20] && !gOldKeyState.extended[20]) *key = 0x404;
    if (gNewKeyState.extended[21] && !gOldKeyState.extended[21]) *key = 0x405;
    if (gNewKeyState.extended[22] && !gOldKeyState.extended[22]) *key = 0x406;
    if (gNewKeyState.extended[23] && !gOldKeyState.extended[23]) *key = 0x407;
    if (gNewKeyState.extended[24] && !gOldKeyState.extended[24]) *key = 0x408;
    if (gNewKeyState.extended[25] && !gOldKeyState.extended[25]) *key = 0x40a;
    if (gNewKeyState.extended[26] && !gOldKeyState.extended[26]) *key = 0x40b;
    if (gNewKeyState.extended[27] && !gOldKeyState.extended[27]) *key = 0x40c;
    if (gNewKeyState.extended[28] && !gOldKeyState.extended[28]) *key = 0x40d;
    if (gNewKeyState.extended[29] && !gOldKeyState.extended[29]) *key = 0x40e;
    if (gNewKeyState.extended[30] && !gOldKeyState.extended[30]) *key = 0x412;
    if (gNewKeyState.extended[31] && !gOldKeyState.extended[31]) *key = 0x413;
    if (gNewKeyState.extended[32] && !gOldKeyState.extended[32]) *key = 0x414;
    if (gNewKeyState.extended[33] && !gOldKeyState.extended[33]) *key = 0x415;
    if (gNewKeyState.extended[34] && !gOldKeyState.extended[34]) *key = 0x416;
    if (gNewKeyState.extended[36] && !gOldKeyState.extended[36]) *key = 0x418;
    if (gNewKeyState.extended[35] && !gOldKeyState.extended[35]) *key = 0x417;
    if (gNewKeyState.extended[37] && !gOldKeyState.extended[37]) *key = 0x419;
    if (gNewKeyState.extended[38] && !gOldKeyState.extended[38]) *key = 0x41a;
    if (gNewKeyState.extended[39] && !gOldKeyState.extended[39]) *key = 0x41b;
    if (gNewKeyState.extended[40] && !gOldKeyState.extended[40]) *key = 0x41c;
    if (gNewKeyState.extended[41] && !gOldKeyState.extended[41]) *key = 0x41d;
    if (gNewKeyState.extended[42] && !gOldKeyState.extended[42]) *key = 0x41e;
    if (gNewKeyState.extended[43] && !gOldKeyState.extended[43]) *key = 0x41f;
    return key;
}

// 0x5524d0
void CPad::Clear(bool a, bool b) {
    memset(this, 0, 0x60);
    memset(&this->SteeringLeftRightBuffer, 0, 0xa8);
    gNewKeyState.Clear();
    gOldKeyState.Clear();
    gTempKeyState.Clear();
    gMouseCur.ClearButtons();
    gMouseOld.ClearButtons();
    gMouseNew.ClearButtons();
    if (b)
        this->Phase = 0;
    this->ShakeDur = 0;
    this->ShakeFreq = 0;
    if (a) {
        this->DisablePlayerControls = 0;
        memset(&this->bDisablePlayerEnterCar, 0, 7);
    }
    memset(&this->HornHistory, 0, 8); // bytes +0x111..+0x118
    memset(&this->LastTimeTouched, 0, 0x10);
    this->NoShakeFreq = 0;
}

// mouse states (new, current, old): buttons cleared, axes kept
// 0x5526e0
void ClearMouseStates() {
    gMouseNew.lmb = 0;
    gMouseNew.rmb = 0;
    gMouseNew.mmb = 0;
    gMouseNew.wheelUp = 0;
    gMouseNew.wheelDown = 0;
    gMouseNew.x1 = 0;
    gMouseNew.x2 = 0;
    gMouseCur.lmb = 0;
    gMouseCur.rmb = 0;
    gMouseCur.mmb = 0;
    gMouseCur.wheelUp = 0;
    gMouseCur.wheelDown = 0;
    gMouseCur.x1 = 0;
    gMouseCur.x2 = 0;
    gMouseOld.lmb = 0;
    gMouseOld.rmb = 0;
    gMouseOld.mmb = 0;
    gMouseOld.wheelUp = 0;
    gMouseOld.wheelDown = 0;
    gMouseOld.x1 = 0;
    gMouseOld.x2 = 0;
}

// per-frame pad update: old = new; new = keyboard + joystick + mouse temp states (then cleared);
// input time, a 5-frame history of a button chosen by the mode (+0x10a), stick history +0x60..+0x72
// 0x552920
void CPad::Update(int index) {
    CPad* data = this;
    CControllerState* st = &NewState;
    OldState = NewState;
    CControllerState tmp;
    *st = *ReconcileTwoControllersInput(&tmp, &PCTempKeyState, &PCTempJoyState);
    *st = *ReconcileTwoControllersInput(&tmp, &PCTempMouseState, st);
    memset(data->PCTempKeyState.w, 0, 0x90);
    if (st->HasInput())
        data->LastTimeTouched = gTimeMs;
    if (++data->HornHistoryIndex >= 5)
        data->HornHistoryIndex = 0;
    bool b = false;
    if (!(short)data->DisablePlayerControls) {
        switch (this->Mode) {
            case 0:
            case 3: b = st->w[0x12] != 0; break;
            case 1: b = st->w[4] != 0; break;
            case 2: b = st->w[6] != 0; break;
        }
    }
    data->HornHistory[data->HornHistoryIndex] = b;
    for (int i = 9; i > 0; i--)
        data->SteeringLeftRightBuffer[i] = data->SteeringLeftRightBuffer[(i - 1)];
    if ((unsigned char)data->JustOutOfFrontEnd)
        data->JustOutOfFrontEnd--;
}

// name: Android CPad::StopPadsShaking (empty there too; same callers: RetryLoadFile, player safe state, restart)
// 0x552b40
void StopPadsShaking() {}

// Both pads Clear(true, true) (inlined in the original), then two flags. Behaviourally equal.
// 0x552b50
CPad::CPad() { Clear(true, true); }

// 0x552b60
void Func_552b60() {
    for (int i = 0; i < 2; i++)
        gPads[i].Clear(true, true);
    gDebugKeyboardPad = 0;
    gField_c007a1 = 0;
}

HRESULT PollJoystick(int pad); // 0x77c950: poll joystick
// name: Android CPad::ConversationYesJustDown (DPadRight released; Android tests yes before no at the same place)
// 0x551c30
bool CPad::ConversationYesJustDown() {
    if (DisablePlayerControls)
        return false;
    return !this->NewState.DPadRight && this->OldState.DPadRight;
}

// name: Android CPad::ConversationNoJustDown (DPadLeft released)
// 0x551c60
bool CPad::ConversationNoJustDown() {
    if (DisablePlayerControls)
        return false;
    return !this->NewState.DPadLeft && this->OldState.DPadLeft;
}

// per-frame pad update: mouse, joystick, controller config, both pads; keyboard states shift
// name: Android CPad::UpdatePads
// 0x552d70
void UpdatePads() {
    gPads[0].UpdateMouse();
    PollJoystick(0);
    gControls.ClearSimButtonPressCheckers();
    gControls.AffectPadFromKeyBoard();
    gControls.AffectPadFromMouse();
    gPads[0].Update(0);
    gPads[1].Update(1);
    gOldKeyState = gNewKeyState;
    gNewKeyState = gTempKeyState;
}

extern float gTimeStep; // 0xc0fd50
// 0x552df0
void UpdatePads_552df0() { UpdatePads(); }

// 0x5505d0
short CPad::GetCarGunUpDown() {
    if (DisablePlayerControls)
        return 0;
    switch (Mode) {
    case 0:
    case 1:
    case 2:
        return NewState.RightStickY;
    case 3:
        return (NewState.DPadUp - NewState.DPadDown) / 2;
    }
    return 0;
}

// 0x550610
short CPad::GetCarGunLeftRight() {
    if (DisablePlayerControls)
        return 0;
    switch (Mode) {
    case 0:
    case 1:
    case 2:
        return NewState.RightStickX;
    case 3:
        return (NewState.DPadRight - NewState.DPadLeft) / 2;
    }
    return 0;
}

// 0x550d60
unsigned char CPad::GetMeleeAttack(char param_2) {
    if (this->DisablePlayerControls == 0) {
        if (this->NewState.ButtonCircle != 0) {
            return 1;
        }
        if (param_2 != '\0') {
            if (this->NewState.ButtonCross != 0) {
                return 2;
            }
            if (this->NewState.ButtonSquare != 0) {
                return 3;
            }
            if (this->NewState.ButtonTriangle != 0) {
                return 4;
            }
        }
    }
    return 0;
}

// name: Android CPad::GetDuck (ShockButtonL held, bDisablePlayerDuck as Android's)
// 0x551130
bool CPad::GetDuck() {
    if (this->DisablePlayerControls != 0) return false;
    if (this->bDisablePlayerDuck) return false;
    if (this->NewState.ShockButtonL) return true; // +0x24
    return false;
}

// name: Android CPad::GetJump (ButtonSquare held, bDisablePlayerJump as Android's)
// 0x551180
bool CPad::GetJump() {
    if (this->DisablePlayerControls != 0) return false;
    if (this->bDisablePlayerJump != 0) return false;
    if (this->NewState.ButtonSquare) return true;
    return false;
}

// name: behaviour: as FirstPersonWalkUpDown, the x axis; no Android counterpart (touch build)
// 0x551810
unsigned int CPad::FirstPersonWalkLeftRight(CPed* ped) {
    unsigned int uVar1;

    uVar1 = 0;
    if ((DisablePlayerControls == 0) && (gDraft_c007a3 != '\0' || (gUseMouse3rdPerson != '\0'))) {
        if ((ped != 0) && (ped->m_attachedTo != 0)) {
            return 0;
        }
        if (gDraft_940014 != '\0') {
            return (unsigned short)NewState.LeftStickX;
        }
        uVar1 = (unsigned short)this->NewState.RightStickX;
    }
    return uVar1;
}

// name: behaviour: the stick that is not the aim stick (0x940014 picks), only in first-person weapon mode (PlayerControlZeldaWeapon); no Android counterpart (touch build)
// 0x551860
unsigned int CPad::FirstPersonWalkUpDown(CPed* ped) {
    unsigned int uVar1;

    uVar1 = 0;
    if ((this->DisablePlayerControls == 0) && (gDraft_c007a3 != '\0' || (gUseMouse3rdPerson != '\0'))) {
        if ((ped != 0) && (ped->m_attachedTo != 0)) {
            return 0;
        }
        if (gDraft_940014 != '\0') {
            return (unsigned short)this->NewState.LeftStickY;
        }
        uVar1 = (unsigned short)this->NewState.RightStickY; // +0x6
    }
    return uVar1;
}

// 0x550910
bool CPad::HornJustDown() {
    if (this->DisablePlayerControls != 0)
        return false;
    switch (this->Mode) {
        case 0:
        case 3:
            return (this->NewState.ShockButtonL != 0) && (this->OldState.ShockButtonL == 0);
        case 1:
            return (this->NewState.LeftShoulder1 != 0) && (this->OldState.LeftShoulder1 == 0);
        case 2:
            return (this->NewState.RightShoulder1 != 0) && (this->OldState.RightShoulder1 == 0);
        default:
            return false;
    }
}

// name: Android CPad::GetCarGunFired (held; returns 1 or 2 like Android's, tested == 1 in the weapon code at the same place)
// 0x5509a0
short CPad::GetCarGunFired() {
    if (this->DisablePlayerControls == 0) {
        int mode = this->Mode;
        if (mode >= 0) {
            if (mode > 2) {
                if (mode == 3 && this->NewState.RightShoulder1 != 0)
                    return 1;
            } else {
                if (this->NewState.ButtonCircle != 0)
                    return 1;
                if (this->bDisablePlayerFireWeaponWithL1 == 0 && this->NewState.LeftShoulder1 != 0)
                    return 2;
            }
        }
    }
    return 0;
}

// 0x550b90
int CPad::GetWeapon(CPed* ped_) {
    CPed* ped = ped_;
    if (this->DisablePlayerControls != 0)
        return 0;
    if (this->bDisablePlayerFireWeapon != 0)
        return 0;
    bool useAlt = false;
    if (ped) {
        if (ped_->m_intelligence->GetTaskUseGun() != 0) {
            useAlt = true;
        } else {
            if (ped_->m_intelligence->GetTaskManager()->GetSimplestActiveTask() != 0) {
                CTask* task = ped_->m_intelligence->GetTaskManager()->GetSimplestActiveTask();
                if (task->GetTaskType() == 0x3fe) // vtable slot 4
                    useAlt = true;
            }
            if (!useAlt && ((intptr_t)ped_->m_attachedTo) != 0)
                useAlt = true;
        }
    }
    if (this->bDisablePlayerFireWeaponWithL1 != 0)
        useAlt = false;
    int r = 0;
    switch (this->Mode) {
        case 0:
        case 1:
            r = (int)this->NewState.ButtonCircle;
            if (useAlt)
                r += (int)this->NewState.LeftShoulder1;
            break;
        case 2:
            return (int)this->NewState.ButtonCross;
        case 3:
            r = (int)this->NewState.RightShoulder1;
            break;
    }
    return r;
}

// 0x5510e0
bool CPad::GetEnterTargeting() {
    if (this->DisablePlayerControls != 0)
        return false;
    switch (this->Mode) {
        case 0:
        case 1:
        case 2:
            return (this->NewState.RightShoulder1 != 0) && (this->OldState.RightShoulder1 == 0);
        case 3:
            return (this->NewState.LeftShoulder1 != 0) && (this->OldState.LeftShoulder1 == 0);
    }
    return false;
}

// 0x551560
bool CPad::SniperZoomIn() {
    if (this->DisablePlayerControls != 0)
        return false;
    switch (this->Mode) {
        case 0:
        case 1:
        case 3:
            return (this->NewState.LeftShoulder2 != 0) || (this->NewState.ButtonSquare != 0);
        case 2:
            return this->NewState.ButtonTriangle ? true : false;
        default:
            return false;
    }
}

// 0x5515b0
bool CPad::SniperZoomOut() {
    if (this->DisablePlayerControls != 0)
        return false;
    switch (this->Mode) {
        case 0:
        case 1:
        case 3:
            return (this->NewState.RightShoulder2 != 0) || (this->NewState.ButtonCross != 0);
        case 2:
            return this->NewState.ButtonSquare ? true : false;
        default:
            return false;
    }
}

// name: behaviour: the aim stick of the first-person weapon cameras (M16_1stPerson, Rocket), dead zone 35 scaled to +-128; Android's LookAroundLeftRight is 0x5518b0; no Android counterpart (touch build)
// 0x551600
unsigned short CPad::FirstPersonAimLeftRight(CPed* ped) {
    if (this->DisablePlayerControls == 0) {
        short s3, s2;
        if (gDraft_940014 != 0) {
            s3 = (short)this->NewState.RightStickX;
            s2 = this->NewState.LeftStickX;
        } else {
            s3 = this->NewState.LeftStickX;
            s2 = (short)this->NewState.RightStickX;
        }
        // the original compares in both branches (the condition is not merged)
        if (gUseMouse3rdPerson == 0) {
            if (gDraft_c007a3 != 0) {
                if (ped != 0 && ped->m_attachedTo != 0) {
                    if (fabsf((float)s2) > fabsf((float)s3))
                        s3 = s2;
                }
            } else {
                if (fabsf((float)s2) > fabsf((float)s3))
                    s3 = s2;
            }
        }
        float f = (float)s3;
        if (fabsf(f) > 35.0f) {
            float g = (float)(f > 0.0f ? f - 35.0 : f + 35.0);
            return (unsigned short)(int)(g * 1.376344084739685);
        }
    }
    return 0;
}

// name: behaviour: as FirstPersonAimLeftRight, the y axis (inverted with 0xc007a2); no Android counterpart (touch build)
// 0x551700
short CPad::FirstPersonAimUpDown(CPed* ped) {
    if (this->DisablePlayerControls == 0) {
        short s3, s2;
        if (gDraft_940014 != 0) {
            s3 = (short)this->NewState.RightStickY;
            s2 = this->NewState.LeftStickY;
        } else {
            s3 = this->NewState.LeftStickY;
            s2 = (short)this->NewState.RightStickY;
        }
        // the original compares in both branches (the condition is not merged)
        if (gUseMouse3rdPerson == 0) {
            if (gDraft_c007a3 != 0) {
                if (ped != 0 && ped->m_attachedTo != 0) {
                    if (fabsf((float)s2) > fabsf((float)s3))
                        s3 = s2;
                }
            } else {
                if (fabsf((float)s2) > fabsf((float)s3))
                    s3 = s2;
            }
        }
        if (gInvertControls != 0)
            s3 = -s3;
        float f = (float)(int)s3;
        if (fabsf(f) > 35.0f) {
            float g = (float)(f > 0.0f ? f - 35.0 : f + 35.0);
            return (unsigned short)(int)(g * 1.376344084739685);
        }
    }
    return 0;
}

static inline bool Draft_5518b0_nz(short v) { return v != 0; } // bool temp, matches setne/test

// name: Android CPad::LookAroundLeftRight (same body: pad 0 right stick x, > 100 and not GetLookBehindForPed, else the 3rd-person mouse cam > 50 * 0.5)
// 0x5518b0
short CPad::LookAroundLeftRight() {
    float f = (float)(int)(short)gPads[0].NewState.RightStickX; // sic: read as a signed word, the field is unsigned
    float af = f < 0.0f ? -f : f;
    if (100.0 < af && !(this->DisablePlayerControls == 0 ? Draft_5518b0_nz(this->NewState.ShockButtonR) : false)) {
        return (int)(f > 0.0f ? (f - 100.0) + 50.0 : (100.0 + f) - 50.0);
    }
    if (gCamera.m_cams[0].Using3rdPersonMouseCam() != 0) {
        float af2 = f < 0.0f ? -f : f;
        if (50.0 < af2)
            return (int)((f > 0.0f ? f - 50.0 : 50.0 + f) * 0.5);
    }
    return 0;
}

// name: Android CPad::LookAroundUpDown (same body: the y of LookAroundLeftRight, inverted)
// 0x5519c0
int CPad::LookAroundUpDown() {
    short s = gPads[0].NewState.RightStickY;
    if (gInvertControls != 0)
        s = -s;
    int absS = s < 0 ? -s : s;
    if (absS > 100) {
        if (this->DisablePlayerControls != 0 || this->NewState.ShockButtonR == 0) {
            if (s > 0)
                return s - 0x32;
            return s + 0x32;
        }
    }
    if (gCamera.m_cams[0].Using3rdPersonMouseCam() != 0 && absS > 0x32) {
        if (s > 0)
            return (int)((double)(s - 0x32) * 0.5); // (int) of st0 = _ftol2_sse
        return (int)((double)(s + 0x32) * 0.5);
    }
    return 0;
}

// 0x551d90
char* Draft_551d90(char* param_1, int param_2) {
    int len = (int)strlen(param_1);
    for (int i = 0; i < 0x1a; i++) {
        if (gNewKeyState.standardKeys[65 + i] != 0 && gOldKeyState.standardKeys[65 + i] == 0 && len < param_2 - 1) {
            param_1[len++] = (char)(i + 'A');
            param_1[len] = '\0';
        }
        if (gNewKeyState.standardKeys[97 + i] != 0 && gOldKeyState.standardKeys[97 + i] == 0 && len < param_2 - 1) {
            param_1[len++] = (char)(i + 'a');
            param_1[len] = '\0';
        }
    }
    for (int i = 0; i < 10; i++) {
        if (gNewKeyState.standardKeys[48 + i] != 0 && gOldKeyState.standardKeys[48 + i] == 0 && len < param_2 - 1) {
            param_1[len++] = (char)(i + '0');
            param_1[len] = '\0';
        }
    }
    if (gNewKeyState.standardKeys[32] != 0 && gOldKeyState.standardKeys[32] == 0 && len < param_2 - 1) {
        param_1[len++] = ' ';
        param_1[len] = '\0';
    }
    if (((gNewKeyState.extended[2] != 0 && gOldKeyState.extended[2] == 0) || (gNewKeyState.extended[30] != 0 && gOldKeyState.extended[30] == 0)) && len > 0) {
        param_1[len - 1] = '\0';
    }
    if ((gNewKeyState.extended[33] == 0 || gOldKeyState.extended[33] != 0) &&
        (gNewKeyState.extended[7] == 0 || gOldKeyState.extended[7] != 0) &&
        (gNewKeyState.extended[8] == 0 || gOldKeyState.extended[8] != 0)) {
        return param_1;
    }
    return 0;
}

// 0x552730
void CPad::StartShake_Distance(short param_2, unsigned char param_3, float x, float y, float z) {
    if (gMenu.field_20 != 0 && gCutsceneRunning == 0) {
        // six copies of the camera position: the original reads each term through its own register
        CVector* c1 = CameraPos_54b();
        CVector* c2 = CameraPos_54b();
        CVector* c3 = CameraPos_54b();
        CVector* c4 = CameraPos_54b();
        CVector* c5 = CameraPos_54b();
        CVector* c6 = CameraPos_54b();
        float d2 = (c3->y - y) * (c4->y - y) + (c1->x - x) * (c2->x - x) + (c5->z - z) * (c6->z - z);
        y = sqrt(d2);
        if (!(y < 7e+01f))
            return;
        if (param_3 == 0) {
            this->ShakeDur = 0;
            this->ShakeFreq = 0;
            return;
        }
        if (param_2 > this->ShakeDur) {
            this->ShakeDur = param_2;
            this->ShakeFreq = param_3;
        }
    }
}

// the original inlines a squared-distance helper whose operands are separate copies of the camera pointer
static __forceinline float Draft_552810_Dist2(const float* a, const float* b, const float* c, const float* d, float x, float y) {
    return (a[1] - y) * (b[1] - y) + (c[0] - x) * (d[0] - x);
}

// 0x552810
void CPad::StartShake_Train(float param_2, float param_3) {
    if (gMenu.field_20 != 0 && gCutsceneRunning == 0) {
        if (FindPlayerVehicle(-1, false) == 0 || FindPlayerVehicle(-1, false)->m_nVehicleType != 6) {
            float* camPos = gCamera.m_matrix ? &gCamera.m_matrix->pos.x : &gCamera.m_placement.x;
            param_3 = Draft_552810_Dist2(camPos, camPos, camPos, camPos, param_2, param_3);
            if (4.9e+03f > param_3 && 100 > this->ShakeDur) {
                this->ShakeDur = 100;
                param_3 = (float)sqrt((double)param_3);
                this->ShakeFreq = (unsigned char)(int)(((70.0 - param_3) * 70.0) / 70.0 + 30.0);
            }
        }
    }
}
