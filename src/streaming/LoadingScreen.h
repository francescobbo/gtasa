#pragma once

// Defined in LoadingScreen.cpp
extern char gRenderingMirror; // 0xce9504
void PauseLoadingScreen(); // 0x59cbe0
void ContinueLoadingScreen(); // 0x59cbf0

// declared for the units that call them (tools/declhome.py --move)
int AppEventHandler(int msg, void* arg);      // 0x54f000: game-side handler, 2 = not handled
void Func_54e2b0();                                                                                                                       // 0x54e2b0
void Func_54e510();                       // 0x54e510
void Func_54e5d0();                       // 0x54e5d0
void Func_54e9a0();                                    // 0x54e9a0
void Func_54f140();                             // 0x54f140
void Idle(void* arg);                              // 0x54ecc0
void InitialiseGame();                                               // 0x54e920
void LoadingScreen(const char* title, const char* text, const char*);    // 0x54e240: error message
