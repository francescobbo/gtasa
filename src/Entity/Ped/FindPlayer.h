#pragma once

// Defined in FindPlayer.cpp
struct CVector;
class CPhysical;
CVector* FindPlayerCoors(CVector* out, int player); // 0x560ce0
CVector* FindPlayerSpeed(int player); // 0x560d60
CPhysical* FindPlayerEntity(int player); // 0x560df0
CVector* FindPlayerCentreOfWorld(int player); // 0x560f20

// declared for the units that call them (tools/declhome.py --move)
extern CVector gMapFallbackPosition; // 0xc0187c
const CVector* FindMapPlayerPosition(int player); // 0x560fe0
CVehicle* Func_560e30(int player);                         // 0x560e30
float* Func_5610d0(float* out, int player);   // 0x5610d0: player position
float Func_561100(int player);                                                                    // 0x561100: heading
