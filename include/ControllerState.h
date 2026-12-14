#pragma once
// CControllerState: one pad's input state (0x30 bytes, 24 shorts). Class and member names: Android Core/Pad.h (same
// size, same order). w[] is the same state by index: some code (0x550010, 0x54fb40) walks the groups by index.
struct CControllerState {
    bool HasInput(); // 0x54fb40 any stick, button or d-pad input
    union {
        struct {
            short LeftStickX;          // +0x0
            short LeftStickY;          // +0x2
            short RightStickX;         // +0x4
            short RightStickY;         // +0x6
            short LeftShoulder1;       // +0x8
            short LeftShoulder2;       // +0xa
            short RightShoulder1;      // +0xc
            short RightShoulder2;      // +0xe
            short DPadUp;              // +0x10
            short DPadDown;            // +0x12
            short DPadLeft;            // +0x14
            short DPadRight;           // +0x16
            short Start;               // +0x18
            short Select;              // +0x1a
            short ButtonSquare;        // +0x1c
            short ButtonTriangle;      // +0x1e
            short ButtonCross;         // +0x20
            short ButtonCircle;        // +0x22
            short ShockButtonL;        // +0x24
            short ShockButtonR;        // +0x26
            short m_bChatIndicated;    // +0x28
            short m_bPedWalk;          // +0x2a
            short m_bVehicleMouseLook; // +0x2c
            short m_bRadioTrackSkip;   // +0x2e
        };
        short w[24];
    };
};
typedef char CControllerState_size_check[sizeof(CControllerState) == 0x30 || sizeof(void*) != 4 ? 1 : -1];
