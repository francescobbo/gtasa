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
short gDraft_c00318; // 0xc00318
short gDraft_c00338[17]; // 0xc00338
short gDraft_c0035a[26]; // 0xc0035a loop bound 0x1a (cmp edx, 0x1a) in 0x551d90
short gDraft_c0039a[26]; // 0xc0039a loop bound 0x1a (cmp edx, 0x1a) in 0x551d90
short gDraft_c004dc; // 0xc004dc
short g_c004e6; // 0xc004e6
short g_c004e8; // 0xc004e8
short gDraft_c00514; // 0xc00514
short gDraft_c00588; // 0xc00588
short gDraft_c005a8[17]; // 0xc005a8
short gDraft_c005ca[25]; // 0xc005ca 25 entries (the gap to gMapKey_c005fc is 50 bytes); loop bound 0x1a reads index 25 = gMapKey_c005fc (sic)
short gDraft_c0060a[25]; // 0xc0060a 25 entries (the gap to gMapKey_c0063c is 50 bytes); loop bound 0x1a reads index 25 = gMapKey_c0063c (sic)
short gDraft_c0074c; // 0xc0074c
short gMouseWheelUp; // 0xc00756
short gMouseWheelDown; // 0xc00758
short gDraft_c00784; // 0xc00784
short gDraft_c007ec; // 0xc007ec
short gDraft_c007ee; // 0xc007ee
extern float g_ccef24;                                   // 0xccef24
float Func_734240();                                   // 0x734240
extern float g_ccef30;                                 // 0xccef30
int RsCameraBeginUpdate(RwCamera* cam);                    // 0x6372a0
void Sprite2dInitPerFrame();                                           // 0x756aa0
void Func_541b70();                                                    // 0x541b70
void Func_761290();                                                    // 0x761290
void ShowFrame(RwCamera* cam);                                           // 0x637290
extern int gScreenH;                                                   // 0xca3db4
void Func_7612a0();         // 0x7612a0
float Func_734240();         // 0x734240
void Sprite2dInitPerFrame(); // 0x756aa0
void Func_552d70();          // 0x552d70
extern CAudioEngine AudioEngine;               // 0x93c998
int RsCameraBeginUpdate(RwCamera* cam);                    // 0x6372a0: begin frame
void Func_7612a0();                                    // 0x7612a0
void FontRender();                                     // 0x737b80
void Func_541b70();                                    // 0x541b70
void Func_761290();                                    // 0x761290
void ShowFrame(RwCamera* cam);                           // 0x637290: show raster
extern float g_ccef30;                                 // 0xccef30: aspect ratio
extern int gScreenH;                                             // 0xca3db4
extern CAudioEngine AudioEngine;                          // 0x93c998
extern int gScreenH;                         // 0xca3db4
void FontRender();                        // 0x737b80
extern float gTimeStep;        // 0xc0fd50
extern char g_bd6f3d;            // 0xbd6f3d
extern short g_c0051a;           // 0xc0051a
extern short g_c0078a;           // 0xc0078a
extern char g_c007a2;            // 0xc007a2
extern int gScreenH;             // 0xca3db4
extern float g_ccef24;           // 0xccef24
bool Func_779d00();                       // 0x779d00: current video mode is exclusive (fullscreen)?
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
char g_ccef34; // 0xccef34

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

// 0x54f930 target: ?Func_54f930@CPad@@QAE_NXZ
__declspec(noinline) bool CPad::Func_54f930() {
    return this->m_NewLeftShoulder1 && !this->m_OldLeftShoulder1;
}

// 0x54f990
bool CPad::Func_54f990() {
    return this->m_NewRightShoulder1 && !this->m_OldRightShoulder1;
}

// 0x54f9d0
bool CPad::Func_54f9d0() {
    return this->field_10 && !this->m_OldDPadUp;
}

// 0x54faf0
bool CPad::Func_54faf0() {
    return this->field_22 && !this->field_52;
}

// 0x54fce0
void CPad::SetTouched() {
    this->m_lastTouchedTime = gTimeMs;
}

// 0x54fcf0
int CPad::GetTouchedTimeDelta() {
    return gTimeMs - this->m_lastTouchedTime;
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
    memset(this, 0, 0x23c);
    memset(&extended[19], 0, sizeof(CKeyboardState) - 0x23e);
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
// 0x54fd90
CMouseControllerState CMouseSettings::Func_54fd90() {
    CMouseControllerState r;
    r.z = 0.0f;
    r.lmb = 0, r.rmb = 0, r.mmb = 0, r.wheelUp = 0; // buttons 1..3 present, wheel up
    r.x = 0.0f;
    r.wheelDown = 0;
    r.x1 = 0;
    r.y = 0.0f;
    r.x2 = 0;
    if (!gp_ca3dc0->field_1c) {
        bool exclusive = false;
        if (!gMenu.field_5c && Func_779d00())
            exclusive = true;
        CreateMouseDevice(exclusive);
        if (!gp_ca3dc0->field_1c)
            return r;
    }
    DIDEVCAPS caps;
    caps.dwSize = sizeof(caps);
    gp_ca3dc0->field_1c->GetCapabilities(&caps);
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

IDirectInputDevice8A* gMouseDevice_d18b04; // 0xd18b04 (= window state +0x1c)
HRESULT GetMouseState(DIMOUSESTATE2* st);         // 0x77ad30
// reads the mouse into 0xc007a4 and shifts the current/old states; +0x120: time of last mouse input
// 0x54fe60
void CPad::UpdateMouse() {
    if (!IsForegroundApp())
        return;
    if (!gMouseDevice_d18b04) {
        bool exclusive = false;
        if (!gMenu.field_5c && Func_779d00())
            exclusive = true;
        CreateMouseDevice(exclusive);
        if (!gMouseDevice_d18b04)
            return;
    }
    DIMOUSESTATE2 st;
    if (FAILED(GetMouseState(&st)))
        return;
    int sx = 1, sy = 1;
    if (!gMenu.field_5c) {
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
        this->m_lastTouchedTime = gTimeMs;
}

CControllerState gReconciled_c00a50; // 0xc00a50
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
// 0x550010
CControllerState* CPad::Reconcile(CControllerState* out, CControllerState* a, CControllerState* b) {
    CControllerState& r = gReconciled_c00a50;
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

// 0x550470
void CPad::Func_550470(int a) { DrunkDrivingBufferUsed = a; }

extern char g_bd6f3d;               // 0xbd6f3d
// pad shake: freq 0 stops it; otherwise (unless a stronger one still runs) the longer duration and its
// frequency (+0x10c / +0x110), the frequency and end time (+0x130 / +0x12c) of this one
// 0x550480
void CPad::StartShake(int dur, unsigned char freq, int time) { // dur is an int: CBike::ProcessControl passes one (the stored value is the short)
    if (!gMenu.field_20 || g_bd6f3d)
        return;
    if (!freq) {
        this->ShakeDur = 0;
        this->ShakeFreq = 0;
        return;
    }
    if (gTimeMs < this->field_12c && freq <= this->NoShakeFreq)
        return;
    if ((short)dur > this->ShakeDur) {
        this->ShakeDur = (short)dur;
        this->ShakeFreq = freq;
    }
    this->NoShakeFreq = freq;
    this->field_12c = gTimeMs + time;
}

// 0x550510
void CPad::Func_550510(int) {}

// &gPads[i] (pads, by the WinMain unit's use).
// noinline: the original's callers call it
// 0x550530 target: ?GetPad@CPad@@SAPAV1@H@Z
__declspec(noinline) CPad* CPad::GetPad(int i) { return &gPads[i]; }

// the left stick x (+0x0) stored as the newest +0x60 entry; returns the entry the +0x74 index picks
// 0x550550
short CPad::GetSteeringLeftRight() {
    if (this->field_10e)
        return 0;
    switch (this->Mode) {
        case 0: break;
        case 1: break;
        case 2: break;
        case 3: break;
        default: return 0;
    }
    this->m_leftStickXHistory[0] = this->field_0;
    return this->m_leftStickXHistory[this->DrunkDrivingBufferUsed];
}

// the left stick y (+0x2) in pad modes 0-3
// 0x550590
short CPad::Func_550590() {
    if (this->field_10e)
        return 0;
    switch (this->Mode) {
        case 0: return this->field_2;
        case 1: return this->field_2;
        case 2: return this->field_2;
        case 3: return this->field_2;
    }
    return 0;
}

// 0x550650
short CPad::Func_550650() {
    if (this->field_10e)
        return 0;
    // four separate case bodies: identical bodies fold to a non-table switch, the original keeps a jump table
    switch (this->Mode) {
        case 0:
            return this->field_0;
        case 1:
            return this->field_0;
        case 2:
            return this->field_0;
        case 3:
            return this->field_0;
        default:
            return 0;
    }
}

short g_c00a80; // 0xc00a80
short g_c00a84; // 0xc00a84
short g_c00a88; // 0xc00a88
short g_c00a8c; // 0xc00a8c
// pad state words: new state +0x0, old +0x30 (shorts), mode +0x10a, disabled +0x10e
// 0x550700
short CPad::Func_550700() {
    if (this->field_10e)
        return 0;
    switch (this->Mode) {
        case 0: return this->field_2;
        case 1: return this->field_2;
        case 2: return this->field_2;
        case 3: return this->field_2;
    }
    return 0;
}

// button +0xa held (now and last frame) and +0xe not (now nor last frame)
// 0x5507b0
bool CPad::GetLookLeft() {
    if (this->field_10e)
        return false;
    if (this->m_NewLeftShoulder2 && !this->m_OldLeftShoulder2)
        return false;
    if (!this->m_NewRightShoulder2 && this->m_OldRightShoulder2)
        return false;
    return this->m_NewLeftShoulder2 && !this->m_NewRightShoulder2;
}

// the same with +0xe and +0xa swapped
// 0x5507f0
bool CPad::GetLookRight() {
    if (this->field_10e)
        return false;
    if (this->m_NewRightShoulder2 && !this->m_OldRightShoulder2)
        return false;
    if (!this->m_NewLeftShoulder2 && this->m_OldLeftShoulder2)
        return false;
    return this->m_NewRightShoulder2 && !this->m_NewLeftShoulder2;
}

// both buttons +0xa and +0xe held, now or last frame (+0x3a, +0x3e)
// 0x550850
bool CPad::GetLookBehindForCar() {
    if (this->field_10e)
        return false;
    bool a = this->m_NewLeftShoulder2 || this->m_OldLeftShoulder2;
    bool b = this->m_NewRightShoulder2 || this->m_OldRightShoulder2;
    return a && b;
}

// 0x5508a0
bool CPad::Func_5508a0() {
    if (this->field_10e)
        return false;
    return this->field_26 ? true : false;
}

// 0x5508c0
bool CPad::GetHorn() {
    if (!this->field_10e) {
        switch (this->Mode) {
            case 0:
            case 3:
                return this->field_24 ? true : false;
            case 1:
                return this->m_NewLeftShoulder1 ? true : false;
            case 2:
                return this->m_NewRightShoulder1 ? true : false;
        }
    }
    return false;
}

// 0x550980
bool CPad::Func_550980() {
    if (field_10e)
        return false;
    return this->field_26 ? true : false;
}

// 0x5509f0
short CPad::GetCarGunFired() {
    if (!this->field_10e) {
        switch (this->Mode) {
            case 0:
            case 1:
            case 2:
                if (this->field_22 && !this->field_52)
                    return 1;
                if (!this->m_bDisablePlayerFireWeaponWithL1 && Func_54f930())
                    return 2;
                break;
            case 3:
                if (this->m_NewRightShoulder1 && !this->m_OldRightShoulder1)
                    return 1;
                break;
        }
    }
    return 0;
}

// 0x550a50
short CPad::GetHandBrake() {
    if (this->field_10e)
        return 0;
    switch (this->Mode) {
        case 0:
        case 1:
            return this->m_NewRightShoulder1;
        case 2:
            return this->field_1e;
        case 3:
            return this->m_NewLeftShoulder1;
    }
    return 0;
}

// the button at +0x1e (mode 2: +0x8) held; false while the pad is disabled (+0x10e) or +0x119 is set
// 0x550ae0
bool CPad::GetExitVehicle() {
    if (this->field_10e || this->m_bDisablePlayerEnterCar)
        return false;
    switch (this->Mode) {
        case 0:
        case 1:
        case 3:
            return this->field_1e ? true : false;
        case 2:
            return this->m_NewLeftShoulder1 ? true : false;
    }
    return false;
}

// 0x550b30
bool CPad::ExitVehicleJustDown() {
    if (this->field_10e)
        return false;
    if (this->m_bDisablePlayerEnterCar)
        return false;
    switch (this->Mode) {
        case 0:
        case 1:
        case 3:
            return this->field_1e && !this->field_4e;
        case 2:
            return Func_54f930();
    }
    return false;
}

// a button by mode (0, 1: +0x22 just pressed, or with the ped aiming / using task 0x3fe / on
// something, also 0x54f930; 2: 0x4dfb60; 3: 0x54f990); none while disabled or flagged +0x11b
// 0x550c60
bool CPad::Func_550c60(CPed* ped) {
    if (this->field_10e)
        return false;
    if (this->m_bDisablePlayerFireWeapon)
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
    if (this->m_bDisablePlayerFireWeaponWithL1)
        alt = false;
    switch (this->Mode) {
        case 0:
        case 1:
            if (Func_54faf0() || (alt && Func_54f930()))
                return true;
            return false;
        case 2:
            return Func_4dfb60();
        case 3:
            return Func_54f990();
    }
    return false;
}

// 0x550a90
short CPad::GetBrake() {
    if (this->field_10e)
        return 0;
    switch (this->Mode) {
        case 0: return this->field_1c;
        case 1: return this->field_1c;
        case 2: return this->field_1c;
        case 3: {
            int v = (short)this->m_NewRightStickY * 2;
            return (short)(v < 0 ? 0 : v);
        }
    }
    return 0;
}

// 1..4 by which of four buttons was pressed (2..4 only with b), else 0
// 0x550db0
char CPad::MeleeAttackJustDown(bool b) {
    if (!this->field_10e) {
        if (this->field_22 && !this->field_52)
            return 1;
        if (b) {
            if (this->field_20 && !this->field_50)
                return 2;
            if (this->field_1c)
                return 3;
            if (Func_54fad0())
                return 4;
        }
    }
    return 0;
}

// 0x54fad0
bool CPad::Func_54fad0() {
    return this->field_1e && !this->field_4e;
}

// 0x550e10
short CPad::GetAccelerate() {
    if (this->field_10e)
        return 0;
    switch (this->Mode) {
        case 0: return this->field_20;
        case 1: return this->field_20;
        case 2: return this->field_20;
        case 3: {
            int v = -(short)this->m_NewRightStickY * 2;
            return (short)(v < 0 ? 0 : v);
        }
    }
    return 0;
}

// 0x550e60
bool CPad::GetAccelerateJustDown() {
    if (this->field_10e)
        return false;
    switch (this->Mode) {
        case 0: return this->field_20 && !this->field_50 ? 1 : 0;
        case 1: return this->field_20 && !this->field_50 ? 1 : 0;
        case 2: return this->field_20 && !this->field_50 ? 1 : 0;
        case 3:
            return this->m_NewRightStickY && !this->field_36 ? 1 : 0;
    }
    return false;
}

// just pressed: +0x1a (mode 1: +0x10)
// 0x550ec0
bool CPad::Func_550ec0() {
    switch (this->Mode) {
        case 0:
        case 2:
        case 3:
            return this->field_1a && !this->field_4a;
        case 1:
            return this->field_10 && !this->m_OldDPadUp;
    }
    return false;
}

// just pressed: +0x12 in mode 1
// 0x550f20
bool CPad::Func_550f20() {
    switch (this->Mode) {
        case 0:
        case 2:
        case 3:
            return false;
        case 1:
            return this->field_12 && !this->field_42;
    }
    return false;
}

// either of the two above
// 0x550f60
bool CPad::Func_550f60() {
    return Func_550ec0() || Func_550f20();
}

// 0x550fe0
bool CPad::NextStationJustUp() {
    if (field_10e)
        return false;
    return !this->field_10 && this->m_OldDPadUp;
}

// 0x551010
bool CPad::LastStationJustUp() {
    if (field_10e)
        return false;
    return !field_12 && field_42;
}

// 0x551040
bool CPad::CycleWeaponLeftJustDown() {
    if (this->field_10e)
        return false;
    if (this->m_bDisablePlayerCycleWeapon)
        return false;
    return this->m_NewLeftShoulder2 && !this->m_OldLeftShoulder2;
}

// 0x551070
bool CPad::CycleWeaponRightJustDown() {
    if (this->field_10e)
        return false;
    if (this->m_bDisablePlayerCycleWeapon)
        return false;
    return this->m_NewRightShoulder2 && !this->m_OldRightShoulder2;
}

// 0x5510a0
bool CPad::GetTarget() {
    if (!this->field_10e) {
        int m = this->Mode;
        if (m >= 0) {
            if (m > 2) {
                if (m == 3)
                    return this->m_NewLeftShoulder1 ? true : false;
            } else
                return this->m_NewRightShoulder1 ? true : false;
        }
    }
    return false;
}

// 0x551150
bool CPad::Func_551150() {
    if (this->field_10e)
        return false;
    if (this->m_bDisablePlayerDuck)
        return false;
    return this->field_24 && !this->field_54;
}

// 0x5511a0
bool CPad::Func_5511a0() {
    if (this->field_10e)
        return false;
    if (this->m_bDisablePlayerJump)
        return false;
    return this->field_1c && !this->field_4c;
}

// 0x5511d0
bool CPad::GetSprint() {
    if (this->field_10e)
        return false;
    switch (this->Mode) {
        case 0:
        case 1:
        case 3:
            return this->field_20 ? true : false;
        case 2:
            return this->field_22 ? true : false;
    }
    return false;
}

// as 0x5511d0, on the press only (not held in the old state)
// 0x551220
bool CPad::SprintJustDown() {
    if (this->field_10e)
        return false;
    switch (this->Mode) {
        case 0:
        case 1:
        case 3:
            return this->field_20 && !this->field_50;
        case 2:
            return this->field_22 && !this->field_52;
    }
    return false;
}

// the skip button (+8) held, unless the pad is disabled (+0x10e / +0x11f), in a mode above 3, or the ped
// is busy (intelligence 0x61d310, or its simplest active task is 0x3fe)
// 0x551280
bool CPad::Func_551280() {
    if (field_10e)
        return false;
    return this->m_NewLeftShoulder2 && !this->m_OldLeftShoulder2;
}

// 0x5512b0
bool CPad::Func_5512b0() {
    if (field_10e)
        return false;
    return this->m_NewRightShoulder2 && !this->m_OldRightShoulder2;
}

// 0x5512e0
short CPad::GetDisplayVitalStats(CPed* ped) {
    if (this->field_10e)
        return 0;
    if (this->m_bDisablePlayerDisplayVitalStats)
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
    return 0 != this->m_NewLeftShoulder1;
}

// edge detectors on pad 1's left stick (past +-15 after being within +-5); `this` is unused
// 0x551380
bool CPad::StickUpJustPushed() {
    short v = gPads[0].field_2;
    if (v < -15 && g_c00a80 >= -5) {
        g_c00a80 = v;
        return true;
    }
    g_c00a80 = v;
    return false;
}

// 0x5513b0
bool CPad::StickDownJustPushed() {
    short v = gPads[0].field_2;
    if (v > 15 && g_c00a84 <= 5) {
        g_c00a84 = v;
        return true;
    }
    g_c00a84 = v;
    return false;
}

// 0x5513e0
bool CPad::StickLeftJustPushed() {
    short v = gPads[0].field_0;
    if (v < -15 && g_c00a88 >= -5) {
        g_c00a88 = v;
        return true;
    }
    g_c00a88 = v;
    return false;
}

// 0x551410
bool CPad::StickRightJustPushed() {
    short v = gPads[0].field_0;
    if (v > 15 && g_c00a8c <= 5) {
        g_c00a8c = v;
        return true;
    }
    g_c00a8c = v;
    return false;
}

// 0x5514a0
bool CPad::CollectPickupJustDown() {
    if (this->field_10e)
        return false;
    switch (this->Mode) {
        case 0:
        case 1:
            return this->m_NewLeftShoulder1 && !this->m_OldLeftShoulder1;
        case 2:
            return this->field_1e && !this->field_4e;
        case 3:
            return this->field_22 && !this->field_52;
    }
    return false;
}

// a pad button by control mode (+0x10a: 0/1 +0x8, 2 +0x1e, 3 +0x22); none while disabled (+0x10e)
// 0x551510
bool CPad::Func_551510() {
    if (this->field_10e)
        return false;
    switch ((unsigned short)this->Mode) {
        case 0:
        case 1:
            if (this->m_NewLeftShoulder1)
                return true;
            return false;
        case 2:
            if (this->field_1e)
                return true;
            return false;
        case 3:
            if (this->field_22)
                return true;
            return false;
    }
    return false;
}

char g_c007a2; // 0xc007a2 (invert)
// a ped on foot or a vehicle passenger also steers with the left stick when it is deflected more
static bool UsesBothSticks_551(CPed* ped) {
    if (g_bfc063 || !ped)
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
    if (this->field_10e)
        return 0;
    short r = (short)this->m_NewRightStickX, l = this->field_0;
    if (UsesBothSticks_551(ped) && fabs((float)l) > fabs((float)r))
        r = l;
    return r;
}

// right stick y (+0x6) the same way (+0x2), negated with 0xc007a2
// 0x551b10
short CPad::Func_551b10(CPed* ped) {
    if (this->field_10e)
        return 0;
    short r = (short)this->m_NewRightStickY, l = this->field_2;
    if (UsesBothSticks_551(ped) && fabs((float)l) > fabs((float)r))
        r = l;
    if (g_c007a2)
        r = -r;
    return r;
}

// 0x551bf0
bool CPad::Func_551bf0() {
    if (this->field_10e)
        return false;
    return this->field_10 ? true : false;
}

// 0x551c10
bool CPad::Func_551c10() {
    if (this->field_10e)
        return false;
    return this->field_12 ? true : false;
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
    memset(&this->m_leftStickXHistory, 0, 0xa8);
    gNewKeyState.Clear();
    gOldKeyState.Clear();
    gTempKeyState.Clear();
    gMouseCur.ClearButtons();
    gMouseOld.ClearButtons();
    gMouseNew.ClearButtons();
    if (b)
        this->field_108 = 0;
    this->ShakeDur = 0;
    this->ShakeFreq = 0;
    if (a) {
        this->field_10e = 0;
        memset(&this->m_bDisablePlayerEnterCar, 0, 7);
    }
    memset(&this->field_111, 0, 8); // bytes +0x111..+0x118
    memset(&this->m_lastTouchedTime, 0, 0x10);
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
    *st = *Reconcile(&tmp, &PCTempKeyState, &PCTempJoyState);
    *st = *Reconcile(&tmp, &PCTempMouseState, st);
    memset(data->field_78, 0, 0x90);
    if (st->HasInput())
        data->m_lastTouchedTime = gTimeMs;
    if (++data->field_116 >= 5)
        data->field_116 = 0;
    bool b = false;
    if (!(short)data->field_10e) {
        switch (this->Mode) {
            case 0:
            case 3: b = st->w[0x12] != 0; break;
            case 1: b = st->w[4] != 0; break;
            case 2: b = st->w[6] != 0; break;
        }
    }
    data->field_111[data->field_116] = b;
    for (int i = 9; i > 0; i--)
        data->m_leftStickXHistory[i] = data->m_leftStickXHistory[(i - 1)];
    if ((unsigned char)data->m_JustOutOfFrontEnd)
        data->m_JustOutOfFrontEnd--;
}

// 0x552b40
void Func_552b40() {}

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

HRESULT Func_77c950(int pad); // 0x77c950: poll joystick
// 0x551c30
bool CPad::Func_551c30() {
    if (field_10e)
        return false;
    return !(this->field_16) && this->field_46;
}

// 0x551c60
bool CPad::Func_551c60() {
    if (field_10e)
        return false;
    return !(this->field_14) && this->field_44;
}

// per-frame pad update: mouse, joystick, controller config, both pads; keyboard states shift
// 0x552d70
void Func_552d70() {
    gPads[0].UpdateMouse();
    Func_77c950(0);
    gControls.Func_53bfb0();
    gControls.Func_540600();
    gControls.Func_540990();
    gPads[0].Update(0);
    gPads[1].Update(1);
    gOldKeyState = gNewKeyState;
    gNewKeyState = gTempKeyState;
}

extern float gTimeStep; // 0xc0fd50
// 0x552df0
void UpdatePads_552df0() { Func_552d70(); }

// 0x5505d0
short CPad::GetCarGunUpDown() {
    if (this->field_10e == 0) {
        int m = this->Mode;
        if (m > 2) {
            if (m == 3)
                return ((int)this->field_10 - (int)this->field_12) / 2;
            return 0;
        }
        return this->m_NewRightStickY;
    }
    return 0;
}

// 0x550610
short CPad::GetCarGunLeftRight() {
    if (this->field_10e == 0) {
        int m = this->Mode;
        if (m > 2) {
            if (m == 3)
                return ((int)this->field_16 - (int)this->field_14) / 2;
            return 0;
        }
        return (unsigned int)this->m_NewRightStickX;
    }
    return 0;
}

// 0x550d60
unsigned char CPad::GetMeleeAttack(char param_2) {
    if (this->field_10e == 0) {
        if (this->field_22 != 0) {
            return 1;
        }
        if (param_2 != '\0') {
            if (this->field_20 != 0) {
                return 2;
            }
            if (this->field_1c != 0) {
                return 3;
            }
            if (this->field_1e != 0) {
                return 4;
            }
        }
    }
    return 0;
}

// 0x551130
bool CPad::Func_551130() {
    if (this->field_10e != 0) return false;
    if (this->m_bDisablePlayerDuck) return false;
    if (this->field_24) return true; // +0x24
    return false;
}

// 0x551180
bool CPad::Func_551180() {
    if (this->field_10e != 0) return false;
    if (this->m_bDisablePlayerJump != 0) return false;
    if (this->field_1c) return true;
    return false;
}

// 0x551810
unsigned short CPad::Func_551810(CPed* ped) {
    unsigned short uVar1;

    uVar1 = 0;
    if ((field_10e == 0) && ((gDraft_c007a3 != '\0' || (g_bfc063 != '\0')))) {
        if ((ped != 0) && (ped->m_attachedTo != 0)) {
            return 0;
        }
        if (gDraft_940014 != '\0') {
            return (unsigned short)field_0;
        }
        uVar1 = this->m_NewRightStickX;
    }
    return uVar1;
}

// 0x551860
unsigned short CPad::GetPedWalkUpDown(CPed* ped) {
    unsigned short uVar1;

    uVar1 = 0;
    if ((this->field_10e == 0) && ((gDraft_c007a3 != '\0' || (g_bfc063 != '\0')))) {
        if ((ped != 0) && (ped->m_attachedTo != 0)) {
            return 0;
        }
        if (gDraft_940014 != '\0') {
            return (unsigned short)this->field_2;
        }
        uVar1 = this->m_NewRightStickY; // +0x6
    }
    return uVar1;
}

// 0x550910
bool CPad::HornJustDown() {
    if (this->field_10e != 0)
        return false;
    switch (this->Mode) {
        case 0:
        case 3:
            return (this->field_24 != 0) && (this->field_54 == 0);
        case 1:
            return (this->m_NewLeftShoulder1 != 0) && (this->m_OldLeftShoulder1 == 0);
        case 2:
            return (this->m_NewRightShoulder1 != 0) && (this->m_OldRightShoulder1 == 0);
        default:
            return false;
    }
}

// 0x5509a0
short CPad::Func_5509a0() {
    if (this->field_10e == 0) {
        int mode = this->Mode;
        if (mode >= 0) {
            if (mode > 2) {
                if (mode == 3 && this->m_NewRightShoulder1 != 0)
                    return 1;
            } else {
                if (this->field_22 != 0)
                    return 1;
                if (this->m_bDisablePlayerFireWeaponWithL1 == 0 && this->m_NewLeftShoulder1 != 0)
                    return 2;
            }
        }
    }
    return 0;
}

// 0x550b90
int CPad::GetWeapon(CPed* ped_) {
    CPed* ped = ped_;
    if (this->field_10e != 0)
        return 0;
    if (this->m_bDisablePlayerFireWeapon != 0)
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
    if (this->m_bDisablePlayerFireWeaponWithL1 != 0)
        useAlt = false;
    int r = 0;
    switch (this->Mode) {
        case 0:
        case 1:
            r = (int)this->field_22;
            if (useAlt)
                r += (int)this->m_NewLeftShoulder1;
            break;
        case 2:
            return (int)this->field_20;
        case 3:
            r = (int)this->m_NewRightShoulder1;
            break;
    }
    return r;
}

// 0x5510e0
bool CPad::GetEnterTargeting() {
    if (this->field_10e != 0)
        return false;
    int mode = this->Mode;
    if (mode >= 0) {
        if (mode > 2) {
            if (mode == 3)
                return (this->m_NewLeftShoulder1 != 0) && (this->m_OldLeftShoulder1 == 0);
        } else {
            return (this->m_NewRightShoulder1 != 0) && (this->m_OldRightShoulder1 == 0);
        }
    }
    return false;
}

// 0x551560
bool CPad::SniperZoomIn() {
    if (this->field_10e != 0)
        return false;
    switch (this->Mode) {
        case 0:
        case 1:
        case 3:
            return (this->m_NewLeftShoulder2 != 0) || (this->field_1c != 0);
        case 2:
            return this->field_1e ? true : false;
        default:
            return false;
    }
}

// 0x5515b0
bool CPad::SniperZoomOut() {
    if (this->field_10e != 0)
        return false;
    switch (this->Mode) {
        case 0:
        case 1:
        case 3:
            return (this->m_NewRightShoulder2 != 0) || (this->field_20 != 0);
        case 2:
            return this->field_1c ? true : false;
        default:
            return false;
    }
}

// 0x551600
unsigned short CPad::LookAroundLeftRight(CPed* ped) {
    if (this->field_10e == 0) {
        short s3, s2;
        if (gDraft_940014 != 0) {
            s3 = (short)this->m_NewRightStickX;
            s2 = this->field_0;
        } else {
            s3 = this->field_0;
            s2 = (short)this->m_NewRightStickX;
        }
        // the original compares in both branches (the condition is not merged)
        if (g_bfc063 == 0) {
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

// 0x551700
short CPad::LookAroundUpDown(CPed* ped) {
    if (this->field_10e == 0) {
        short s3, s2;
        if (gDraft_940014 != 0) {
            s3 = (short)this->m_NewRightStickY;
            s2 = this->field_2;
        } else {
            s3 = this->field_2;
            s2 = (short)this->m_NewRightStickY;
        }
        // the original compares in both branches (the condition is not merged)
        if (g_bfc063 == 0) {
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
        if (g_c007a2 != 0)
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

// 0x5518b0
short CPad::Func_5518b0() {
    float f = (float)(int)gDraft_c007ec;
    float af = f < 0.0f ? -f : f;
    if (100.0 < af && !(this->field_10e == 0 ? Draft_5518b0_nz(this->field_26) : false)) {
        return (int)(f > 0.0f ? (f - 100.0) + 50.0 : (100.0 + f) - 50.0);
    }
    if (gCamera.m_cams[0].Using3rdPersonMouseCam() != 0) {
        float af2 = f < 0.0f ? -f : f;
        if (50.0 < af2)
            return (int)((f > 0.0f ? f - 50.0 : 50.0 + f) * 0.5);
    }
    return 0;
}

// 0x5519c0
int CPad::Func_5519c0() {
    short s = gDraft_c007ee;
    if (g_c007a2 != 0)
        s = -s;
    int absS = s < 0 ? -s : s;
    if (absS > 100) {
        if (this->field_10e != 0 || this->field_26 == 0) {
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
        if (gDraft_c005ca[i] != 0 && gDraft_c0035a[i] == 0 && len < param_2 - 1) {
            param_1[len++] = (char)(i + 'A');
            param_1[len] = '\0';
        }
        if (gDraft_c0060a[i] != 0 && gDraft_c0039a[i] == 0 && len < param_2 - 1) {
            param_1[len++] = (char)(i + 'a');
            param_1[len] = '\0';
        }
    }
    for (int i = 0; i < 10; i++) {
        if (gDraft_c005a8[i] != 0 && gDraft_c00338[i] == 0 && len < param_2 - 1) {
            param_1[len++] = (char)(i + '0');
            param_1[len] = '\0';
        }
    }
    if (gDraft_c00588 != 0 && gDraft_c00318 == 0 && len < param_2 - 1) {
        param_1[len++] = ' ';
        param_1[len] = '\0';
    }
    if (((gDraft_c0074c != 0 && gDraft_c004dc == 0) || (gDraft_c00784 != 0 && gDraft_c00514 == 0)) && len > 0) {
        param_1[len - 1] = '\0';
    }
    if ((g_c0078a == 0 || g_c0051a != 0) &&
        (gMouseWheelUp == 0 || g_c004e6 != 0) &&
        (gMouseWheelDown == 0 || g_c004e8 != 0)) {
        return param_1;
    }
    return 0;
}

// 0x552730
void CPad::StartShake_Distance(short param_2, unsigned char param_3, float x, float y, float z) {
    if (gMenu.field_20 != 0 && g_bd6f3d == 0) {
        // six copies of the camera position: the original reads each term through its own register
        CVector* c1 = CameraPos_54b();
        CVector* c2 = CameraPos_54b();
        CVector* c3 = CameraPos_54b();
        CVector* c4 = CameraPos_54b();
        CVector* c5 = CameraPos_54b();
        CVector* c6 = CameraPos_54b();
        float d2 = (c3->y - y) * (c4->y - y) + (c1->x - x) * (c2->x - x) + (c5->z - z) * (c6->z - z);
        y = (float)sqrt(d2);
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
    if (gMenu.field_20 != 0 && g_bd6f3d == 0) {
        if (FindPlayerVehicle(-1, false) == 0 || (FindPlayerVehicle(-1, false))->m_nVehicleType != 6) {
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
