// Boundary: unproven: a name-to-key lookup by type code (hash, weapon type, model id). The original calls 0x4a09d0 from 0x4a1850; it is a separate object from CFx.cpp (found by inlining trial).

#include "Common.h"
#include "Hash.h"
#include "ModelInfoClasses.h"
#include "Weapon.h"

class CBaseModelInfo;

// 0x4a09d0
int ResolveNameToKey(const char* param_1, int param_2) {
    int id; // sic: not set for type 2; the compiler puts it in param_2's dead stack slot, so type 2 returns 2
    if (param_2 == 4 || param_2 == 6 || param_2 == 5)
        return HashKeyUpper(param_1);
    if (param_2 == 9)
        return FindWeaponType(param_1);
    if (param_2 != 2) {
        id = -1;
        GetModelInfoByName(param_1, &id);
    }
    return id;
}
