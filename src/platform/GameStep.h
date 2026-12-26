#pragma once

// declared for the units that call them (tools/declhome.py --move)
extern unsigned int gDraft_bffbb4; // 0xbffbb4 (defined in GameStep.cpp)
void ActivateMenuOnFocus();                                          // 0x54b9c0
void FinalShutdown();                                       // 0x54b990
void Func_54b8e0();                                      // 0x54b8e0
bool InitialiseOnceBeforeRW();                                       // 0x54b8c0
void ProcessGameStep();                   // 0x54bc50
