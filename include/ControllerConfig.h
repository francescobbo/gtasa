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
        field_12e8 = 0;
        Func_53eb60();
        Func_53ed00();
        Func_53b3d0();
    }
    int GetMouseBindingKey(int action); // 0x53d850
    __declspec(noinline) void Func_53d8d0(int action);
    char* Func_53d620(int action);
    char* Func_53d6f0(int action);
    char* BindingLabel(int action, int rank);
    char* Func_53e440(int action, int type);
    void Func_53ea30(unsigned short action, char* out, int size); // 0x53ea30
    void Func_53eaf0(int action, int key, int slot);
    void Func_53ed00(); // 0x53ed00
    void Func_53d9f0(const struct CMouseControllerState& mouse, bool unused); // 0x53d9f0 default mouse bindings for the buttons the mouse has (MouseState.h)
    void Func_541470(); // 0x541470
    void Func_53ff90(int buttons); // 0x53ff90
    void Func_53eb60(); // 0x53eb60
    void Func_53bb30(int a0, char a1); // 0x53bb30
    char Func_53d810(int a0);          // 0x53d810
    const char* Func_53d820(int a0);           // 0x53d820
    void Func_53b3d0();                // 0x53b3d0
    void Func_53b370(FILE* f);
    int Func_53b320(); // 0x53b320
    int BindingKey(int action, int slot);
    void RemoveBindingConflicts(int action, int key, int slot);
    bool Func_53ebf0(FILE* f); // 0x53ebf0
    void Func_53bfb0();
    __declspec(noinline) bool Func_53bfd0(int key);                        // 0x53bfd0: keyboard key down
    bool Func_53d1b0(int key);                                             // 0x53d1b0: mouse button down
    bool Func_53d2a0(int key);                                             // 0x53d2a0: mouse button released?
    __declspec(noinline) void Func_53dcf0(int key, int slot, CControllerState* state); // 0x53dcf0
    void Func_53df90(int key, int slot, CControllerState* state);                      // 0x53df90
    void Func_53dfe0(int key, int slot, CControllerState* state);                      // 0x53dfe0
    __declspec(noinline) void Func_53e090(int key, int slot, CControllerState* state); // 0x53e090
    void Func_53e2d0(int key, int slot, CControllerState* state);                      // 0x53e2d0
    void Func_53e350(int key, int slot, void* state);
    void Func_53e380(int key, int slot, void* state);
    void Func_53e3c0(int action, int slot);
    void ApplyKey_540600(int key, int slot, CControllerState CPad::* stateMember);
    void Func_540600();
    void Func_540990();
    void Func_540360(int key, unsigned int slot); // 0x540360
    void Func_540520(int key, unsigned int slot); // 0x540520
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
    char GetNumOfSettingsForAction(int action);                       // 0x53d740 how many of the action's four bindings are in use (name from gta-reversed)
    void SetMouseButtonAssociatedWithAction(int action, int button);  // 0x53d870 binding slot 2, priority = bindings in use + 1 (name from gta-reversed)
    char GetIsKeyboardKeyJustDown(int key);       // 0x53c6a0 (name ours: behaviour)
    char m_bJoyJustInitialised;                                 // +0x0 (gta-reversed, by use)
    char pad_1[3];
    unsigned char m_OldJoyState[0x110];   // +0x4 the previous joystick state (a DIJOYSTATE2: WinMain.cpp reads it there) (gta-reversed, by use)
    unsigned char m_NewJoyState[0x110]; // +0x114 the current joystick state (rgbButtons from +0x30: 0x53d7b0) (gta-reversed, by use)
    unsigned field_224;             // +0x224 button bits, the earlier state (0x53b320 tests `field_228 & m && !(field_224 & m)`)
    unsigned field_228;             // +0x228 button bits, the later state
    char field_22c;                 // +0x22c zero: the buttons come from the joystick states (+0x4 / +0x114); nonzero: from the bits at +0x224 / +0x228. Set to 1 by every pad poll (0x77bf30 XInput, 0x77c950 DirectInput; was gPadValid)
    char field_22d[59][0x28];   // +0x22d: 59 text buffers of 0x28 bytes, 0x28 apart (slot k at +0x22d + 0x28 k, up to +0xb65); the GXT label copies of 0x53b3d0 fill the slots they use
    unsigned char field_b65[0x11];  // +0xb65 one flag per pad button (0x53d7b0)
    char pad_b76[0xb78 - 0xb76];
    CControllerBinding field_b78[0x3b][4]; // +0xb78
    char field_12d8[4][4];                 // +0x12d8, cleared by 0x53ed00
    char field_12e8;                       // +0x12e8: mouse has button 1
};
extern CControllerConfig gControls; // 0xbfd4e0
