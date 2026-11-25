// units.txt row 0x63cd1e-0x63d6f0 (exe bring-up). Placeholder names; fields by offset.
#include <string.h>

// melee skill (anim style) index from WEAPON.DAT names; unknown names are unarmed (4)
// 0x63d510
int GetMeleeSkill_63d510(const char* s) {
    if (!strcmp(s, "UNARMED")) return 4;
    if (!strcmp(s, "BBALLBAT")) return 8;
    if (!strcmp(s, "KNIFE")) return 9;
    if (!strcmp(s, "GOLFCLUB")) return 10;
    if (!strcmp(s, "SWORD")) return 0xb;
    if (!strcmp(s, "CHAINSAW")) return 0xc;
    if (!strcmp(s, "DILDO")) return 0xd;
    if (!strcmp(s, "FLOWERS")) return 0xe;
    return 4;
}
