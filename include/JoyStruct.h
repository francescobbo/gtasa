#pragma once
// JoyStruct / CJoySticks: the two game pads' joystick info (names and layout from gta-reversed's ControllerConfigManager.h,
// same fields: 0x77c950 reads/sets them per pad, 0x77ab10 sets the axis flags from the device's axes, 0x77cd20 clears them).
// 2 at 0xd1dc90.
struct JoyStruct {
    unsigned wDeviceID;      // +0x0
    bool bJoyAttachedToPort; // +0x4 set when the pad's DirectInput device exists
    bool bZAxisPresent;      // +0x5
    bool bZRotPresent;       // +0x6
    unsigned wVendorID;      // +0x8 LOWORD of DIPROP_VIDPID
    unsigned wProductID;     // +0xc HIWORD of DIPROP_VIDPID
};
typedef char JoyStruct_size_check[sizeof(JoyStruct) == 0x10 || sizeof(void*) != 4 ? 1 : -1];
struct CJoySticks {
    JoyStruct JoyStickNum[2];
};
extern CJoySticks AllValidWinJoys; // 0xd1dc90
