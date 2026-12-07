#pragma once
// Declarations of unit_768cb0.cpp's functions that other units call.
class CEntity;
struct CVector;

// a new explosion (false: all 16 records busy, or a molotov over water)
bool AddExplosion(CEntity* victim, CEntity* creator, int type, CVector pos, int time, unsigned char makeSound,
                  float camShake, char invisible); // 0x769940
