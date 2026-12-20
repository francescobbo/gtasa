#pragma once

// Defined in Hash.cpp
unsigned HashKeyUpper(const char* s); // 0x54d090
unsigned AppendKey(unsigned key, const char* s); // 0x54d0d0

// declared for the units that call them (tools/declhome.py --move)
unsigned GetUppercaseKey(const char* s);                    // 0x54d060
extern unsigned gCrcTable[256]; // 0x93f8c0 crc table
