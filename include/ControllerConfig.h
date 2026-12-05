#pragma once
// CControllerConfig: shared class of the units' copies CControllerConfig_464d, CControllerConfig_53c (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
#include <stdio.h>
// 0xbfd4e0: control bindings (layout from 0x53d8d0, 0x53eb60, 0x53ebf0 and the other methods below).
struct CControllerBinding {                           // 8 bytes; priority 1..4, 0 = unused
    CControllerBinding() : key(0), priority(0) {} // inlined into the static initializer 0x89aa00
    int key;
    int priority;
};
class CControllerConfig {
public:
    CControllerConfig() {
        field_0 = 0;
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
    void Func_53ed00();
    void Func_53d9f0(const struct CStruct_54fd90& mouse, bool unused);
    void Func_541470();
    void Func_53ff90(int buttons); // 0x53ff90
    void Func_53eb60();
    void Func_53bb30(int a0, char a1); // 0x53bb30
    char Func_53d810(int a0);          // 0x53d810
    int Func_53d820(int a0);           // 0x53d820
    void Func_53b3d0();                // 0x53b3d0
    void Func_53b370(FILE* f);
    int Func_53b320();
    int BindingKey(int action, int slot);
    void RemoveBindingConflicts(int action, int key, int slot);
    bool Func_53ebf0(FILE* f);
    void Func_53bfb0();
    __declspec(noinline) bool Func_53bfd0(int key);                        // 0x53bfd0: keyboard key down
    bool Func_53d1b0(int key);                                             // 0x53d1b0: mouse button down
    bool Func_53d2a0(int key);                                             // 0x53d2a0: mouse button released?
    __declspec(noinline) void Func_53dcf0(int key, int slot, void* state); // 0x53dcf0
    void Func_53df90(int key, int slot, void* state);                      // 0x53df90
    void Func_53dfe0(int key, int slot, void* state);                      // 0x53dfe0
    __declspec(noinline) void Func_53e090(int key, int slot, void* state); // 0x53e090
    void Func_53e2d0(int key, int slot, void* state);                      // 0x53e2d0
    void Func_53e350(int key, int slot, void* state);
    void Func_53e380(int key, int slot, void* state);
    void Func_53e3c0(int action, int slot);
    void ApplyKey_540600(int key, int slot, int stateOffset);
    void Func_540600();
    void Func_540990();
    void Func_540360(int key, unsigned int slot); // 0x540360
    void Func_540520(int key, unsigned int slot); // 0x540520
    void Func_53d7b0(int); // 0x53d7b0 (called from unit_777f30.cpp; defined as a view in unit_516ff4.cpp)
    char GetIsKeyboardKeyJustDown(int key);       // 0x53c6a0 (name ours: behaviour)
    char field_0;                                 // +0x0
    char pad_1[0xb78 - 1];
    CControllerBinding field_b78[0x3b][4]; // +0xb78
    char field_12d8[4][4];                 // +0x12d8, cleared by 0x53ed00
    char field_12e8;                       // +0x12e8: mouse has button 1
};
extern CControllerConfig gControls; // 0xbfd4e0
