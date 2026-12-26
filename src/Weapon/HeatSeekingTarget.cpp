// Inferred boundary. With this body visible to UpdateProjectiles, MSVC moves
// the next load ahead of each store in the forward-vector copy at 0x76c39f.
#include "Vehicle.h"
#include "WeaponProjectiles.h"
#include "CollisionTests.h"

// CWeapon::EvaluateTargetForHeatSeekingMissile. Lower scores are better.
// 0x771930
float EvaluateTargetForHeatSeekingMissile_76b(CEntity* e, CVector* pos, CVector* dir, float maxRatio, char favourAir,
                                              CEntity* preferred) {
    CVector delta = *PLACEABLE_POS(e) - *pos;
    (void)delta.x; // Keep the original x87 load order in Magnitude.
    float dist = delta.Magnitude();
    CVector end = *pos + 250.0f * *dir;
    CVector target = *PLACEABLE_POS(e);
    float lineDist = DistToLine(pos, &end, &target);
    float score = sqrtf(dist) * 0.1f + lineDist / dist;
    if (lineDist * maxRatio < dist) {
        if (favourAir && (e->m_typeStatus & 7) == 2) {
            int cls = ((CVehicle*)e)->m_nVehicleSubType;
            if (cls == 3 || cls == 4)
                score = (float)(score * 0.25);
        }
        if (preferred && preferred == e)
            score = (float)(0.25 * score);
        return score;
    }
    return -1.0f;
}
