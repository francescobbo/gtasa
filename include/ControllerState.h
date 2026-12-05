#pragma once
// CControllerState: one pad's input state (0x30 bytes, 24 shorts). The class name is gta-reversed's (same size,
// same group order). Index of w[]: 0..3 the two sticks (left x, y, right x, y), 4..7 the shoulder buttons,
// 8..11 the d-pad (up, down, left, right), 12..23 the buttons (gta-reversed: Start, Select, Square, Triangle,
// Cross, Circle, the two stick clicks, then the chat/walk/mouse-look/radio-skip flags). Names of the single
// members are not used: the code (0x550010, 0x54fb40) walks the groups by index.
struct CControllerState {
    bool HasInput(); // 0x54fb40 any stick, button or d-pad input
    short w[24];
};
typedef char CControllerState_size_check[sizeof(CControllerState) == 0x30 || sizeof(void*) != 4 ? 1 : -1];
