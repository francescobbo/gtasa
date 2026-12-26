#pragma once

// declared for the units that call them (tools/declhome.py --move)
extern bool gGammaSaved;         // 0xd1dc29
int AttachPlugins();                                      // 0x54dbf0
bool BeginClearedFrame(char r, char g, char b, char r2, char g2, char b2, short a); // 0x54da10: begin a cleared frame
bool Func_54db10(unsigned short r, unsigned short g, unsigned short b, unsigned short r2, unsigned short g2, unsigned short b2, short a); // 0x54db10 begin the frame
void Func_54dbc0();                                                           // 0x54dbc0: end the frame
void Terminate3D();                                       // 0x54dc90

// declared for the units that call them (tools/declhome.py --move)
extern char gClearColours[8];
