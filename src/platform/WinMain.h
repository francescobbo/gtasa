#pragma once

// declared for the units that call them (tools/declhome.py --move)
extern int gMaxFPS;        // 0xca3db8 (frame rate? WinMain's timer is 1000 / this)
void InitJoystickInfo();                                               // 0x77cd20 (same unit)
HRESULT PollJoystick(int pad); // 0x77c950: poll joystick
extern int gSubsystemEventSent; // 0xd1dc48: set to 1 once the subsystem event is sent
extern int gWinMainState;    // 0xd19020: WinMain state
