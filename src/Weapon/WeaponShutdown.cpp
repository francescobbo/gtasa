// 0x76d640 calls all three empty shutdown routines even in this build.
// Keeping their bodies out of sight preserves the calls. Name from both reference trees.
#include "Common.h"
#include "ColModel.h"
#include "ProjectileInfo.h"
#include "WeaponProjectiles.h"
#include "WeaponEffects.h"
#include "WeaponShutdown.h"

extern CColModel gPelletTestCol; // 0xd16230

// 0x76d640
void ShutdownWeapons() {
    ShutdownWeaponInfo();
    ShutdownShotInfos();
    ShutdownExplosions();
    ShutdownProjectileInfo();
    ShutdownBulletInfos();
    gPelletTestCol.RemoveCollisionVolumes();
}
