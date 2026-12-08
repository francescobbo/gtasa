// Boundary: unproven: a name-to-key lookup by type code (hash, weapon type, model id). The original calls 0x4a09d0 from 0x4a1850; it is a separate object from CFx.cpp (found by inlining trial).

#include "Common.h"

class CBaseModelInfo;
CBaseModelInfo* GetModelInfoByName(const char* name, int* id); // 0x4cf9a0
int FindWeaponType(const char* name);                          // 0x7772a0
unsigned HashKeyUpper(const char* s);                          // 0x54d090

// 0x4a09d0
int Func_4a09d0(const char* param_1, int param_2) {
    int iVar1;

    if (((param_2 != 4) && (param_2 != 6)) && (param_2 != 5)) {
        if (param_2 == 9) {
            iVar1 = FindWeaponType(param_1);
            return iVar1;
        }
        if (param_2 != 2) {
            param_2 = -1;
            GetModelInfoByName(param_1, (int*)(&param_2));
        }
        return param_2;
    }
    iVar1 = HashKeyUpper(param_1);
    return iVar1;
}
