#include "Dummy.h"

#include "IplPool.h"

// 0x5b5a60
void CDummyObject::UpdateFromObject(CEntity* object) {
    m_flags |= 0x81;
    object->m_flags |= 0x2000;
    AttachToRwObject(object->m_rwObject, false);
    object->m_flags &= ~0x2000u;
    if (m_rwObject) {
        float* rwMatrix = (float*)(*(char**)((char*)m_rwObject + 4) + 0x10);
        if (m_matrix)
            m_matrix->UpdateRwMatrix(rwMatrix);
        else
            m_placement.UpdateRwMatrix(rwMatrix);
    }
    object->DetachFromRwObject();

    unsigned char ipl = ((unsigned char*)object)[0x2e];
    if (ipl) {
        CIplDef* slot = gIplPool->flags[ipl].free ? 0 : &gIplPool->objects[ipl];
        if (slot->disableDynamicStreaming) {
            m_flags ^= (object->m_flags ^ m_flags) & 0x200;
            m_flags ^= (object->m_flags ^ m_flags) & 0x80;
            m_flags ^= (object->m_flags ^ m_flags) & 1;
        }
    }
    m_lod = object->m_lod;
    object->m_lod = 0;
}
