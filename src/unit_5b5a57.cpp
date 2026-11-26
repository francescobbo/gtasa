#include "Placeable.h"

struct CIplPool_405a00;
extern CIplPool_405a00* gIplPool_95bbbc; // 0x95bbbc

// 0x5b5a60
void CDummyObject::Func_5b5a60(CEntity* object) {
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
        char** pool = (char**)gIplPool_95bbbc;
        char* slot = pool[1][ipl] & 0x80 ? 0 : pool[0] + ipl * 0x34;
        if (slot[0x2f]) {
            m_flags ^= (object->m_flags ^ m_flags) & 0x200;
            m_flags ^= (object->m_flags ^ m_flags) & 0x80;
            m_flags ^= (object->m_flags ^ m_flags) & 1;
        }
    }
    m_lod = object->m_lod;
    object->m_lod = 0;
}
