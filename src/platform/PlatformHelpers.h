#pragma once

// declared for the units that call them (tools/declhome.py --move)
extern int gOsType;                        // 0xd18ac8
extern float gPadRX; // 0xd18b10 (PlatformHelpers.cpp)
extern float gPadRY; // 0xd18b14
extern float gPadLX; // 0xd18b18
extern float gPadLY; // 0xd18b1c
HRESULT CreateMouseDevice(bool exclusive);                                    // 0x77ab60
int Func_77b340();                      // 0x77b340
HRESULT InitPads();                                          // 0x77b7f0
void PlayMovieInWindow(int nShow, const char* movie);                   // 0x77b5d0, plays a movie (strings)
void ReleaseMouseDevice();                                                           // 0x77ade0: release the mouse device
void ReleaseMovieObject();                                   // 0x77ae90
void SendShiftKeyEvents(LPARAM* key, int down); // 0x77bd20
bool TranslateVirtualKey(LPARAM* out, LPARAM lParam, WPARAM vk); // 0x77b850, al
extern DWORD gVideoMem;                           // 0xd18ae0: total video memory (0x7795e0)
