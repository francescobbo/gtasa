// units.txt row 0x686d86-0x6871a0 (class unknown).
#include "Placeable.h"
extern unsigned char gCurrentPlayer_c100bc; // 0xc100bc
extern char gPlayers_686[][0x190];          // 0xc100d0 player infos (the ped at +0)
extern float g_8add80; // 0x8add80
bool Func_4078a0(); // 0x4078a0

// false while the player drives faster than the limit, or while 0x4078a0 says so
// 0x686ed0
bool Func_686ed0() {
    CPed* ped = *(CPed**)gPlayers_686[gCurrentPlayer_c100bc];
    char* veh = (char*)ped->field_58c;
    if ((ped->field_46c & 0x100) && veh) {
        float sx = *(float*)(veh + 0x44), sy = *(float*)(veh + 0x48), sz = *(float*)(veh + 0x4c);
        float s2 = sy * sy + sx * sx + sz * sz;
        if (s2 > g_8add80)
            return false;
    }
    if (Func_4078a0())
        return false;
    return true;
}
