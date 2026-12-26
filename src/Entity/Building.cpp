// 0x403e00-0x40418d: CPlaceable family overrides
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include "Building.h"
#include "Pool.h"
#include "BaseModelInfo.h"
#include "Pools.h"
#include "Streaming.h"


// CBuilding: an entity of type 1 that uses collision
// 0x403e00
CBuilding::CBuilding() {
    m_flags |= 1;
    m_type = 1;
}

// sets flag bit 2 at +0x1c; the argument is a byte (movzx), Placeable.h declares it int
// 0x403e20
void CEntity::SetIsStatic(int a0) { m_flagBits.bit2 = (unsigned char)a0; }

// 0x403e40
void CEntity::ProcessControl() {}

// 0x403e50
void CEntity::ProcessCollision() {}

// 0x403e60
void CEntity::ProcessShift() {}

// 0x403e70
bool CEntity::TestCollision(int a0) { return false; }

// 0x403e80
void CEntity::Teleport(CVector pos, char a3) {}

// 0x403e90
void CEntity::GetCollisionFlags(CEntity* a0, bool a1, char* a2, char* a3, char* a4, char* a5) {}

// 0x403ea0
unsigned char CEntity::GetCollisionSubSteps(char* a0, char* a1) { return 1; }

// 0x403eb0
void CEntity::MarkForRemoval() {}

// only tail-calls ~CEntity; not referenced anywhere (likely CBuilding's own dtor, unproven)
// 0x403ec0
void CEntity::Func_403ec0() { CEntity::~CEntity(); }

// calls DeleteRwObject, calls RemoveModel on the old index if its entry's field_8 is 0, stores the new index
// 0x403ed0
void CEntity::ReplaceModelIndex(int a0) {
    DeleteRwObject();
    if (gModelInfos[m_modelIndex]->m_nRefCount == 0)
        StreamingRemoveModel(m_modelIndex);
    m_modelIndex = a0;
}

// 0x403f20
void CAnimatedBuilding::PreRender() {
    if (!m_rwObject) {
        return;
    }
    CEntity::PreRender();
    UpdateRwFrame();
    UpdateRpHAnim();
}

// the building pool's members, out of line (0x38-byte slots)
// 0x403f40 target: ?IsFreeAt@?$ObjectPool@VCBuilding@@@@QAE_NH@Z
template bool ObjectPool<CBuilding>::IsFreeAt(int i);
// 0x403f60 target: ?GetId@?$ObjectPool@VCBuilding@@@@QAEHH@Z
template int ObjectPool<CBuilding>::GetId(int i);
// 0x403f80 target: ?SetFreeAt@?$ObjectPool@VCBuilding@@@@QAEXH_N@Z
template void ObjectPool<CBuilding>::SetFreeAt(int i, bool v);
// 0x403fb0 target: ?SetIdAt@?$ObjectPool@VCBuilding@@@@QAEXHE@Z
template void ObjectPool<CBuilding>::SetIdAt(int i, unsigned char id);
// 0x403fd0 target: ?New@?$ObjectPool@VCBuilding@@@@QAEPAVCBuilding@@XZ
template CBuilding* ObjectPool<CBuilding>::New();
// 0x404030 target: ?Delete@?$ObjectPool@VCBuilding@@@@QAEXPAVCBuilding@@@Z
template void ObjectPool<CBuilding>::Delete(CBuilding* p);
// 0x404060 target: ?IsValidPtr@?$ObjectPool@VCBuilding@@@@QAE_NPAVCBuilding@@@Z
template bool ObjectPool<CBuilding>::IsValidPtr(CBuilding* p);

// 0x4040a0 target: ??2CBuilding@@SAPAXI@Z
void* CBuilding::operator new(size_t) { return gBuildingPool->New(); }

// true if p is a building-pool slot in use (null-safe)
// 0x4040f0
bool IsBuildingPointerValid(CBuilding* p) {
    if (!p)
        return false;
    int i = p - gBuildingPool->objects;
    if (i >= 0 && i < gBuildingPool->size && !gBuildingPool->IsFreeAt(i)) // not via Func_404060: different code
        return true;
    return false;
}

// 0x4040b0 target: ??3CBuilding@@SAXPAX@Z
void CBuilding::operator delete(void* e) {
    ObjectPool<CBuilding>* p = gBuildingPool;
    int i = (CBuilding*)e - p->objects;
    p->flags[i].free = 1;
    if (i < p->firstFree)
        p->firstFree = i;
}

// CBuilding scalar deleting destructor: ~CEntity, then operator delete inlined
// 0x404140 target: ??_GCBuilding@@UAEPAXI@Z
