// units.txt row 0x6b2336-0x6b23a0: small CWeaponInfo accessors (placeholder names).
#include "Weapon.h"

// 0x6b2350
int CWeaponInfo::GetCrouchReloadAnimationID() {
    if ((unsigned char)(flags >> 13) & 1 && (unsigned char)(flags >> 12) & 1)
        return 0xe3;
    return 0;
}
