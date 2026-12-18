#pragma once

// Defined in FindPlayer.cpp
struct CVector;
class CPhysical;
CVector* FindPlayerCoors(CVector* out, int player); // 0x560ce0
CVector* FindPlayerSpeed(int player); // 0x560d60
CPhysical* FindPlayerEntity(int player); // 0x560df0
CVector* FindPlayerCentreOfWorld(int player); // 0x560f20
