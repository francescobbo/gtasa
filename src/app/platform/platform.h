#pragma once
#include "RwGlobals.h"

// declared for the units that call them (tools/declhome.py --move)
class CPtrListDouble;
struct RwImage;
extern float gXaxis[3];                                                         // 0x9465d0 (rotation axis)
extern float gYaxis[3];                                                         // 0x9465dc (rotation axis)
extern int gKeyboardHandlerSet;   // 0xca3dc8
extern int gMouseHandlerSet;          // 0xca3dd4
extern int gPadHandlerSet;          // 0xca3de0
extern int g_ca3dec; // 0xca3dec
int RsEventHandler(int event, void* param); // 0x637a10
int RsPadEventHandler(int msg, void* arg);            // 0x637400
void RsRwTerminate();              // 0x637440
int SendKeyboardEvent(int msg, void* arg); // 0x6373c0

// declared for the units that call them (tools/declhome.py --move)
class CPtrListDouble;
struct RwImage;
extern CPtrListDouble gList; // 0xca3e04
RwImage* RsGrabScreen(RwCamera* camera);     // 0x637980
int RsInitialize();                                        // 0x637460 (Entity/Ped/PlayerPedControl.cpp): settings defaults
RwBool RsRwInitialize(HWND hWnd);             // 0x637b20 (below)
