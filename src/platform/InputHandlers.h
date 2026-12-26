#pragma once

// declared for the units that call them (tools/declhome.py --move)
int InstallInputHandlers();                               // 0x7780e0 (Entity/Vehicle/VehicleRender.cpp)
int KeyboardHandler(int event, void* param);     // 0x777f30
int PadHandler(int event, void* param);          // 0x7780b0
