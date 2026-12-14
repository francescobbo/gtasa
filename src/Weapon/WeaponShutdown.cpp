// 0x76d640 calls all three empty shutdown routines even in this build.
// Keeping their bodies out of sight preserves the calls. Name from both reference trees.
#include "Common.h"
#include "ColModel.h"
#include "ProjectileInfo.h"

extern CColModel gPelletTestCol; // 0xd16230
void ShutdownBulletInfos(); // 0x768d70
void ShutdownExplosions(); // 0x769660
void ShutdownShotInfos(); // 0x76ced0
void ShutdownWeaponInfo(); // 0x7771d0

// 0x76d640
void ShutdownWeapons() {
    ShutdownWeaponInfo();
    ShutdownShotInfos();
    ShutdownExplosions();
    ShutdownProjectileInfo();
    ShutdownBulletInfos();
    gPelletTestCol.RemoveCollisionVolumes();
}
