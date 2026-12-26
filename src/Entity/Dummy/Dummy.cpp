// 0x541e50-0x5420c3: trivial functions.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include "Dummy.h"
#include "Pool.h"
ObjectPool<CDummy>* gDummyPool; // 0xc018b8

// CDummy: an entity of type 5
// 0x541e50
CDummy::CDummy() { m_type = 5; }

// 0x541e70
CDummy::~CDummy() {}

// the dummy pool's members, out of line (0x38-byte slots)
// 0x541e80 target: ?IsFreeAt@?$ObjectPool@VCDummy@@@@QAE_NH@Z
template bool ObjectPool<CDummy>::IsFreeAt(int i);
// 0x541ea0 target: ?GetId@?$ObjectPool@VCDummy@@@@QAEHH@Z
template int ObjectPool<CDummy>::GetId(int i);
// 0x541ec0 target: ?SetFreeAt@?$ObjectPool@VCDummy@@@@QAEXH_N@Z
template void ObjectPool<CDummy>::SetFreeAt(int i, bool v);
// 0x541ef0 target: ?SetIdAt@?$ObjectPool@VCDummy@@@@QAEXHE@Z
template void ObjectPool<CDummy>::SetIdAt(int i, unsigned char id);
// 0x541f50 target: ?New@?$ObjectPool@VCDummy@@@@QAEPAVCDummy@@XZ
template CDummy* ObjectPool<CDummy>::New();

// 0x541f10
bool IsValidPoolDummy_541f10(CEntity* entity) {
    if (!entity)
        return false;
    ObjectPool<CDummy>* pool = gDummyPool;
    int index = pool->GetIndex((CDummy*)entity);
    if (index >= 0 && index <= pool->size)
        return true;
    return false;
}

// 0x541fb0 target: ?Delete@?$ObjectPool@VCDummy@@@@QAEXPAVCDummy@@@Z
template void ObjectPool<CDummy>::Delete(CDummy* p);

// 0x541fe0 target: ??2CDummy@@SAPAXI@Z
void* CDummy::operator new(size_t) { return gDummyPool->New(); }

// 0x541ff0 target: ??3CDummy@@SAXPAX@Z
void CDummy::operator delete(void* p) {
    ObjectPool<CDummy>* pool = gDummyPool;
    int i = pool->GetIndex((CDummy*)p);
    pool->flags[i].free = 1;
    if (i < pool->firstFree)
        pool->firstFree = i;
}

// Inlined into the caller below
static inline bool IsDummyPointerValid_NotInWorld(CDummy* dummy) {
    if (!dummy)
        return false;
    int index = gDummyPool->GetIndex(dummy);
    return index >= 0 && index <= gDummyPool->size; // sic: accepts size itself
}
// 0x542030
bool IsValidPoolDummy_542030(CEntity* entity) {
    if (!IsDummyPointerValid_NotInWorld((CDummy*)entity))
        return false;
    return true;
}

// CDummy scalar deleting destructor: ~CDummy and operator delete inlined
// 0x542070 target: ??_GCDummy@@UAEPAXI@Z
