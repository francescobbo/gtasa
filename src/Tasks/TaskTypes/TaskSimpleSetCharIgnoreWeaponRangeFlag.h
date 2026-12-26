#pragma once

// declared for the units that call them (tools/declhome.py --move)
void AddModelAnim(int model, const char* name);                                                    // 0x47a000
void InitScriptRecords();                           // 0x479fe0
bool SetModelAnimFile(int model, const char* name);                                                // 0x47a0a0
