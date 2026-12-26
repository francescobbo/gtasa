#pragma once
// CControllerConfig: shared class of the units' copies CControllerConfig_464d, CControllerConfig_53c (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
#include <stdio.h>
#include "ControllerState.h"
#include "Pad.h"
// 0xbfd4e0: control bindings (layout from 0x53d8d0, 0x53eb60, 0x53ebf0 and the other methods below).
struct CControllerBinding {                           // 8 bytes; priority 1..4, 0 = unused
    CControllerBinding() : key(0), priority(0) {} // inlined into the static initializer 0x89aa00
    int key;
    int priority;
};
class CControllerConfig {
public:
    CControllerConfig() {
        m_bJoyJustInitialised = 0;
        MouseFoundInitSet = 0;
        MakeControllerActionsBlank();
        InitDefaultControlConfiguration();
        Func_53b3d0();
    }
    int GetMouseBindingKey(int action); // 0x53d850
    __declspec(noinline) void ResetSettingOrder(int action);
    char* Func_53d620(int action);
    char* Func_53d6f0(int action);
    char* BindingLabel(int action, int rank); // 0x541370
    char* Func_53e440(int action, int type);
    void Func_53ea30(unsigned short action, char* out, int size); // 0x53ea30
    void SetControllerKeyAssociatedWithAction(int action, int key, int slot);
    void InitDefaultControlConfiguration(); // 0x53ed00
    void InitDefaultControlConfigMouse(const struct CMouseControllerState& mouse, bool unused); // 0x53d9f0 default mouse bindings for the buttons the mouse has (MouseState.h)
    void ReinitControls(); // 0x541470
    void InitDefaultControlConfigJoyPad(int buttons); // 0x53ff90
    void MakeControllerActionsBlank(); // 0x53eb60
    void Func_53bb30(int a0, char a1); // 0x53bb30
    char Func_53d810(int a0);          // 0x53d810
    const char* Func_53d820(int a0);           // 0x53d820
    void Func_53b3d0();                // 0x53b3d0
    void Func_53b370(FILE* f);
    int GetJoyButtonJustDown(); // 0x53b320
    int BindingKey(int action, int slot);
    void RemoveBindingConflicts(int action, int key, int slot);
    bool LoadSettings(FILE* f); // 0x53ebf0
    void ClearSimButtonPressCheckers();
    __declspec(noinline) bool GetIsKeyboardKeyDown(int key);                        // 0x53bfd0: keyboard key down
    bool GetIsMouseButtonDown(int key);                                             // 0x53d1b0: mouse button down
    bool GetIsMouseButtonUp(int key);                                             // 0x53d2a0: mouse button released?
    __declspec(noinline) void AffectControllerStateOn_ButtonDown_Driving(int key, int slot, CControllerState* state); // 0x53dcf0
    void AffectControllerStateOn_ButtonDown_FirstPersonOnly(int key, int slot, CControllerState* state);                      // 0x53df90
    void AffectControllerStateOn_ButtonDown_ThirdPersonOnly(int key, int slot, CControllerState* state);                      // 0x53dfe0
    __declspec(noinline) void AffectControllerStateOn_ButtonDown_FirstAndThirdPersonOnly(int key, int slot, CControllerState* state); // 0x53e090
    void AffectControllerStateOn_ButtonDown_AllStates(int key, int slot, CControllerState* state);                      // 0x53e2d0
    void Func_53e350(int key, int slot, void* state);
    void Func_53e380(int key, int slot, void* state);
    void Func_53e3c0(int action, int slot);
    void ApplyKey_540600(int key, int slot, CControllerState CPad::* stateMember);
    void AffectPadFromKeyBoard();
    void AffectPadFromMouse();
    void Func_540360(int key, unsigned int slot); // 0x540360
    void AffectControllerStateOn_ButtonUp(int key, unsigned int slot); // 0x540520
    void Func_53d7b0(int); // 0x53d7b0 (called from InputHandlers.cpp)
    // the per-group checks of RemoveBindingConflicts (0x541180): each compares key against the bindings of the actions of one group in the slot and calls Func_53e3c0 on a hit
    void Func_540b70(int action, int key, int slot); // 0x540b70
    void Func_540c30(int action, int key, int slot); // 0x540c30
    void Func_540db0(int action, int key, int slot); // 0x540db0
    void Func_540ec0(int action, int key, int slot); // 0x540ec0
    void ClearConflictingAction10(int action, int key, int slot); // 0x5410b0
    void Func_541110(int action, int key, int slot); // 0x541110
    char* Func_5413e0(int action);             // 0x5413e0 the label of the action's first binding in use among the first two (Func_53e440), 0 when none
    CControllerConfig* Func_541430();           // 0x541430 the constructor out of line (the inline one above runs in the static initializer)
    char GetNumOfSettingsForAction(int action);                       // 0x53d740 how many of the action's four bindings are in use
    void SetMouseButtonAssociatedWithAction(int action, int button);  // 0x53d870 binding slot 2, priority = bindings in use + 1
    char GetIsKeyboardKeyJustDown(int key);       // 0x53c6a0 (name ours: behaviour)
    char m_bJoyJustInitialised;                                 // +0x0
    char pad_1[3];
    unsigned char m_OldJoyState[0x110];   // +0x4 the previous joystick state (a DIJOYSTATE2: WinMain.cpp reads it there)
    unsigned char m_NewJoyState[0x110]; // +0x114 the current joystick state (rgbButtons from +0x30: 0x53d7b0)
    unsigned m_OldXInputButtons; // +0x224 button bits, the earlier state (0x53b320 tests `m_NewXInputButtons & m && !(m_OldXInputButtons & m)`); name: behaviour, the previous XInput poll (0x77bf30)
    unsigned m_NewXInputButtons; // +0x228 button bits, the later state; name: behaviour, the current XInput poll (0x77bf30)
    char m_bPadPolled; // +0x22c zero: the buttons come from the joystick states (+0x4 / +0x114); nonzero: from the bits at +0x224 / +0x228. Set to 1 by every pad poll (0x77bf30 XInput, 0x77c950 DirectInput; was gPadValid); name: behaviour
    char field_22d[59][0x28];   // +0x22d: 59 text buffers of 0x28 bytes, 0x28 apart (slot k at +0x22d + 0x28 k, up to +0xb65); the GXT label copies of 0x53b3d0 fill the slots they use
    unsigned char field_b65[0x11];  // +0xb65 one flag per pad button (0x53d7b0)
    char pad_b76[0xb78 - 0xb76];
    CControllerBinding ConfigurationForAction[0x3b][4]; // +0xb78
    char m_bStickMovementBothDown[4][4]; // +0x12d8 cleared by 0x53ed00 (same use in AffectControllerStateOn_ButtonDown_Driving); one array here, name: ours
    char MouseFoundInitSet; // +0x12e8 mouse has button 1 (set in InitDefaultControlConfigMouse, cleared in the ctor)
};
extern CControllerConfig gControls; // 0xbfd4e0

// declared for the units that call them (tools/declhome.py --move)
extern char g_bfe7cc[0x20];                                                            // 0xbfe7cc

// declared for the units that call them (tools/declhome.py --move)
void __stdcall Draft_53bbc0(int param_1, int param_2); // 0x53bbc0 (stdcall, ret 8: no object)
void __stdcall Draft_53bde0(int param_1, int param_2); // 0x53bde0 (stdcall, ret 8: no object)
