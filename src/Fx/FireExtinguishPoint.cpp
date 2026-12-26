// Boundary inferred: this function calls CFire::Extinguish, while Shutdown inlines it.
#include "FireMgr.h"

// 0x549280
void CFireMgr::ExtinguishPoint(float x, float y, float z, float r) {
    CFire* f = records;
    int n = 60;
    do {
        if (f->m_flags & 1) {
            float d = (y - f->pos.y) * (y - f->pos.y) + (x - f->pos.x) * (x - f->pos.x) + (z - f->pos.z) * (z - f->pos.z);
            if (d < r * r) {
                f->m_flags &= 0xfd;
                f->Extinguish();
            }
        }
        f++;
    } while (--n);
}
