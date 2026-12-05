#pragma once
// CMouseControllerState: one mouse state (0x14 bytes): the buttons (left, right, middle, wheel up, wheel down,
// two extra buttons), then the wheel delta, x and y movement. The class name is gta-reversed's (same layout and
// the same HasInput at 0x54fd40 by behaviour); member names are ours (gta-reversed: bmx1/bmx2, Z, X, Y).
struct CMouseControllerState {
    bool HasInput(); // 0x54fd40 any button down or any movement (src/unit_5483f0.cpp)
    // the buttons cleared as one dword, one word and one byte (CPad::Clear 0x5524d0 does this for the three states)
    void ClearButtons() {
        *(int*)&lmb = 0;
        *(short*)&wheelDown = 0;
        x2 = 0;
    }
    unsigned char lmb, rmb, mmb, wheelUp, wheelDown, x1, x2; // +0x0
    char pad_7;                                              // +0x7
    float z, x, y;                                           // +0x8
};
typedef char CMouseControllerState_size_check[sizeof(CMouseControllerState) == 0x14 || sizeof(void*) != 4 ? 1 : -1];
extern CMouseControllerState gMouseNew; // 0xc007a4 this frame's state
extern CMouseControllerState gMouseCur; // 0xc007b8 the current state
extern CMouseControllerState gMouseOld; // 0xc007cc the previous state

// The object at 0xc33930 (the mouse invert flags: [0] and [1], read by the mouse look in unit_5483f0.cpp; the same
// address is declared `unsigned char gMouseInvert[2]` in DataGlobalsC.h). Its method 0x54fd90 creates the mouse device
// when needed and returns what the mouse has (gta-reversed: WinInput::GetMouseSetUp; the byte fields are buttons 1..3
// present, [3] / [4] set with 3 axes, [5], [6]). Class name ours.
class CMouseSettings {
public:
    CMouseControllerState Func_54fd90(); // 0x54fd90 thiscall with a hidden result pointer
    unsigned char invert[2];             // +0x0
};
extern CMouseSettings gMouseSettings; // 0xc33930
