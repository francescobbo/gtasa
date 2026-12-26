#pragma once

// declared for the units that call them (tools/declhome.py --move)
FILE* Func_4b2940(const char* name, const char* mode);   // 0x4b2940 (FileOpen)
bool Func_4b2950(FILE* f, char* buf, int size);          // 0x4b2950 (FileReadLine)
void Func_4b2960(FILE* f);                               // 0x4b2960 (FileClose)
