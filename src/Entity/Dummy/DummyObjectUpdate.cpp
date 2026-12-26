// Boundary: fragment. CDummyObject::UpdateFromObject (0x5b5a60) is in objmap's CDummyObject block (0x5b58f0-0x5ba0a0), whose main part is DummyObject.cpp in another unit, so it is named by its content.
#include "Dummy.h"

#include "IplPool.h"
#include "rw_min.h"

// 0x5b5a60
void CDummyObject::UpdateFromObject(CEntity* object) {
    m_flags |= 0x81;
    object->m_flags |= 0x2000;
    AttachToRwObject(object->m_rwObject, false);
    object->m_flags &= ~0x2000u;
    if (m_rwObject) {
        RwMatrix* rwMatrix = &m_rwObject->parent->modelling;
        if (m_matrix)
            m_matrix->UpdateRwMatrix(rwMatrix);
        else
            m_placement.UpdateRwMatrix(rwMatrix);
    }
    object->DetachFromRwObject();

    unsigned char ipl = (unsigned char)object->m_IplIndex;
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
