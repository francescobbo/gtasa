#pragma once

// declared for the units that call them (tools/declhome.py --move)
bool LoadColFromBuffer_5483f0(const char* buf, int size, unsigned char slot); // 0x5483f0
CEntity* LoadObjectInstance(const char* line);                    // 0x548620: inst line -> entity
